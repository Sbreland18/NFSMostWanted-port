// Main menu: leaves out the Xbox Live entry, which can only answer "Your current Xbox Live
// privileges prevent you from accessing this feature". graphics.ini HideLiveMenuEntries, on by default.
//
// sub_82237900 builds the main menu (MainMenu.fng). For each entry it allocates 76 bytes, fills them
// in and adds them to the menu. The Xbox Live one:
//     lis r11,-32248
//     addi r11,r11,-23960    its methods, 0x8207A268
//     ori r6,r7,18853        its icon
//     ori r10,r5,61866       its label, 0x8AC4F1AA ("Xbox Live" in LANGUAGES\ENGLISH.BIN)
//     stw r10,44(r3)
//     stw r11,0(r3)
//     ...
//     mr r3,r29              the menu
//     bl 0x822e00b8          adds the entry in r4
// The first method, sub_822370F8 (r3 = entry, r4 = 1), destroys an entry:
//     clrlwi r10,r4,31
//     cmplwi cr6,r10,0
//     beq cr6,0x8223712c
//     bl 0x8215cda0          frees it
//
// The hook on sub_822E00B8 destroys that one entry instead of adding it. The menu centres on and
// steps through the entries it was given, so the others close up. Only this builder uses these methods.
#include "guest_memory.h"
#include "log.h"
#include "port_config.h"

#include <ppc_context.h>

namespace
{
    constexpr uint32_t kXboxLiveEntryMethods = 0x8207A268, kXboxLiveLabel = 0x8AC4F1AA;
}

PPC_FUNC_IMPL(__imp__sub_822370F8);
PPC_FUNC_IMPL(__imp__sub_822E00B8);
PPC_FUNC(sub_822E00B8)
{
    const uint32_t entry = ctx.r4.u32;
    if (entry != 0 && Port::Config::Get().hide_live_menu_entries &&
        GuestMemory::Read32(entry) == kXboxLiveEntryMethods && GuestMemory::Read32(entry + 44) == kXboxLiveLabel)
    {
        static bool logged = false; // the title's main thread only
        if (!logged)
            LOG_PATCH(INFO, "Main menu: the Xbox Live entry is left out (HideLiveMenuEntries)");
        logged = true;
        ctx.r3.u64 = entry;
        ctx.r4.u64 = 1;
        __imp__sub_822370F8(ctx, base);
        return;
    }
    __imp__sub_822E00B8(ctx, base);
}
