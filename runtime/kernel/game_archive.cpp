#include "game_archive.h"

#include "vfs.h"

#include <filesystem>
#include <fstream>
#include <iterator>

namespace
{
    constexpr size_t kEntryBytes = 24;
    constexpr uint64_t kSector = 2048;
    constexpr uint32_t kMaxBytes = 256u << 20; // above any file of the title's

    uint32_t Le32(const uint8_t* p)
    {
        return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
    }

    uint32_t PathHash(const std::string& path)
    {
        uint32_t hash = 0xFFFFFFFF;
        for (const char c : path)
            hash = hash * 33 + uint8_t(c >= 'a' && c <= 'z' ? c - 'a' + 'A' : c == '/' ? '\\' : c);
        return hash;
    }

    bool ReadLoose(const std::string& path, std::vector<uint8_t>& out)
    {
        std::filesystem::path file;
        std::error_code ec;
        if (!Vfs::Resolve("d:\\" + path, file) || !std::filesystem::is_regular_file(file, ec))
            return false;
        std::ifstream in(file, std::ios::binary);
        out.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
        return in.good() || in.eof();
    }
}

bool GameArchive::Read(const std::string& path, std::vector<uint8_t>& out)
{
    if (ReadLoose(path, out))
        return true;
    std::vector<uint8_t> index;
    if (!ReadLoose("NFS\\ZDIR.BIN", index))
        return false;
    const uint32_t hash = PathHash(path);
    for (size_t at = 0; at + kEntryBytes <= index.size(); at += kEntryBytes)
    {
        const uint8_t* e = index.data() + at;
        if (Le32(e) != hash)
            continue;
        std::filesystem::path file;
        const uint32_t size = Le32(e + 0x10);
        if (size > kMaxBytes || !Vfs::Resolve("d:\\NFS\\ZZDATA" + std::to_string(Le32(e + 4)) + ".BIN", file))
            return false;
        std::ifstream in(file, std::ios::binary);
        in.seekg(std::streamoff(Le32(e + 8) * kSector));
        out.resize(size);
        in.read(reinterpret_cast<char*>(out.data()), std::streamsize(size));
        return in.good() && uint32_t(in.gcount()) == size;
    }
    return false;
}
