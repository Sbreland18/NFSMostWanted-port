// Loose files in <mods> replace members of the title's archives (NFS\ZDIR.BIN, NFS\ZZDATA<n>.BIN).
//
// The title opens files through a list of devices; its archive device ("discu:", methods at
// 0x82089968) and the disc are two of them. Opening (sub_823BB278) and asking for a size
// (sub_823BBD20) both look the path up in the archive index with sub_823BB7E0
// (r3 = device, r4 = path; returns the index entry, 0 if there is none):
//     mr r3,r4
//     bl 0x823ba6e8          hash of the path
//     ...                    binary search of the 24-byte entries
// Opening gives up on 0, so that the disc is tried next:
//     bl 0x823bb7e0
//     mr r30,r3
//     cmplwi cr6,r30,0
//     beq cr6,0x823bb344     li r3,0
// and the size is then taken from the disc file (sub_8261CCC8, sub_8261CDC8).
//
// Small files (the menu text, fonts) come from bundles the title keeps in memory instead
// (Global\GlobalMemoryFile.bin, InGameMemoryFile.bin). The open routine sub_823BBAB8 asks for
// them before the archives with sub_823BA920 (r3 = path; returns the 20-byte entry, 0 if none):
//     bl 0x823ba6e8          hash of the path
//     ...
//     lwz r6,0(r11)
//     cmplw cr6,r6,r3
//     beq cr6,0x823ba994     mr r3,r11
//     ...
//     li r3,0
// and so does the read routine sub_823BBF50.
//
// Both hooks answer 0 for a path the mods folder has. The disc open that follows is already
// redirected to the mods folder (runtime/kernel/vfs.cpp).
#include "guest_memory.h"
#include "log.h"
#include "vfs.h"

#include <ppc_context.h>

#include <mutex>
#include <set>
#include <string>

namespace
{
    // The path after any "device:" and leading separators.
    std::string RelativePath(uint32_t address)
    {
        std::string path;
        for (uint32_t i = 0; i < 260; i++)
        {
            const char c = char(GuestMemory::Base()[address + i]);
            if (c == 0)
                break;
            path += c;
        }
        if (const size_t colon = path.find(':'); colon != std::string::npos)
            path.erase(0, colon + 1);
        path.erase(0, path.find_first_not_of("\\/"));
        return path;
    }

    std::mutex g_mutex;
    std::set<std::string> g_logged;

    // True if the mods folder has the file named at `address`.
    bool Replaced(uint32_t address)
    {
        static const bool mods = !Vfs::ModsDirectory().empty(); // set before the title starts
        if (!mods || address == 0)
            return false;
        const std::string path = RelativePath(address);
        if (!Vfs::HasModFile(path))
            return false;
        std::lock_guard lock(g_mutex);
        if (g_logged.insert(path).second)
            LOG_PATCH(INFO, "Mods: %s replaces the packaged file", path.c_str());
        return true;
    }
}

PPC_FUNC_IMPL(__imp__sub_823BB7E0);
PPC_FUNC(sub_823BB7E0)
{
    if (Replaced(ctx.r4.u32))
        ctx.r3.u64 = 0;
    else
        __imp__sub_823BB7E0(ctx, base);
}

PPC_FUNC_IMPL(__imp__sub_823BA920);
PPC_FUNC(sub_823BA920)
{
    if (Replaced(ctx.r3.u32))
        ctx.r3.u64 = 0;
    else
        __imp__sub_823BA920(ctx, base);
}
