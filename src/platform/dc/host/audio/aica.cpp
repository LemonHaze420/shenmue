#include "platform/dc/aica.hpp"
#include "platform/dc/host/audio/backend.hpp"
#include <cstring>

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || SHENMUE_IS_S2)
#include "platform/dc/aica_stream.hpp"
#if SHENMUE_IS_S2
namespace shenmue {
namespace s2 {
#else
namespace shenmue {
namespace s1 {
#endif
AicaBankRegion g_aicaBankRegions[kAicaBankCount];
AicaStreamSlot g_aicaStreamSlots[kAicaBankCount];
std::uint32_t g_aicaStreamBufferBytes = 0;
namespace {
volatile std::int32_t g_aicaCommandBusy;
volatile std::uint32_t *volatile g_aicaCommandWritePointer;
std::uintptr_t g_aicaBankDataBegin;
volatile std::uint32_t *g_aicaMemoryTable;
std::uint32_t g_aicaRamSize;
std::uint32_t g_aicaBankBytesLoaded;
#if SHENMUE_IS_S2
AicaBankUploadWork bankUploadWork;
AicaBankUploadWork *g_aicaUploadWork;
#else
std::uint32_t g_aicaBankUploadState = 0;
const std::uint32_t *g_aicaUploadSource = 0;
volatile std::uint32_t *g_aicaUploadDestination = 0;
std::uint32_t g_aicaUploadRemaining = 0;
std::uint32_t g_aicaUploadWordsPerFrame = 0;
std::uint32_t g_aicaUploadShiftedBytes = 0;
#endif
std::uint32_t g_aicaDriverVersion;
alignas(32) std::uint8_t hostStreamBuffers[8][2][0x4040];
std::uint32_t hostStreamPosition[8], hostStreamPlaying[8];
struct HostBankUpload {
    std::uint32_t words, remaining, written;
    std::int32_t bank, result;
    bool active, streamed;
};
HostBankUpload hostBankUpload = {};

#if SHENMUE_IS_S2 || SHENMUE_IS_S1
volatile std::uint32_t *g_aicaDriverWork;
#endif
} // namespace

std::uint32_t ReadAicaWord(const volatile std::uint32_t *source) {
#if SHENMUE_IS_S2
    std::uint32_t value;
    syG2Read(const_cast<const std::uint32_t *>(source), &value, 4, 1, 0, 0);
    return value;
#else
    return *source;
#endif
}

void WriteAicaWord(std::uint32_t value, volatile std::uint32_t *destination) {
#if SHENMUE_IS_S2
    syG2Write(&value, const_cast<std::uint32_t *>(destination), 4, 1, 0, 0);
#else
    *destination = value;
#endif
}

std::int32_t SOND_ExecuteRawAicaCommand(std::uint32_t command) {
    return dc_host_aica_main_command(command);
}

#if SHENMUE_IS_S2
std::int32_t nlsndExecuteAicaCommand(std::uint32_t bank, std::uint32_t command, std::int32_t volume) {
#else
std::int32_t ExecuteAicaCommand(std::uint32_t bank, std::uint32_t command, std::int32_t volume) {
#endif
    std::uint32_t packed = command + ((bank & 15U) << 24);
    if (command & 0xff00U) {
        switch (command) {
        case 0x1a0:
        case 0x4a0:
        case 0x9a0:
        case 0xaa0:
        case 0x10a0:
#if SHENMUE_IS_S2
        case 0x19a0:
        case 0x1ca0:
#endif
            packed += (static_cast<std::uint32_t>(volume) & 127U) << 16;
            break;
        case 0x5a0:
        case 0x6a0:
        case 0x7a0:
        case 0x11a0:
            packed += ((static_cast<std::uint32_t>(volume) + 64U) & 127U) << 16;
            break;
        case 0x1ba0:
            packed += (static_cast<std::uint32_t>(volume) & 15U) << 16;
            break;
        case 0x30a0:
#if SHENMUE_IS_S2 || SHENMUE_IS_S1
        case 0x28a0:
        case 0x29a0:
#endif
            packed += ((static_cast<std::uint32_t>(volume) - 1U) & 15U) << 16;
            break;
#if SHENMUE_IS_S2 || SHENMUE_IS_S1
        case 0x2a0:
        case 0x3a0:
            break;
        default:
            return -2;
#endif
        }
    }
    return SOND_ExecuteRawAicaCommand(packed);
}

#if SHENMUE_IS_S2
std::int32_t nlsndExecuteAicaCommand2Ch(std::uint32_t bank, std::uint32_t channel, std::uint32_t command, std::int32_t volume) {
#else
std::int32_t ExecuteAicaCommand2Ch(std::uint32_t bank, std::uint32_t channel, std::uint32_t command, std::int32_t volume) {
#endif
    std::uint32_t packed = ((channel - 1U) & 15U) + ((bank & 15U) << 24) + command;
    switch (command) {
    case 0x1b0:
    case 0x2b0:
    case 0x7b0:
    case 0x27b0:
#if SHENMUE_IS_S2
    case 0x40b0:
    case 0x41b0:
#endif
        packed += (static_cast<std::uint32_t>(volume) & 127U) << 16;
        break;
    case 0xab0:
    case 0x2ab0:
        packed += ((static_cast<std::uint32_t>(volume) + 64U) & 127U) << 16;
        break;
#if SHENMUE_IS_S2
    case 0xcb0:
    case 0xdb0:
    case 0x2cb0:
    case 0x2db0:
        packed += (static_cast<std::uint32_t>(volume) & 15U) << 16;
        break;
    case 0x78b0:
    case 0x7bb0:
        break;
#endif
    default:
        return -2;
    }
    return SOND_ExecuteRawAicaCommand(packed);
}

#if SHENMUE_IS_S2
std::int32_t nlsndExecuteEnvironmentAicaCommand(std::uint32_t bank, std::uint32_t command, std::int32_t volume) {
#else
std::int32_t ExecuteEnvironmentAicaCommand(std::uint32_t bank, std::uint32_t command, std::int32_t volume) {
#endif
    const std::uint32_t value = static_cast<std::uint32_t>(volume);
    std::uint32_t packed = command + ((bank & 15U) << 8);
    switch (command) {
    case 0xa5: {
        const std::int32_t result = SOND_ExecuteRawAicaCommand(((value & 0x7f00U) << 8) + ((bank & 15U) << 8) + 0x70a5U);
        if (result)
            return result;
        packed = ((bank & 15U) << 8) + ((value & 127U) << 16) + 0xa5U;
        break;
    }
    case 0x10a5:
        packed += (value & 127U) << 16;
        break;
    case 0xa7:
    case 0x10a7:
    case 0x20a5:
    case 0x30a5:
    case 0x40a5:
        packed += ((value + 64U) & 127U) << 16;
        break;
    case 0x50a5:
        packed += (value & 15U) << 16;
        break;
    case 0xa6:
        packed += ((value & 127U) << 16) + ((value & 128U) << 5);
        break;
    default:
        return -2;
    }
    return SOND_ExecuteRawAicaCommand(packed);
}

#if SHENMUE_IS_S1 || SHENMUE_IS_S2
std::int32_t SOND_QueryBankLevel(std::uint32_t bank, std::uint32_t command) {
    return dc_host_aica_query_bank(bank, command);
}
#endif

#if SHENMUE_IS_S1 || SHENMUE_IS_S2
std::int32_t ExecuteCdAicaCommand(std::uint32_t command, std::uint32_t volume) {
    if (command != 0xa3U)
        return -2;
    const std::uint32_t packed = (volume & 15U) * 0x10000U;
    std::int32_t result = SOND_ExecuteRawAicaCommand(packed + 0xa3U);
    if (!result)
        result = SOND_ExecuteRawAicaCommand(packed + 0x1a3U);
    return result;
}

#if SHENMUE_IS_S2
std::int32_t SOND_ConsumeDriverEvent() {
    volatile std::uint32_t *const eventWord = g_aicaDriverWork + 4;
    const std::int32_t event = static_cast<std::int32_t>(ReadAicaWord(eventWord));
    if (event)
        WriteAicaWord(0, eventWord);
    return event;
}
#else
std::int32_t SOND_ConsumeDriverEvent() {
    const std::int32_t event = static_cast<std::int32_t>(g_aicaDriverWork[4]);
    if (event)
        g_aicaDriverWork[4] = 0;
    return event;
}
#endif

#endif

#if SHENMUE_IS_S1 || SHENMUE_IS_S2
std::int32_t SOND_QueryBankPlaybackState(std::int32_t bank) {
    return dc_host_aica_query_playback(bank);
}
#endif

std::int32_t SOND_InitializeAicaDriver(const std::uint32_t *driver, std::uint32_t mode) {
    if (mode != 0)
        return -2;
    const std::int32_t result = dc_host_aica_initialize(driver, mode);
    if (result)
        return result;
    g_aicaDriverVersion = driver[0xc4 / 4];
    g_aicaRamSize = mode == 0 ? 0x200000 : 0x800000;
    if (g_aicaRamSize != 0x200000)
        return -2;
    if (driver[0x54 / 4] > g_aicaRamSize || driver[0x84 / 4] >= g_aicaRamSize || driver[0xc8 / 4] >= g_aicaRamSize)
        return -2;
    syG2Write(driver, reinterpret_cast<void *>(kAicaRamBegin), 4, driver[0x54 / 4] >> 2, 1, 1);
    for (std::size_t index = 0; index < kAicaBankCount; ++index) {
        g_aicaBankRegions[index].bankId = -1;
        g_aicaBankRegions[index].address = g_aicaBankRegions[index].size = 0;
        g_aicaStreamSlots[index].state = -1;
        g_aicaStreamSlots[index].flags = 0;
        g_aicaStreamSlots[index].leftBuffer = g_aicaStreamSlots[index].rightBuffer = UINT32_MAX;
    }
    g_aicaBankDataBegin = kAicaRamBegin + driver[0x84 / 4];
    g_aicaMemoryTable = reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0x10 + driver[0x80 / 4]);
    g_aicaDriverWork = reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + driver[0xc8 / 4]);
    g_aicaBankBytesLoaded = 0;
    g_aicaCommandBusy = 0;
    g_aicaCommandWritePointer = reinterpret_cast<volatile std::uint32_t *>(kAicaCommandRingBegin);
    g_aicaUploadWork = &bankUploadWork;
    *g_aicaUploadWork = AicaBankUploadWork();
    hostBankUpload = HostBankUpload();
    return nlsndDmaInitialize();
}

#if SHENMUE_IS_S2
std::int32_t SOND_CheckBankUpload(const std::uint32_t *data, std::int32_t bank, std::uint32_t reservedBytes) {
#else
std::int32_t SOND_CheckBankUpload(const std::uint32_t *data, std::int32_t bank) {
#endif
    if (bank < 0 || bank >= static_cast<std::int32_t>(kAicaBankCount))
        return -1;
    const char *const magic = reinterpret_cast<const char *>(data);
    const char signature[] = "DTPK";
    for (std::int32_t index = 0; index < 4; ++index) {
        if (magic[index] != signature[index])
            return -2;
    }
    if (g_aicaBankRegions[bank].bankId != -1)
        return -3;
    std::uint32_t size = data[2];
#if SHENMUE_IS_S2
    const std::uint32_t available = g_aicaRamSize - static_cast<std::uint32_t>(g_aicaBankDataBegin - kAicaRamBegin);
    if (reservedBytes) {
        if ((reservedBytes & 3U) || static_cast<std::int32_t>(reservedBytes) < static_cast<std::int32_t>(size))
            return -6;
        size = reservedBytes;
    }
#else
    const std::uint32_t available = *reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0x88);
#endif
    if (static_cast<std::int32_t>(g_aicaBankBytesLoaded + size) > static_cast<std::int32_t>(available))
        return -4;
#if SHENMUE_IS_S2
    if (g_aicaUploadWork->state)
#else
    if (g_aicaBankUploadState)
#endif
        return -5;
    return 0;
}

std::int32_t SOND_CheckBankRelease(std::int32_t bank) {
    if (bank < 0 || bank >= static_cast<std::int32_t>(kAicaBankCount))
        return -1;
    if (g_aicaBankRegions[bank].bankId == -1)
        return -2;
#if SHENMUE_IS_S2
    if (g_aicaUploadWork->state)
        return -3;
#endif
    return 0;
}

std::uintptr_t SOND_ReserveBankRegion(std::int32_t bank, std::int32_t bankId, std::uint32_t size, std::uint32_t *movedBytes) {
    g_aicaBankBytesLoaded += size;
    g_aicaBankRegions[bank].bankId = bankId;
    g_aicaBankRegions[bank].size = size;
    WriteAicaWord(static_cast<std::uint32_t>(bankId), reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0x60) + bank);
    std::uintptr_t address = 0;
    for (std::int32_t previous = bank - 1; previous >= 0; --previous) {
        if (g_aicaBankRegions[previous].bankId != -1) {
            address = g_aicaBankRegions[previous].address + g_aicaBankRegions[previous].size;
            break;
        }
    }
    if (address == 0)
        address = g_aicaBankDataBegin;
    g_aicaBankRegions[bank].address = address;
    std::uint32_t shifted = 0;
    for (std::int32_t next = bank + 1; next < static_cast<std::int32_t>(kAicaBankCount); ++next) {
        if (g_aicaBankRegions[next].bankId != -1) {
            shifted += g_aicaBankRegions[next].size;
            g_aicaBankRegions[next].address += size;
        }
    }
    *movedBytes = shifted;
    return address;
}

std::uintptr_t SOND_ReleaseBankRegion(std::int32_t bank, std::uint32_t size, std::uint32_t *movedBytes) {
    g_aicaBankBytesLoaded -= size;
    g_aicaBankRegions[bank].bankId = -1;
    WriteAicaWord(UINT32_MAX, reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0x60) + bank);
    std::uint32_t shifted = 0;
    std::uintptr_t address = 0;
    for (std::int32_t next = bank + 1; next < static_cast<std::int32_t>(kAicaBankCount); ++next) {
        if (g_aicaBankRegions[next].bankId != -1) {
            if (address == 0)
                address = g_aicaBankRegions[next].address;
            shifted += g_aicaBankRegions[next].size;
            g_aicaBankRegions[next].address -= size;
        }
    }
    *movedBytes = shifted;
    return address;
}

std::int32_t SOND_MoveAicaMemory(std::uintptr_t source, std::uintptr_t destination, std::uint32_t size) {
    if (source < kAicaRamBegin || destination < kAicaRamBegin)
        return -1;
    const std::uintptr_t from = source - kAicaRamBegin, to = destination - kAicaRamBegin;
    if (from > 0x200000 || to > 0x200000 || size > 0x200000 - from || size > 0x200000 - to)
        return -1;
    std::uint8_t *const ram = static_cast<std::uint8_t *>(dc_host_aica_ram());
    std::memmove(ram + to, ram + from, size);
    return 0;
}

std::int32_t SOND_IsMemoryMovePending() {
    return 0;
}

#if SHENMUE_IS_S2
std::int32_t SOND_WaitBankUploadCommand() {
    for (std::uint32_t attempt = 0; attempt < kAicaPollLimit; ++attempt) {
        if (SOND_ExecuteRawAicaCommand(0x18a0) == 0)
            return 0;
    }
    return -0x100;
}

std::int32_t SOND_WaitBankUploadBusy() {
    for (std::uint32_t attempt = 0; attempt < kAicaPollLimit; ++attempt) {
        if (ReadAicaWord(reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0xb4)))
            return 0;
    }
    return -0x100;
}

std::int32_t SOND_WaitMemoryMove() {
    for (std::uint32_t attempt = 0; attempt < 0x1000000; ++attempt) {
        if (!SOND_IsMemoryMovePending())
            return 0;
    }
    return -0x100;
}

std::int32_t SOND_FinishBankUpload() {
    WriteAicaWord(1, reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0xb0));
    for (std::uint32_t attempt = 0; attempt < kAicaPollLimit; ++attempt) {
        if (!ReadAicaWord(reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0xb4))) {
            WriteAicaWord(0, reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0xb0));
            return 0;
        }
    }
    return -0x100;
}

std::int32_t SOND_UploadBank(const std::uint32_t *data, std::int32_t bank) {
    const std::uint32_t reserved = 0;
    std::int32_t result = SOND_CheckBankUpload(data, bank, reserved);
    if (result)
        return result;
    result = dc_host_aica_load_bank(data, data[2], bank, reserved);
    if (result)
        return result;
    const std::uint32_t bytes = reserved ? reserved : data[2];
    std::uint32_t shifted;
    const std::uintptr_t destination = SOND_ReserveBankRegion(bank, data[1], bytes, &shifted);
    if (shifted)
        SOND_MoveAicaMemory(destination, destination + bytes, shifted);
    syG2Write(data, reinterpret_cast<void *>(destination), 4, data[2] >> 2, 1, 1);
    return 0;
}

std::int32_t SOND_UploadBank(const std::uint32_t *data, std::int32_t bank, std::uint32_t reservedBytes) {
    const std::uint32_t reserved = reservedBytes;
    std::int32_t result = SOND_CheckBankUpload(data, bank, reserved);
    if (result)
        return result;
    result = dc_host_aica_load_bank(data, data[2], bank, reserved);
    if (result)
        return result;
    const std::uint32_t bytes = reserved ? reserved : data[2];
    std::uint32_t shifted;
    const std::uintptr_t destination = SOND_ReserveBankRegion(bank, data[1], bytes, &shifted);
    if (shifted)
        SOND_MoveAicaMemory(destination, destination + bytes, shifted);
    syG2Write(data, reinterpret_cast<void *>(destination), 4, data[2] >> 2, 1, 1);
    return 0;
}

std::int32_t SOND_CheckBankReplacement(const std::uint32_t *data, std::int32_t bank) {
    if (bank < 0 || bank >= static_cast<std::int32_t>(kAicaBankCount))
        return -1;
    const char *const magic = reinterpret_cast<const char *>(data);
    const char signature[] = "DTPK";
    for (std::int32_t index = 0; index < 4; ++index) {
        if (magic[index] != signature[index])
            return -2;
    }
    if (g_aicaBankRegions[bank].bankId == -1)
        return -3;
    if (static_cast<std::int32_t>(g_aicaBankRegions[bank].size) < static_cast<std::int32_t>(data[2]))
        return -4;
    return g_aicaUploadWork->state ? -5 : 0;
}

std::int32_t SOND_ReplaceBank(const std::uint32_t *data, std::int32_t bank) {
    std::int32_t result = SOND_CheckBankReplacement(data, bank);
    if (result)
        return result;
    result = dc_host_aica_replace_bank(data, data[2], bank, g_aicaBankRegions[bank].size);
    if (result)
        return result;
    g_aicaBankRegions[bank].bankId = data[1];
    syG2Write(data, reinterpret_cast<void *>(static_cast<std::uintptr_t>(g_aicaBankRegions[bank].address)), 4, data[2] >> 2, 1, 1);
    return 0;
}

std::int32_t SOND_BeginBankUpload(const std::uint32_t *data, std::int32_t bank, std::uint32_t wordsPerFrame) {
    if (!wordsPerFrame || hostBankUpload.active)
        return -5;
    const std::int32_t result = SOND_UploadBank(data, bank);
    if (result)
        return result;
    hostBankUpload = HostBankUpload();
    hostBankUpload.active = true;
    hostBankUpload.result = result;
    return 0;
}

std::int32_t SOND_BeginBankUpload(const std::uint32_t *data, std::int32_t bank, std::uint32_t wordsPerFrame, std::uint32_t reservedBytes) {
    if (!wordsPerFrame || hostBankUpload.active)
        return -5;
    const std::int32_t result = SOND_UploadBank(data, bank, reservedBytes);
    if (result)
        return result;
    hostBankUpload = HostBankUpload();
    hostBankUpload.active = true;
    hostBankUpload.result = result;
    return 0;
}

std::int32_t SOND_BeginBankReplacement(const std::uint32_t *data, std::int32_t bank, std::uint32_t wordsPerFrame) {
    if (!wordsPerFrame || hostBankUpload.active)
        return -5;
    const std::int32_t result = SOND_ReplaceBank(data, bank);
    if (result)
        return result;
    hostBankUpload = HostBankUpload();
    hostBankUpload.active = true;
    hostBankUpload.result = result;
    return 0;
}

std::int32_t SOND_BeginStreamReplacement(const std::uint32_t *data, std::int32_t bank, std::uint32_t wordsPerFrame) {
    if (!wordsPerFrame || hostBankUpload.active)
        return -5;
    const std::int32_t validation = SOND_CheckBankReplacement(data, bank);
    if (validation)
        return validation;
    const std::int32_t result = dc_host_aica_begin_bank_stream(bank, data[2], g_aicaBankRegions[bank].size);
    if (result)
        return result;
    hostBankUpload = HostBankUpload();
    hostBankUpload.active = true;
    hostBankUpload.streamed = true;
    hostBankUpload.bank = bank;
    hostBankUpload.words = wordsPerFrame;
    hostBankUpload.remaining = data[2];
    g_aicaBankRegions[bank].bankId = data[1];
    return 0;
}

std::int32_t SOND_WriteStreamChunk(const std::uint32_t *data) {
    if (!hostBankUpload.active || !hostBankUpload.streamed)
        return -1;
    const std::uint32_t bytes = hostBankUpload.remaining < hostBankUpload.words * 4 ? hostBankUpload.remaining : hostBankUpload.words * 4;
    const std::int32_t result = dc_host_aica_write_bank_stream(data, bytes);
    if (result < 0)
        return result;
    syG2Write(data, reinterpret_cast<void *>(static_cast<std::uintptr_t>(g_aicaBankRegions[hostBankUpload.bank].address) + hostBankUpload.written), 4,
        bytes >> 2, 1, 1);
    hostBankUpload.written += bytes;
    hostBankUpload.remaining -= bytes;
    if (!hostBankUpload.remaining) {
        hostBankUpload.streamed = false;
        hostBankUpload.result = result;
        WriteAicaWord(g_aicaBankRegions[hostBankUpload.bank].size,
            reinterpret_cast<volatile std::uint32_t *>(static_cast<std::uintptr_t>(g_aicaBankRegions[hostBankUpload.bank].address) + 8));
    }
    return hostBankUpload.remaining ? 1 : 0;
}

std::int32_t SOND_SetUploadWords(std::uint32_t wordsPerFrame) {
    if (!wordsPerFrame)
        return -1;
    hostBankUpload.words = wordsPerFrame;
    return 0;
}

std::int32_t SOND_PollBankUpload() {
    if (!hostBankUpload.active)
        return -1;
    if (hostBankUpload.streamed)
        return 0;
    hostBankUpload.active = false;
    return hostBankUpload.result;
}

std::int32_t SOND_ReleaseBank(std::int32_t bank) {
    std::int32_t result = SOND_CheckBankRelease(bank);
    if (result)
        return result;
    result = dc_host_aica_unload_bank(bank);
    if (result)
        return result;
    const std::uint32_t bytes = g_aicaBankRegions[bank].size;
    std::uint32_t shifted;
    const std::uintptr_t source = SOND_ReleaseBankRegion(bank, bytes, &shifted);
    if (source && shifted)
        SOND_MoveAicaMemory(source, source - bytes, shifted);
    return 0;
}

std::int32_t SOND_FinishAicaDriver() {
    const std::int32_t result = dc_host_aica_finish();
    const std::int32_t dmaResult = nlsndDmaFinish();
    return result ? result : dmaResult;
}
#else
std::int32_t SOND_UploadBank(const std::uint32_t *data, std::int32_t bank) {
    const std::int32_t admitted = SOND_CheckBankUpload(data, bank);
    if (admitted)
        return admitted;
    const std::uint32_t size = data[2];
    std::uint32_t shifted;
    const std::uintptr_t destination = SOND_ReserveBankRegion(bank, static_cast<std::int32_t>(data[1]), size, &shifted);
    std::uint32_t attempt = 0;
    for (; attempt < kAicaPollLimit; ++attempt) {
        if (SOND_ExecuteRawAicaCommand(0x18a0) == 0)
            break;
    }
    if (attempt == kAicaPollLimit)
        return -0x100;
    volatile std::uint32_t *const busy = reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0xb4);
    for (attempt = 0; attempt < kAicaPollLimit; ++attempt) {
        if (*busy)
            break;
    }
    if (attempt == kAicaPollLimit)
        return -0x100;
    if (shifted) {
        const std::int32_t result = SOND_MoveAicaMemory(destination, destination + size, shifted);
        if (result)
            return result;
        while (SOND_IsMemoryMovePending()) {
        }
    }
    volatile std::uint32_t *const ram = reinterpret_cast<volatile std::uint32_t *>(destination);
    for (std::uint32_t index = 0; index < (size >> 2); ++index)
        ram[index] = data[index];
    *reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0xb0) = 1;
    for (attempt = 0; attempt < kAicaPollLimit; ++attempt) {
        if (*busy == 0)
            break;
    }
    if (attempt == kAicaPollLimit)
        return -0x100;
    *reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0xb0) = 0;
    return 0;
}

std::int32_t SOND_ReleaseBank(std::int32_t bank) {
    const std::int32_t admitted = SOND_CheckBankRelease(bank);
    if (admitted)
        return admitted;
    const std::uint32_t size = g_aicaBankRegions[bank].size;
    std::uint32_t shifted;
    const std::uintptr_t source = SOND_ReleaseBankRegion(bank, size, &shifted);
    std::uint32_t attempt = 0;
    for (; attempt < kAicaPollLimit; ++attempt) {
        if (SOND_ExecuteRawAicaCommand(0x18a0) == 0)
            break;
    }
    if (attempt == kAicaPollLimit)
        return -0x100;
    volatile std::uint32_t *const busy = reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0xb4);
    for (attempt = 0; attempt < kAicaPollLimit; ++attempt) {
        if (*busy)
            break;
    }
    if (attempt == kAicaPollLimit)
        return -0x100;
    if (source) {
        const std::int32_t result = SOND_MoveAicaMemory(source, source - size, shifted);
        if (result)
            return result;
        while (SOND_IsMemoryMovePending()) {
        }
    }
    *reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0xb0) = 1;
    for (attempt = 0; attempt < kAicaPollLimit; ++attempt) {
        if (*busy == 0)
            break;
    }
    if (attempt == kAicaPollLimit)
        return -0x100;
    *reinterpret_cast<volatile std::uint32_t *>(kAicaRamBegin + 0xb0) = 0;
    return 0;
}

#endif

std::int32_t SOND_ConfigureStreamSlots(std::int16_t mono, std::int16_t stereo, std::int16_t mode) {
    if (mode)
        return -2;
    if (mono < 0 || stereo < 0 || mono + stereo > 8 || mono + 2 * stereo > 8)
        return -1;
    for (unsigned index = 0; index < 8; ++index)
        if (g_aicaStreamSlots[index].state == 1)
            return -3;
    g_aicaStreamBufferBytes = mono || stereo ? 0x4000 : 0;
    for (unsigned index = 0; index < 8; ++index) {
        AicaStreamSlot &slot = g_aicaStreamSlots[index];
        slot.flags = 0;
        slot.state = index < static_cast<unsigned>(mono + stereo) ? 0 : -1;
        if (slot.state == 0) {
            const bool twoChannels = index >= static_cast<unsigned>(mono);
            slot.leftBuffer = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(hostStreamBuffers[index][0]));
            slot.rightBuffer = twoChannels ? static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(hostStreamBuffers[index][1])) : 0;
            slot.bufferState = &hostStreamPosition[index];
            slot.playState = &hostStreamPlaying[index];
            slot.hardware = 0;
            const std::int32_t result =
                dc_host_aica_stream_attach(index, hostStreamBuffers[index][0], twoChannels ? hostStreamBuffers[index][1] : 0, g_aicaStreamBufferBytes);
            if (result)
                return result;
        } else
            slot.leftBuffer = slot.rightBuffer = UINT32_MAX;
    }
    return 0;
}
}
} // namespace shenmue
#endif
