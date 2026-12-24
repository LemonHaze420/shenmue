#include "common/gdi_disc.hpp"

#include <array>
#include <cctype>
#include <cstddef>
#include <cstring>

namespace shenmue::gdi {
namespace {

namespace fs = std::filesystem;

constexpr std::uint32_t kSectorUserBytes = 2048;
constexpr std::uint32_t kHighDensityStartLba = 45000;
constexpr std::uint32_t kMaxDirectoryDepth = 32;
constexpr std::size_t kRawChunkSectors = 64;

char lowerAscii(char value) {
    return static_cast<char>(std::tolower(static_cast<unsigned char>(value)));
}

std::string lowerString(const std::string &value) {
    std::string result;
    result.reserve(value.size());
    for (const char ch : value)
        result.push_back(lowerAscii(ch));
    return result;
}

std::uint32_t readLe32(const std::byte *bytes) {
    std::uint32_t value = 0;
    std::memcpy(&value, bytes, sizeof(value));
    return value;
}

std::string trimWhitespace(const std::string &line) {
    std::size_t start = 0;
    while (start < line.size() && std::isspace(static_cast<unsigned char>(line[start])))
        ++start;
    std::size_t end = line.size();
    while (end > start && std::isspace(static_cast<unsigned char>(line[end - 1])))
        --end;
    return line.substr(start, end - start);
}

bool parseUint32Token(const std::string &line, std::size_t &cursor, std::uint32_t &value) {
    while (cursor < line.size() && std::isspace(static_cast<unsigned char>(line[cursor])))
        ++cursor;
    if (cursor >= line.size() || !std::isdigit(static_cast<unsigned char>(line[cursor])))
        return false;
    std::uint64_t parsed = 0;
    while (cursor < line.size() && std::isdigit(static_cast<unsigned char>(line[cursor]))) {
        parsed = parsed * 10U + static_cast<std::uint64_t>(line[cursor] - '0');
        if (parsed > 0xffffffffULL)
            return false;
        ++cursor;
    }
    value = static_cast<std::uint32_t>(parsed);
    return true;
}

bool parseUint64Token(const std::string &line, std::size_t &cursor, std::uint64_t &value) {
    while (cursor < line.size() && std::isspace(static_cast<unsigned char>(line[cursor])))
        ++cursor;
    if (cursor >= line.size() || !std::isdigit(static_cast<unsigned char>(line[cursor])))
        return false;
    std::uint64_t parsed = 0;
    while (cursor < line.size() && std::isdigit(static_cast<unsigned char>(line[cursor]))) {
        const std::uint64_t digit = static_cast<std::uint64_t>(line[cursor] - '0');
        if (parsed > (UINT64_MAX - digit) / 10U)
            return false;
        parsed = parsed * 10U + digit;
        ++cursor;
    }
    value = parsed;
    return true;
}

bool parseFilenameAndOffset(const std::string &line, std::size_t cursor, std::string &filename, std::uint64_t &byteOffset) {
    while (cursor < line.size() && std::isspace(static_cast<unsigned char>(line[cursor])))
        ++cursor;
    if (cursor >= line.size())
        return false;
    std::size_t offsetStart = line.size();
    while (offsetStart > cursor && !std::isspace(static_cast<unsigned char>(line[offsetStart - 1])))
        --offsetStart;
    if (offsetStart <= cursor)
        return false;
    std::size_t offsetCursor = offsetStart;
    if (!parseUint64Token(line, offsetCursor, byteOffset) || offsetCursor != line.size())
        return false;
    std::size_t nameEnd = offsetStart;
    while (nameEnd > cursor && std::isspace(static_cast<unsigned char>(line[nameEnd - 1])))
        --nameEnd;
    if (nameEnd <= cursor)
        return false;
    if (line[cursor] == '"' && line[nameEnd - 1] == '"' && nameEnd - cursor >= 2) {
        ++cursor;
        --nameEnd;
    }
    filename = line.substr(cursor, nameEnd - cursor);
    return !filename.empty();
}

bool resolveTrackFile(const fs::path &directory, const std::string &filename, fs::path &resolved) {
    std::error_code error;
    const fs::path direct = directory / fs::path(filename);
    if (fs::is_regular_file(direct, error)) {
        resolved = direct;
        return true;
    }
    error.clear();
    const std::string target = lowerString(filename);
    for (fs::directory_iterator cursor(directory, error), end; !error && cursor != end; cursor.increment(error)) {
        if (cursor->is_regular_file(error) && lowerString(cursor->path().filename().string()) == target) {
            resolved = cursor->path();
            return true;
        }
        error.clear();
    }
    return false;
}

std::string normalizeDiscPath(const char *path) {
    std::string result;
    if (!path)
        return result;
    result.reserve(std::strlen(path));
    const char *cursor = path;
    while (*cursor) {
        char ch = *cursor++;
        if (ch == '\\')
            ch = '/';
        if (ch == '/') {
            while (*cursor == '/' || *cursor == '\\')
                ++cursor;
            if (result.empty())
                continue;
            result.push_back('/');
            continue;
        }
        if (ch == '.' && (result.empty() || result.back() == '/') && (*cursor == '/' || *cursor == '\\')) {
            ++cursor;
            while (*cursor == '/' || *cursor == '\\')
                ++cursor;
            continue;
        }
        result.push_back(lowerAscii(ch));
    }
    while (!result.empty() && result.back() == '/')
        result.pop_back();
    return result;
}

std::string normalizeIsoName(const std::byte *bytes, std::size_t length) {
    std::size_t end = length;
    for (std::size_t index = 0; index < length; ++index) {
        if (bytes[index] == std::byte{';'}) {
            end = index;
            break;
        }
    }
    while (end > 0 && bytes[end - 1] == std::byte{'.'})
        --end;
    std::string name;
    name.reserve(end);
    for (std::size_t index = 0; index < end; ++index)
        name.push_back(lowerAscii(static_cast<char>(std::to_integer<unsigned char>(bytes[index]))));
    return name;
}

std::size_t rawSectorDataOffset(std::uint32_t sectorSize, const std::byte *sector) {
    if (sectorSize == 2352)
        return sector[15] == std::byte{2} ? 24U : 16U;
    if (sectorSize == 2336)
        return 8U;
    return 0U;
}

} // namespace

bool IsGdiPath(const fs::path &path) {
    std::error_code error;
    return fs::is_regular_file(path, error) && lowerString(path.extension().string()) == ".gdi";
}

bool ResolveWhatsShenmueSource(const fs::path &target, fs::path &gameDirectory, fs::path &discImage) {
    std::error_code error;
    if (fs::is_regular_file(target, error)) {
        if (!IsGdiPath(target))
            return false;
        GdiDisc disc;
        if (!disc.open(target) || !disc.hasFile("sprite/TNTITLE.SPR"))
            return false;
        const fs::path parent = target.parent_path();
        gameDirectory = parent.empty() ? fs::current_path(error) : parent;
        if (error)
            return false;
        discImage = target;
        return true;
    }
    error.clear();
    if (!fs::is_directory(target, error))
        return false;
    if (fs::is_regular_file(target / "sprite" / "TNTITLE.SPR", error) || (error.clear(), fs::is_regular_file(target / "SPRITE" / "TNTITLE.SPR", error))) {
        gameDirectory = target;
        discImage.clear();
        return true;
    }
    error.clear();
    std::vector<fs::path> candidates;
    for (fs::directory_iterator cursor(target, error), end; !error && cursor != end; cursor.increment(error)) {
        if (IsGdiPath(cursor->path()))
            candidates.push_back(cursor->path());
        error.clear();
    }
    for (std::size_t index = 1; index < candidates.size(); ++index) {
        fs::path value = std::move(candidates[index]);
        std::size_t insert = index;
        while (insert > 0 && value.filename() < candidates[insert - 1].filename()) {
            candidates[insert] = std::move(candidates[insert - 1]);
            --insert;
        }
        candidates[insert] = std::move(value);
    }
    for (const fs::path &candidate : candidates) {
        GdiDisc disc;
        if (disc.open(candidate) && disc.hasFile("sprite/TNTITLE.SPR")) {
            gameDirectory = target;
            discImage = candidate;
            return true;
        }
    }
    return false;
}

bool GdiDisc::open(const fs::path &gdiPath) {
    close();

    std::ifstream input(gdiPath);
    if (!input)
        return false;

    std::string line;
    std::uint32_t trackCount = 0;
    bool haveCount = false;
    while (std::getline(input, line)) {
        if (!haveCount && line.size() >= 3 && static_cast<unsigned char>(line[0]) == 0xef &&
            static_cast<unsigned char>(line[1]) == 0xbb && static_cast<unsigned char>(line[2]) == 0xbf)
            line.erase(0, 3);
        const std::string trimmed = trimWhitespace(line);
        if (trimmed.empty())
            continue;
        std::size_t cursor = 0;
        if (!parseUint32Token(trimmed, cursor, trackCount) || trackCount == 0 || trackCount > 99)
            return false;
        haveCount = true;
        break;
    }
    if (!haveCount)
        return false;

    const fs::path baseDirectory = gdiPath.parent_path();
    std::vector<GdiTrack> tracks;
    tracks.reserve(trackCount);
    while (tracks.size() < trackCount && std::getline(input, line)) {
        const std::string trimmed = trimWhitespace(line);
        if (trimmed.empty())
            continue;
        std::size_t cursor = 0;
        GdiTrack track{};
        std::string filename;
        if (!parseUint32Token(trimmed, cursor, track.number) || !parseUint32Token(trimmed, cursor, track.startLba) ||
            !parseUint32Token(trimmed, cursor, track.type) || !parseUint32Token(trimmed, cursor, track.sectorSize) ||
            !parseFilenameAndOffset(trimmed, cursor, filename, track.byteOffset))
            return false;

        if (track.type == 4) {
            if (track.sectorSize != 2048 && track.sectorSize != 2336 && track.sectorSize != 2352)
                return false;
            if (!resolveTrackFile(baseDirectory, filename, track.path))
                return false;
            std::error_code error;
            const std::uint64_t fileSize = fs::file_size(track.path, error);
            if (error || fileSize < track.byteOffset)
                return false;
            track.sectorCount = static_cast<std::uint32_t>((fileSize - track.byteOffset) / track.sectorSize);
        }
        tracks.push_back(std::move(track));
    }
    if (tracks.size() != trackCount)
        return false;

    tracks_ = std::move(tracks);
    streams_.resize(tracks_.size());

    std::uint32_t rootLba = 0;
    std::uint32_t rootSize = 0;
    bool foundPvd = false;
    std::array<std::byte, kSectorUserBytes> sector{};
    for (int pass = 0; pass < 2 && !foundPvd; ++pass) {
        for (const GdiTrack &track : tracks_) {
            if (track.type != 4 || track.sectorCount <= 16)
                continue;
            const bool isHighDensity = track.startLba >= kHighDensityStartLba;
            if ((pass == 0 && !isHighDensity) || (pass == 1 && isHighDensity))
                continue;
            for (std::uint32_t descriptor = 16; descriptor < 32 && descriptor < track.sectorCount; ++descriptor) {
                if (!readSector(track.startLba + descriptor, sector.data()))
                    break;
                if (std::memcmp(sector.data() + 1, "CD001", 5) != 0)
                    break;
                if (sector[0] == std::byte{0xff})
                    break;
                if (sector[0] == std::byte{0x01}) {
                    rootLba = readLe32(sector.data() + 156 + 2);
                    rootSize = readLe32(sector.data() + 156 + 10);
                    foundPvd = rootSize > 0;
                    break;
                }
            }
            if (foundPvd)
                break;
        }
    }

    if (foundPvd)
        files_.emplace(std::string{}, GdiEntry{.lba = rootLba, .size = rootSize, .flags = 0x02U, .index = 0});
    if (!foundPvd || !indexDirectory(rootLba, rootSize, {}, 0) || files_.size() < 2) {
        close();
        return false;
    }

    open_ = true;
    return true;
}

void GdiDisc::close() {
    std::scoped_lock lock(readMutex_);
    open_ = false;
    files_.clear();
    streams_.clear();
    tracks_.clear();
}

bool GdiDisc::isOpen() const {
    return open_;
}

const GdiEntry *GdiDisc::find(const char *path) const {
    if (!open_ || !path)
        return nullptr;
    const std::unordered_map<std::string, GdiEntry>::const_iterator found = files_.find(normalizeDiscPath(path));
    return found == files_.end() ? nullptr : &found->second;
}

bool GdiDisc::hasFile(const char *path) const {
    const GdiEntry *const entry = find(path);
    return entry && !(entry->flags & 0x02U);
}

bool GdiDisc::getFileSize(const char *path, std::uint64_t &size) const {
    const GdiEntry *const entry = find(path);
    if (!entry || (entry->flags & 0x02U))
        return false;
    size = entry->size;
    return true;
}

bool GdiDisc::read(const char *path, std::uint64_t offset, void *destination, std::uint64_t size) const {
    if (!destination && size != 0)
        return false;
    const GdiEntry *const entry = find(path);
    if (!entry || (entry->flags & 0x02U))
        return false;
    if (offset > entry->size || size > entry->size - offset)
        return false;
    if (size == 0)
        return true;
    return readBytes(entry->lba, offset, destination, size);
}

const GdiTrack *GdiDisc::findTrack(std::uint32_t lba, std::size_t &trackIndex) const {
    for (std::size_t index = 0; index < tracks_.size(); ++index) {
        const GdiTrack &track = tracks_[index];
        if (track.type == 4 && lba >= track.startLba && lba - track.startLba < track.sectorCount) {
            trackIndex = index;
            return &track;
        }
    }
    return nullptr;
}

bool GdiDisc::readSector(std::uint32_t lba, std::byte *destination) const {
    return readBytes(lba, 0, destination, kSectorUserBytes);
}

bool GdiDisc::readBytes(std::uint32_t startLba, std::uint64_t offset, void *destination, std::uint64_t size) const {
    std::scoped_lock lock(readMutex_);
    std::byte *output = static_cast<std::byte *>(destination);
    std::uint32_t currentLba = startLba + static_cast<std::uint32_t>(offset / kSectorUserBytes);
    std::uint32_t sectorOffset = static_cast<std::uint32_t>(offset % kSectorUserBytes);
    std::uint64_t remaining = size;
    std::vector<std::byte> rawChunk;

    while (remaining > 0) {
        std::size_t trackIndex = 0;
        const GdiTrack *const track = findTrack(currentLba, trackIndex);
        if (!track)
            return false;

        std::unique_ptr<std::ifstream> &stream = streams_[trackIndex];
        if (!stream || !stream->is_open()) {
            stream = std::make_unique<std::ifstream>(track->path, std::ios::binary);
            if (!*stream)
                return false;
        }
        stream->clear();

        const std::uint32_t trackSector = currentLba - track->startLba;
        const std::uint32_t availableSectors = track->sectorCount - trackSector;
        if (track->sectorSize == kSectorUserBytes) {
            const std::uint64_t maxTrackBytes = static_cast<std::uint64_t>(availableSectors) * kSectorUserBytes - sectorOffset;
            const std::uint64_t toRead = remaining < maxTrackBytes ? remaining : maxTrackBytes;
            const std::uint64_t fileOffset = track->byteOffset + static_cast<std::uint64_t>(trackSector) * kSectorUserBytes + sectorOffset;
            stream->seekg(static_cast<std::streamoff>(fileOffset), std::ios::beg);
            stream->read(reinterpret_cast<char *>(output), static_cast<std::streamsize>(toRead));
            if (static_cast<std::uint64_t>(stream->gcount()) != toRead)
                return false;
            output += toRead;
            remaining -= toRead;
            const std::uint64_t totalAdvance = static_cast<std::uint64_t>(sectorOffset) + toRead;
            currentLba += static_cast<std::uint32_t>(totalAdvance / kSectorUserBytes);
            sectorOffset = static_cast<std::uint32_t>(totalAdvance % kSectorUserBytes);
            continue;
        }

        const std::uint64_t neededSectors = (static_cast<std::uint64_t>(sectorOffset) + remaining + kSectorUserBytes - 1U) / kSectorUserBytes;
        std::size_t chunkSectors = kRawChunkSectors;
        if (static_cast<std::uint64_t>(chunkSectors) > neededSectors)
            chunkSectors = static_cast<std::size_t>(neededSectors);
        if (chunkSectors > availableSectors)
            chunkSectors = availableSectors;

        const std::size_t chunkBytes = chunkSectors * track->sectorSize;
        if (rawChunk.size() < chunkBytes)
            rawChunk.resize(chunkBytes);
        const std::uint64_t fileOffset = track->byteOffset + static_cast<std::uint64_t>(trackSector) * track->sectorSize;
        stream->seekg(static_cast<std::streamoff>(fileOffset), std::ios::beg);
        stream->read(reinterpret_cast<char *>(rawChunk.data()), static_cast<std::streamsize>(chunkBytes));
        if (static_cast<std::size_t>(stream->gcount()) != chunkBytes)
            return false;

        for (std::size_t index = 0; index < chunkSectors && remaining > 0; ++index) {
            const std::byte *const rawSector = rawChunk.data() + index * track->sectorSize;
            const std::size_t dataOffset = rawSectorDataOffset(track->sectorSize, rawSector);
            const std::uint32_t copyMax = kSectorUserBytes - sectorOffset;
            const std::uint32_t copyCount = remaining < copyMax ? static_cast<std::uint32_t>(remaining) : copyMax;
            std::memcpy(output, rawSector + dataOffset + sectorOffset, copyCount);
            output += copyCount;
            remaining -= copyCount;
            sectorOffset = 0;
            ++currentLba;
        }
    }
    return true;
}

bool GdiDisc::indexDirectory(std::uint32_t lba, std::uint32_t size, const std::string &prefix, std::uint32_t depth) {
    if (depth > kMaxDirectoryDepth || size == 0)
        return false;
    std::vector<std::byte> bytes(size);
    if (!readBytes(lba, 0, bytes.data(), size))
        return false;

    std::size_t cursor = 0;
    while (cursor < bytes.size()) {
        const std::uint8_t recordLength = std::to_integer<std::uint8_t>(bytes[cursor]);
        if (recordLength == 0) {
            cursor = ((cursor / kSectorUserBytes) + 1U) * kSectorUserBytes;
            continue;
        }
        if (recordLength < 34 || cursor + recordLength > bytes.size())
            return false;

        const std::byte *const record = bytes.data() + cursor;
        const std::uint32_t extentLba = readLe32(record + 2);
        const std::uint32_t extentSize = readLe32(record + 10);
        const std::uint8_t flags = std::to_integer<std::uint8_t>(record[25]);
        const std::uint8_t nameLength = std::to_integer<std::uint8_t>(record[32]);
        if (33U + nameLength > recordLength)
            return false;

        const bool isSpecial = nameLength == 1 && (record[33] == std::byte{0} || record[33] == std::byte{1});
        if (!isSpecial && nameLength > 0) {
            const std::string name = normalizeIsoName(record + 33, nameLength);
            if (!name.empty()) {
                const std::string fullPath = prefix.empty() ? name : prefix + "/" + name;
                std::size_t rawLength = 0;
                while (rawLength < nameLength && record[33 + rawLength] != std::byte{';'})
                    ++rawLength;
                std::vector<std::string> &siblings = files_[prefix].children;
                files_[fullPath] = GdiEntry{.lba = extentLba, .size = extentSize, .flags = flags, .index = static_cast<std::uint32_t>(siblings.size()),
                    .name = std::string(reinterpret_cast<const char *>(record + 33), rawLength)};
                siblings.push_back(fullPath);
                if ((flags & 0x02U) && !indexDirectory(extentLba, extentSize, fullPath, depth + 1U))
                    return false;
            }
        }
        cursor += recordLength;
    }
    return true;
}

} // namespace shenmue::gdi
