#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define TEXTURE_8MB 0x800000
#define TEXTURE_16MB 0x1000000

extern KMDWORD kmiFBUnifiedBank;
extern KMINT32 kmiFBMemorySize;
extern KMINT32 kmiFBFirstBankBase;
extern KMINT32 kmiFBBankSize;
extern KMINT32 kmiFBSecondBankBase;
extern KMINT32 kmiFBSecondBankSize;
extern KMINT32 kmiGetProfileInt(const char *section, const char *key, KMINT32 defaultValue);
extern KMSTATUS kmiFBreset(void);
extern KMFBBLOCK *kmiFBGetBlock(void);
extern KMSTATUS kmiFBCompact(KMFBBLOCK **freeHead, KMFBBLOCK **freeTail, KMFBBLOCK **usedHead, KMFBBLOCK **usedTail);

// @verified - d
KMSTATUS kmiFBinit(void) {
    KMFBBLOCK *block;
    if (kmiFBUnifiedBank == 1) {
        if (kmiGetProfileInt("HARDWARE", "EnableTexture16MB", 0) == 1) {
            kmiDeviceExtension.x18 = TEXTURE_16MB;
            kmiFBMemorySize = TEXTURE_16MB;
            kmiFBFirstBankBase = 0;
            kmiFBBankSize = TEXTURE_16MB;
            kmiFBSecondBankBase = TEXTURE_16MB;
            kmiFBSecondBankSize = 0;
            kmiWriteRegister(228, 0);
        } else {
            kmiDeviceExtension.x18 = TEXTURE_8MB;
            kmiFBMemorySize = TEXTURE_8MB;
            kmiFBFirstBankBase = 0;
            kmiFBBankSize = TEXTURE_8MB;
            kmiFBSecondBankBase = TEXTURE_8MB;
            kmiFBSecondBankSize = 0;
            kmiWriteRegister(228, 0);
        }
        kmiFBreset();
        kmiFBBank[0].freeSize = kmiFBBankSize;
        kmiFBBank[1].freeSize = kmiFBSecondBankSize;
        block = kmiFBGetBlock();
        if (block == 0) return 3;
        block->address = kmiFBFirstBankBase;
        block->size = kmiFBBankSize;
        block->next = kmiFBBank[0].free.head;
        kmiFBBank[0].free.head = block;
        block->previous = kmiFBBank[0].free.tail;
        kmiFBBank[0].free.tail = block;
        return 0;
    }
    if (kmiGetProfileInt("HARDWARE", "EnableTexture16MB", 0) == 1) {
        kmiDeviceExtension.x18 = TEXTURE_16MB;
        kmiFBMemorySize = TEXTURE_16MB / 2;
        kmiFBFirstBankBase = 0;
        kmiFBBankSize = TEXTURE_16MB / 2;
        kmiFBSecondBankBase = TEXTURE_16MB / 2;
        kmiFBSecondBankSize = TEXTURE_16MB / 2;
        kmiWriteRegister(228, 0);
    } else {
        kmiDeviceExtension.x18 = TEXTURE_8MB;
        kmiFBMemorySize = TEXTURE_8MB / 2;
        kmiFBFirstBankBase = 0;
        kmiFBBankSize = TEXTURE_8MB / 2;
        kmiFBSecondBankBase = TEXTURE_8MB / 2;
        kmiFBSecondBankSize = TEXTURE_8MB / 2;
        kmiWriteRegister(228, 0);
    }
    kmiFBreset();
    kmiFBBank[0].freeSize = kmiFBBankSize;
    kmiFBBank[1].freeSize = kmiFBSecondBankSize;
    block = kmiFBGetBlock();
    if (block == 0) return 3;
    block->address = kmiFBFirstBankBase;
    block->size = kmiFBBankSize;
    block->next = kmiFBBank[0].free.head;
    kmiFBBank[0].free.head = block;
    block->previous = kmiFBBank[0].free.tail;
    kmiFBBank[0].free.tail = block;
    block = kmiFBGetBlock();
    if (block == 0) return 3;
    block->address = kmiFBSecondBankBase;
    block->size = kmiFBSecondBankSize;
    block->next = kmiFBBank[1].free.head;
    kmiFBBank[1].free.head = block;
    block->previous = kmiFBBank[1].free.tail;
    kmiFBBank[1].free.tail = block;
    return 0;
}

// @verified - d
KMSTATUS kmiFBGarbageCollect(void) {
    KMSTATUS status = kmiFBCompact(&kmiFBBank[0].free.head, &kmiFBBank[0].free.tail, &kmiFBBank[0].used.head, &kmiFBBank[0].used.tail);
    if (status == 0) status = kmiFBCompact(&kmiFBBank[1].free.head, &kmiFBBank[1].free.tail, &kmiFBBank[1].used.head, &kmiFBBank[1].used.tail);
    return status;
}

#endif
