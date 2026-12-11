#pragma once

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace shenmue::gdi {

struct GdiTrack {
    std::uint32_t number;
    std::uint32_t startLba;
    std::uint32_t type;
    std::uint32_t sectorSize;
    std::uint64_t byteOffset;
    std::uint32_t sectorCount;
    std::filesystem::path path;
};

struct GdiEntry {
    std::uint32_t lba;
    std::uint32_t size;
    std::uint8_t flags;
    std::uint32_t index;
    std::string name;
    std::vector<std::string> children;
};

class GdiDisc {
  public:
    bool open(const std::filesystem::path &gdiPath);
    void close();
    bool isOpen() const;
    bool hasFile(const char *path) const;
    bool getFileSize(const char *path, std::uint64_t &size) const;
    bool read(const char *path, std::uint64_t offset, void *destination, std::uint64_t size) const;
    const GdiEntry *find(const char *path) const;
    bool readBytes(std::uint32_t startLba, std::uint64_t offset, void *destination, std::uint64_t size) const;

  private:
    const GdiTrack *findTrack(std::uint32_t lba, std::size_t &trackIndex) const;
    bool readSector(std::uint32_t lba, std::byte *destination) const;
    bool indexDirectory(std::uint32_t lba, std::uint32_t size, const std::string &prefix, std::uint32_t depth);

    bool open_ = false;
    std::vector<GdiTrack> tracks_;
    mutable std::vector<std::unique_ptr<std::ifstream>> streams_;
    mutable std::mutex readMutex_;
    std::unordered_map<std::string, GdiEntry> files_;
};

bool IsGdiPath(const std::filesystem::path &path);
bool ResolveWhatsShenmueSource(const std::filesystem::path &target, std::filesystem::path &gameDirectory, std::filesystem::path &discImage);

} // namespace shenmue::gdi
