#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
KMINT32 kmiFBfindFreeOffset(KMINT32 size) {
    KMFBBLOCK *block;
    KMINT32 address, last;
    if (size & 31) size = size - (size % 32 - 32);
    for (block = kmiFBBank[0].free.head; block; block = block->next) {
        if (block->size >= size) {
            last = block->size - size + block->address;
            for (address = block->address; address <= last; address += 32) {
                if (kmiFBCheckFreeRange(1, address + kmiFBBankSize, size) == 0) return address;
            }
        }
    }
    return -1;
}

// @verified - d
KMDWORD kmiConvertAddress64To32(KMDWORD address) {
    KMDWORD converted = ((address & ~7) >> 1) + (address & 3);
    if (address & 4) converted += 0x400000;
    if (address > 0x7fffff) converted += 0x400000;
    return converted;
}

// @verified - d
KMDWORD kmiConvertAddress32To64(KMDWORD address) {
    KMDWORD bank = 0;
    if (address <= 0x7fffff) {
        if (address > 0x3fffff) {
            bank = 4;
            address -= 0x400000;
        }
        return (address & ~3) * 2 + (address & 3) + bank;
    }
    if (address > 0xbfffff) {
        bank = 4;
        address -= 0x400000;
    }
    return (address & ~3) * 2 + (address & 3) + bank - 0x800000;
}

#endif
