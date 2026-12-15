#include "shenmue.h"
#include "s2/aica_driver_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

AicaBankRegion g_aicaBankRegions[8];
AicaStreamSlot g_aicaStreamSlots[8];
long g_aicaStreamBufferBytes;
static volatile long g_aicaCommandBusy = 0;
static volatile unsigned long *volatile g_aicaCommandWritePointer = 0;
static volatile unsigned long *g_aicaDriverWork = 0;
static unsigned long g_aicaBankDataBegin = 0;
static volatile unsigned long *g_aicaMemoryTable = 0;
static unsigned long g_aicaRamSize = 0;
static unsigned long g_aicaBankBytesLoaded = 0;
static unsigned long g_aicaDriverVersion = 0;
static AicaBankUploadWork bankUploadWork = {0};
static AicaBankUploadWork *g_aicaUploadWork = 0;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
long g_aicaRawCommandResult;
#endif
static const signed char g_aicaPanTable[32] = {0,  4,  8,   12,  16,  20,  24,  28,  32,  36,  40,  44,  48,  52,  56,  60,
                                               0, -4, -8, -12, -16, -20, -24, -28, -32, -36, -40, -44, -48, -52, -56, -60};
static const unsigned long g_aicaEmptyBank[25] = {0x4b505444, 0xffff, 0x64, 0, 0xffff00, 0x15500, 0x200000, 0, 0x60};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static const char *g_libsndVersion = "\nlibsnd Ver.1.05a Build:Feb 22 2001 16:57:35\n";
#else
static const char *g_libsndVersion = "\nlibsnd Ver.1.05e Build:Jul  2 2001 10:45:20\n";
#endif

long WriteAicaWord(unsigned long value, volatile unsigned long *destination) {
    syG2Write(&value, (void *)destination, 4, 1, 0, 0);
    return 0;
}

long ReadAicaWord(volatile unsigned long *source) {
    long value;
    syG2Read((const void *)source, &value, 4, 1, 0, 0);
    return value;
}

long SOND_WaitBankUploadCommand(void) {
    long attempt;
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (SOND_ExecuteRawAicaCommand(0x18a0) == 0)
            return 0;
    }
    return -0x100;
}

long SOND_WaitBankUploadBusy(void) {
    long attempt;
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (ReadAicaWord((volatile unsigned long *)0xa08000b4) != 0)
            return 0;
    }
    return -0x100;
}

long SOND_WaitMemoryMove(void) {
    long attempt;
    for (attempt = 0; attempt < 0x1000000; attempt++) {
        if (SOND_IsMemoryMovePending() == 0)
            return 0;
    }
    return -0x100;
}

long SOND_FinishBankUpload(void) {
    long attempt;
    WriteAicaWord(1, (volatile unsigned long *)0xa08000b0);
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (ReadAicaWord((volatile unsigned long *)0xa08000b4) == 0)
            goto finished;
    }
    return -0x100;
finished:
    WriteAicaWord(0, (volatile unsigned long *)0xa08000b0);
    return 0;
}

long SOND_MoveAicaMemory(unsigned long source, unsigned long destination, unsigned long size) {
    long attempt;
    WriteAicaWord(source - 0xa0800000, (volatile unsigned long *)0xa0800090);
    WriteAicaWord(destination - 0xa0800000, (volatile unsigned long *)0xa0800094);
    WriteAicaWord(size, (volatile unsigned long *)0xa0800098);
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (ReadAicaWord((volatile unsigned long *)0xa0800098) != 0)
            goto accepted;
    }
    return -0x100;
accepted:
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (SOND_ExecuteRawAicaCommand(0x2000a0) == 0)
            goto issued;
    }
    return -0x100;
issued:
    return 0;
}

long SOND_IsMemoryMovePending(void) {
    if (ReadAicaWord((volatile unsigned long *)0xa0800098) != 0)
        return 1;
    return 0;
}

long SOND_CheckBankUpload(const unsigned long *data, long bank, unsigned long reservedBytes) {
    long available;
    long size;
    long index;
    const char *magic;
    const char *signature;
    if (bank < 0 || bank > 7)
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
    available = ReadAicaWord((volatile unsigned long *)0xa0800088);
    if (reservedBytes != 0) {
        if (reservedBytes & 3)
            return -6;
        if ((long)reservedBytes < size)
            return -6;
        size = reservedBytes;
    }
    if ((long)(g_aicaBankBytesLoaded + size) > available)
        return -4;
    if (g_aicaUploadWork->state != 0)
        return -5;
    return 0;
}

long SOND_CheckBankReplacement(const unsigned long *data, long bank) {
    long size;
    long index;
    const char *magic;
    const char *signature;
    if (bank < 0 || bank > 7)
        return -1;
    magic = (const char *)data;
    signature = "DTPK";
    for (index = 0; index < 4; index++) {
        if (*magic++ != *signature++)
            return -2;
    }
    if (g_aicaBankRegions[bank].bankId == -1)
        return -3;
    size = data[2];
    if ((long)g_aicaBankRegions[bank].size < size)
        return -4;
    if (g_aicaUploadWork->state != 0)
        return -5;
    return 0;
}

unsigned long SOND_ReserveBankRegion(long bank, long bankId, unsigned long size, unsigned long *movedBytes) {
    unsigned long shifted;
    long index;
    unsigned long address;
    g_aicaBankBytesLoaded += size;
    g_aicaBankRegions[bank].size = size;
    g_aicaBankRegions[bank].bankId = bankId;
    WriteAicaWord(bankId, (volatile unsigned long *)0xa0800060 + bank);
    shifted = 0;
    address = 0;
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

long SOND_CheckBankRelease(long bank) {
    if (bank < 0 || bank > 7)
        return -1;
    if (g_aicaBankRegions[bank].bankId == -1)
        return -2;
    if (g_aicaUploadWork->state != 0)
        return -3;
    return 0;
}

unsigned long SOND_ReleaseBankRegion(long bank, unsigned long size, unsigned long *movedBytes) {
    unsigned long shifted;
    long index;
    unsigned long address;
    g_aicaBankBytesLoaded -= size;
    g_aicaBankRegions[bank].bankId = -1;
    WriteAicaWord(0xffffffff, (volatile unsigned long *)0xa0800060 + bank);
    shifted = 0;
    address = 0;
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

long SOND_InitializeAicaDriver(const unsigned long *driver, unsigned long mode) {
    long index;
    unsigned long value;
    volatile unsigned long *bankIds;
    g_aicaDriverVersion = ReadAicaWord((volatile unsigned long *)(driver + 0xc4 / 4));
    if (g_aicaDriverVersion < 0x6f4)
        return -1;
    if (mode == 0)
        g_aicaRamSize = 0x200000;
    else if (mode == 0x200)
        g_aicaRamSize = 0x800000;
    else
        return -2;
    value = ReadAicaWord((volatile unsigned long *)0xa0702c00);
    value = (value & 0xfffe) | 1;
    WriteAicaWord(value, (volatile unsigned long *)0xa0702c00);
    WriteAicaWord(mode, (volatile unsigned long *)0xa0702800);
    value = ReadAicaWord((volatile unsigned long *)0xa0702c00);
    value = (value & 0xfffe) | 1;
    WriteAicaWord(value, (volatile unsigned long *)0xa0702c00);
    value = ReadAicaWord((volatile unsigned long *)(driver + 0x54 / 4));
    syG2Write(driver, (void *)0xa0800000, 4, value >> 2, 1, 1);
    WriteAicaWord(mode, (volatile unsigned long *)0xa0800050);
    bankIds = (volatile unsigned long *)0xa0800060;
    for (index = 0; index < 8; index++) {
        WriteAicaWord(0xffffffff, bankIds);
        bankIds++;
    }
    value = ReadAicaWord((volatile unsigned long *)0xa0702c00);
    value &= 0xfffe;
    WriteAicaWord(value, (volatile unsigned long *)0xa0702c00);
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
    g_aicaBankDataBegin = driver[0x84 / 4] + 0xa0800000;
    g_aicaMemoryTable = (volatile unsigned long *)(driver[0x80 / 4] + 0xa0800010);
    g_aicaDriverWork = (volatile unsigned long *)(driver[0xc8 / 4] + 0xa0800000);
    g_aicaCommandWritePointer = (volatile unsigned long *)0xa0800400;
    g_aicaBankBytesLoaded = 0;
    g_aicaCommandBusy = 0;
    g_aicaUploadWork = &bankUploadWork;
    g_aicaUploadWork->state = 0;
    for (index = 0; index < 0x400000; index++) {
        if (ReadAicaWord((volatile unsigned long *)0xa080005c) != 0)
            goto started;
    }
    return -0x100;
started:
    value = ReadAicaWord((volatile unsigned long *)0xa070289c);
    value &= 0x7f7;
    WriteAicaWord(value, (volatile unsigned long *)0xa070289c);
    if (nlsndDmaInitialize() != 0)
        return -0x80;
    return 0;
}

long SOND_FinishAicaDriver(void) {
    nlsndExecuteAicaCommand(0, 0x100a0, 0);
    nlsndExecuteAicaCommand(0, 0x400a0, 0);
    if (nlsndDmaFinish() != 0)
        return -0x80;
    return 0;
}

long SOND_UploadBank(const unsigned long *data, long bank) {
    unsigned long destination;
    unsigned long size;
    long bankId;
    long result;
    unsigned long shifted;
    result = SOND_CheckBankUpload(data, bank, 0);
    if (result != 0)
        return result;
    size = data[2];
    bankId = data[1];
    destination = SOND_ReserveBankRegion(bank, bankId, size, &shifted);
    result = SOND_WaitBankUploadCommand();
    if (result != 0)
        return result;
    result = SOND_WaitBankUploadBusy();
    if (result != 0)
        return result;
    if (shifted != 0) {
        result = SOND_MoveAicaMemory(destination, destination + size, shifted);
        if (result != 0)
            return result;
        result = SOND_WaitMemoryMove();
        if (result != 0)
            return result;
    }
    syG2Write(data, (void *)destination, 4, size >> 2, 1, 1);
    result = SOND_FinishBankUpload();
    if (result != 0)
        return result;
    return 0;
}

long SOND_UploadReservedBank(const unsigned long *data, long bank, unsigned long reservedBytes) {
    unsigned long destination;
    unsigned long size;
    long bankId;
    long result;
    unsigned long shifted;
    if (reservedBytes == 0)
        return -6;
    result = SOND_CheckBankUpload(data, bank, reservedBytes);
    if (result != 0)
        return result;
    size = data[2];
    bankId = data[1];
    destination = SOND_ReserveBankRegion(bank, bankId, reservedBytes, &shifted);
    result = SOND_WaitBankUploadCommand();
    if (result != 0)
        return result;
    result = SOND_WaitBankUploadBusy();
    if (result != 0)
        return result;
    if (shifted != 0) {
        result = SOND_MoveAicaMemory(destination, destination + reservedBytes, shifted);
        if (result != 0)
            return result;
        result = SOND_WaitMemoryMove();
        if (result != 0)
            return result;
    }
    syG2Write(data, (void *)destination, 4, size >> 2, 1, 1);
    WriteAicaWord(reservedBytes, (volatile unsigned long *)(destination + 8));
    result = SOND_FinishBankUpload();
    if (result != 0)
        return result;
    return 0;
}

long SOND_ReplaceBank(const unsigned long *data, long bank) {
    long result;
    long attempt;
    unsigned long size;
    unsigned long bankId;
    result = SOND_CheckBankReplacement(data, bank);
    if (result != 0)
        return result;
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (nlsndExecuteAicaCommand((unsigned short)bank, 0x1100a0, 0) == 0)
            goto issued;
    }
    return -0x100;
issued:
    size = data[2];
    bankId = data[1];
    if (g_aicaBankRegions[bank].bankId == bankId)
        bankId |= 0x80000000;
    g_aicaBankRegions[bank].bankId = bankId;
    WriteAicaWord(bankId, (volatile unsigned long *)0xa0800060 + bank);
    result = SOND_WaitBankUploadCommand();
    if (result != 0)
        return result;
    result = SOND_WaitBankUploadBusy();
    if (result != 0)
        return result;
    syG2Write(data, (void *)g_aicaBankRegions[bank].address, 4, size >> 2, 1, 1);
    WriteAicaWord(g_aicaBankRegions[bank].size, (volatile unsigned long *)(g_aicaBankRegions[bank].address + 8));
    result = SOND_FinishBankUpload();
    if (result != 0)
        return result;
    return 0;
}

long SOND_BeginBankUpload(const unsigned long *data, long bank, unsigned long wordsPerFrame) {
    unsigned long bytes;
    long bankId;
    long result;
    unsigned long shifted;
    result = SOND_CheckBankUpload(data, bank, 0);
    if (result != 0)
        return result;
    bytes = data[2];
    bankId = data[1];
    g_aicaUploadWork->destination = g_aicaUploadWork->beginAddress = SOND_ReserveBankRegion(bank, bankId, bytes, &shifted);
    g_aicaUploadWork->source = data;
    g_aicaUploadWork->state = 1;
    g_aicaUploadWork->wordsPerFrame = wordsPerFrame;
    g_aicaUploadWork->allocationBytes = g_aicaUploadWork->remainingBytes = bytes;
    g_aicaUploadWork->shiftedBytes = shifted;
    return 0;
}

long SOND_BeginReservedBankUpload(const unsigned long *data, long bank, unsigned long wordsPerFrame, unsigned long reservedBytes) {
    long bankId;
    long result;
    unsigned long shifted;
    if (reservedBytes == 0)
        return -6;
    result = SOND_CheckBankUpload(data, bank, reservedBytes);
    if (result != 0)
        return result;
    bankId = data[1];
    g_aicaUploadWork->destination = g_aicaUploadWork->beginAddress = SOND_ReserveBankRegion(bank, bankId, reservedBytes, &shifted);
    g_aicaUploadWork->source = data;
    g_aicaUploadWork->state = 0x8001;
    g_aicaUploadWork->wordsPerFrame = wordsPerFrame;
    g_aicaUploadWork->allocationBytes = reservedBytes;
    g_aicaUploadWork->remainingBytes = data[2];
    g_aicaUploadWork->shiftedBytes = shifted;
    return 0;
}

long SOND_BeginBankReplacement(const unsigned long *data, long bank, unsigned long wordsPerFrame) {
    long attempt;
    unsigned long bankId;
    long result;
    result = SOND_CheckBankReplacement(data, bank);
    if (result != 0)
        return result;
    for (attempt = 0; attempt < 0x400000; attempt++) {
        if (nlsndExecuteAicaCommand((unsigned short)bank, 0x1100a0, 0) == 0)
            goto issued;
    }
    return -0x100;
issued:
    bankId = data[1];
    if (g_aicaBankRegions[bank].bankId == bankId)
        bankId |= 0x80000000;
    g_aicaBankRegions[bank].bankId = bankId;
    WriteAicaWord(bankId, (volatile unsigned long *)0xa0800060 + bank);
    g_aicaUploadWork->destination = g_aicaUploadWork->beginAddress = g_aicaBankRegions[bank].address;
    g_aicaUploadWork->source = data;
    g_aicaUploadWork->state = 0x8001;
    g_aicaUploadWork->wordsPerFrame = wordsPerFrame;
    g_aicaUploadWork->allocationBytes = g_aicaBankRegions[bank].size;
    g_aicaUploadWork->remainingBytes = data[2];
    g_aicaUploadWork->shiftedBytes = 0;
    return 0;
}

long SOND_BeginStreamUpload(const unsigned long *data, long bank, unsigned long wordsPerFrame) {
    long result;
    result = SOND_BeginBankUpload(data, bank, wordsPerFrame);
    if (result != 0)
        return result;
    g_aicaUploadWork->state = 0x1001;
    return 0;
}

long SOND_BeginReservedStreamUpload(const unsigned long *data, long bank, unsigned long wordsPerFrame, unsigned long reservedBytes) {
    long result;
    result = SOND_BeginReservedBankUpload(data, bank, wordsPerFrame, reservedBytes);
    if (result != 0)
        return result;
    g_aicaUploadWork->state = 0x9001;
    return 0;
}

long SOND_BeginStreamReplacement(const unsigned long *data, long bank, unsigned long wordsPerFrame) {
    long result;
    result = SOND_BeginBankReplacement(data, bank, wordsPerFrame);
    if (result != 0)
        return result;
    g_aicaUploadWork->state = 0x9001;
    return 0;
}

long SOND_WriteStreamChunk(const unsigned long *data) {
    unsigned long words;
    if ((g_aicaUploadWork->state & 0x10ff) != 0x1004)
        return -1;
    if ((long)g_aicaUploadWork->remainingBytes < (long)(g_aicaUploadWork->wordsPerFrame * 4))
        words = g_aicaUploadWork->remainingBytes >> 2;
    else
        words = g_aicaUploadWork->wordsPerFrame;
    syG2Write(data, (void *)g_aicaUploadWork->destination, 4, words, 1, 1);
    if ((g_aicaUploadWork->remainingBytes -= words * 4) == 0) {
        if (g_aicaUploadWork->state & 0x8000)
            WriteAicaWord(g_aicaUploadWork->allocationBytes, (volatile unsigned long *)(g_aicaUploadWork->beginAddress + 8));
        WriteAicaWord(1, (volatile unsigned long *)0xa08000b0);
        g_aicaUploadWork->state++;
        return 0;
    }
    g_aicaUploadWork->destination += words * 4;
    return 1;
}

unsigned long SOND_GetStreamDestination(void) {
    if ((g_aicaUploadWork->state & 0x10ff) != 0x1004)
        return 0;
    return g_aicaUploadWork->destination;
}

long SOND_GetStreamRemainingBytes(void) {
    if ((g_aicaUploadWork->state & 0x10ff) != 0x1004)
        return -1;
    return g_aicaUploadWork->remainingBytes;
}

long SOND_FinishStreamUpload(void) {
    if ((g_aicaUploadWork->state & 0x10ff) != 0x1004)
        return -1;
    if (g_aicaUploadWork->state & 0x8000)
        WriteAicaWord(g_aicaUploadWork->allocationBytes, (volatile unsigned long *)(g_aicaUploadWork->beginAddress + 8));
    WriteAicaWord(1, (volatile unsigned long *)0xa08000b0);
    g_aicaUploadWork->state++;
    return 0;
}

long SOND_SetUploadWords(unsigned long wordsPerFrame) {
    if (wordsPerFrame == 0)
        return -1;
    g_aicaUploadWork->wordsPerFrame = wordsPerFrame;
    return 0;
}

long SOND_PollBankUpload(void) {
    unsigned long mode;
    unsigned long words;
    switch (g_aicaUploadWork->state & 0xff) {
    case 0:
        return -1;
    case 1:
        if (SOND_WaitBankUploadCommand() != 0)
            return 1;
        g_aicaUploadWork->state++;
        return 1;
    case 2:
        if (ReadAicaWord((volatile unsigned long *)0xa08000b4) == 0)
            return 1;
        if (g_aicaUploadWork->shiftedBytes != 0)
            SOND_MoveAicaMemory(g_aicaUploadWork->destination, g_aicaUploadWork->destination + g_aicaUploadWork->allocationBytes,
                                g_aicaUploadWork->shiftedBytes);
        g_aicaUploadWork->state++;
        return 1;
    case 3:
        if (SOND_IsMemoryMovePending() != 0)
            return 1;
        g_aicaUploadWork->state++;
    case 4:
        mode = g_aicaUploadWork->state & 0x7f00;
        if (mode == 0) {
            if ((long)g_aicaUploadWork->remainingBytes < (long)(g_aicaUploadWork->wordsPerFrame * 4))
                words = g_aicaUploadWork->remainingBytes >> 2;
            else
                words = g_aicaUploadWork->wordsPerFrame;
            syG2Write(g_aicaUploadWork->source, (void *)g_aicaUploadWork->destination, 4, words, 1, 1);
            if ((g_aicaUploadWork->remainingBytes -= words * 4) == 0) {
                if (g_aicaUploadWork->state & 0x8000)
                    WriteAicaWord(g_aicaUploadWork->allocationBytes, (volatile unsigned long *)(g_aicaUploadWork->beginAddress + 8));
                WriteAicaWord(1, (volatile unsigned long *)0xa08000b0);
                g_aicaUploadWork->state++;
                return 1;
            }
            g_aicaUploadWork->destination += words * 4;
            g_aicaUploadWork->source = (const unsigned long *)((const char *)g_aicaUploadWork->source + words * 4);
        } else if (mode == 0x100) {
            WriteAicaWord(1, (volatile unsigned long *)0xa08000b0);
            g_aicaUploadWork->state++;
        } else
            return 0;
        return 1;
    case 5:
        if (ReadAicaWord((volatile unsigned long *)0xa08000b4) != 0)
            return 1;
        WriteAicaWord(0, (volatile unsigned long *)0xa08000b0);
        g_aicaUploadWork->state = 0;
        return 0;
    default:
        return -1;
    }
}

long SOND_ClearStreamBank(void) {
    unsigned long mode;
    if (g_aicaUploadWork->state == 0)
        return -1;
    switch (g_aicaUploadWork->state & 0xff) {
    case 4:
        mode = g_aicaUploadWork->state & 0x7f00;
        if (mode == 0x100)
            return -1;
        else {
            syG2Write(g_aicaEmptyBank, (void *)g_aicaUploadWork->beginAddress, 4, 25, 1, 1);
            WriteAicaWord(g_aicaUploadWork->allocationBytes, (volatile unsigned long *)(g_aicaUploadWork->beginAddress + 8));
            WriteAicaWord(1, (volatile unsigned long *)0xa08000b0);
            g_aicaUploadWork->state++;
            return 0;
        }
    }
    return 1;
}

long SOND_ReleaseBank(long bank) {
    unsigned long source;
    unsigned long shifted;
    unsigned long bytes;
    long result;
    result = SOND_CheckBankRelease(bank);
    if (result != 0)
        return result;
    bytes = g_aicaBankRegions[bank].size;
    source = SOND_ReleaseBankRegion(bank, bytes, &shifted);
    result = SOND_WaitBankUploadCommand();
    if (result != 0)
        return result;
    result = SOND_WaitBankUploadBusy();
    if (result != 0)
        return result;
    if (source != 0) {
        result = SOND_MoveAicaMemory(source, source - bytes, shifted);
        if (result != 0)
            return result;
        result = SOND_WaitMemoryMove();
        if (result != 0)
            return result;
    }
    result = SOND_FinishBankUpload();
    if (result != 0)
        return result;
    return 0;
}

long SOND_BeginBankRelease(long bank) {
    unsigned long bytes;
    long result;
    unsigned long shifted;
    result = SOND_CheckBankRelease(bank);
    if (result != 0)
        return result;
    bytes = g_aicaBankRegions[bank].size;
    g_aicaUploadWork->destination = SOND_ReleaseBankRegion(bank, bytes, &shifted);
    g_aicaUploadWork->state = 0x101;
    g_aicaUploadWork->allocationBytes = -bytes;
    g_aicaUploadWork->shiftedBytes = shifted;
    return 0;
}

const unsigned long *SOND_GetEmptyBank(void) {
    return g_aicaEmptyBank;
}

long nlsndExecuteAicaCommand(unsigned short bank, unsigned long command, long volume) {
    register unsigned long packed = (bank & 15) << 24;
    packed += command;
    if (command & 0xff00) {
        switch (command) {
        case 0x1a0:
        case 0x4a0:
        case 0x9a0:
        case 0xaa0:
        case 0x10a0:
        case 0x19a0:
        case 0x1ca0:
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
        case 0x28a0:
        case 0x29a0:
        case 0x30a0:
            packed += ((volume - 1) & 15) << 16;
            break;
        case 0x2a0:
        case 0x3a0:
            break;
        default:
            return -2;
        }
    }
    return SOND_ExecuteRawAicaCommand(packed);
}

long nlsndExecuteAicaCommand2Ch(unsigned long bank, unsigned long channel, unsigned long command, long volume) {
    register unsigned long packed = ((bank & 15) << 24) + ((channel - 1) & 15) + command;
    switch (command) {
    case 0x1b0:
    case 0x2b0:
    case 0x7b0:
    case 0x27b0:
    case 0x40b0:
    case 0x41b0:
        packed += (volume & 127) << 16;
        break;
    case 0xab0:
    case 0x2ab0:
        packed += ((volume + 64) & 127) << 16;
        break;
    case 0xcb0:
    case 0xdb0:
    case 0x2cb0:
    case 0x2db0:
        packed += (volume & 15) << 16;
        break;
    case 0x78b0:
    case 0x7bb0:
        break;
    default:
        return -2;
    }
    return SOND_ExecuteRawAicaCommand(packed);
}

long nlsndExecuteEnvironmentAicaCommand(unsigned long bank, long command, long volume) {
    register unsigned long packed = ((bank & 15) << 8) + command;
    register long result;
    switch (command) {
    case 0xa5:
        packed = ((bank & 15) << 8) + 0x70a5 + ((volume & 0x7f00) << 8);
        if ((result = SOND_ExecuteRawAicaCommand(packed)) != 0)
            return result;
        packed = ((bank & 15) << 8) + 0xa5 + ((volume & 127) << 16);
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
        packed += ((volume & 127) << 16) + ((volume & 0x80) << 5);
        break;
    default:
        return -2;
    }
    return SOND_ExecuteRawAicaCommand(packed);
}

long nlsndExecuteMasterAicaCommand(unsigned long bank, long command, long volume) {
    register unsigned long packed = command + ((bank & 15) << 8);
    register long result;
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

long ExecuteCdAicaCommand(unsigned long command, unsigned long volume) {
    register unsigned long packed = command;
    register long result;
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

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
long SOND_ExecuteRawAicaCommand(unsigned long command) {
#else
long SOND_ExecuteRawAicaCommand(unsigned long command) {
    register long result = 0;
    char mask;
    mask = get_imask();
    set_imask(14);
    result = SOND_IssueRawAicaCommand(command);
    g_aicaRawCommandResult = result;
    set_imask(mask);
    return result;
}

long SOND_IssueRawAicaCommand(unsigned long command) {
#endif
    register long result = 0;
    if (g_aicaCommandBusy != 0)
        return -3;
    g_aicaCommandBusy = -1;
    if ((command & 0x80) == 0) {
        result = -2;
        goto finished;
    }
    if (ReadAicaWord(g_aicaCommandWritePointer) != 0) {
        result = -1;
        goto finished;
    }
    WriteAicaWord(command, g_aicaCommandWritePointer);
    g_aicaCommandWritePointer++;
    if (g_aicaCommandWritePointer == (volatile unsigned long *)0xa0800500)
        g_aicaCommandWritePointer = (volatile unsigned long *)0xa0800400;
finished:
    g_aicaCommandBusy = 0;
    return result;
}

long SOND_QueryBankLevel(unsigned long bank, long command) {
    unsigned long address;
    if (bank > 7)
        return -128;
    address = ReadAicaWord(g_aicaDriverWork) + 0xa0800000;
    address = (unsigned long)(bank * 32 + 20 + (char *)address);
    switch (command) {
    case 0x4a0:
        return ReadAicaWord((volatile unsigned long *)address) & 127;
    case 0x10a0:
        return (ReadAicaWord((volatile unsigned long *)address) & 0x7f00) >> 8;
    default:
        return -128;
    }
}

long SOND_QueryChannelLevel(unsigned long bank, long channel, long command) {
    unsigned long address;
    unsigned long status;
    long pan;
    long index;
    if (bank > 7)
        return -128;
    index = channel - 1;
    if (index < 0 || index > 15)
        return -128;
    address = ReadAicaWord(g_aicaDriverWork + 1) + 0xa0800000;
    address = (bank * 16 + index) * 4 + address;
    if ((status = (unsigned char)ReadAicaWord((volatile unsigned long *)address)) == 0xff)
        return -0x81;
    address = ReadAicaWord(g_aicaDriverWork + 2) + 0xa0800000;
    address += (status & 63) * 64;
    switch (command) {
    case 0x1b0:
        return ReadAicaWord((volatile unsigned long *)(address + 20)) & 127;
    case 0x2b0:
        return (ReadAicaWord((volatile unsigned long *)(address + 20)) & 0x7f00) >> 8;
    case 0x27b0:
        return (ReadAicaWord((volatile unsigned long *)(address + 8)) & 0x7f0000) >> 16;
    case 0x2ab0:
        pan = (ReadAicaWord((volatile unsigned long *)(address + 8)) & 0x1f000000) >> 24;
        return g_aicaPanTable[pan];
    default:
        return -128;
    }
}

long SOND_ConsumeDriverEvent(void) {
    long event;
    volatile unsigned long *address;
    address = g_aicaDriverWork + 4;
    event = ReadAicaWord(address);
    if (event != 0)
        WriteAicaWord(0, address);
    return event;
}

long SOND_QueryBankPlaybackState(long bank) {
    unsigned long address;
    long channel;
    unsigned long status;
    long result;
    result = 0;
    address = ReadAicaWord(g_aicaDriverWork + 3) + 0xa0800000;
    for (channel = 0; channel < 16; channel++) {
        status = (unsigned char)ReadAicaWord((volatile unsigned long *)address);
        if ((status & 0x80) && ((unsigned long)(ReadAicaWord((volatile unsigned long *)address) & 0xff0000) >> 16) == bank) {
            result = 0x100;
            if (status & 1)
                result = 0x101;
            return result;
        }
        address += 48;
    }
    return result;
}

long SOND_ReadDriverWordEC(void) {
    return ReadAicaWord((volatile unsigned long *)0xa08000ec);
}

long SOND_ReadDriverWordE8(void) {
    return ReadAicaWord((volatile unsigned long *)0xa08000e8);
}

long SOND_GetFreeBankBytes(void) {
    return ReadAicaWord((volatile unsigned long *)0xa0800088) - g_aicaBankBytesLoaded;
}

const char *nlsndGetVersionString(void) {
    return g_libsndVersion;
}

long SOND_ConfigureStreamSlots(short mono, short stereo, short mode) {
    unsigned long available;
    unsigned long span;
    unsigned long position;
    unsigned long hardware;
    unsigned long reserved;
    short index;
    short channels;
    if (mode != 0)
        return -2;
    if ((channels = mono + stereo * 2) > 8)
        return -1;
    for (index = 0; index < 8; index++) {
        if (g_aicaStreamSlots[index].state == 1)
            return -3;
    }
    WriteAicaWord(mono, (volatile unsigned long *)0xa08000a0);
    WriteAicaWord(stereo, (volatile unsigned long *)0xa08000a4);
    available = ReadAicaWord((volatile unsigned long *)0xa080008c);
    if (channels != 0) {
        if ((g_aicaStreamBufferBytes = ((long)(available - channels * 64) / channels) & 0x7fffffe0) > 0x4000)
            g_aicaStreamBufferBytes = 0x4000;
        span = g_aicaStreamBufferBytes + 64;
        if ((reserved = ReadAicaWord(g_aicaMemoryTable)) & 31)
            reserved = (reserved & ~31) + 32;
        position = g_aicaRamSize - reserved - span;
        hardware = 0xa0800100;
    } else
        g_aicaStreamBufferBytes = span = 0;
    WriteAicaWord(span, (volatile unsigned long *)0xa08000a8);
    for (index = 0; index < mono; index++) {
        g_aicaStreamSlots[index].state = g_aicaStreamSlots[index].flags = 0;
        g_aicaStreamSlots[index].hardware = hardware;
        g_aicaStreamSlots[index].leftBuffer = position + 0xa0800000;
        WriteAicaWord(position, (volatile unsigned long *)(hardware + 12));
        position -= span;
        g_aicaStreamSlots[index].rightBuffer = 0;
        WriteAicaWord(0, (volatile unsigned long *)(hardware + 16));
        g_aicaStreamSlots[index].bufferState = hardware + 20;
        g_aicaStreamSlots[index].playState = hardware + 4;
        hardware += 96;
    }
    for (; index < mono + stereo; index++) {
        g_aicaStreamSlots[index].state = g_aicaStreamSlots[index].flags = 0;
        g_aicaStreamSlots[index].hardware = hardware;
        g_aicaStreamSlots[index].rightBuffer = position + 0xa0800000;
        WriteAicaWord(position, (volatile unsigned long *)(hardware + 16));
        position -= span;
        g_aicaStreamSlots[index].leftBuffer = position + 0xa0800000;
        WriteAicaWord(position, (volatile unsigned long *)(hardware + 12));
        position -= span;
        g_aicaStreamSlots[index].bufferState = hardware + 20;
        g_aicaStreamSlots[index].playState = hardware + 4;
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

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void set_imask(register int mask) {
    int sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    sr = (sr & ~0xf0) | ((mask & 15) << 4);
    __asm__ volatile("ldc %0,sr" : : "r"(sr));
}

unsigned int get_imask(void) {
    unsigned int sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return (sr & 0xf0) >> 4;
}
#endif

#endif
