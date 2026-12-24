// graphics.ini Language: the language of the title's text. The disc holds the text files of ten
// languages; the speech and the movies are English.
//
// The title never asks the console for its language here. Its start-up picks the first one:
//     li r3,0
//     bl 0x822bcbc8
// sub_822BCBC8 (r3 = language) notes the number at 0x828FF0C8 and loads that language's file, found by
// its number in the table at 0x828FF000 (20 bytes a language: number, name, file, ...). The hook
// changes the number of the first call.
#include "log.h"
#include "port_config.h"

#include <ppc_context.h>

#include <string>

namespace
{
    struct Language
    {
        const char* name; // graphics.ini
        uint32_t number;  // in the table at 0x828FF000
    };
    constexpr Language kLanguages[] = {{"english", 0}, {"french", 1}, {"german", 2}, {"italian", 3}, {"spanish", 4},
                                       {"dutch", 5},   {"swedish", 6}, {"danish", 7}, {"polish", 12}, {"finnish", 13}};
}

PPC_FUNC_IMPL(__imp__sub_822BCBC8);
PPC_FUNC(sub_822BCBC8)
{
    static bool first = true;
    if (first && ctx.r3.u32 == 0)
    {
        const std::string wanted = Port::GetConfigValue("Language");
        for (const Language& l : kLanguages)
            if (_stricmp(l.name, wanted.c_str()) == 0 && l.number != 0)
            {
                ctx.r3.u64 = l.number;
                LOG_PATCH(INFO, "Language: %s", l.name);
            }
    }
    first = false;
    __imp__sub_822BCBC8(ctx, base);
}
