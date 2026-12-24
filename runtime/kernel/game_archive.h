#pragma once
// Host-side reader for the title's archives (NFS\ZDIR.BIN, NFS\ZZDATA<n>.BIN), for work the port
// does ahead of the title, such as building shaders at launch (gpu/shader_prebuild.h). The title
// reads them with its own code (patches/nfsmw/mods_archive.cpp quotes its lookup).
//
// ZDIR.BIN: 24-byte entries, little-endian, sorted by the first word:
//   +0x00 hash of the path   +0x04 number of the ZZDATA file   +0x08 position, in 2048-byte sectors
//   +0x0C a copy of it       +0x10 size in bytes               +0x14 not used here
// The hash (sub_823BA6E8) starts at 0xFFFFFFFF and takes hash * 33 + c for each character of the path
// in capitals, with backslashes and no drive.

#include <cstdint>
#include <string>
#include <vector>

namespace GameArchive
{
    // The bytes of the title's file `path` ("fx\\compiled\\car.fx.o"), stored as they are: from the
    // mods folder or the game folder if it is loose there, as for the title, else from the archives.
    // False if there is no such file or it cannot be read.
    bool Read(const std::string& path, std::vector<uint8_t>& out);
}
