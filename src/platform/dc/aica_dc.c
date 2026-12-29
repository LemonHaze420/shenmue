#include "platform/dc/aica_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || SHENMUE_IS_S2)
#include "platform/dc/aica_stream_dc.h"
AicaBankRegion g_aicaBankRegions[kAicaBankCount];
AicaStreamSlot g_aicaStreamSlots[kAicaBankCount];
uint32_t g_aicaStreamBufferBytes = 0;
#if SHENMUE_IS_S1 || SHENMUE_IS_DEMO
static int32_t g_aicaCommandBusy;
static uint32_t *g_aicaCommandWritePointer;
#endif
static uintptr_t g_aicaBankDataBegin;
static volatile uint32_t *g_aicaMemoryTable;
static uint32_t g_aicaRamSize;
static uint32_t g_aicaBankBytesLoaded;
static uint32_t g_aicaBankUploadState = 0;
static const uint32_t *g_aicaUploadSource = 0;
static volatile uint32_t *g_aicaUploadDestination = 0;
static uint32_t g_aicaUploadRemaining = 0;
static uint32_t g_aicaUploadWordsPerFrame = 0;
static uint32_t g_aicaUploadShiftedBytes = 0;
static uint32_t g_aicaDriverVersion;
#if SHENMUE_IS_S2 || SHENMUE_IS_S1
static volatile uint32_t *g_aicaDriverWork;
#endif


#if defined(SHENMUE_DC_HOST_AICA)
#include "platform/dc/host/audio/backend.hpp"
static int32_t g_aicaUploadBank;

static int32_t FinishHostBankTransfer(void) {
    const AicaBankRegion *region = &g_aicaBankRegions[g_aicaUploadBank];
    const uint32_t *data = region->bankId == -1 ? NULL : (const uint32_t *)region->address;
    return dc_host_aica_complete_transfer(g_aicaUploadBank, data, g_aicaBankBytesLoaded);
}
#endif

#if SHENMUE_IS_S1 || SHENMUE_IS_DEMO
#if SHENMUE_IS_S1
static const int8_t kAicaPanTable[32] = {0, 4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60,
                                         0, -4, -8, -12, -16, -20, -24, -28, -32, -36, -40, -44, -48, -52, -56, -60};
#endif

int32_t SOND_MoveAicaMemory(uintptr_t source, uintptr_t destination, uint32_t size) {
#if SHENMUE_IS_S1
    int32_t attempt;
#else
    register int32_t attempt;
#endif
    *(volatile uint32_t *)(0xa0800090) = source - 0xa0800000U;
    *(volatile uint32_t *)(0xa0800094) = destination - 0xa0800000U;
    *(volatile uint32_t *)(0xa0800098) = size;
#if SHENMUE_IS_S1
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (*(volatile uint32_t *)(0xa0800098))
            goto started;
    }
    return -0x100;
started:
#endif
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (SOND_ExecuteRawAicaCommand(0x2000a0) == 0)
            goto sent;
    }
    return -0x100;
sent:
    return 0;
}

int32_t SOND_IsMemoryMovePending() {
    if (*(volatile uint32_t *)(0xa0800098))
        return 1;
    return 0;
}

int32_t SOND_CheckBankUpload(const uint32_t *data, int32_t bank) {
    uint32_t available;
    uint32_t size;
    int32_t index;
    int32_t unused;
    const char *magic;
    const char *signature;
    if (bank < 0 || bank >= 8)
        return -1;
    magic = (const char *)data;
    signature = "DTPK";
    for (index = 0; index < 4; index++) {
        if (*magic++ != *signature++)
            return -2;
    }
    if (g_aicaBankRegions[bank].bankId != -1)
        return -3;
    size = data[2];
#if defined(SHENMUE_DC_HOST_AICA)
    if (size < 0x64 || (size & 3) || size > g_aicaRamSize)
        return -2;
#endif
    available = *(volatile uint32_t *)(0xa0800088);
    if ((int32_t)(g_aicaBankBytesLoaded + size) > (int32_t)available)
        return -4;
    if (g_aicaBankUploadState)
        return -5;
    return 0;
}

uintptr_t SOND_ReserveBankRegion(int32_t bank, int32_t bankId, uint32_t size, uint32_t *movedBytes) {
    uint32_t shifted;
    int32_t index;
    uintptr_t address;
#if defined(SHENMUE_DC_HOST_AICA)
    g_aicaUploadBank = bank;
#endif
    g_aicaBankBytesLoaded += size;
    g_aicaBankRegions[bank].bankId = bankId;
    g_aicaBankRegions[bank].size = size;
    ((volatile uint32_t *)(0xa0800060))[bank] = bankId;
    address = shifted = 0;
    for (index = bank - 1; index >= 0; index--) {
        if (g_aicaBankRegions[index].bankId != -1) {
            address = g_aicaBankRegions[index].address + g_aicaBankRegions[index].size;
            break;
        }
    }
    if (address == 0)
        address = g_aicaBankDataBegin;
    g_aicaBankRegions[bank].address = address;
    for (index = bank + 1; index < 8; index++) {
        if (g_aicaBankRegions[index].bankId != -1) {
            shifted += g_aicaBankRegions[index].size;
            g_aicaBankRegions[index].address += size;
        }
    }
    *movedBytes = shifted;
    return address;
}

int32_t SOND_CheckBankRelease(int32_t bank) {
    if (bank < 0 || bank >= 8)
        return -1;
    if (g_aicaBankRegions[bank].bankId == -1)
        return -2;
#if SHENMUE_IS_S1
    if (g_aicaBankUploadState)
        return -3;
#endif
    return 0;
}

uintptr_t SOND_ReleaseBankRegion(int32_t bank, uint32_t size, uint32_t *movedBytes) {
    uint32_t shifted;
    int32_t index;
    uintptr_t address;
#if defined(SHENMUE_DC_HOST_AICA)
    g_aicaUploadBank = bank;
#endif
    g_aicaBankBytesLoaded -= size;
    g_aicaBankRegions[bank].bankId = -1;
    ((volatile uint32_t *)(0xa0800060))[bank] = -1;
    address = shifted = 0;
    for (index = bank + 1; index < 8; index++) {
        if (g_aicaBankRegions[index].bankId != -1) {
            if (address == 0)
                address = g_aicaBankRegions[index].address;
            shifted += g_aicaBankRegions[index].size;
            g_aicaBankRegions[index].address -= size;
        }
    }
    *movedBytes = shifted;
    return address;
}

int32_t SOND_InitializeAicaDriver(const uint32_t *driver, uint32_t mode) {
    register uint32_t index;
    register uint32_t value;
    register const uint32_t *source;
    register volatile uint32_t *destination;
    uint32_t unused0;
    uint32_t unused1;
#if defined(SHENMUE_DC_HOST_AICA)
    if (!driver)
        return -1;
#endif
    g_aicaDriverVersion = driver[0xc4 / 4];
    if (g_aicaDriverVersion < (SHENMUE_IS_S1 ? 0x6cc : 0x6a4))
        return -1;
    if (mode == 0)
        g_aicaRamSize = 0x200000;
    else if (mode == 0x200)
        g_aicaRamSize = 0x800000;
    else
        return -2;
#if defined(SHENMUE_DC_HOST_AICA)
    if (driver[0x54 / 4] > g_aicaRamSize || driver[0x80 / 4] > g_aicaRamSize - 0x14 || driver[0x84 / 4] > g_aicaRamSize - 0x20000)
        return -2;
#endif
#if SHENMUE_IS_S1
    value = *(volatile uint32_t *)(0xa0702c00);
    value = (value & 0xfffe) | 1;
    *(volatile uint32_t *)(0xa0702c00) = value;
#endif
    *(volatile uint32_t *)(0xa0702800) = mode;
    value = *(volatile uint32_t *)(0xa0702c00);
    value = (value & 0xfffe) | 1;
    *(volatile uint32_t *)(0xa0702c00) = value;
    source = driver;
    destination = (volatile uint32_t *)(0xa0800000);
    value = *(const uint32_t *)((const uint8_t *)driver + 0x54);
    for (index = 0; index < value >> 2; index++)
        *destination++ = *source++;
    *(volatile uint32_t *)(0xa0800050) = mode;
    destination = (volatile uint32_t *)(0xa0800060);
#if SHENMUE_IS_S1
    for (index = 0; index < 8; index++)
        *destination++ = 0xffffffff;
#else
    for (index = 0; index < 8; index++) {
        do {
            *destination = 0xffffffff;
        } while (*destination != 0xffffffff);
        destination++;
    }
#endif
    value = *(volatile uint32_t *)(0xa0702c00);
    value &= 0xfffe;
    *(volatile uint32_t *)(0xa0702c00) = value;
    for (index = 0; index < 8; index++) {
        g_aicaBankRegions[index].bankId = -1;
        g_aicaBankRegions[index].address = 0;
        g_aicaBankRegions[index].size = 0;
    }
    for (index = 0; index < 8; index++) {
        g_aicaStreamSlots[index].state = -1;
        g_aicaStreamSlots[index].flags = 0;
        g_aicaStreamSlots[index].leftBuffer = g_aicaStreamSlots[index].rightBuffer = 0xffffffff;
    }
    g_aicaBankDataBegin = *(const uint32_t *)((const uint8_t *)driver + 0x84) + 0xa0800000;
    g_aicaMemoryTable = (volatile uint32_t *)(*(const uint32_t *)((const uint8_t *)driver + 0x80) + 0xa0800010);
#if SHENMUE_IS_S1
    g_aicaDriverWork = (volatile uint32_t *)(*(const uint32_t *)((const uint8_t *)driver + 0xc8) + 0xa0800000);
#endif
    g_aicaCommandWritePointer = (uint32_t *)(0xa0800400);
    g_aicaBankBytesLoaded = 0;
    g_aicaBankUploadState = 0;
    g_aicaCommandBusy = 0;
#if defined(SHENMUE_DC_HOST_AICA)
    return dc_host_aica_start_driver(g_aicaRamSize);
#elif SHENMUE_IS_S1
    for (index = 0; index < 0x400000; index++) {
        if (*(volatile uint32_t *)(0xa080005c))
            goto started;
    }
    return -0x100;
started:
    value = *(volatile uint32_t *)(0xa070289c);
    value &= 0x7f7;
    *(volatile uint32_t *)(0xa070289c) = value;
#else
    while (*(volatile uint32_t *)(0xa080005c) == 0) {
    }
#endif
    return 0;
}

int32_t SOND_UploadBank(const uint32_t *data, int32_t bank) {
    register int32_t attempt;
    register const uint32_t *source;
    register volatile uint32_t *destination;
    uintptr_t address;
    uint32_t size;
    int32_t bankId;
    int32_t result;
    uint32_t shifted;
    if ((result = SOND_CheckBankUpload(data, bank)) != 0)
        return result;
    size = data[2];
    bankId = data[1];
    address = SOND_ReserveBankRegion(bank, bankId, size, &shifted);
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (SOND_ExecuteRawAicaCommand(0x18a0) == 0)
            goto locked;
    }
    return -0x100;
locked:
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (*(volatile uint32_t *)(0xa08000b4))
            goto ready;
    }
    return -0x100;
ready:
    if (shifted) {
        if ((result = SOND_MoveAicaMemory(address, address + size, shifted)) != 0)
            return result;
#if SHENMUE_IS_S1
        for (attempt = 0; attempt < 0x1000000; attempt++) {
            if (!SOND_IsMemoryMovePending())
                goto moved;
        }
        return -0x100;
#else
        while (SOND_IsMemoryMovePending()) {
        }
#endif
    }
#if SHENMUE_IS_S1
moved:
#endif
    source = data;
    destination = (volatile uint32_t *)address;
    for (attempt = 0; attempt < size >> 2; attempt++)
        *destination++ = *source++;
    *(volatile uint32_t *)(0xa08000b0) = 1;
#if defined(SHENMUE_DC_HOST_AICA)
    return FinishHostBankTransfer();
#else
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (*(volatile uint32_t *)(0xa08000b4) == 0)
            goto done;
    }
    return -0x100;
done:
    *(volatile uint32_t *)(0xa08000b0) = 0;
    return 0;
#endif
}

int32_t SOND_BeginBankUpload(const uint32_t *data, int32_t bank, uint32_t wordsPerFrame) {
    uint32_t size;
    int32_t bankId;
    int32_t result;
    uint32_t shifted;
    if ((result = SOND_CheckBankUpload(data, bank)) != 0)
        return result;
    size = data[2];
    bankId = data[1];
    g_aicaUploadDestination = (volatile uint32_t *)SOND_ReserveBankRegion(bank, bankId, size, &shifted);
    g_aicaUploadSource = data;
    g_aicaBankUploadState = 1;
    g_aicaUploadWordsPerFrame = wordsPerFrame;
    g_aicaUploadRemaining = size;
    g_aicaUploadShiftedBytes = shifted;
    return 0;
}

int32_t SOND_BeginStreamUpload(const uint32_t *data, int32_t bank, uint32_t wordsPerFrame) {
    uint32_t size;
    int32_t bankId;
    int32_t result;
    uint32_t shifted;
    if ((result = SOND_CheckBankUpload(data, bank)) != 0)
        return result;
    size = data[2];
    bankId = data[1];
    g_aicaUploadDestination = (volatile uint32_t *)SOND_ReserveBankRegion(bank, bankId, size, &shifted);
    g_aicaBankUploadState = 0x1001;
    g_aicaUploadWordsPerFrame = wordsPerFrame;
    g_aicaUploadRemaining = size;
    g_aicaUploadShiftedBytes = shifted;
    return 0;
}

int32_t SOND_WriteStreamChunk(const uint32_t *data) {
    int32_t word;
    const uint32_t *source;
    if (g_aicaBankUploadState != 0x1004)
        return -1;
    source = data;
    for (word = 0; word < (int32_t)g_aicaUploadWordsPerFrame; word++) {
        *g_aicaUploadDestination++ = *source++;
        if ((g_aicaUploadRemaining -= 4) == 0) {
            *(volatile uint32_t *)(0xa08000b0) = 1;
            g_aicaBankUploadState++;
            return 0;
        }
    }
    return 1;
}

int32_t SOND_PollBankUpload() {
    int32_t word;
    uint32_t mode;
    switch ((uint8_t)g_aicaBankUploadState) {
    case 0:
        return -1;
    case 1:
#if SHENMUE_IS_S1
        for (word = 0; word < 0x400000; word++) {
            if (SOND_ExecuteRawAicaCommand(0x18a0) == 0)
                goto locked;
        }
        return 1;
    locked:
#else
        while (SOND_ExecuteRawAicaCommand(0x18a0) == -1) {
        }
#endif
        g_aicaBankUploadState++;
        return 1;
    case 2:
        if (!*(volatile uint32_t *)(0xa08000b4))
            return 1;
        if (g_aicaUploadShiftedBytes)
            SOND_MoveAicaMemory((uintptr_t)g_aicaUploadDestination, (uintptr_t)g_aicaUploadDestination + g_aicaUploadRemaining,
                                g_aicaUploadShiftedBytes);
        g_aicaBankUploadState++;
        return 1;
    case 3:
        if (SOND_IsMemoryMovePending())
            return 1;
        g_aicaBankUploadState++;
    case 4:
        if ((mode = g_aicaBankUploadState & 0xff00) == 0) {
            for (word = 0; word < (int32_t)g_aicaUploadWordsPerFrame; word++) {
                *g_aicaUploadDestination++ = *g_aicaUploadSource++;
                if ((g_aicaUploadRemaining -= 4) == 0) {
                    *(volatile uint32_t *)(0xa08000b0) = 1;
                    g_aicaBankUploadState++;
                    return 1;
                }
            }
        } else if (mode == 0x100) {
            *(volatile uint32_t *)(0xa08000b0) = 1;
            g_aicaBankUploadState++;
        } else {
            return 0;
        }
        return 1;
    case 5:
#if defined(SHENMUE_DC_HOST_AICA)
        g_aicaBankUploadState = 0;
        return FinishHostBankTransfer();
#else
        if (*(volatile uint32_t *)(0xa08000b4))
            return 1;
        *(volatile uint32_t *)(0xa08000b0) = 0;
        g_aicaBankUploadState = 0;
        return 0;
#endif
    }
}

int32_t SOND_ReleaseBank(int32_t bank) {
    uintptr_t address;
    int32_t attempt;
    uint32_t shifted;
    uint32_t size;
    int32_t result;
    if ((result = SOND_CheckBankRelease(bank)) != 0)
        return result;
    size = g_aicaBankRegions[bank].size;
    address = SOND_ReleaseBankRegion(bank, size, &shifted);
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (SOND_ExecuteRawAicaCommand(0x18a0) == 0)
            goto locked;
    }
    return -0x100;
locked:
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (*(volatile uint32_t *)(0xa08000b4))
            goto ready;
    }
    return -0x100;
ready:
    if (address) {
        if ((result = SOND_MoveAicaMemory(address, address - size, shifted)) != 0)
            return result;
#if SHENMUE_IS_S1
        for (attempt = 0; attempt < 0x1000000; attempt++) {
            if (!SOND_IsMemoryMovePending())
                goto moved;
        }
        return -0x100;
#else
        while (SOND_IsMemoryMovePending()) {
        }
#endif
    }
#if SHENMUE_IS_S1
moved:
#endif
    *(volatile uint32_t *)(0xa08000b0) = 1;
#if defined(SHENMUE_DC_HOST_AICA)
    return FinishHostBankTransfer();
#else
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (*(volatile uint32_t *)(0xa08000b4) == 0)
            goto done;
    }
    return -0x100;
done:
    *(volatile uint32_t *)(0xa08000b0) = 0;
    return 0;
#endif
}

int32_t SOND_BeginBankRelease(int32_t bank) {
    uint32_t size;
    int32_t result;
    uint32_t shifted;
    if ((result = SOND_CheckBankRelease(bank)) != 0)
        return result;
    size = g_aicaBankRegions[bank].size;
    g_aicaUploadDestination = (volatile uint32_t *)SOND_ReleaseBankRegion(bank, size, &shifted);
    g_aicaBankUploadState = 0x101;
    g_aicaUploadRemaining = -size;
    g_aicaUploadShiftedBytes = shifted;
    return 0;
}

int32_t ExecuteAicaCommand(uint16_t bank, uint32_t command, int32_t volume) {
    register uint32_t packed;
    packed = ((bank & 15) << 24) + command;
    if (command & 0xff00) {
        switch (command) {
        case 0x1a0:
        case 0x4a0:
        case 0x9a0:
        case 0xaa0:
        case 0x10a0:
            packed += (volume & 127) << 16;
            break;
        case 0x5a0:
        case 0x6a0:
        case 0x7a0:
        case 0x11a0:
            packed += ((volume + 64) & 127) << 16;
            break;
        case 0x1ba0:
            packed += (volume & 15) << 16;
            break;
#if SHENMUE_IS_S1
        case 0x28a0:
        case 0x29a0:
#endif
        case 0x30a0:
            packed += ((volume - 1) & 15) << 16;
            break;
#if SHENMUE_IS_S1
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

int32_t ExecuteAicaCommand2Ch(uint32_t bank, uint32_t channel, uint32_t command, int32_t volume) {
    register uint32_t packed;
    packed = ((channel - 1) & 15) + ((bank & 15) << 24) + command;
    switch (command) {
    case 0x1b0:
    case 0x2b0:
    case 0x7b0:
    case 0x27b0:
        packed += (volume & 127) << 16;
        break;
    case 0xab0:
    case 0x2ab0:
        packed += ((volume + 64) & 127) << 16;
        break;
    default:
        return -2;
    }
    return SOND_ExecuteRawAicaCommand(packed);
}

int32_t ExecuteEnvironmentAicaCommand(uint32_t bank, uint32_t command, int32_t volume) {
    register uint32_t packed;
    register int32_t result;
    packed = command + ((bank & 15) << 8);
    switch (command) {
    case 0xa5:
        packed = ((bank & 15) << 8) + ((volume & 0x7f00) << 8) + 0x70a5;
        if ((result = SOND_ExecuteRawAicaCommand(packed)) != 0)
            return result;
        packed = (bank & 15) << 8;
        packed += (volume & 127) << 16;
        packed += 0xa5;
        break;
    case 0x10a5:
        packed += (volume & 127) << 16;
        break;
    case 0xa7:
    case 0x10a7:
    case 0x20a5:
    case 0x30a5:
    case 0x40a5:
        packed += ((volume + 64) & 127) << 16;
        break;
    case 0x50a5:
        packed += (volume & 15) << 16;
        break;
    case 0xa6:
        packed += ((volume & 127) << 16) + ((volume & 128) << 5);
        break;
    default:
        return -2;
    }
    return SOND_ExecuteRawAicaCommand(packed);
}

int32_t ExecuteAicaCommandA4(uint32_t bank, uint32_t command, int32_t volume) {
    register uint32_t packed;
    register int32_t result;
    packed = command + ((bank & 15) << 8);
    switch (command) {
    case 0xa4:
        packed = ((volume & 0x7f00) << 8) + 0x70a4;
        if ((result = SOND_ExecuteRawAicaCommand(packed)) != 0)
            return result;
        packed = ((volume & 127) << 16) + 0xa4;
        break;
    case 0x10a4:
        packed += (volume & 15) << 16;
        break;
    case 0x20a4:
        packed += ((volume + 64) & 127) << 16;
        break;
    default:
        return -2;
    }
    return SOND_ExecuteRawAicaCommand(packed);
}

int32_t ExecuteCdAicaCommand(uint32_t command, uint32_t volume) {
    register uint32_t packed;
    register int32_t result;
    packed = command;
    switch (packed) {
    case 0xa3:
        packed += (volume & 15) << 16;
        if ((result = SOND_ExecuteRawAicaCommand(packed)) != 0)
            return result;
        packed += 0x100;
        return SOND_ExecuteRawAicaCommand(packed);
    default:
        return -2;
    }
}

int32_t SOND_ExecuteRawAicaCommand(uint32_t command) {
    int32_t result;
    result = 0;
    if (g_aicaCommandBusy)
        return -3;
    g_aicaCommandBusy = -1;
    if (!(command & 0x80))
        result = -2;
#if defined(SHENMUE_DC_HOST_AICA)
    else
        result = dc_host_aica_dispatch(command);
#else
    else if (*g_aicaCommandWritePointer)
        result = -1;
    else {
        *g_aicaCommandWritePointer++ = command;
        if (g_aicaCommandWritePointer == (uint32_t *)(0xa0800500))
            g_aicaCommandWritePointer = (uint32_t *)(0xa0800400);
    }
#endif
    g_aicaCommandBusy = 0;
    return result;
}

#if SHENMUE_IS_S1
int32_t SOND_QueryBankLevel(uint32_t bank, uint32_t command) {
#if defined(SHENMUE_DC_HOST_AICA)
    return bank >= 8 ? -128 : dc_host_aica_query_bank(bank, command);
#else
    volatile int32_t *level;
    if (bank >= 8)
        return -128;
    level = (volatile int32_t *)(g_aicaDriverWork[0] + 0xa0800000);
    level += bank * 8 + 5;
    switch (command) {
    case 0x4a0:
        return *level & 127;
    case 0x10a0:
        return (*level & 0x7f00) >> 8;
    }
    return -128;
#endif
}

int16_t SOND_QueryChannelLevel(uint32_t bank, uint32_t channel, uint32_t command) {
    volatile int32_t *state;
    int32_t voice;
    int32_t pan;
    int32_t index;
    if (bank >= 8)
        return -128;
    index = channel - 1;
    if (index < 0 || index >= 16)
        return -128;
    state = (volatile int32_t *)(*(volatile uint32_t *)((uintptr_t)g_aicaDriverWork + 4) + 0xa0800000);
    state += bank * 16 + index;
    if ((voice = *state & 255) == 255)
        return -129;
    state = (volatile int32_t *)(*(volatile uint32_t *)((uintptr_t)g_aicaDriverWork + 8) + 0xa0800000);
    state += (voice & 63) * 16;
    switch (command) {
    case 0x1b0:
        return state[5] & 127;
    case 0x2b0:
        return (state[5] & 0x7f00) >> 8;
    case 0x27b0:
        return (state[2] & 0x7f0000) >> 16;
    case 0x2ab0:
        pan = (int8_t)((uint32_t)(state[2] & 0x1f000000) >> 24);
        return kAicaPanTable[pan];
    }
    return -128;
}

int32_t SOND_ConsumeDriverEvent() {
#if defined(SHENMUE_DC_HOST_AICA)
    return dc_host_aica_consume_event();
#else
    int32_t event;
    volatile uint32_t *pointer;
    pointer = g_aicaDriverWork + 4;
    if ((event = *pointer) != 0)
        *pointer = 0;
    return event;
#endif
}

int32_t SOND_QueryBankPlaybackState(int32_t bank) {
#if defined(SHENMUE_DC_HOST_AICA)
    return dc_host_aica_query_playback(bank);
#else
    volatile uint32_t *state;
    int32_t channel;
    uint32_t value;
    int32_t result;
    result = 0;
    state = (volatile uint32_t *)(*(volatile uint32_t *)((uintptr_t)g_aicaDriverWork + 12) + 0xa0800000);
    for (channel = 0; channel < 16; channel++) {
        value = *state & 255;
        if (value & 0x80) {
            if ((int16_t)((*state & 0xff0000) >> 16) == bank) {
                result = 0x100;
                if (value & 1)
                    result = 0x101;
                return result;
            }
        }
        state += 12;
    }
    return result;
#endif
}

#endif

uint32_t SOND_GetDriverStatusEC() {
    return *(volatile uint32_t *)(0xa08000ec);
}

uint32_t SOND_GetDriverStatusE8() {
    return *(volatile uint32_t *)(0xa08000e8);
}

#if SHENMUE_IS_S1
void SOND_DriverNullsub() {
}
#endif

uint32_t SOND_GetFreeBankBytes() {
    return *(volatile uint32_t *)(0xa0800088) - g_aicaBankBytesLoaded;
}

const char *SOND_GetLibraryVersion() {
#if SHENMUE_IS_S1
    return "libsnd0.91a-19990920";
#else
    return "libsnd0.87-19990608";
#endif
}

int32_t SOND_ConfigureStreamSlots(int16_t mono, int16_t stereo, int16_t mode) {
    uint32_t available;
    uint32_t span;
    uint32_t position;
    uintptr_t hardware;
    uint32_t reserved;
    int16_t index;
    int16_t channels;
    if (mode)
        return -2;
    channels = mono + stereo * 2;
    if (channels > 8)
        return -1;
    for (index = 0; index < 8; index++) {
        if (g_aicaStreamSlots[index].state == 1)
            return -3;
    }
    *(volatile uint32_t *)(0xa08000a0) = mono;
    *(volatile uint32_t *)(0xa08000a4) = stereo;
    available = *(volatile uint32_t *)(0xa080008c);
    if (channels) {
        if ((int32_t)(g_aicaStreamBufferBytes = (int32_t)(available - channels * 64) / channels & 0x7fffffe0) > 0x4000)
            g_aicaStreamBufferBytes = 0x4000;
        span = g_aicaStreamBufferBytes + 64;
        if ((reserved = *g_aicaMemoryTable) & 31)
            reserved = (reserved & -32) + 32;
        position = g_aicaRamSize - span - reserved;
        hardware = 0xa0800100;
    } else {
        span = 0;
        g_aicaStreamBufferBytes = 0;
    }
    *(volatile uint32_t *)(0xa08000a8) = span;
    for (index = 0; index < mono; index++) {
        g_aicaStreamSlots[index].state = g_aicaStreamSlots[index].flags = 0;
        g_aicaStreamSlots[index].leftBuffer = position + 0xa0800000;
        *(volatile uint32_t *)(hardware + 12) = position;
        position -= span;
        g_aicaStreamSlots[index].rightBuffer = 0;
        *(volatile uint32_t *)(hardware + 16) = 0;
        g_aicaStreamSlots[index].bufferState = (volatile uint32_t *)(hardware + 20);
        g_aicaStreamSlots[index].playState = (volatile uint32_t *)(hardware + 4);
        hardware += 96;
    }
    for (; index < mono + stereo; index++) {
        g_aicaStreamSlots[index].state = g_aicaStreamSlots[index].flags = 0;
        g_aicaStreamSlots[index].rightBuffer = position + 0xa0800000;
        *(volatile uint32_t *)(hardware + 16) = position;
        position -= span;
        g_aicaStreamSlots[index].leftBuffer = position + 0xa0800000;
        *(volatile uint32_t *)(hardware + 12) = position;
        position -= span;
        g_aicaStreamSlots[index].bufferState = (volatile uint32_t *)(hardware + 20);
        g_aicaStreamSlots[index].playState = (volatile uint32_t *)(hardware + 4);
        hardware += 96;
    }
    for (; index < 8; index++) {
        g_aicaStreamSlots[index].state = -1;
        g_aicaStreamSlots[index].flags = 0;
        g_aicaStreamSlots[index].leftBuffer = g_aicaStreamSlots[index].rightBuffer = 0xffffffff;
    }
    SOND_ExecuteRawAicaCommand(0xa1);
    return 0;
}

#if SHENMUE_IS_S1 || SHENMUE_IS_DEMO
void *nlsndStreamConfigurationGetHeader(const AicaStreamConfiguration *configuration, uint32_t *size) {
    const uint8_t *bytes;
    bytes = (const uint8_t *)configuration;
    *size = bytes[7] << 4;
    return (void *)bytes;
}

void nlsndStreamConfigure(int16_t stream, const AicaStreamConfiguration *configuration) {
    int16_t word;
    int16_t format;
    const uint32_t *source;
    volatile uint32_t *destination;
    if (g_aicaStreamSlots[stream].state != 1)
        return;
    if (g_aicaStreamSlots[stream].flags)
        return;
    source = (const uint32_t *)configuration;
    destination = (volatile uint32_t *)(stream * 0x60 + 0xa0800100) + 8;
    for (word = 0; word < sizeof(AicaStreamConfiguration) / sizeof(uint32_t); word++)
        *destination++ = *source++;
    g_aicaStreamSlots[stream].sampleRate = configuration->sampleRate;
    format = ((const uint8_t *)configuration)[8];
    switch (format) {
    case 0:
        g_aicaStreamSlots[stream].bitsPerSample = 16;
        break;
    case 1:
        g_aicaStreamSlots[stream].bitsPerSample = 8;
        break;
    case 2:
    case 3:
        g_aicaStreamSlots[stream].bitsPerSample = 4;
        break;
    }
    return;
}

void *nlsndStreamGetBuffer(int16_t stream, int16_t channel, uint32_t *bytes) {
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return 0;
    *bytes = g_aicaStreamBufferBytes;
    return (void *)(&g_aicaStreamSlots[(int8_t)stream].leftBuffer)[channel];
}

uint32_t nlsndStreamGetSampleRate(int16_t stream) {
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return 0;
    return g_aicaStreamSlots[(int8_t)stream].sampleRate;
}

int32_t nlsndStreamGetBitsPerSample(int16_t stream) {
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return 0;
    return g_aicaStreamSlots[(int8_t)stream].bitsPerSample;
}

uint32_t nlsndStreamGetPlayPosition(int16_t stream) {
    uint32_t position;
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return 0;
    if (!g_aicaStreamSlots[stream].flags)
        return 0;
    position = *g_aicaStreamSlots[stream].bufferState;
    return position;
}

int32_t nlsndStreamOpen(int16_t channels) {
    int32_t unused;
    int16_t index;
    int16_t found;
    found = 0;
    if (channels == 1) {
        for (index = 0; index < 8; index++) {
            if (g_aicaStreamSlots[index].state == 0 && g_aicaStreamSlots[index].rightBuffer == 0) {
                found = 1;
                break;
            }
        }
        if (!found)
            return -1;
    } else if (channels == 2) {
        for (index = 0; index < 8; index++) {
            if (g_aicaStreamSlots[index].state == 0 && g_aicaStreamSlots[index].rightBuffer != 0) {
                found = 1;
                break;
            }
        }
        if (!found)
            return -1;
    } else {
        return -1;
    }
    g_aicaStreamSlots[index].state = 1;
    return index;
}

void nlsndStreamClose(int16_t stream) {
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return;
    if (g_aicaStreamSlots[stream].flags)
        return;
    g_aicaStreamSlots[stream].state = 0;
    return;
}

void nlsndStreamPlay(int16_t stream) {
    uint32_t command;
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return;
    if (g_aicaStreamSlots[stream].flags)
        return;
    command = (stream << 12) + 0x1a1;
    SOND_ExecuteRawAicaCommand(command);
    g_aicaStreamSlots[stream].flags = 1;
    return;
}

void nlsndStreamStop(int16_t stream) {
    register uintptr_t primary;
    register uintptr_t secondary;
    register uint32_t value;
    register uint32_t secondaryValue;
#if SHENMUE_IS_S1
    uint32_t command;
    uint32_t attempt;
    volatile uint32_t *configuration;
    volatile uint32_t *state;
    if (g_aicaStreamSlots[stream].state != 1)
        return;
#else
    uint32_t command;
    volatile uint32_t *configuration;
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return;
#endif
    if (!g_aicaStreamSlots[stream].flags)
        return;
    configuration = (volatile uint32_t *)(stream * 0x60 + 0xa0800128);
    command = (stream << 12) + 0x2a1;
#if SHENMUE_IS_S1
    state = g_aicaStreamSlots[stream].playState;
    for (attempt = 0; attempt < 0x40000; attempt++) {
        if (*state)
            goto primaryReady;
    }
    goto send;
primaryReady:
    primary = *state;
    primary |= 0xa0000000;
    value = *(volatile uint32_t *)primary;
    value &= 0x7ff;
    *(volatile uint32_t *)primary = value;
    if ((*configuration & 0x300) == 0x100) {
        state = g_aicaStreamSlots[stream].playState + 1;
        for (attempt = 0; attempt < 0x40000; attempt++) {
            if (*state)
                goto secondaryReady;
        }
        goto send;
    secondaryReady:
        secondary = *state;
        secondary |= 0xa0000000;
        secondaryValue = *(volatile uint32_t *)secondary;
        secondaryValue &= 0x7ff;
        *(volatile uint32_t *)secondary = secondaryValue;
    }
#else
    while ((primary = *g_aicaStreamSlots[stream].playState) == 0) {
    }
    primary |= 0xa0000000;
    value = *(volatile uint32_t *)primary;
    value &= 0x7ff;
    *(volatile uint32_t *)primary = value;
    if ((*configuration & 0x300) == 0x100) {
        while ((secondary = *(volatile uint32_t *)((uintptr_t)g_aicaStreamSlots[stream].playState + 4)) == 0) {
        }
        secondary |= 0xa0000000;
        secondaryValue = *(volatile uint32_t *)secondary;
        secondaryValue &= 0x7ff;
        *(volatile uint32_t *)secondary = secondaryValue;
    }
#endif

    value |= 0x8000;
    *(volatile uint32_t *)primary = value;
#if SHENMUE_IS_S1
send:
#endif
    SOND_ExecuteRawAicaCommand(command);
    g_aicaStreamSlots[stream].flags = 0;
    return;
}

void nlsndStreamControlNoOpA(int16_t unused) {
    return;
}

void nlsndStreamControlNoOpB(int16_t unused) {
    return;
}

void nlsndStreamConfigurationInit(AicaStreamConfiguration *configuration) {
    uint8_t *destination;
    const uint8_t *source;
    int32_t byte;
    source = (const uint8_t *)&kAicaStreamDefaultConfiguration;
    destination = (uint8_t *)configuration;
    for (byte = 0; byte < 64; byte++)
        *destination++ = *source++;
    return;
}

void nlsndStreamConfigurationSetPitch(AicaStreamConfiguration *configuration, int16_t octave, uint16_t pitch) {
    AicaStreamConfiguration *target;
    target = configuration;
    target->pitch = (octave << 11) | pitch;
    return;
}

void nlsndStreamConfigurationSetChannels(AicaStreamConfiguration *configuration, int16_t channels) {
    uint8_t *code;
    code = (uint8_t *)configuration + 9;
    switch (channels) {
    case 1:
        *code = *code & 0x80;
        break;
    case 2:
        *code = (*code & 0x80) | 1;
        break;
    case 4:
        *code = (*code & 0x80) | 2;
        break;
    }
    return;
}

void nlsndStreamConfigurationSetVolume(AicaStreamConfiguration *configuration, int16_t channel, int16_t volume) {
    uint8_t *target;
    target = (uint8_t *)configuration;
    *(target + channel * 4 + 49) = volume;
    return;
}

void nlsndStreamConfigurationSetPan(AicaStreamConfiguration *configuration, int16_t channel, int16_t pan) {
    uint8_t *target;
    target = (uint8_t *)configuration;
    *(target + channel * 4 + 50) = pan;
    return;
}

void nlsndStreamConfigurationSetBitsPerSample(AicaStreamConfiguration *configuration, int16_t bits) {
    AicaStreamConfiguration *target;
    target = configuration;
    switch (bits) {
    case 4:
        target->format = 3;
        break;
    case 8:
        target->format = 1;
        break;
    case 16:
        target->format = 0;
        break;
    }
    return;
}

void nlsndStreamConfigurationSetEffects(AicaStreamConfiguration *configuration, int16_t level, int16_t send) {
    uint8_t *effects;
    int32_t index;
    uint32_t value;
    effects = (uint8_t *)configuration + 51;
    value = (level << 4) | send;
    for (index = 0; index < 4; index++) {
        *effects = value;
        effects += 4;
    }
    return;
}

void nlsndStreamConfigurationSetDirectLevel(AicaStreamConfiguration *configuration, int16_t level) {
    uint8_t *direct;
    int32_t index;
    direct = (uint8_t *)configuration + 48;
    for (index = 0; index < 4; index++) {
        *direct = level;
        direct += 4;
    }
    return;
}

int32_t nlsndStreamConfigurationGet(const AicaStreamConfiguration *configuration, AicaStreamConfigurationProperty property, int16_t channel) {
    register uint32_t bytes;
    register int32_t channels;
    register int32_t bits;
    bytes = configuration->dataBytes;
    switch (((const int8_t *)configuration)[9] & 3) {
    case 0:
        channels = 1;
        break;
    case 1:
        channels = 2;
        break;
    case 2:
        channels = 4;
        break;
    }
    switch (((const int8_t *)configuration)[8]) {
    case 0:
        bits = 16;
        break;
    case 1:
        bits = 8;
        break;
    case 2:
    case 3:
        bits = 4;
        break;
    }
    switch (property) {
    case AicaStreamConfigurationProperty_SampleRate:
        return *(const uint16_t *)((const uint8_t *)configuration + 42);
    case AicaStreamConfigurationProperty_BitsPerSample:
        return bits;
    case AicaStreamConfigurationProperty_SampleCount:
        return (int32_t)(bytes << 3) / bits / channels;
    case AicaStreamConfigurationProperty_DataBytes:
        return bytes;
    case AicaStreamConfigurationProperty_Channels:
        return channels;
    case AicaStreamConfigurationProperty_Volume:
        return *((const uint8_t *)configuration + channel * 4 + 49);
    case AicaStreamConfigurationProperty_Pan:
        return *((const uint8_t *)configuration + channel * 4 + 50);
    case AicaStreamConfigurationProperty_EffectSend:
        return *((const uint8_t *)configuration + 51) & 15;
    case AicaStreamConfigurationProperty_EffectLevel:
        return (*((const uint8_t *)configuration + 51) & 0xf0) >> 4;
    case AicaStreamConfigurationProperty_Unknown9:
        if (*((const int8_t *)configuration + 31))
            return 0;
        bytes = *(const uint16_t *)((const uint8_t *)configuration + 22) >> 6;
        if (!bytes)
            return 1;
        return bytes;
    case AicaStreamConfigurationProperty_Unknown10:
        return *((const uint8_t *)configuration + 30);
    default:
        return -1;
    }
}

void nlsndStreamSetVolume(int16_t stream, int16_t channel, int16_t volume) {
    register uint32_t command;
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return;
    command = (stream << 12) | (volume << 16) | 0xa2;
    command += channel << 11;
    SOND_ExecuteRawAicaCommand(command);
    return;
}

void nlsndStreamSetParameter0C(int16_t stream, int16_t value) {
    register uint32_t command;
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return;
    command = ((value + 64) << 16) | (stream << 12) | 0xca1;
    SOND_ExecuteRawAicaCommand(command);
    return;
}

void nlsndStreamSetPan(int16_t stream, int16_t channel, int16_t pan) {
    register uint32_t command;
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return;
    command = (stream << 12) | (pan << 16) | 0x1a2;
    command += channel << 11;
    SOND_ExecuteRawAicaCommand(command);
    return;
}

void nlsndStreamSetParameter08(int16_t stream, int16_t value) {
    register uint32_t command;
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return;
    command = ((value + 64) << 16) | (stream << 12) | 0x8a1;
    SOND_ExecuteRawAicaCommand(command);
    return;
}

void nlsndStreamSetParameter09(int16_t stream, int16_t value) {
    register uint32_t command;
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return;
    command = ((value + 64) << 16) | (stream << 12) | 0x9a1;
    SOND_ExecuteRawAicaCommand(command);
    return;
}

void nlsndStreamSetEffectsControl(int16_t stream, int16_t octave, int16_t pitch) {
    register uint32_t pitchCommand;
    register uint32_t octaveCommand;
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return;
    pitchCommand = (stream << 12) | (pitch << 16) | 0x2a2;
    SOND_ExecuteRawAicaCommand(pitchCommand);
    octaveCommand = (stream << 12) | (octave << 16) | 0x3a2;
    SOND_ExecuteRawAicaCommand(octaveCommand);
    if (g_aicaStreamSlots[stream].rightBuffer) {
        pitchCommand += 0x800;
        SOND_ExecuteRawAicaCommand(pitchCommand);
        octaveCommand += 0x800;
        SOND_ExecuteRawAicaCommand(octaveCommand);
    }
    return;
}

void nlsndStreamSetDirectControl(int16_t stream, int16_t first, int16_t second) {
    register uint32_t command;
    if (g_aicaStreamSlots[(int8_t)stream].state != 1)
        return;
    command = (stream << 12) | (first << 16) | 0xaa1;
    SOND_ExecuteRawAicaCommand(command);
    command = (stream << 12) | (second << 16) | 0xba1;
    SOND_ExecuteRawAicaCommand(command);
    return;
}

#if SHENMUE_IS_DEMO
void NLSND_NoOp_0() {
}
#endif

#if SHENMUE_IS_DEMO
void NLSND_NoOp_1() {
}
#endif

#if SHENMUE_IS_DEMO
void NLSND_NoOp_2() {
}
#endif

#if SHENMUE_IS_DEMO
void NLSND_NoOp_3() {
}
#endif

#if SHENMUE_IS_DEMO
void NLSND_NoOp_4() {
}
#endif

#if SHENMUE_IS_DEMO
void NLSND_NoOp_5() {
}
#endif

#if SHENMUE_IS_DEMO
void NLSND_NoOp_6() {
}
#endif

#if SHENMUE_IS_DEMO
void NLSND_NoOp_7() {
}
#endif
#endif

uint32_t ReadAicaWord(const volatile uint32_t *source) {
    return *source;
}

void WriteAicaWord(uint32_t value, volatile uint32_t *destination) {
    *destination = value;
}
#endif

#endif
