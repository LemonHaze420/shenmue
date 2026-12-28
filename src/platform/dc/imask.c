#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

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
