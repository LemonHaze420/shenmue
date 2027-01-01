#include "platform/dc/host/services/files.hpp"
#include "common/gdi_disc.hpp"
#if defined(SHENMUE_DC_HOST_ASSET_OFFSET)
#include <zlib.h>
#include "s2/aica_middleware.hpp"
#include <random>
#if SHENMUE_DC_HOST_S1 && !SHENMUE_DC_HOST_WHATS
extern "C" {
std::uint16_t g_vmuSavePalette[16];
unsigned char g_vmuSaveIconFrames[0x600];
}
#elif !SHENMUE_DC_HOST_S1
namespace shenmue::s2 {
void SetDebugScreenFontPixels(const std::uint16_t *pixels);
}
#endif
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <map>
#include <string>
#include <vector>
#if defined(_WIN32)
#include <windows.h>
#endif

namespace {
using shenmue::host::DiscSystemId;
namespace fs = std::filesystem;
constexpr std::uint32_t sectorBytes = 2048;
struct GdHandle {
    std::uint32_t work;
    std::int32_t id, fad, bytes, sectors, offset, transferred, reading, transfer;
    std::uint32_t readCallback, readObject, transferCallback, transferObject, errorCallback, errorObject;
    std::int32_t channel, wait, extraError;
    std::int16_t action, transferFlag, used, mode, status, error;
};
static_assert(sizeof(GdHandle) == 84);
struct AdxHandle {
    std::uint8_t used, status, jointFlag, retained;
    std::uint32_t stream, joint;
    std::int32_t fad, sectors, bytes, position, readPosition, requested, read;
    std::uint32_t buffer;
    std::int32_t bufferBytes;
};
static_assert(sizeof(AdxHandle) == 48);
struct File {
    FILE *file{};
    bool image{};
    std::uint64_t base{}, bytes{}, position{};
};
struct Partition {
    fs::path path;
    std::vector<std::pair<std::uint32_t, std::uint32_t>> entries;
    std::int32_t status{};
};
GdHandle gdHandles[64]{};
AdxHandle adxHandles[64]{};
File gdFiles[64], adxFiles[64];
Partition partitions[256];
fs::path root, current;
std::map<void *, fs::path> directories;
GdHandle systemHandle{};
bool initialized{};

std::uint32_t ReadLe32(const std::uint8_t *p) {
    return static_cast<std::uint32_t>(p[0]) | static_cast<std::uint32_t>(p[1]) << 8 | static_cast<std::uint32_t>(p[2]) << 16 |
        static_cast<std::uint32_t>(p[3]) << 24;
}

shenmue::gdi::GdiDisc disc;
bool imageMode{};

std::string Canonical(const fs::path &path) {
    fs::path relative = path.lexically_normal().lexically_relative(root.lexically_normal());
    if (relative.empty())
        return {};
    std::string key;
    for (const fs::path &component : relative) {
        std::string part = component.string();
        if (part.empty() || part == ".")
            continue;
        if (part == "..")
            return "\1";
        const std::size_t version = part.find(';');
        if (version != std::string::npos)
            part.resize(version);
        while (!part.empty() && part.back() == '.')
            part.pop_back();
        if (part.empty())
            return "\1";
        for (char &c : part)
            if (c >= 'a' && c <= 'z')
                c = static_cast<char>(c - 'a' + 'A');
        if (!key.empty())
            key += '/';
        key += part;
    }
    return key;
}
const shenmue::gdi::GdiEntry *FindIso(const fs::path &path) {
    return disc.find(Canonical(path).c_str());
}

fs::path RelativePath(const char *text) {
    std::string value = text ? text : "";
    std::replace(value.begin(), value.end(), '\\', '/');
    while (!value.empty() && value.front() == '/')
        value.erase(value.begin());
    return fs::path(value);
}
fs::path Resolve(const char *name, void *directory = nullptr) {
    const fs::path relative = RelativePath(name);
    if (directory) {
        const auto found = directories.find(directory);
        if (found != directories.end())
            return found->second / relative;
    }
    if (name && (name[0] == '/' || name[0] == '\\'))
        return root / relative;
    return current / relative;
}
int GdIndex(const void *handle) {
    for (int i = 0; i < 64; ++i)
        if (handle == gdHandles + i && gdHandles[i].used)
            return i;
    return -1;
}
int AdxIndex(const void *handle) {
    for (int i = 0; i < 64; ++i)
        if (handle == adxHandles + i && adxHandles[i].used)
            return i;
    return -1;
}
bool Open(File &file, const fs::path &path, std::uint64_t base = 0, std::uint64_t size = UINT64_MAX) {
    file = {};
    if (imageMode) {
        const shenmue::gdi::GdiEntry *entry = FindIso(path);
        if (!entry || (entry->flags & 2U) || base > entry->size || (size != UINT64_MAX && size > entry->size - base))
            return false;
        file.image = true;
        file.base = static_cast<std::uint64_t>(entry->lba) * sectorBytes + base;
        file.bytes = size == UINT64_MAX ? entry->size - base : size;
        return true;
    }
    _wfopen_s(&file.file, path.c_str(), L"rb");
    if (!file.file)
        return false;
    if (_fseeki64(file.file, 0, SEEK_END) || _ftelli64(file.file) < 0) {
        std::fclose(file.file);
        file = {};
        return false;
    }
    const std::uint64_t total = static_cast<std::uint64_t>(_ftelli64(file.file));
    if (base > total || (size != UINT64_MAX && size > total - base)) {
        std::fclose(file.file);
        file = {};
        return false;
    }
    file.base = base;
    file.bytes = size == UINT64_MAX ? total - base : size;
    return _fseeki64(file.file, static_cast<__int64>(base), SEEK_SET) == 0;
}
void Close(File &file) {
    if (file.file)
        std::fclose(file.file);
    file = {};
}
bool ReadBytesAt(File &file, std::uint64_t offset, void *output, std::size_t bytes) {
    if ((!file.file && !file.image) || offset > file.bytes || bytes > file.bytes - offset)
        return false;
    if (!bytes)
        return true;
    if (!output)
        return false;
    if (file.image)
        return disc.readBytes(0, file.base + offset, output, bytes);
    if (_fseeki64(file.file, static_cast<__int64>(file.base + offset), SEEK_SET))
        return false;
    return std::fread(output, 1, bytes, file.file) == bytes;
}
bool ReadExact(File &file, void *output, std::size_t bytes) {
    if (!ReadBytesAt(file, file.position, output, bytes))
        return false;
    file.position += bytes;
    return true;
}
int Read(File &file, void *output, std::uint32_t sectors) {
    if ((!file.file && !file.image) || !output || sectors > UINT32_MAX / sectorBytes)
        return -10;
    const std::uint64_t requested = static_cast<std::uint64_t>(sectors) * sectorBytes;
    const std::uint64_t available = file.position < file.bytes ? file.bytes - file.position : 0;
    const std::size_t bytes = static_cast<std::size_t>(std::min(requested, available));
    if (bytes && !ReadBytesAt(file, file.position, output, bytes))
        return -19;
    if (requested > bytes)
        std::memset(static_cast<std::uint8_t *>(output) + bytes, 0, static_cast<std::size_t>(requested - bytes));
    file.position += requested;
    return static_cast<int>((bytes + sectorBytes - 1) / sectorBytes);
}
int Seek(File &file, int sectors, int origin) {
    if (!file.file && !file.image)
        return -10;
    const std::int64_t base = origin == 0 ? 0 : origin == 1 ? static_cast<std::int64_t>(file.position) : static_cast<std::int64_t>(file.bytes);
    const std::int64_t offset = base + static_cast<std::int64_t>(sectors) * sectorBytes;
    if (origin < 0 || origin > 2 || offset < 0 || offset > static_cast<std::int64_t>((file.bytes + sectorBytes - 1) / sectorBytes * sectorBytes))
        return -16;
    file.position = static_cast<std::uint64_t>(offset);
    return 0;
}
DiscSystemId bootSystemId{};
bool bootSystemIdReady;

bool ReadDiscSystemId(DiscSystemId &id) {
    unsigned char header[256]{};
    if (imageMode) {
        if (!disc.isOpen() || !disc.readBytes(45000, 0, header, sizeof(header)))
            return false;
    } else {
        File file;
        if (!Open(file, root / "IP.BIN"))
            return false;
        const bool read = ReadBytesAt(file, 0, header, sizeof(header));
        Close(file);
        if (!read)
            return false;
    }
    if (std::memcmp(header, "SEGA SEGAKATANA", 14) || header[0x2c] != '/' || header[0x2b] < '1' || header[0x2b] > '9' ||
        header[0x2d] < header[0x2b] || header[0x2d] > '9')
        return false;
    id = {};
    id.number = header[0x2b] - '0';
    id.count = header[0x2d] - '0';
    std::memcpy(id.product, header + 0x40, 10);
    return true;
}
} // namespace

extern "C" void dc_host_set_disc_root(const wchar_t *path) {
    for (int i = 0; i < 64; ++i) {
        Close(gdFiles[i]);
        Close(adxFiles[i]);
        gdHandles[i] = {};
        adxHandles[i] = {};
    }
    for (Partition &partition : partitions)
        partition = {};
    directories.clear();
    disc.close();
    initialized = false;
    root = fs::path(path ? path : L"");
    current = root;
    std::wstring extension = root.extension().wstring();
    for (wchar_t &c : extension)
        if (c >= L'a' && c <= L'z')
            c -= L'a' - L'A';
    imageMode = extension == L".GDI";
}
#if defined(SHENMUE_DC_HOST_ASSET_OFFSET)
static bool ReadDiscAsset(const char *name, unsigned offset, void *destination, unsigned bytes) {
    File file;
    const bool valid = Open(file, root / name) && ReadBytesAt(file, offset, destination, bytes);
    Close(file);
    return valid;
}

extern "C" bool dc_host_load_disc_assets() {
    if (root.empty() || (imageMode && !disc.open(root)))
        return false;
    using namespace shenmue::s2::aica;
#if SHENMUE_DC_HOST_WHATS
    if (!ReadDiscAsset("SOUND/AICADRV.BIN", SHENMUE_DC_HOST_ASSET_OFFSET, kAicaResidentPcm.data(), kAicaResidentPcm.size()) ||
        crc32(0, kAicaResidentPcm.data(), kAicaResidentPcm.size()) != 0x9b16d6d6)
        return false;
#else
#if SHENMUE_DC_HOST_S1
    const unsigned sampleOffset = 0x87c8;
    unsigned char icon[sizeof(g_vmuSavePalette) + sizeof(g_vmuSaveIconFrames)];
    if (!ReadDiscAsset("1ST_READ.BIN", SHENMUE_DC_HOST_ASSET_OFFSET, icon, sizeof(icon)) ||
        crc32(0, icon, sizeof(icon)) != 0x228dafb2)
        return false;
    std::memcpy(g_vmuSavePalette, icon, sizeof(g_vmuSavePalette));
    std::memcpy(g_vmuSaveIconFrames, icon + sizeof(g_vmuSavePalette), sizeof(g_vmuSaveIconFrames));
#else
    const unsigned sampleOffset = 0x9108;
    alignas(32) static std::uint16_t pixels[8192];
    if (!ReadDiscAsset("1ST_READ.BIN", SHENMUE_DC_HOST_ASSET_OFFSET, pixels, sizeof(pixels)) ||
        crc32(0, reinterpret_cast<const Bytef *>(pixels), sizeof(pixels)) != 0xff3eec4b)
        return false;
    shenmue::s2::SetDebugScreenFontPixels(pixels);
#endif
    if (!ReadDiscAsset("MISC/AICADRV.BIN", sampleOffset, kAicaResidentPcm.data(), kAicaResidentPcm.size()))
        return false;
#endif
    std::minstd_rand noise;
    for (unsigned i = 0; i < kAicaResidentNoisePcm.size(); i += sizeof(std::int16_t)) {
        const std::int16_t sample = (static_cast<int>(noise() >> 15) - 32768) * 4 / 5;
        std::memcpy(kAicaResidentNoisePcm.data() + i, &sample, sizeof(sample));
    }
    return true;
}
#endif

extern "C" int gdFsInit(int, void *, int, void *) {
    if (root.empty())
        return -1;
    std::error_code error;
    if (imageMode ? (!disc.isOpen() && !disc.open(root)) : !fs::is_directory(root, error))
        return -8;
    current = root;
    initialized = true;
    if (!bootSystemIdReady)
        bootSystemIdReady = ReadDiscSystemId(bootSystemId);
    systemHandle.status = 0;
    return 0;
}
extern "C" int syBtCheckDisc() {
    DiscSystemId id;
    return ReadDiscSystemId(id) ? 0 : -1;
}
extern "C" int syBtGetBootSystemID(DiscSystemId *id) {
    if (!id || !bootSystemIdReady)
        return 0;
    *id = bootSystemId;
    return 1;
}
extern "C" int syBtGetCurrentSystemID(DiscSystemId *id) {
    return id && ReadDiscSystemId(*id) ? 1 : 0;
}
extern "C" int gdFsInitOvl(int maximum, void *work, int directoryEntries, void *directory) {
    return gdFsInit(maximum, work, directoryEntries, directory);
}
extern "C" int gdFsSearchName(const char *name, void *handle, int) {
    if (!name || !handle)
        return 0;
    const auto *words = static_cast<const std::int32_t *>(handle);
    const auto *entries = reinterpret_cast<const char *>(words + 4);
    for (int index = 0; index < words[0]; ++index) {
        const char *candidate = entries + index * 44 + 10;
        int position = 0;
        for (;; ++position) {
            char left = name[position], right = candidate[position];
            if (left >= 'a' && left <= 'z')
                left -= 'a' - 'A';
            if (right >= 'a' && right <= 'z')
                right -= 'a' - 'A';
            if (left != right || !left)
                break;
        }
        if (!name[position] && !candidate[position])
            return index + 1;
    }
    return 0;
}
extern "C" void gdFsFinish() {
    for (int i = 0; i < 64; ++i) {
        Close(gdFiles[i]);
        gdHandles[i] = {};
    }
    directories.clear();
    initialized = false;
}
extern "C" void *gdFsCreateDirhn(void *buffer, int maximum) {
    if (!buffer || maximum < 0)
        return nullptr;
    auto *words = static_cast<std::int32_t *>(buffer);
    words[0] = 0;
    words[1] = maximum;
    words[2] = words[3] = 0;
    directories[buffer] = root;
    return buffer;
}
extern "C" int gdFsLoadDir(const char *name, void *handle) {
    if (!handle)
        return -10;
    const fs::path path = root / RelativePath(name);
    std::error_code error;
    const shenmue::gdi::GdiEntry *isoDirectory = imageMode ? FindIso(path) : nullptr;
    if (imageMode ? (!isoDirectory || !(isoDirectory->flags & 2U)) : !fs::is_directory(path, error))
        return -11;
    auto *words = static_cast<std::int32_t *>(handle);
    struct Entry {
        std::int32_t fad, bytes;
        std::uint8_t flag, search;
        char name[32];
        char pad[2];
    };
    static_assert(sizeof(Entry) == 44);
    auto *entries = reinterpret_cast<Entry *>(words + 4);
    int count = 0;
    if (imageMode) {
        if (words[1] < 0 || isoDirectory->children.size() > static_cast<std::size_t>(words[1]))
            return -12;
        for (const std::string &key : isoDirectory->children) {
            const shenmue::gdi::GdiEntry &entry = *disc.find(key.c_str());
            Entry &output = entries[count++];
            output = {};
            output.fad = entry.lba + 150;
            output.bytes = entry.size;
            output.flag = entry.flags;
            std::memcpy(output.name, entry.name.data(), std::min(entry.name.size(), sizeof(output.name) - 1));
        }
        words[0] = count;
        words[2] = isoDirectory->lba + 150;
        directories[handle] = path;
        return 0;
    }
    for (const fs::directory_entry &entry : fs::directory_iterator(path, error)) {
        if (count == words[1])
            return -12;
        Entry &output = entries[count];
        output = {};
        output.flag = entry.is_directory(error) ? 2 : 0;
        output.bytes = output.flag ? 0 : static_cast<int>(entry.file_size(error));
        const std::string filename = entry.path().filename().string();
        std::memcpy(output.name, filename.data(), std::min(filename.size(), sizeof(output.name) - 1));
        ++count;
    }
    if (error)
        return -19;
    words[0] = count;
    directories[handle] = path;
    return 0;
}
extern "C" int gdFsSetDir(void *handle) {
    const auto found = directories.find(handle);
    if (found == directories.end())
        return -10;
    current = found->second;
    return 0;
}
extern "C" int gdFsChangeDir(const char *name) {
    const fs::path path = root / RelativePath(name);
    std::error_code error;
    const shenmue::gdi::GdiEntry *entry = imageMode ? FindIso(path) : nullptr;
    if (imageMode ? (!entry || !(entry->flags & 2U)) : !fs::is_directory(path, error))
        return -11;
    current = path;
    return 0;
}
extern "C" int gdFsGetDirInfo(const char *name, void *information) {
    if (!information)
        return -10;
    const fs::path path = Resolve(name);
    std::error_code error;
    if (imageMode) {
        const shenmue::gdi::GdiEntry *entry = FindIso(path);
        if (!entry)
            return -8;
        auto *words = static_cast<std::uint32_t *>(information);
        words[0] = entry->lba + 150;
        words[1] = entry->size;
        words[2] = entry->flags;
        return 0;
    }
    if (!fs::exists(path, error))
        return -8;
    auto *words = static_cast<std::uint32_t *>(information);
    words[0] = 0;
    const bool directory = fs::is_directory(path, error);
    words[1] = directory ? 0 : static_cast<std::uint32_t>(fs::file_size(path, error));
    words[2] = directory ? 2 : 0;
    return error ? -19 : 0;
}
extern "C" void *gdFsOpen(const char *name, void *directory) {
    for (int i = 0; i < 64; ++i) {
        if (gdHandles[i].used)
            continue;
        if (!Open(gdFiles[i], Resolve(name, directory)))
            return nullptr;
        GdHandle &handle = gdHandles[i];
        handle = {};
        const shenmue::gdi::GdiEntry *entry = imageMode ? FindIso(Resolve(name, directory)) : nullptr;
        handle.id = entry ? static_cast<std::int32_t>(entry->index) : i;
        handle.fad = entry ? static_cast<int>(entry->lba + 150) : 0;
        handle.bytes = static_cast<int>(gdFiles[i].bytes);
        handle.sectors = (handle.bytes + sectorBytes - 1) / sectorBytes;
        handle.used = 1;
        return &handle;
    }
    return nullptr;
}
extern "C" void gdFsClose(void *handle) {
    const int index = GdIndex(handle);
    if (index < 0)
        return;
    Close(gdFiles[index]);
    gdHandles[index] = {};
}
extern "C" int gdFsSeek(void *handle, int sectors, int origin) {
    const int index = GdIndex(handle);
    if (index < 0)
        return -10;
    const int result = Seek(gdFiles[index], sectors, origin);
    gdHandles[index].offset = static_cast<int>(gdFiles[index].position);
    return result;
}
extern "C" int gdFsTell(void *handle) {
    const int index = GdIndex(handle);
    return index < 0 ? -10 : static_cast<int>(gdFiles[index].position / sectorBytes);
}
extern "C" int gdFsGetFileSize(void *handle, int *bytes) {
    const int index = GdIndex(handle);
    if (index < 0 || !bytes)
        return 0;
    *bytes = gdHandles[index].bytes;
    return 1;
}
extern "C" int gdFsGetFileSctSize(void *handle, int *sectors) {
    const int index = GdIndex(handle);
    if (index < 0 || !sectors)
        return 0;
    *sectors = gdHandles[index].sectors;
    return 1;
}
extern "C" int gdFsReqRd32(void *handle, int sectors, void *destination) {
    const int index = GdIndex(handle);
    if (index < 0 || sectors < 0)
        return -10;
    GdHandle &record = gdHandles[index];
    record.status = 2;
    const int result = Read(gdFiles[index], destination, static_cast<std::uint32_t>(sectors));
    record.status = result < 0 ? 5 : 1;
    record.error = static_cast<std::int16_t>(result < 0 ? result : 0);
    record.transferred = result < 0 ? 0 : result * sectorBytes;
    record.offset = static_cast<int>(gdFiles[index].position);
    if (record.readCallback)
        reinterpret_cast<void (*)(void *)>(static_cast<std::uintptr_t>(record.readCallback))(
            reinterpret_cast<void *>(static_cast<std::uintptr_t>(record.readObject)));
    return result < 0 ? result : 1;
}
extern "C" int gdFsGetStat(void *handle) {
    if (handle == &systemHandle)
        return systemHandle.status;
    const int index = GdIndex(handle);
    return index < 0 ? 5 : gdHandles[index].status;
}
extern "C" int gdFsGetErrStat(void *handle) {
    const int i = GdIndex(handle);
    return i < 0 ? -10 : gdHandles[i].error;
}
extern "C" int gdFsGetNumRd(void *handle) {
    const int i = GdIndex(handle);
    return i < 0 ? -10 : gdHandles[i].transferred / sectorBytes;
}
extern "C" void *gdFsGetWorkHn() {
    return nullptr;
}
extern "C" void *gdFsGetSysHn() {
    return &systemHandle;
}
extern "C" int gdFsReqDrvStat() {
    if (root.empty())
        return -1;
    systemHandle.status = 1;
    return 0;
}
extern "C" int gdFsGetDrvStat() {
    std::error_code e;
    return (imageMode ? fs::is_regular_file(root, e) : fs::is_directory(root, e)) ? 1 : 6;
}
extern "C" void gdFsExecServer() {
}
extern "C" int gdFsRead(void *handle, int sectors, void *destination) {
    return gdFsReqRd32(handle, sectors, destination);
}
extern "C" int gdFsIsTrayOpen() {
    return gdFsGetDrvStat() == 6;
}
extern "C" int gdFsGetToc(int, void *) {
    return -30;
}
extern "C" int gdFsDaPlay(int, int, int) {
    return -30;
}
extern "C" int gdFsDaPlaySct(int, int, int) {
    return -30;
}
extern "C" int gdFsDaStop() {
    return 0;
}
extern "C" int gdFsDaGetInfo(void *) {
    return -20;
}

extern "C" void ADXF_CloseAll() {
    for (int i = 0; i < 64; ++i) {
        Close(adxFiles[i]);
        adxHandles[i] = {};
    }
}
extern "C" void ADXF_Init() {
    ADXF_CloseAll();
}
extern "C" void ADXF_Finish() {
    ADXF_CloseAll();
    for (Partition &partition : partitions)
        partition = {};
}
extern "C" long ADXF_LoadPartitionNw(long id, const char *name, void *directory, void *info) {
    if (id < 0 || id >= 256)
        return -3;
    Partition &partition = partitions[id];
    partition = {};
    partition.path = Resolve(name, directory);
    File file;
    if (!Open(file, partition.path)) {
        partition.status = 4;
        return -4;
    }
    std::uint8_t header[8];
    if (!ReadExact(file, header, sizeof(header)) || ReadLe32(header) != 0x00534641U) {
        Close(file);
        partition.status = 4;
        return -4;
    }
    const std::uint32_t count = ReadLe32(header + 4);
    if (count > 65536 || static_cast<std::uint64_t>(count) * 8 > file.bytes - 8) {
        Close(file);
        partition.status = 4;
        return -4;
    }
    std::vector<std::uint8_t> table(static_cast<std::size_t>(count) * 8);
    if (!ReadExact(file, table.data(), table.size())) {
        Close(file);
        partition.status = 4;
        return -4;
    }
    partition.entries.reserve(count);
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint8_t *entry = table.data() + i * 8;
        const std::uint32_t offset = ReadLe32(entry), size = ReadLe32(entry + 4);
        if (offset > file.bytes || size > file.bytes - offset) {
            Close(file);
            partition.status = 4;
            return -4;
        }
        partition.entries.emplace_back(offset, size);
    }
    Close(file);
    if (info) {
        auto *words = static_cast<std::uint32_t *>(info);
        words[0] = 0;
        words[1] = 20 + ((count + 2) & ~1U) * 2;
        words[2] = 0;
        words[3] = count;
        words[4] = 0;
    }
    partition.status = 3;
    return 0;
}
extern "C" long ADXF_LoadPartition(long id, const char *name, void *info, long) {
    return ADXF_LoadPartitionNw(id, name, nullptr, info);
}
extern "C" long ADXF_GetPtStat(long id) {
    return id < 0 || id >= 256 ? 4 : partitions[id].status;
}
extern "C" void *ADXF_Open(char *name, void *directory) {
    for (int i = 0; i < 64; ++i) {
        if (adxHandles[i].used)
            continue;
        if (!Open(adxFiles[i], Resolve(name, directory)))
            return nullptr;
        AdxHandle &record = adxHandles[i];
        record = {};
        record.used = 1;
        record.status = 1;
        const shenmue::gdi::GdiEntry *entry = imageMode ? FindIso(Resolve(name, directory)) : nullptr;
        record.fad = entry ? static_cast<int>(entry->lba + 150) : 0;
        record.bytes = static_cast<int>(adxFiles[i].bytes);
        record.sectors = (record.bytes + sectorBytes - 1) / sectorBytes;
        return &record;
    }
    return nullptr;
}
extern "C" void *ADXF_OpenAfs(long partitionId, long entry) {
    if (partitionId < 0 || partitionId >= 256 || entry < 0)
        return nullptr;
    const Partition &partition = partitions[partitionId];
    if (partition.status != 3 || static_cast<std::size_t>(entry) >= partition.entries.size())
        return nullptr;
    for (int i = 0; i < 64; ++i) {
        if (adxHandles[i].used)
            continue;
        const auto [offset, bytes] = partition.entries[entry];
        if (!Open(adxFiles[i], partition.path, offset, bytes))
            return nullptr;
        AdxHandle &record = adxHandles[i];
        record = {};
        record.used = 1;
        record.status = 1;
        record.bytes = bytes;
        const shenmue::gdi::GdiEntry *container = imageMode ? FindIso(partition.path) : nullptr;
        record.fad = offset / sectorBytes + (container ? container->lba + 150 : 0);
        record.sectors = (bytes + sectorBytes - 1) / sectorBytes;
        return &record;
    }
    return nullptr;
}
extern "C" void ADXF_Close(void *handle) {
    const int i = AdxIndex(handle);
    if (i >= 0) {
        Close(adxFiles[i]);
        adxHandles[i] = {};
    }
}
extern "C" long ADXF_GetFsizeSct(void *handle) {
    const int i = AdxIndex(handle);
    return i < 0 ? -3 : adxHandles[i].sectors;
}
extern "C" long ADXF_GetFsizeByte(void *handle) {
    const int i = AdxIndex(handle);
    return i < 0 ? -3 : adxHandles[i].bytes;
}
extern "C" long ADXF_GetStat(void *handle) {
    const int i = AdxIndex(handle);
    return i < 0 ? 4 : adxHandles[i].status;
}
extern "C" long ADXF_GetNumReadSct(void *handle) {
    const int i = AdxIndex(handle);
    return i < 0 ? -3 : adxHandles[i].read;
}
extern "C" long ADXF_Stop(void *handle) {
    const int i = AdxIndex(handle);
    if (i < 0)
        return -3;
    adxHandles[i].status = 1;
    return 0;
}
extern "C" long ADXF_Seek(void *handle, long position, long origin) {
    const int i = AdxIndex(handle);
    if (i < 0)
        return -3;
    if (Seek(adxFiles[i], position, origin))
        return -3;
    adxHandles[i].position = static_cast<int>(adxFiles[i].position / sectorBytes);
    return adxHandles[i].position;
}
extern "C" long ADXF_ReadNw32(void *handle, long sectors, void *destination) {
    const int i = AdxIndex(handle);
    if (i < 0 || sectors < 0)
        return -3;
    AdxHandle &record = adxHandles[i];
    record.status = 2;
    record.readPosition = record.position;
    record.requested = sectors;
    const int result = Read(adxFiles[i], destination, sectors);
    record.read = result < 0 ? 0 : result;
    record.position = static_cast<int>(adxFiles[i].position / sectorBytes);
    record.status = result < 0 ? 4 : 3;
    return result < 0 ? -1 : 0;
}
extern "C" void ADXF_ExecServer() {
}
extern "C" int dc_host_read_afs(long partitionId, long entry, std::vector<std::uint8_t> *output) {
    if (!output || partitionId < 0 || partitionId >= 256 || entry < 0)
        return 0;
    const Partition &partition = partitions[partitionId];
    if (partition.status != 3 || static_cast<std::size_t>(entry) >= partition.entries.size())
        return 0;
    const auto [offset, bytes] = partition.entries[entry];
    File file;
    if (!Open(file, partition.path, offset, bytes))
        return 0;
    output->resize(bytes);
    const bool result = ReadExact(file, output->data(), bytes);
    Close(file);
    return result ? 1 : 0;
}
