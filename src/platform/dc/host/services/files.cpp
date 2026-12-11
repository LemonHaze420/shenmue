#include "platform/dc/host/services/files.hpp"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <map>
#include <mutex>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include <windows.h>

namespace {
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

struct Track {
    unsigned number{}, lba{}, kind{}, stride{};
    fs::path path;
    std::uint64_t offset{}, count{};
    FILE *stream{};
};
struct IsoEntry {
    std::uint32_t extent{}, bytes{};
    std::uint8_t flags{};
    int id{};
    std::string name, parent;
    std::vector<std::string> children;
};
std::vector<Track> tracks;
std::map<std::string, IsoEntry> iso;
bool imageMode{}, imageReady{};
std::mutex imageLock;

void CloseImage() {
    for (Track &track : tracks)
        if (track.stream)
            std::fclose(track.stream);
    tracks.clear();
    iso.clear();
    imageReady = false;
}
Track *FindTrack(std::uint64_t lba) {
    for (Track &track : tracks)
        if (track.kind == 4 && lba >= track.lba && lba - track.lba < track.count)
            return &track;
    return nullptr;
}
bool ImageReadAt(std::uint64_t logical, void *output, std::uint64_t bytes) {
    if (!bytes)
        return true;
    if (!output)
        return false;
    std::lock_guard<std::mutex> guard(imageLock);
    std::uint8_t raw[2352 * 32];
    auto *destination = static_cast<std::uint8_t *>(output);
    while (bytes) {
        const std::uint64_t lba = logical / sectorBytes;
        unsigned within = static_cast<unsigned>(logical % sectorBytes);
        Track *track = FindTrack(lba);
        if (!track)
            return false;
        const std::uint64_t remainingSectors = (within + bytes + sectorBytes - 1) / sectorBytes;
        const unsigned sectors = static_cast<unsigned>(std::min<std::uint64_t>({remainingSectors, 32, track->count - (lba - track->lba)}));
        const std::uint64_t position = track->offset + (lba - track->lba) * track->stride;
        if (_fseeki64(track->stream, static_cast<__int64>(position), SEEK_SET))
            return false;
        const std::size_t count = static_cast<std::size_t>(sectors) * track->stride;
        if (std::fread(raw, 1, count, track->stream) != count)
            return false;
        for (unsigned sector = 0; sector < sectors && bytes; ++sector) {
            const std::uint8_t *data = raw + sector * track->stride;
            if (track->stride == 2352) {
                if (data[0] != 0 || data[11] != 0 || data[15] != 1)
                    return false;
                for (unsigned sync = 1; sync < 11; ++sync)
                    if (data[sync] != 0xff)
                        return false;
                data += 16;
            }
            const unsigned available = sectorBytes - within;
            const unsigned copied = static_cast<unsigned>(std::min<std::uint64_t>(bytes, available));
            std::memcpy(destination, data + within, copied);
            destination += copied;
            logical += copied;
            bytes -= copied;
            within = 0;
        }
    }
    return true;
}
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
const IsoEntry *FindIso(const fs::path &path) {
    const auto found = iso.find(Canonical(path));
    return found == iso.end() ? nullptr : &found->second;
}
bool MountImage() {
    CloseImage();
    FILE *descriptor = nullptr;
    _wfopen_s(&descriptor, root.c_str(), L"rb");
    if (!descriptor)
        return false;
    char line[4096];
    if (!std::fgets(line, sizeof(line), descriptor)) {
        std::fclose(descriptor);
        return false;
    }
    const char *countText = line;
    if (static_cast<unsigned char>(line[0]) == 0xef && static_cast<unsigned char>(line[1]) == 0xbb && static_cast<unsigned char>(line[2]) == 0xbf)
        countText += 3;
    unsigned expected = 0;
    if (sscanf_s(countText, "%u", &expected) != 1 || !expected || expected > 99) {
        std::fclose(descriptor);
        return false;
    }
    bool valid = true;
    while (std::fgets(line, sizeof(line), descriptor)) {
        std::istringstream row(line);
        Track track;
        if (!(row >> track.number))
            continue;
        if (!(row >> track.lba >> track.kind >> track.stride)) {
            valid = false;
            break;
        }
        row >> std::ws;
        std::string name;
        if (row.peek() == '"') {
            row.get();
            if (!std::getline(row, name, '"')) {
                valid = false;
                break;
            }
        } else if (!(row >> name)) {
            valid = false;
            break;
        }
        if (!(row >> track.offset) || name.empty()) {
            valid = false;
            break;
        }
        track.path = root.parent_path() / fs::path(std::u8string(reinterpret_cast<const char8_t *>(name.data()), name.size()));
        if (track.kind == 4) {
            if (track.stride != 2048 && track.stride != 2352) {
                valid = false;
                break;
            }
            _wfopen_s(&track.stream, track.path.c_str(), L"rb");
            if (!track.stream) {
                valid = false;
                break;
            }
            if (_fseeki64(track.stream, 0, SEEK_END)) {
                std::fclose(track.stream);
                valid = false;
                break;
            }
            const __int64 length = _ftelli64(track.stream);
            if (length < 0 || static_cast<std::uint64_t>(length) < track.offset || (static_cast<std::uint64_t>(length) - track.offset) % track.stride) {
                std::fclose(track.stream);
                valid = false;
                break;
            }
            track.count = (static_cast<std::uint64_t>(length) - track.offset) / track.stride;
        }
        tracks.push_back(track);
    }
    std::fclose(descriptor);
    if (!valid || tracks.size() != expected) {
        CloseImage();
        return false;
    }
    Track *session = nullptr;
    for (Track &track : tracks)
        if (track.kind == 4 && track.lba >= 45000) {
            session = &track;
            break;
        }
    if (!session)
        for (Track &track : tracks)
            if (track.kind == 4) {
                session = &track;
                break;
            }
    if (!session) {
        CloseImage();
        return false;
    }
    std::uint8_t volume[sectorBytes];
    if (!ImageReadAt((static_cast<std::uint64_t>(session->lba) + 16) * sectorBytes, volume, sizeof(volume)) || std::memcmp(volume, "\1CD001\1", 7) ||
        volume[128] != 0 || volume[129] != 8) {
        CloseImage();
        return false;
    }
    IsoEntry directory;
    directory.extent = ReadLe32(volume + 158);
    directory.bytes = ReadLe32(volume + 166);
    directory.flags = 2;
    iso.emplace("", directory);
    std::vector<std::string> pending(1, "");
    std::set<std::pair<unsigned, unsigned>> visited;
    for (std::size_t next = 0; next < pending.size(); ++next) {
        const std::string key = pending[next];
        IsoEntry &parent = iso.at(key);
        if (parent.bytes > 16 * 1024 * 1024U || !visited.emplace(parent.extent, parent.bytes).second) {
            valid = false;
            break;
        }
        std::vector<std::uint8_t> records(parent.bytes);
        if (!ImageReadAt(static_cast<std::uint64_t>(parent.extent) * sectorBytes, records.data(), records.size())) {
            valid = false;
            break;
        }
        for (std::size_t offset = 0; offset < records.size();) {
            const unsigned length = records[offset];
            if (!length) {
                offset = (offset / sectorBytes + 1) * sectorBytes;
                continue;
            }
            if (length < 34 || length > records.size() - offset || length > sectorBytes - offset % sectorBytes) {
                valid = false;
                break;
            }
            const std::uint8_t *record = records.data() + offset;
            offset += length;
            const unsigned nameBytes = record[32];
            if (!nameBytes || 33 + nameBytes > length) {
                valid = false;
                break;
            }
            if (nameBytes == 1 && (record[33] == 0 || record[33] == 1))
                continue;
            if (record[25] & 0x80U) {
                valid = false;
                break;
            }
            std::string name(reinterpret_cast<const char *>(record + 33), nameBytes);
            const std::size_t version = name.find(';');
            if (version != std::string::npos)
                name.resize(version);
            if (name.empty() || name.find_first_of("/\\:") != std::string::npos) {
                valid = false;
                break;
            }
            IsoEntry entry;
            entry.extent = ReadLe32(record + 2);
            entry.bytes = ReadLe32(record + 10);
            entry.flags = record[25];
            entry.id = static_cast<int>(parent.children.size());
            entry.name = name;
            entry.parent = key;
            const fs::path path = root / fs::path(key) / fs::path(name);
            const std::string childKey = Canonical(path);
            if (childKey == "\1" || iso.find(childKey) != iso.end()) {
                valid = false;
                break;
            }
            if (entry.bytes) {
                const Track *track = FindTrack(entry.extent);
                const std::uint64_t sectors = (static_cast<std::uint64_t>(entry.bytes) + sectorBytes - 1) / sectorBytes;
                if (!track || sectors > track->count - (entry.extent - track->lba)) {
                    valid = false;
                    break;
                }
            }
            iso.emplace(childKey, std::move(entry));
            parent.children.push_back(childKey);
            if (record[25] & 2U)
                pending.push_back(childKey);
            if (iso.size() > 100000) {
                valid = false;
                break;
            }
        }
        if (!valid)
            break;
    }
    if (!valid) {
        CloseImage();
        return false;
    }
    imageReady = true;
    return true;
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
        const IsoEntry *entry = imageReady ? FindIso(path) : nullptr;
        if (!entry || (entry->flags & 2U) || base > entry->bytes || (size != UINT64_MAX && size > entry->bytes - base))
            return false;
        file.image = true;
        file.base = static_cast<std::uint64_t>(entry->extent) * sectorBytes + base;
        file.bytes = size == UINT64_MAX ? entry->bytes - base : size;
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
        return ImageReadAt(file.base + offset, output, bytes);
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
    CloseImage();
    initialized = false;
    root = fs::path(path ? path : L"");
    current = root;
    std::wstring extension = root.extension().wstring();
    for (wchar_t &c : extension)
        if (c >= L'a' && c <= L'z')
            c -= L'a' - L'A';
    imageMode = extension == L".GDI";
}
extern "C" int gdFsInit(int, void *, int, void *) {
    if (root.empty())
        return -1;
    std::error_code error;
    if (imageMode ? (!imageReady && !MountImage()) : !fs::is_directory(root, error))
        return -8;
    current = root;
    initialized = true;
    systemHandle.status = 0;
    return 0;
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
    const IsoEntry *isoDirectory = imageMode ? FindIso(path) : nullptr;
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
            const IsoEntry &entry = iso.at(key);
            Entry &output = entries[count++];
            output = {};
            output.fad = entry.extent + 150;
            output.bytes = entry.bytes;
            output.flag = entry.flags;
            std::memcpy(output.name, entry.name.data(), std::min(entry.name.size(), sizeof(output.name) - 1));
        }
        words[0] = count;
        words[2] = isoDirectory->extent + 150;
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
    const IsoEntry *entry = imageMode ? FindIso(path) : nullptr;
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
        const IsoEntry *entry = FindIso(path);
        if (!entry)
            return -8;
        auto *words = static_cast<std::uint32_t *>(information);
        words[0] = entry->extent + 150;
        words[1] = entry->bytes;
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
        const IsoEntry *entry = imageMode ? FindIso(Resolve(name, directory)) : nullptr;
        handle.id = entry ? entry->id : i;
        handle.fad = entry ? static_cast<int>(entry->extent + 150) : 0;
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
        const IsoEntry *entry = imageMode ? FindIso(Resolve(name, directory)) : nullptr;
        record.fad = entry ? static_cast<int>(entry->extent + 150) : 0;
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
        const IsoEntry *container = imageMode ? FindIso(partition.path) : nullptr;
        record.fad = offset / sectorBytes + (container ? container->extent + 150 : 0);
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
