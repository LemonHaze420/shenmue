#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define SYMMU_MMUCR (*(volatile unsigned long *)0xff000010)
#define SYMMU_UTLB_ADDRESS(entry) (*(volatile unsigned long *)(0xf6000000 + (entry) * 256))
#define SYMMU_UTLB_DATA(entry) (*(volatile unsigned long *)(0xf7000000 + (entry) * 256))
#define SYMMU_ADDRESS(entry) (*(volatile unsigned long *)(0xf6000000 + ((entry) << 8)))
#define SYMMU_DATA(entry) (*(volatile unsigned long *)(0xf7000000 + ((entry) << 8)))
#define SYMMU_UTLB_TAG(entry) (*(unsigned long *)(0xf6000000 + ((entry) << 8)))
#define SYMMU_UTLB_COUNT 64
#define SYMMU_VALID 0x100
#define SYMMU_NONE 0xff

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *const sygMmuBuild = "\nsyMmu Ver 1.50 Build:Oct 21 2000 19:30:32\n";
#else
const char *const sygMmuBuild = "\nsyMmu Ver 1.50 Build:Feb 20 2001 11:44:32\n";
#endif
const unsigned short sygMmuVer = 0x0501;

void syMmuInit(void) {
    SYMMU_MMUCR = 0x40005;
}

// @verified - d
long syMmuAddEntry(unsigned long ppn, unsigned long vpn, char size) {
    unsigned long entry;
    unsigned long mask;
    unsigned long sz;
    unsigned long data;
    entry = (SYMMU_MMUCR >> 18) & 0x3f;
    for (; entry < SYMMU_UTLB_COUNT; entry++) {
        if (!(SYMMU_UTLB_TAG(entry) & SYMMU_VALID))
            break;
    }
    if (entry == SYMMU_UTLB_COUNT) {
        return SYMMU_NONE;
    }
    vpn = (vpn & 0xfffffc00) | SYMMU_VALID;
    switch (size) {
    case 1:
        sz = 0x00;
        mask = 0x1ffffc00;
        break;
    case 2:
        sz = 0x10;
        mask = 0x1ffff000;
        break;
    case 3:
        sz = 0x80;
        mask = 0x1fff0000;
        break;
    case 4:
        sz = 0x90;
        mask = 0x1ff00000;
        break;
    }
    data = (ppn & mask) | sz | 0x13e;
    SYMMU_UTLB_ADDRESS(entry) = vpn;
    SYMMU_UTLB_DATA(entry) = data;
    return entry;
}

void syMmuDeleteEntry(unsigned long entry) {
    if (entry < SYMMU_UTLB_COUNT) {
        SYMMU_ADDRESS(entry) &= ~SYMMU_VALID;
        SYMMU_UTLB_DATA(entry) = 0;
    }
}

void syMmuCacheCtrl(unsigned long entry, char mode) {
    if (entry < SYMMU_UTLB_COUNT) {
        SYMMU_DATA(entry) = (SYMMU_DATA(entry) & ~9) | mode;
    }
}

#endif
