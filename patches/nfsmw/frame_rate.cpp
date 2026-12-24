// Unlocked frame rate and frame limits (graphics.ini UnlockFrameRate, FrameRateLimit, BackgroundFrameRate).
//
// The title draws one picture per vertical blank and moves its world in fixed steps. Three places
// tie both to 60 a second.
//
// 1. sub_82598670 (r3 = device), called before each present, queues the wait for the vertical blank
//    unless the presentation interval is D3DPRESENT_INTERVAL_IMMEDIATE (0x80000000):
//        lis r11,-32768
//        lwz r10,13772(r31)
//        cmplw cr6,r10,r11
//        beq cr6,0x825987c8     no wait
//    The hook shows it that value.
//
// 2. sub_823A1F60 creates the step scheduler (0x82A2CB6C holds it) with a step of 1/60 s:
//        lfs f1,-560(r11)       1/60 (0x820AFDD0)
//        bl 0x823a1a40          stfs f13,32(r31)
//    sub_823A2348 then runs as many whole steps as the frame's time holds and keeps the rest. Above
//    60 fps some frames would hold no step and the cars would stand still in them, so the hook makes
//    the step shorter. The simulation (sub_82467760) reads the step when a race is loaded. The limit of
//    6 steps a frame grows with it (cutscene_clock.cpp).
//
// 3. sub_823C66C8 counts the world's time in 60ths of a second, but never less than one a frame:
//        cmpwi cr6,r8,0
//        bne cr6,0x823c6728
//        li r8,1
//        add r10,r10,r8
//        stw r10,-10132(r9)     0x828FD86C
//        stw r10,-10128(r9)     0x828FD870
//    The hook takes the extra ticks back, so that this clock keeps real time.
//
// Photo Mode freezes the world in the main loop, which measures a frame with the timebase and draws
// nothing while that stands still (so the timebase is not stopped):
//        lwz r3,80(r1)          the frame's milliseconds, at 0x823B0140
//        bl 0x823afe20          the frame
// The hook passes 0: a frame that lasts no time runs no step.
#include "game_pause.h"
#include "guest_memory.h"
#include "log.h"
#include "port_config.h"

#include <ppc_context.h>

#include <bit>
#include <chrono>
#include <thread>

namespace
{
    constexpr uint32_t kInterval = 13772, kImmediate = 0x80000000, kScheduler = 0x82A2CB6C, kStep = 32;
    constexpr uint32_t kTicks = 0x828FD86C, kTicksCopy = 0x828FD870, kLeftOverTime = 0x82A2CD18, kFrameTime = 0x82A39660;

    using Clock = std::chrono::steady_clock;

    float ReadFloat(uint32_t a) { return std::bit_cast<float>(GuestMemory::Read32(a)); }

    // The world's steps a second while the frame rate is unlocked. At 120 a car accelerates as it does
    // at 60; at 240 it was 2 to 3 mph slower after the start, every time (docs/phase4-modernization.md).
    constexpr float kStepsPerSecond = 120.0f;

    // The title's render thread only.
    void Limit()
    {
        const auto& config = Port::Config::Get();
        float limit = config.fps_limit;
        if (!Port::WindowFocused() && config.background_fps > 0 && (limit <= 0 || config.background_fps < limit))
            limit = config.background_fps;
        static Clock::time_point next = Clock::now();
        const auto now = Clock::now();
        if (limit <= 0.0f)
        {
            next = now;
            return;
        }
        const auto period = std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(1.0 / limit));
        next += period;
        if (next < now) // late: start again from here
        {
            next = now;
            return;
        }
        if (next - now > std::chrono::milliseconds(2))
            std::this_thread::sleep_until(next - std::chrono::milliseconds(1));
        while (Clock::now() < next)
            std::this_thread::yield();
    }
}

PPC_FUNC_IMPL(__imp__sub_82598670);
PPC_FUNC(sub_82598670)
{
    const uint32_t interval = ctx.r3.u32 + kInterval;
    if (Port::Config::Get().unlock_fps)
    {
        const uint32_t kept = GuestMemory::Read32(interval);
        GuestMemory::Write32(interval, kImmediate);
        __imp__sub_82598670(ctx, base);
        GuestMemory::Write32(interval, kept);
    }
    else
        __imp__sub_82598670(ctx, base);
    Limit();
    Kernel::WaitWhileGamePaused(); // PauseOnFocusLoss: the main loop is held here
}

PPC_FUNC_IMPL(__imp__sub_823A1F60);
PPC_FUNC(sub_823A1F60)
{
    __imp__sub_823A1F60(ctx, base);
    const uint32_t scheduler = GuestMemory::Read32(kScheduler);
    if (scheduler != 0 && Port::Config::Get().unlock_fps)
    {
        GuestMemory::Write32(scheduler + kStep, std::bit_cast<uint32_t>(1.0f / kStepsPerSecond));
        LOG_PATCH(INFO, "Unlocked frame rate: the world moves in steps of 1/%.0f s", kStepsPerSecond);
    }
}

PPC_FUNC_IMPL(__imp__sub_823AFE20);
PPC_FUNC(sub_823AFE20)
{
    if (Kernel::ClocksStopped())
        ctx.r3.u64 = 0;
    __imp__sub_823AFE20(ctx, base);
}

PPC_FUNC_IMPL(__imp__sub_823C66C8);
PPC_FUNC(sub_823C66C8)
{
    const float time = ReadFloat(kFrameTime) + ReadFloat(kLeftOverTime);
    __imp__sub_823C66C8(ctx, base);
    // no whole 60th was taken out of the time left over: the tick counted was the extra one
    if ((Port::Config::Get().unlock_fps || Kernel::ClocksStopped()) && ReadFloat(kLeftOverTime) == time)
    {
        const uint32_t ticks = GuestMemory::Read32(kTicks) - 1;
        GuestMemory::Write32(kTicks, ticks);
        GuestMemory::Write32(kTicksCopy, ticks);
    }
}
