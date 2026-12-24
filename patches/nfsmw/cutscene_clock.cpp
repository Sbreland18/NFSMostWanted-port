// Cutscene clock: keeps the picture of an in-engine cutscene ("NIS") in step with its sound.
//
// The title advances its world by the real time of each frame, but never by more than two limits;
// time over them is dropped. The sound of a cutscene is one long stream that does not wait,
// so every frame over the limit leaves the picture further behind the sound for the rest of the
// scene (the last crash of the career opening was heard about 1.3 s before it was seen).
//
// sub_823C6500 (f1 = seconds since the last frame) applies the limit:
//     lfs f0,-13028(r9)      time left over from the last frame (0x82A2CD1C)
//     fadds f0,f0,f1
//     lfs f13,-10116(r10)    the limit in 60ths of a second (0x828FD87C); 4 while driving
//     fmuls f13,f13,f12      f12 = 1/60
//     fcmpu cr6,f0,f13
//     blt cr6,0x823c65d8
//     fmr f0,f13             the rest is dropped
//     ...
//     stfs f0,-27040(r11)    this frame's step in seconds (0x82A39660)
//
// sub_824784C0 starts a cutscene (its class is "NISActivity") and sets a limit of its own:
//     lfs f0,-10116(r11)
//     stfs f0,936(r31)       keeps the old limit
//     lfs f0,2112(r30)       7.0 (0x82063878)
//     stfs f0,-10116(r11)
// sub_82478C70 ends it and puts the old limit back:
//     lfs f0,892(r31)
//     stfs f0,-10116(r11)
//
// sub_823A20C0 (r4 = steps of 1/60 s due this frame) runs at most 6 of them:
//     li r11,6
//     ...
//     cmplw cr6,r4,r11
//     ble cr6,0x823a211c
//     mr r4,r11              the rest is dropped
//     ...
//     lwz r11,40(r30)        after each step: the count of steps run
//     addi r7,r11,1
//     stw r7,40(r30)
//
// The hooks let a cutscene catch up on frames of up to half a second: the first limit is raised,
// and the steps the second one leaves are run in further batches of at most 6. Both limits are left
// alone while driving: there they keep a hitch from throwing the car forward.
#include "guest_memory.h"
#include "log.h"

#include <ppc_context.h>

#include <algorithm>
#include <bit>
#include <cmath>

namespace
{
    constexpr uint32_t kStepLimit = 0x828FD87C, kLeftOver = 0x82A2CD1C, kStep = 0x82A39660;
    constexpr float kTitleCutsceneLimit = 7.0f, kCutsceneLimit = 30.0f; // 60ths of a second
    constexpr uint32_t kStepsRun = 40, kStepLength = 32; // offsets in the step scheduler
    constexpr uint32_t kTitleMostSteps = 6;

    // Only touched by the title's main thread.
    bool g_in_cutscene = false;
    double g_seconds = 0, g_dropped = 0, g_longest = 0;
    uint32_t g_extra_steps = 0;

    float ReadFloat(uint32_t address) { return std::bit_cast<float>(GuestMemory::Read32(address)); }
}

PPC_FUNC_IMPL(__imp__sub_823C6500);
PPC_FUNC(sub_823C6500)
{
    if (!g_in_cutscene)
    {
        __imp__sub_823C6500(ctx, base);
        return;
    }
    const double frame = ctx.f1.f64, before = ReadFloat(kLeftOver) + frame;
    __imp__sub_823C6500(ctx, base);
    g_seconds += frame;
    g_longest = std::max(g_longest, frame);
    g_dropped += std::max(0.0, before - ReadFloat(kStep) - ReadFloat(kLeftOver));
}

PPC_FUNC_IMPL(__imp__sub_823A20C0);
PPC_FUNC(sub_823A20C0)
{
    const uint32_t self = ctx.r3.u32, due = ctx.r4.u32, first = GuestMemory::Read32(self + kStepsRun);
    __imp__sub_823A20C0(ctx, base);
    uint32_t run = GuestMemory::Read32(self + kStepsRun) - first;
    const uint32_t own = run;
    // With the shorter steps of an unlocked frame rate (frame_rate.cpp), 6 of them hold less time than
    // the title allows a frame. Runs cut for another reason (one step, below 6) are left as they are.
    const uint32_t per_60th = uint32_t(std::lround(1.0f / (60.0f * ReadFloat(self + kStepLength))));
    const uint32_t wanted = g_in_cutscene ? due : own == kTitleMostSteps ? std::min(due, kTitleMostSteps * per_60th) : own;
    while (run < wanted)
    {
        ctx.r3.u64 = self;
        ctx.r4.u64 = wanted - run;
        __imp__sub_823A20C0(ctx, base);
        const uint32_t now = GuestMemory::Read32(self + kStepsRun) - first;
        if (now == run)
            break; // no step was run: do not spin
        run = now;
    }
    if (g_in_cutscene)
        g_extra_steps += run - own;
}

PPC_FUNC_IMPL(__imp__sub_824784C0);
PPC_FUNC(sub_824784C0)
{
    __imp__sub_824784C0(ctx, base);
    if (ReadFloat(kStepLimit) == kTitleCutsceneLimit)
        GuestMemory::Write32(kStepLimit, std::bit_cast<uint32_t>(kCutsceneLimit));
    g_in_cutscene = true;
    g_seconds = g_dropped = g_longest = 0;
    g_extra_steps = 0;
    LOG_PATCH(INFO, "Cutscene starts: frames of up to %.0f ms keep their time", ReadFloat(kStepLimit) * 1000 / 60);
}

PPC_FUNC_IMPL(__imp__sub_82478C70);
PPC_FUNC(sub_82478C70)
{
    __imp__sub_82478C70(ctx, base);
    if (g_in_cutscene)
        LOG_PATCH(INFO, "Cutscene ends after %.1f s: %.2f s dropped, %u steps caught up, longest frame %.0f ms", g_seconds,
                  g_dropped, g_extra_steps, g_longest * 1000);
    g_in_cutscene = false;
}
