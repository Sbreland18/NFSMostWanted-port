// graphics.ini MotionBlur, Bloom, DepthOfField, CameraShake: the title's own effects, off when the
// player says so. Read every frame, so PC Settings changes them at once.
//
// The first three belong to the pass that puts the finished scene on the screen. sub_822246F0 sets
// it up: motion blur (sub_82223D40), colours, depth of field (sub_82224240), bloom (sub_82224380).
// The views are at 0x82C3F590, 384 bytes each (lis r11,-32060; addi r11,r11,-2672).
#include "guest_memory.h"
#include "photo_mode.h"
#include "port_config.h"

#include <ppc_context.h>

namespace
{
    constexpr uint32_t kViews = 0x82C3F590, kViewSize = 384;
}

// sub_82223D40 (r4 = view, r6 = how far the blur reaches from the centre: left, top, right, bottom)
// takes the reach from the camera's speed. When its cutscenes switch the blur off (0x828F50D6), or
// the game is paused, the title stores nothing but zeros (r24 = 0, r31 = r6):
//     stw r24,0(r31)
//     stw r24,4(r31)
//     stw r24,8(r31)
//     stw r24,12(r31)
PPC_FUNC_IMPL(__imp__sub_82223D40);
PPC_FUNC(sub_82223D40)
{
    const uint32_t reach = ctx.r6.u32;
    __imp__sub_82223D40(ctx, base);
    if (!Port::Config::Get().motion_blur || Port::Photo::Active()) // it follows the car, not the free camera
        for (uint32_t side = 0; side < 4; ++side)
            GuestMemory::Write32(reach + side * 4, 0);
}

// Depth of field, from the view's focus distance (view + 144) and range (view + 148). sub_822241A0
// (r4 = view) says whether the pass needs it; sub_82224240 (r4 = view) hands the shader the distance,
// the range and 1 / range, and for a range of 0 a strength of 0:
//     fcmpu cr6,f31,f13
//     beq cr6,0x822242e4
//     ...
//     fmr f0,f13
// It must run: without it the shader keeps the last focus it was given.
PPC_FUNC_IMPL(__imp__sub_822241A0);
PPC_FUNC(sub_822241A0)
{
    if (Port::Config::Get().depth_of_field)
        __imp__sub_822241A0(ctx, base);
    else
        ctx.r3.u64 = 0;
}

PPC_FUNC_IMPL(__imp__sub_82224240);
PPC_FUNC(sub_82224240)
{
    const uint32_t focus = kViews + ctx.r4.u32 * kViewSize + 144;
    const uint32_t distance = GuestMemory::Read32(focus), range = GuestMemory::Read32(focus + 4);
    if (!Port::Config::Get().depth_of_field)
    {
        GuestMemory::Write32(focus, 0);
        GuestMemory::Write32(focus + 4, 0);
    }
    __imp__sub_82224240(ctx, base);
    GuestMemory::Write32(focus, distance);
    GuestMemory::Write32(focus + 4, range);
}

// sub_82224380 hands the shader g_fBloomScale, a constant of the title's (4.0):
//     lis r11,-32111
//     lfs f0,-30028(r11)
//     stfs f0,80(r1)
//     bl 0x824491f8
// The glow is what is left of the brightest parts above 0.5 (sub_82223220: lfs f0,4324(r29)), so it is
// faint by day.
PPC_FUNC_IMPL(__imp__sub_82224380);
PPC_FUNC(sub_82224380)
{
    constexpr uint32_t kBloomScale = 0x82908AB4;
    const uint32_t was = GuestMemory::Read32(kBloomScale);
    if (!Port::Config::Get().bloom)
        GuestMemory::Write32(kBloomScale, 0);
    __imp__sub_82224380(ctx, base);
    GuestMemory::Write32(kBloomScale, was);
}

// sub_823B6718 (r3 = player, r4 = the camera's matrix) turns the driving camera by the shake that hits
// and cutscene events start. It leaves the matrix alone while a value of its settings is below 1:
//     lfs f0,36(r11)
//     fcmpu cr6,f0,f31
//     blt cr6,0x823b68a4
PPC_FUNC_IMPL(__imp__sub_823B6718);
PPC_FUNC(sub_823B6718)
{
    if (Port::Config::Get().camera_shake)
        __imp__sub_823B6718(ctx, base);
}
