#include "platform/dc/host/services/backup.hpp"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#if defined(_WIN32)
#include <windows.h>
#endif
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <algorithm>

namespace {
namespace fs = std::filesystem;
using Complete = int (*)(int, int, int);
using Progress = int (*)();
Complete complete;
Progress progress;
fs::path saveRoot;
bool backupInitialized, configurationInitialized;
int soundMode;
constexpr int disconnected = -1;
struct ImageDescriptor {
    char shortDescription[18], longDescription[34];
    std::uint8_t applicationId[16];
    std::uint32_t palette, icons;
    std::uint16_t iconCount, iconSpeed;
    std::uint32_t eyecatch;
    std::uint16_t eyecatchType, retained;
    std::uint32_t data, bytes;
};
static_assert(sizeof(ImageDescriptor) == 96 && offsetof(ImageDescriptor, data) == 88);
bool Connected(int port) {
    return backupInitialized && port == 0 && !saveRoot.empty();
}
fs::path SavePath(const char *filename) {
    if (!filename || std::strchr(filename, '/') || std::strchr(filename, '\\') || std::strchr(filename, ':'))
        return {};
    return saveRoot / filename;
}
void Completed(int port, int operation, int result) {
    if (progress)
        progress();
    if (complete)
        complete(port, operation, result);
}
std::uint16_t Crc(const std::uint8_t *data, std::size_t bytes) {
    std::uint16_t crc = 0;
    for (std::size_t i = 0; i < bytes; ++i) {
        const std::uint8_t byte = i == 0x46 || i == 0x47 ? 0 : data[i];
        crc ^= static_cast<std::uint16_t>(byte) << 8;
        for (int bit = 0; bit < 8; ++bit)
            crc = static_cast<std::uint16_t>((crc << 1) ^ ((crc & 0x8000) ? 0x1021 : 0));
    }
    return crc;
}
void Put16(std::uint8_t *p, std::uint16_t value) {
    p[0] = static_cast<std::uint8_t>(value);
    p[1] = static_cast<std::uint8_t>(value >> 8);
}
std::uint16_t Get16(const std::uint8_t *p) {
    return p[0] | static_cast<std::uint16_t>(p[1]) << 8;
}
std::uint32_t Get32(const std::uint8_t *p) {
    return p[0] | static_cast<std::uint32_t>(p[1]) << 8 | static_cast<std::uint32_t>(p[2]) << 16 | static_cast<std::uint32_t>(p[3]) << 24;
}
} // namespace
extern "C" void dc_host_set_save_root(const wchar_t *path) {
    saveRoot = path && *path ? fs::path(path) : fs::path();
}
extern "C" int buInit(int, int, void *, void (*callback)()) {
    if (!saveRoot.empty()) {
        std::error_code error;
        fs::create_directories(saveRoot, error);
        if (error)
            return -1;
    }
    backupInitialized = true;
    if (callback)
        callback();
    if (complete)
        complete(0, Connected(0) ? 1 : 2, 0);
    return 0;
}
extern "C" int buExit() {
    backupInitialized = false;
    return 0;
}
extern "C" int buStat(int port) {
    return Connected(port) ? 0 : disconnected;
}
extern "C" int buIsFormat(int port) {
    return Connected(port) ? 0 : disconnected;
}
extern "C" void buSetCompleteCallback(Complete callback) {
    complete = callback;
}
extern "C" void buSetProgressCallback(Progress callback) {
    progress = callback;
}
extern "C" int buIsExistFile(int port, const char *filename) {
    if (!Connected(port))
        return disconnected;
    std::error_code error;
    const fs::path path = SavePath(filename);
    return !path.empty() && fs::is_regular_file(path, error) ? 0 : -4;
}
extern "C" int buGetFileSize(int port, const char *filename) {
    if (buIsExistFile(port, filename))
        return -4;
    std::error_code error;
    const std::uint64_t bytes = fs::file_size(SavePath(filename), error);
    return error ? -6 : static_cast<int>((bytes + 511) / 512);
}
extern "C" int buGetDiskFree(int port, int) {
    if (!Connected(port))
        return disconnected;
    std::error_code error;
    std::uint64_t occupied = 0;
    for (const fs::directory_entry &entry : fs::directory_iterator(saveRoot, error))
        if (entry.is_regular_file(error))
            occupied += (entry.file_size(error) + 511) / 512;
    return error ? -6 : occupied < 200 ? static_cast<int>(200 - occupied) : 0;
}
extern "C" int buLoadFileEx(int port, const char *filename, void *data, int firstBlock, int blocks) {
    if (!Connected(port) || !data || firstBlock < 0 || blocks < 0)
        return -6;
    const fs::path path = SavePath(filename);
    FILE *file = nullptr;
    if (path.empty() || _wfopen_s(&file, path.c_str(), L"rb") || !file)
        return -4;
    const std::size_t bytes = static_cast<std::size_t>(blocks) * 512;
    const bool result = !_fseeki64(file, static_cast<std::int64_t>(firstBlock) * 512, SEEK_SET) && std::fread(data, 1, bytes, file) == bytes;
    std::fclose(file);
    Completed(port, 11, result ? 0 : -6);
    return result ? 0 : -6;
}
extern "C" int buLoadFile(int port, const char *filename, void *data, int blocks) {
    return buLoadFileEx(port, filename, data, 0, blocks);
}
extern "C" int buSaveFile(int port, const char *filename, void *data, int blocks, const void *, std::uint32_t) {
    if (!Connected(port) || !data || blocks < 0)
        return -6;
    const fs::path path = SavePath(filename);
    FILE *file = nullptr;
    if (path.empty() || _wfopen_s(&file, path.c_str(), L"wb") || !file)
        return -6;
    const std::size_t bytes = static_cast<std::size_t>(blocks) * 512;
    const bool result = std::fwrite(data, 1, bytes, file) == bytes;
    const bool closed = std::fclose(file) == 0;
    Completed(port, 12, result && closed ? 0 : -6);
    return result && closed ? 0 : -6;
}
extern "C" int buMakeBackupFileImage(void *output, const ImageDescriptor *descriptor) {
    if (!output || !descriptor || descriptor->iconCount > 3 || descriptor->eyecatchType > 3)
        return -6;
    auto *image = static_cast<std::uint8_t *>(output);
    const std::uint32_t eyecatchBytes[] = {0, 8064, 4544, 2048};
    const std::uint32_t headerBytes = 128 + descriptor->iconCount * 512 + eyecatchBytes[descriptor->eyecatchType];
    if (headerBytes > UINT32_MAX - descriptor->bytes)
        return -6;
    std::memmove(image + headerBytes, reinterpret_cast<void *>(static_cast<std::uintptr_t>(descriptor->data)), descriptor->bytes);
    std::memset(image, 0, 128);
    std::memcpy(image, descriptor->shortDescription, 16);
    std::memcpy(image + 16, descriptor->longDescription, 32);
    std::memcpy(image + 48, descriptor->applicationId, 16);
    Put16(image + 64, descriptor->iconCount);
    Put16(image + 66, descriptor->iconSpeed);
    Put16(image + 68, descriptor->eyecatchType);
    image[72] = static_cast<std::uint8_t>(descriptor->bytes);
    image[73] = static_cast<std::uint8_t>(descriptor->bytes >> 8);
    image[74] = static_cast<std::uint8_t>(descriptor->bytes >> 16);
    image[75] = static_cast<std::uint8_t>(descriptor->bytes >> 24);
    if (descriptor->palette)
        std::memcpy(image + 96, reinterpret_cast<void *>(static_cast<std::uintptr_t>(descriptor->palette)), 32);
    if (descriptor->icons && descriptor->iconCount)
        std::memcpy(image + 128, reinterpret_cast<void *>(static_cast<std::uintptr_t>(descriptor->icons)), descriptor->iconCount * 512);
    if (descriptor->eyecatch && descriptor->eyecatchType)
        std::memcpy(image + 128 + descriptor->iconCount * 512, reinterpret_cast<void *>(static_cast<std::uintptr_t>(descriptor->eyecatch)),
            eyecatchBytes[descriptor->eyecatchType]);
    Put16(image + 70, Crc(image, headerBytes + descriptor->bytes));
    return 0;
}
extern "C" int buAnalyzeBackupFileImage(void *information, void *data) {
    if (!information || !data)
        return -6;
    const auto *image = static_cast<const std::uint8_t *>(data);
    const std::uint16_t icons = Get16(image + 64), eyecatch = Get16(image + 68);
    const std::uint32_t eyecatchBytes[] = {0, 8064, 4544, 2048};
    const std::uint32_t bytes = Get32(image + 72);
    if (icons > 3 || eyecatch > 3 || bytes > 128 * 1024)
        return -6;
    const std::uint32_t headerBytes = 128 + icons * 512 + eyecatchBytes[eyecatch];
    if (Get16(image + 70) != Crc(image, headerBytes + bytes))
        return -6;
    auto *descriptor = static_cast<ImageDescriptor *>(information);
    *descriptor = {};
    std::memcpy(descriptor->shortDescription, image, 16);
    std::memcpy(descriptor->longDescription, image + 16, 32);
    std::memcpy(descriptor->applicationId, image + 48, 16);
    descriptor->iconCount = icons;
    descriptor->iconSpeed = Get16(image + 66);
    descriptor->eyecatchType = eyecatch;
    descriptor->palette = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image + 96));
    descriptor->icons = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image + 128));
    descriptor->eyecatch = eyecatch ? static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image + 128 + icons * 512)) : 0;
    descriptor->data = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image + headerBytes));
    descriptor->bytes = bytes;
    return 0;
}
extern "C" std::uint32_t syRtcGetDate(void *date) {
    if (!date)
        return 0;
#if defined(_WIN32)
    SYSTEMTIME current;
    GetLocalTime(&current);
    auto *out = static_cast<std::uint8_t *>(date);
    std::memset(out, 0, 12);
    Put16(out, current.wYear);
    out[2] = static_cast<std::uint8_t>(current.wMonth);
    out[3] = static_cast<std::uint8_t>(current.wDay);
    out[4] = static_cast<std::uint8_t>(current.wHour);
    out[5] = static_cast<std::uint8_t>(current.wMinute);
    out[6] = static_cast<std::uint8_t>(current.wSecond);
    out[7] = static_cast<std::uint8_t>(current.wDayOfWeek);
#else
    const std::time_t now = std::time(nullptr);
    std::tm current = {};
    localtime_r(&now, &current);
    auto *out = static_cast<std::uint8_t *>(date);
    std::memset(out, 0, 12);
    Put16(out, static_cast<std::uint16_t>(current.tm_year + 1900));
    out[2] = static_cast<std::uint8_t>(current.tm_mon + 1);
    out[3] = static_cast<std::uint8_t>(current.tm_mday);
    out[4] = static_cast<std::uint8_t>(current.tm_hour);
    out[5] = static_cast<std::uint8_t>(current.tm_min);
    out[6] = static_cast<std::uint8_t>(current.tm_sec);
    out[7] = static_cast<std::uint8_t>(current.tm_wday);
#endif
    return 1;
}
extern "C" int syCfgInit(void *) {
    configurationInitialized = true;
    return 0;
}
extern "C" int syCfgExit() {
    configurationInitialized = false;
    return 0;
}
extern "C" int syCfgSetSoundMode(int mode) {
    if (!configurationInitialized || (mode != 0 && mode != 1))
        return -1;
    soundMode = mode;
    return 0;
}
extern "C" int syCfgGetSoundMode(int *mode) {
    if (!configurationInitialized || !mode)
        return -1;
    *mode = soundMode;
    return 0;
}

extern "C" int syCfgGetLanguage(int *language) {
    if (!configurationInitialized || !language)
        return -1;
    *language = 1;
#if defined(_WIN32)
    switch (PRIMARYLANGID(GetUserDefaultUILanguage())) {
    case LANG_JAPANESE:
        *language = 0;
        break;
    case LANG_GERMAN:
        *language = 2;
        break;
    case LANG_FRENCH:
        *language = 3;
        break;
    case LANG_SPANISH:
        *language = 4;
        break;
    case LANG_ITALIAN:
        *language = 5;
        break;
    default:
        break;
    }
#else
    const char *locale = std::getenv("LC_ALL");
    if (!locale || !*locale)
        locale = std::getenv("LC_MESSAGES");
    if (!locale || !*locale)
        locale = std::getenv("LANG");
    if (locale) {
        const char *names[] = {"ja", "en", "de", "fr", "es", "it"};
        for (int index = 0; index < 6; ++index) {
            if (!std::strncmp(locale, names[index], 2) && (!locale[2] || locale[2] == '_' || locale[2] == '.' || locale[2] == '@')) {
                *language = index;
                break;
            }
        }
    }
#endif
    return 0;
}
