// Wide and tall pictures (AspectRatio in graphics.ini).
//
// The title draws a 1280x720 screen, always. The renderer stretches that screen over the picture's
// real shape (CommandProcessor::SurfaceScale); the hooks here undo the stretch where it shows:
// the cameras see more to the sides on a picture wider than 16:9 (Hor+) and more above and below on
// a taller one (Vert+), and the HUD and menus keep their shape in the middle.
//
// sub_8243EAC0 (r3 = the camera's matrices, r4 = its view) builds a camera's projection at r3 + 64
// from the horizontal field of view (camera + 196) and the shape of the view's target:
//     fdivs f12,f30,f2       1 / tan(half the field of view)
//     stfs f12,0(r30)        r30 = r3 + 64: the projection's x scale
//     ...
//     fneg f9,f10
//     stfs f9,84(r31)        its y scale
//     ...
//     mr r5,r30
//     mr r4,r31
//     mr r3,r29              r29 = r31 + 128
//     bl 0x8263ce30          camera x projection
// and then takes the planes it culls with from the product, so the scales are changed at that
// call: what the wider picture shows is not culled. The view's number is at r4 + 4: 1, 2, 4 and 5 are
// the players' cameras and 17 the road's reflection of them (the function compares it with these);
// the mirror, the cube map and the shadow cameras draw square or own-shaped pictures and are left.
//
// sub_82440D80 sets the matrix that every HUD and menu element is drawn with, a scale about the
// middle of the screen:
//     stfs f13,96(r1)        x scale (0.75 of the y scale)
//     stfs f0,116(r1)        y scale
//     addi r4,r1,96
//     bl 0x82453768          sets it for the shader
// The title also parks items just outside its screen ("EVENT HANDLER" above the title screen), which
// the extra picture would show. sub_824457B0 writes the four corners of a HUD or menu item, 32
// bytes apart, at r3 (in the item's units: the screen ends at 1 / the scales above):
//     stfs f..,0(r3) ...     x, y, z of the first corner
// An item wholly beyond the edge the picture was extended past is shrunk to nothing there. One that
// is partly on the screen, or covers it (the dimming behind a dialog), is left as it is.
//
// sub_8245CDF0 draws the rear-view mirror's picture into the frame the HUD draws around it. The place
// is in fractions of the screen; the width is negative, for the mirror's flip:
//     lfs f4,600(r30)        height 0.128
//     lfs f2,592(r30)        top 0.785 (from the bottom)
//     lfs f3,1656(r11)       width -0.275
//     lfs f1,1652(r11)       left 0.638
//     bl 0x8245ca98          builds the quad; called from nowhere else
#include "guest_memory.h"
#include "log.h"
#include "port_config.h"
#include "photo_mode.h"
#include "photo_view.h"
#include "scene_camera.h"

#include <ppc_context.h>

#include <algorithm>
#include <atomic>
#include <bit>
#include <iterator>

namespace
{
    // What 16:9 content is multiplied by to keep its shape: x below 1 on a wider picture, y below 1
    // on a taller one.
    struct Fit
    {
        float x = 1.0f, y = 1.0f;
    };

    const Fit& PictureFit()
    {
        static const Fit fit = [] { // fixed before the title starts
            using Port::Config;
            const Config& c = Config::Get();
            const float k = float(Config::kTitleWidth) * float(c.render_height) / (float(Config::kTitleHeight) * float(c.render_width));
            Fit f;
            if (k < 0.999f)
                f.x = k;
            else if (k > 1.001f)
                f.y = 1.0f / k;
            if (f.x != 1.0f || f.y != 1.0f)
                LOG_PATCH(INFO, "Widescreen: cameras see %.2f times as much %s; the HUD and menus stay 16:9 in the middle",
                          double(1.0f / (f.x * f.y)), f.x != 1.0f ? "across" : "up and down");
            return f;
        }();
        return fit;
    }

    void Scale(uint32_t address, float by)
    {
        GuestMemory::Write32(address, std::bit_cast<uint32_t>(std::bit_cast<float>(GuestMemory::Read32(address)) * by));
    }

    thread_local uint32_t t_projection = 0; // the projection sub_8243EAC0 is building
    thread_local uint32_t t_view = 0;       // and whose
    thread_local bool t_hud_matrix = false; // inside sub_82440D80
    struct Squares
    {
        uint32_t count = 0, items[100] = {};
    };
    thread_local Squares t_squares;
    thread_local Squares* t_white_squares = nullptr; // while sub_82445198 writes its squares
    std::atomic<float> g_hud_edge[2] = {0.0f, 0.0f}; // where the title's screen ends, in HUD units

    float ReadFloat(uint32_t address) { return std::bit_cast<float>(GuestMemory::Read32(address)); }

    // Shrinks an item wholly past the edge the picture was extended beyond (corners as above).
    void HideParkedItem(uint32_t corners)
    {
        const Fit& fit = PictureFit();
        const uint32_t axis = fit.x < 1.0f ? 0 : 1; // the axis the picture was extended along
        const float edge = g_hud_edge[axis];
        if ((axis == 1 && fit.y >= 1.0f) || edge <= 0.0f)
            return;
        bool below = true, above = true;
        float low = 0.0f, high = 0.0f;
        for (uint32_t i = 0; i < 4; i++)
        {
            const float v = ReadFloat(corners + 32 * i + 4 * axis);
            below = below && v <= -edge;
            above = above && v >= edge;
            low = std::min(low, v);
            high = std::max(high, v);
        }
        // The dimming behind a dialog, 1.3 times the title's screen: made to reach the picture's
        // edges. The title screen's picture (1.1 times) keeps its shape.
        if (low <= -1.25f * edge && high >= 1.25f * edge)
        {
            for (uint32_t i = 0; i < 4; i++)
                Scale(corners + 32 * i + 4 * axis, 1.0f / (axis == 0 ? fit.x : fit.y));
            return;
        }
        if (!below && !above)
            return;
        for (uint32_t i = 1; i < 4; i++)
            for (uint32_t c = 0; c < 8; c += 4)
                GuestMemory::Write32(corners + 32 * i + c, GuestMemory::Read32(corners + c));
    }
}

PPC_FUNC_IMPL(__imp__sub_8243EAC0);
PPC_FUNC(sub_8243EAC0)
{
    const uint32_t view = GuestMemory::Read32(ctx.r4.u32 + 4), camera = GuestMemory::Read32(ctx.r4.u32 + 64);
    if (camera != 0 && (view == 1 || view == 2 || view == 4 || view == 5 || view == 17))
        t_projection = ctx.r3.u32 + 64, t_view = view;
    const uint32_t matrices = ctx.r3.u32;
    __imp__sub_8243EAC0(ctx, base);
    t_projection = 0;
    if (camera != 0)
        NoteSceneCamera(matrices, view);
}

PPC_FUNC_IMPL(__imp__sub_8263CE30);
PPC_FUNC(sub_8263CE30)
{
    if (t_projection != 0 && ctx.r5.u32 == t_projection)
    {
        Scale(t_projection, PictureFit().x);
        Scale(t_projection + 20, PictureFit().y);
        const float zoom = ResolvePhotoView(ctx.r4.u32, t_view);
        Scale(t_projection, 1.0f / zoom);
        Scale(t_projection + 20, 1.0f / zoom);
        t_projection = 0;
    }
    __imp__sub_8263CE30(ctx, base);
}

PPC_FUNC_IMPL(__imp__sub_82440D80);
PPC_FUNC(sub_82440D80)
{
    t_hud_matrix = true;
    __imp__sub_82440D80(ctx, base);
    t_hud_matrix = false;
}

PPC_FUNC_IMPL(__imp__sub_82453768);
PPC_FUNC(sub_82453768)
{
    if (t_hud_matrix)
    {
        t_hud_matrix = false;
        const float x = ReadFloat(ctx.r4.u32), y = ReadFloat(ctx.r4.u32 + 20);
        g_hud_edge[0] = x > 0.0f ? 1.0f / x : 0.0f;
        g_hud_edge[1] = y > 0.0f ? 1.0f / y : 0.0f;
        Scale(ctx.r4.u32, PictureFit().x);
        Scale(ctx.r4.u32 + 20, PictureFit().y);
    }
    __imp__sub_82453768(ctx, base);
}

PPC_FUNC_IMPL(__imp__sub_8245CA98);
PPC_FUNC(sub_8245CA98)
{
    const double x = PictureFit().x, y = PictureFit().y;
    ctx.f1.f64 = 0.5 + (ctx.f1.f64 - 0.5) * x;
    ctx.f2.f64 = 0.5 + (ctx.f2.f64 - 0.5) * y;
    ctx.f3.f64 *= x;
    ctx.f4.f64 *= y;
    if (Port::Photo::HideHud()) // the mirror goes with the frame the HUD draws around it
        ctx.f3.f64 = ctx.f4.f64 = 0;
    __imp__sub_8245CA98(ctx, base);
}

PPC_FUNC_IMPL(__imp__sub_824457B0);
PPC_FUNC(sub_824457B0)
{
    const uint32_t corners = ctx.r3.u32;
    __imp__sub_824457B0(ctx, base);
    HideParkedItem(corners);
}

PPC_FUNC_IMPL(__imp__sub_82445198);
PPC_FUNC(sub_82445198)
{
    t_white_squares = &t_squares;
    t_squares.count = 0;
    __imp__sub_82445198(ctx, base);
    t_white_squares = nullptr;
}

PPC_FUNC_IMPL(__imp__sub_8245B588);
PPC_FUNC(sub_8245B588)
{
    __imp__sub_8245B588(ctx, base);
    if (t_white_squares != nullptr && ctx.r3.u32 != 0 && t_white_squares->count < std::size(t_white_squares->items))
        t_white_squares->items[t_white_squares->count++] = ctx.r3.u32;
}

PPC_FUNC_IMPL(__imp__sub_8245B768);
PPC_FUNC(sub_8245B768)
{
    if (t_white_squares != nullptr)
    {
        for (uint32_t i = 0; i < t_white_squares->count; i++)
            HideParkedItem(t_white_squares->items[i]);
        t_white_squares = nullptr;
    }
    __imp__sub_8245B768(ctx, base);
}
