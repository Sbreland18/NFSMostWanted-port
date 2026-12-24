// Entries of the title's menus: PC Settings and Achievements in Options and in the pause menu, and no
// Xbox Live entry in the main menu, which can only answer "Your current Xbox Live privileges prevent
// you from accessing this feature". graphics.ini PcSettingsInOptions, AchievementsInPauseMenu and
// HideLiveMenuEntries, all on by default.
//
// A menu is a list of 76-byte entries: methods at 0, icon at 12, label at 44 (a number that
// LANGUAGES\ENGLISH.BIN turns into text). sub_822DD698 (r3 = memory, r4 = icon, r5 = label, r6 = 0)
// fills one in:
//     stw r4,12(r3)
//     stw r5,44(r3)
// and sub_822E00B8 (r3 = menu, r4 = entry) adds it:
//     addi r3,r3,44          the menu's list; its selected entry is at list + 12
//     lwz r11,0(r3)
//     lwz r10,8(r11)
//     bctrl
//
// sub_8223C300 fills Options, from the main menu and from the pause menu; both have Controls
// (label 0x04DC6DB5). sub_82241AC8 fills the pause menu; Options (0x2B5A03A8) is its last:
//     lis r5,11098
//     ori r5,r5,936
//     bl 0x82241088
//     bl 0x822e00b8
// The new entries follow those two, with their methods.
//
// sub_8223BEA8 (Options) and sub_822406A0 (pause) take the screens' messages: r3 = menu,
// r4 = message; 0xC98356BA comes every frame. While a new entry is selected the hooks have the
// next press of A open the port's page instead of reaching the title (Kernel::TakeNextAccept):
// once a screen has seen A on an entry it hides its icons and takes no more input until it is
// left, so answering its "accepted" message (0x0C407210) would leave the menu dead under the page.
//
// sub_822BCE58 (r3 = label) looks a label's text up in the language file, 0 if it has none. The hook
// answers for the new labels.
//
// The Xbox Live entry: sub_82237900 builds the main menu (MainMenu.fng). For each entry it allocates 76 bytes, fills them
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
#include "achievement_list.h"
#include "guest_memory.h"
#include "input_provider.h"
#include "log.h"
#include "pc_settings.h"
#include "port_config.h"

#include <ppc_context.h>

#include <cstring>

namespace
{
    constexpr uint32_t kXboxLiveEntryMethods = 0x8207A268, kXboxLiveLabel = 0x8AC4F1AA;
    constexpr uint32_t kControlsLabel = 0x04DC6DB5, kPauseOptionsLabel = 0x2B5A03A8;
    constexpr uint32_t kEntrySize = 76, kLabel = 44;
    constexpr uint32_t kSelectedEntry = 44 + 12; // in a menu
    constexpr uint32_t kEveryFrame = 0xC98356BA; // the message a screen gets every frame

    struct NewEntry
    {
        uint32_t label; // not in the language file
        const char* text;
        // The title's icons, by the hash of their name: in the front end, and in a race (which loads
        // other ones; a missing icon shows as a round smudge).
        uint32_t icon, race_icon;
        uint32_t guest_text = 0; // the text in the title's memory, once made
    };
    NewEntry g_pc_settings{0x50435345, "PC Settings", 0x8A006328, 0x8A006328}, // OPTIONS_ICON_DISPLAY
             g_achievements{0x50434143, "Achievements", 0x9A962438, 0xC5E2CA6C}; // Challenge Series', INGAME_ICON_LEADERBOARD

    // The title's main thread only, like everything here: the menu being filled gets the new
    // entries after the one with this label (0: none).
    uint32_t g_add_after = 0;
}

PPC_FUNC_IMPL(__imp__sub_8215CB08); // r3 = size, r4 to r6 = 0: memory from the title's heap
PPC_FUNC_IMPL(__imp__sub_822370F8);
PPC_FUNC_IMPL(__imp__sub_822DD698);
PPC_FUNC_IMPL(__imp__sub_822E00B8);

static uint32_t Allocate(PPCContext& ctx, uint8_t* base, uint32_t size)
{
    ctx.r3.u64 = size;
    ctx.r4.u64 = ctx.r5.u64 = ctx.r6.u64 = 0;
    __imp__sub_8215CB08(ctx, base);
    return ctx.r3.u32;
}

// Adds an entry with the methods of `like`, which is in the menu already.
static void AddEntry(PPCContext& ctx, uint8_t* base, uint32_t menu, uint32_t like, NewEntry& added, bool race)
{
    if (added.guest_text == 0)
    {
        const uint32_t size = uint32_t(strlen(added.text)) + 1;
        const uint32_t text = Allocate(ctx, base, size);
        if (text == 0)
            return;
        memcpy(base + text, added.text, size);
        added.guest_text = text;
        LOG_PATCH(INFO, "Menus: %s entry added", added.text);
    }
    const uint32_t entry = Allocate(ctx, base, kEntrySize);
    if (entry == 0)
        return;
    ctx.r3.u64 = entry;
    ctx.r4.u64 = race ? added.race_icon : added.icon;
    ctx.r5.u64 = added.label;
    ctx.r6.u64 = 0;
    __imp__sub_822DD698(ctx, base);
    GuestMemory::Write32(entry, GuestMemory::Read32(like));
    ctx.r3.u64 = menu;
    ctx.r4.u64 = entry;
    __imp__sub_822E00B8(ctx, base);
}

PPC_FUNC(sub_822E00B8)
{
    const uint32_t menu = ctx.r3.u32, entry = ctx.r4.u32;
    const Port::Config& config = Port::Config::Get();
    if (entry != 0 && config.hide_live_menu_entries && GuestMemory::Read32(entry) == kXboxLiveEntryMethods &&
        GuestMemory::Read32(entry + kLabel) == kXboxLiveLabel)
    {
        static bool logged = false;
        if (!logged)
            LOG_PATCH(INFO, "Main menu: the Xbox Live entry is left out (HideLiveMenuEntries)");
        logged = true;
        ctx.r3.u64 = entry;
        ctx.r4.u64 = 1;
        __imp__sub_822370F8(ctx, base);
        return;
    }
    __imp__sub_822E00B8(ctx, base);
    if (entry == 0 || g_add_after == 0 || GuestMemory::Read32(entry + kLabel) != g_add_after)
        return;
    const bool pause = g_add_after == kPauseOptionsLabel;
    g_add_after = 0;
    // Options: +324 is set when the pause menu opened it (lbz r11,324(r3)).
    const bool race = pause || base[menu + 324] != 0;
    if (config.pc_settings_in_options)
        AddEntry(ctx, base, menu, entry, g_pc_settings, race);
    if (!pause || config.achievements_in_pause_menu)
        AddEntry(ctx, base, menu, entry, g_achievements, race);
}

PPC_FUNC_IMPL(__imp__sub_8223C300);
PPC_FUNC(sub_8223C300)
{
    g_add_after = kControlsLabel;
    __imp__sub_8223C300(ctx, base);
    g_add_after = 0;
}

PPC_FUNC_IMPL(__imp__sub_82241AC8);
PPC_FUNC(sub_82241AC8)
{
    g_add_after = kPauseOptionsLabel;
    __imp__sub_82241AC8(ctx, base);
    g_add_after = 0;
}

PPC_FUNC_IMPL(__imp__sub_822BCE58);
PPC_FUNC(sub_822BCE58)
{
    for (const NewEntry* added : {&g_pc_settings, &g_achievements})
        if (ctx.r3.u32 == added->label && added->guest_text != 0)
        {
            ctx.r3.u64 = added->guest_text;
            return;
        }
    __imp__sub_822BCE58(ctx, base);
}

// The selected entry, each frame: on a new one, the next A opens its page.
static void WatchSelection(uint32_t menu, uint32_t message)
{
    if (message != kEveryFrame)
        return;
    const uint32_t entry = GuestMemory::Read32(menu + kSelectedEntry);
    const uint32_t label = entry != 0 ? GuestMemory::Read32(entry + kLabel) : 0;
    if (label == g_pc_settings.label)
        Kernel::TakeNextAccept([] {
            LOG_PATCH(INFO, "Menus: PC Settings chosen");
            Port::PcSettings::RequestOpen();
        });
    else if (label == g_achievements.label)
        Kernel::TakeNextAccept([] {
            LOG_PATCH(INFO, "Menus: Achievements chosen");
            Port::AchievementList::OpenForTitle(nullptr);
        });
}

PPC_FUNC_IMPL(__imp__sub_8223BEA8);
PPC_FUNC(sub_8223BEA8)
{
    WatchSelection(ctx.r3.u32, ctx.r4.u32);
    __imp__sub_8223BEA8(ctx, base);
}

PPC_FUNC_IMPL(__imp__sub_822406A0);
PPC_FUNC(sub_822406A0)
{
    WatchSelection(ctx.r3.u32, ctx.r4.u32);
    __imp__sub_822406A0(ctx, base);
}
