#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "sh4_interrupt.h"

#define DMAC_SAR2 (*(volatile KMDWORD *)0xffa00020)
#define DMAC_DAR2 (*(volatile KMDWORD *)0xffa00024)
#define DMAC_DMATCR2 (*(volatile KMDWORD *)0xffa00028)
#define DMAC_CHCR2 (*(volatile KMDWORD *)0xffa0002c)
#define DMAC_DMAOR (*(volatile KMDWORD *)0xffa00040)
#define CCN_QACR0 (*(volatile KMDWORD *)0xff000038)
#define CCN_QACR1 (*(volatile KMDWORD *)0xff00003c)
#define SB_C2DSTAT (*(volatile KMDWORD *)0xa05f6800)
#define SB_C2DLEN (*(volatile KMDWORD *)0xa05f6804)
#define SB_C2DST (*(volatile KMDWORD *)0xa05f6808)
#define SB_LMMODE0 (*(volatile KMDWORD *)0xa05f6884)
#define PVR_SOFTRESET (*(volatile KMDWORD *)0xa05f8008)

#define DMA_BANKS 2
#define DMA_ENTRIES 8

typedef struct {
    KMDWORD serial;
    KMDWORD source;
    KMDWORD reserved8;
    KMDWORD destination;
    KMDWORD reserved10;
    KMDWORD size;
    KMDWORD flags;
    KMDWORD reserved1c;
} KMDMAREQUEST;

static KMDMAREQUEST kmiDMAQueue[DMA_BANKS][DMA_ENTRIES];
static KMDWORD kmiDMAQueueWrite[DMA_BANKS];
static KMDWORD kmiDMASerial;
static KMDWORD kmiDMAQueueRead[DMA_BANKS];
static KMDWORD kmiDMAActiveIndex;
static KMDWORD kmiDMAActiveBank;

#define SET_INTERRUPT_MASK(mask) writeStatusRegister((readStatusRegister() & ~0xf0) | ((mask) << 4))
#define START_REQUEST(bank, index, length) \
    { \
        KMDWORD control; \
        kmiDMAQueue[bank][index].flags = (kmiDMAQueue[bank][index].flags & ~3) | 2; \
        DMAC_SAR2 = kmiDMAQueue[bank][index].source; \
        DMAC_DAR2 = (kmiDMAQueue[bank][index].destination + 0xf0000000) * 2; \
        DMAC_DMATCR2 = (length) >> 5; \
        control = 0x241; \
        if ((kmiDMAQueue[bank][index].flags & 4) == 0) control |= 0x80; \
        if (kmiDMAQueue[bank][index].flags & 16) control |= 0x1000; \
        DMAC_CHCR2 = control; \
        SB_C2DSTAT = kmiDMAQueue[bank][index].destination; \
        SB_C2DLEN = kmiDMAQueue[bank][index].size; \
        SB_C2DST = 1; \
        kmiDMAActiveIndex = index; \
        kmiDMAActiveBank = bank; \
        kmiDMAQueueRead[bank] = (kmiDMAQueueRead[bank] + 1) & 7; \
    }

// @verified - d
void kmiInitializeDMA(void) {
    volatile KMDWORD *control = &DMAC_CHCR2;
    KMDWORD i;
    DMAC_SAR2 = 0;
    DMAC_DAR2 = 0;
    DMAC_DMATCR2 = 0;
    *control = 0x12c0;
    DMAC_DMAOR = 0x8201;
    SB_LMMODE0 = 0;
    CCN_QACR0 = 16;
    CCN_QACR1 = 16;
    kmiDMAQueueWrite[0] = 0;
    kmiDMAQueueWrite[1] = 0;
    kmiDMAQueueRead[0] = 0;
    kmiDMAQueueRead[1] = 0;
    kmiDMASerial = 0;
    kmiDMAActiveIndex = 7;
    kmiDMAActiveBank = 1;
    for (i = 0; i < DMA_ENTRIES; ++i) {
        kmiDMAQueue[0][i].flags = 0;
        kmiDMAQueue[1][i].flags = 8;
    }
}

// @verified - d
int kmiDMAHazardReset(void) {
    KMDWORD i;
    SB_C2DST = 0;
    PVR_SOFTRESET = 1;
    PVR_SOFTRESET = 0;
    while (SB_C2DST) {
    }
    i = DMAC_CHCR2;
    DMAC_CHCR2 = i & ~1;
    PVR_SOFTRESET = 1;
    PVR_SOFTRESET = 0;
    kmiDMAQueueWrite[0] = 0;
    kmiDMAQueueWrite[1] = 0;
    kmiDMAQueueRead[0] = 0;
    kmiDMAQueueRead[1] = 0;
    kmiDMASerial = 0;
    kmiDMAActiveIndex = 7;
    kmiDMAActiveBank = 7;
    for (i = 0; i < DMA_ENTRIES; ++i) {
        kmiDMAQueue[0][i].flags = 0;
        kmiDMAQueue[1][i].flags = 8;
    }
    return 0;
}

// @verified - d
int kmiDMAtoTARequest(KMDWORD destination, KMDWORD address, KMDWORD size, KMDWORD flags, KMDWORD **request) {
    KMDWORD mask = interruptMask();
    KMDWORD bank, index, source;
    KMDWORD status;
    int result;
    status = readStatusRegister();
    status &= ~0xf0;
    status |= 14 << 4;
    writeStatusRegister(status);
    if (size == 0) {
        SET_INTERRUPT_MASK(mask);
        return 0x103;
    }
    source = address;
    result = 0x100;
    bank = (flags & 8) >> 3;
    index = kmiDMAQueueWrite[bank];
    status = kmiDMAQueue[bank][index].flags & 3;
    if (status == 0) {
        if (source & 31) source = (source + 31) & ~31;
        if (size & 31) size = (size + 31) & ~31;
        kmiDMAQueue[bank][index].serial = kmiDMASerial;
        kmiDMAQueue[bank][index].source = source;
        kmiDMAQueue[bank][index].destination = destination;
        kmiDMAQueue[bank][index].size = size;
        kmiDMAQueue[bank][index].flags = flags;
        kmiDMAQueue[bank][index].flags |= 1;
        *request = &kmiDMAQueue[bank][index].serial;
        kmiDMAQueueWrite[bank] = (kmiDMAQueueWrite[bank] + 1) & 7;
        ++kmiDMASerial;
        result = 0;
    }
    if (result == 0x100) {
        SET_INTERRUPT_MASK(mask);
        return result;
    }
    if ((kmiDMAQueue[kmiDMAActiveBank][kmiDMAActiveIndex].flags & 3) == 0 && (kmiDMAQueue[bank][index].flags & 3) == 1) START_REQUEST(bank, index, size);
    SET_INTERRUPT_MASK(mask);
    return result;
}

// @verified - d
int kmiExecuteDMAChain(void) {
    KMDWORD bank, index;
    int started;
    kmiDMAQueue[kmiDMAActiveBank][kmiDMAActiveIndex].flags &= ~3;
    started = 0;
    for (bank = 0; bank < DMA_BANKS; ++bank) {
        index = kmiDMAQueueRead[bank];
        if ((kmiDMAQueue[bank][index].flags & 3) == 1) {
            START_REQUEST(bank, index, kmiDMAQueue[bank][index].size);
            started = 1;
            break;
        }
    }
    return started;
}

// @verified - d
int kmiQueryFinishDMA(KMDWORD serial) {
    KMDWORD bank, index;
    for (bank = 0; bank < DMA_BANKS; ++bank) {
        for (index = 0; index < DMA_ENTRIES; ++index) {
            if (kmiDMAQueue[bank][index].serial == serial && (kmiDMAQueue[bank][index].flags & 3)) return 0;
        }
    }
    return 1;
}

// @verified - d
int kmiWaitForFinishDMA(KMDWORD serial) {
    while (kmiQueryFinishDMA(serial) != 1) {
    }
    return 1;
}

// @verified - d
int kmiCh2DMAtoTA(KMDWORD source, KMDWORD size) {
    size = (size + 31) & ~31;
    DMAC_SAR2 = source;
    DMAC_DAR2 = 0;
    DMAC_DMATCR2 = size >> 5;
    DMAC_CHCR2 = 0x12c1;
    if (size) {
        SB_C2DSTAT = 0x10000000;
        SB_C2DLEN = size;
        SB_C2DST = 1;
        return 1;
    }
    return 0;
}

#endif
