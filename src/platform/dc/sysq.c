#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define SYSQ_MMUCR (*(volatile unsigned long *)0xff000010)
#define SYSQ_ENTRY_COUNT(table) (sizeof(table) / sizeof((table)[0]))

unsigned long syMmuAddEntry(unsigned long vpn, unsigned long ppn, long size);
void syMmuDeleteEntry(unsigned long entry);

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *const sygSqBuild = "\nsySq Ver 1.50 Build:Oct 21 2000 19:30:36\n";
#else
const char *const sygSqBuild = "\nsySq Ver 1.50 Build:Feb 20 2001 11:44:34\n";
#endif
const unsigned char sygSqVer[2] = {1, 5};
unsigned long sygSqMmuWorkRAMEntry[16];
unsigned long sygSqMmuTAFIFO_POLYEntry[8];
unsigned long sygSqMmuTAFIFO_YUVEntry[1];

void sySqInit(void) {
    unsigned long vpn;
    unsigned long ppn;
    unsigned long offset;
    unsigned long i;
    if (SYSQ_MMUCR & 1) {
        vpn = 0x0c000000;
        ppn = 0xe0000000;
        for (offset = 0, i = 0; vpn + offset <= 0x0cffffff; offset += 0x100000, i++) {
            sygSqMmuWorkRAMEntry[i] = syMmuAddEntry(vpn + offset, ppn + offset, 4);
        }
        vpn = 0x10000000;
        ppn = 0xe1000000;
        for (offset = 0, i = 0; vpn + offset <= 0x107fffff; offset += 0x100000, i++) {
            sygSqMmuTAFIFO_POLYEntry[i] = syMmuAddEntry(vpn + offset, ppn + offset, 4);
        }
        sygSqMmuTAFIFO_YUVEntry[0] = syMmuAddEntry(0x10800000, 0xe1800000, 4);
    }
}

void sySqFinish(void) {
    unsigned long i;
    for (i = 0; i < SYSQ_ENTRY_COUNT(sygSqMmuWorkRAMEntry); i++) {
        syMmuDeleteEntry(sygSqMmuWorkRAMEntry[i]);
    }
    for (i = 0; i < SYSQ_ENTRY_COUNT(sygSqMmuTAFIFO_POLYEntry); i++) {
        syMmuDeleteEntry(sygSqMmuTAFIFO_POLYEntry[i]);
    }
    for (i = 0; i < SYSQ_ENTRY_COUNT(sygSqMmuTAFIFO_YUVEntry); i++) {
        syMmuDeleteEntry(sygSqMmuTAFIFO_YUVEntry[i]);
    }
}

unsigned long sySqStart(unsigned long addr) {
    if (((addr >> 24) & 0x1f) <= 12) {
        addr = ((addr << 8) >> 8) | 0xe0000000;
    } else {
        addr = ((addr << 8) >> 8) | 0xe1000000;
    }
    return addr;
}

unsigned long sySqEnd(unsigned long addr) {
    if (addr < 0xe1000000) {
        addr = ((addr << 8) >> 8) | 0x8c000000;
    } else {
        addr = ((addr << 8) >> 8) | 0x10000000;
    }
    return addr;
}

#endif
