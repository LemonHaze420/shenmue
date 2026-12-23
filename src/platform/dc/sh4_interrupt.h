#ifndef SHENMUE_DC_SH4_INTERRUPT_H
#define SHENMUE_DC_SH4_INTERRUPT_H

#include <sg_xpt.h>

static __inline__ Uint32 readStatusRegister(void) {
    Uint32 sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return sr;
}

static __inline__ Uint32 interruptMask(void) {
    Uint32 sr;
    __asm__ volatile("stc sr,%0\n\tand #240,%0" : "=z"(sr));
    return sr >> 4;
}

static __inline__ void writeStatusRegister(Uint32 sr) {
    __asm__ volatile("ldc %0,sr" : : "r"(sr));
}

#endif
