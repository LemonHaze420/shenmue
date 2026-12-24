#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "sh4_interrupt.h"

extern void kmyPurgeCache(KMDWORD address);
extern int kmiDMAtoTARequest(KMDWORD, KMDWORD *, KMDWORD, KMDWORD, KMDWORD **);
extern int kmiWaitForFinishDMA(KMDWORD);

// @verified - d
int kmiWriteRegister(KMDWORD address, KMDWORD value) {
    *(volatile KMDWORD *)(address + 0xa05f8000) = value;
    return 1;
}

// @verified - d
void kmiPurgeMemory(KMDWORD address, KMDWORD size) {
    KMDWORD line;
    for (line = address; line <= address + size; line += 32) kmyPurgeCache(line);
}

// @verified - d
KMDWORD kmiReadRegister(KMDWORD address) {
    return *(volatile KMDWORD *)(address + 0xa05f8000);
}

// @verified - d
int kmiCopyToPVRMemory(KMDWORD destination, const void *source, KMDWORD size) {
    kmiMemCopy4((void *)(destination + 0xa5000000), source, size);
    return 1;
}

// @verified - d
int kmiCopyFromPVRMemory(void *destination, KMDWORD source, KMDWORD size) {
    kmiMemCopy4(destination, (const void *)(source + 0xa5000000), size);
    return 1;
}

// @verified - d
KMSTATUS kmiCopyToFrameBuffer(void *destination, const void *source, KMDWORD size) {
    KMDWORD mask = (readStatusRegister() & 0xf0) >> 4;
    KMDWORD *request;
    KMDWORD aligned, rest;
    if (((KMDWORD)destination & 31) == 0 && ((KMDWORD)source & 31) == 0 && mask == 0) {
        kmiPurgeMemory((KMDWORD)source, size);
        aligned = size & ~31;
        if (aligned) {
            while (kmiDMAtoTARequest((KMDWORD)destination + 0x11000000, (KMDWORD *)source, aligned, 24, &request) == 256) {
            }
            kmiDeviceExtension.x430 = *request;
        } else {
            kmiDeviceExtension.x430 = 0;
        }
        rest = size & 31;
        if (rest) {
            destination = (KMBYTE *)destination + aligned;
            source = (const KMBYTE *)source + aligned;
            kmiMemCopy4((void *)((KMDWORD)destination + 0xa4000000), source, rest);
        }
        if (kmiDeviceExtension.x434 == 1) kmiWaitForFinishDMA(kmiDeviceExtension.x430);
    } else {
        kmiMemCopy4((void *)((KMDWORD)destination + 0xa4000000), source, size);
    }
    return 1;
}

// @verified - d
KMSTATUS kmiCopyFromFrameBuffer(void *destination, const void *source, KMDWORD size) {
    kmiMemCopy4(destination, (const void *)((KMDWORD)source + 0xa4000000), size);
    kmiPurgeMemory((KMDWORD)destination, size);
    return 1;
}

// @verified - d
void kmiWriteRegisters(KMDWORD count, const KMDWORD *table) {
    KMDWORD i;
    for (i = 0; i < count; ++i) kmiWriteRegister(table[i * 2], table[i * 2 + 1]);
}

// @verified - d
int kmiCopyTextureToTexture(void) {
    return 1;
}

#endif
