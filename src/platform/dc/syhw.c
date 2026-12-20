#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define SYHW_INTC_ICR (*(volatile unsigned short *)0xffd00000)
#define SYHW_INTC_IPRA (*(volatile unsigned short *)0xffd00004)
#define SYHW_INTC_IPRB (*(volatile unsigned short *)0xffd00008)
#define SYHW_INTC_IPRC (*(volatile unsigned short *)0xffd0000c)
#define SYHW_SCIF_SCFCR2 (*(volatile unsigned short *)0xffe80020)
#define SYHW_CCR (*(volatile unsigned long *)0xff00001c)
#define SYHW_OC_ADDRESS_ARRAY 0xf4000000

typedef struct {
    unsigned long addr;
    unsigned long value;
} SYHWREG;

void syIntInit(long mode, long stack);
void sySqInit(void);
void sySqFinish(void);
void syCacheInit_P2_(long form);
void syTmrInit(void);
void syChainInit(void);
void syG2SysInit(void *work);
void syExtChkInit(void);
void syExtChkExit(void);
void syHwCacheFinish(void);

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char sygHwBuild[] = "\nsyHw Ver 1.08am_am2c Build:Oct 21 2000 19:30:48\n";
#else
const char sygHwBuild[] = "\nsyHw Ver 1.08am_am2c Build:Feb 20 2001 11:44:43\n";
#endif
const long sygCacheForm = 0x105;
const SYHWREG sygHwRegs[] = {
    {0xa05f6800, 0x11ff0000}, {0xa05f6804, 0x00000020}, {0xa05f6810, 0x0cff0000}, {0xa05f6814, 0x0cff0000}, {0xa05f6818, 0x00000000},
    {0xa05f681c, 0x00000000}, {0xa05f6840, 0x00000000}, {0xa05f6844, 0x00000000}, {0xa05f6848, 0x00000000}, {0xa05f684c, 0x00000000},
    {0xa05f6884, 0x00000000}, {0xa05f6888, 0x00000000}, {0xa05f68a0, 0x80000000}, {0xa05f68a4, 0x00000000}, {0xa05f68ac, 0x00000000},
    {0xa05f6910, 0x00000000}, {0xa05f6914, 0x00000000}, {0xa05f6918, 0x00000000}, {0xa05f6920, 0x00000000}, {0xa05f6924, 0x00000000},
    {0xa05f6928, 0x00000000}, {0xa05f6930, 0x00000000}, {0xa05f6934, 0x00000000}, {0xa05f6938, 0x00000000}, {0xa05f6940, 0x00000000},
    {0xa05f6944, 0x00000000}, {0xa05f6950, 0x00000000}, {0xa05f6954, 0x00000000}, {0xa05f6c04, 0x0cff0000}, {0xa05f6c10, 0x00000000},
    {0xa05f6c14, 0x00000000}, {0xa05f6c80, 0xc3500000}, {0xa05f6c8c, 0x61557f00}, {0xa05f6ce8, 0x00000001}, {0xa05f7800, 0x009f0000},
    {0xa05f7804, 0x0cff0000}, {0xa05f7808, 0x00000020}, {0xa05f780c, 0x00000000}, {0xa05f7810, 0x00000005}, {0xa05f7814, 0x00000000},
    {0xa05f781c, 0x00000000}, {0xa05f7820, 0x009f0000}, {0xa05f7824, 0x0cff0000}, {0xa05f7828, 0x00000020}, {0xa05f782c, 0x00000000},
    {0xa05f7830, 0x00000005}, {0xa05f7834, 0x00000000}, {0xa05f783c, 0x00000000}, {0xa05f7840, 0x009f0000}, {0xa05f7844, 0x0cff0000},
    {0xa05f7848, 0x00000020}, {0xa05f784c, 0x00000000}, {0xa05f7850, 0x00000005}, {0xa05f7854, 0x00000000}, {0xa05f785c, 0x00000000},
    {0xa05f7890, 0x0000001b}, {0xa05f7894, 0x00000271}, {0xa05f7898, 0x00000000}, {0xa05f789c, 0x00000001}, {0xa05f78a0, 0x00000000},
    {0xa05f78a4, 0x00000000}, {0xa05f78a8, 0x00000000}, {0xa05f78ac, 0x00000000}, {0xa05f78b0, 0x00000000}, {0xa05f78b4, 0x00000000},
    {0xa05f78b8, 0x00000000}, {0xa05f78bc, 0x46597f00}, {0xa05f7c00, 0x04ff0000}, {0xa05f7c04, 0x0cff0000}, {0xa05f7c08, 0x00000020},
    {0xa05f7c0c, 0x00000000}, {0xa05f7c10, 0x00000000}, {0xa05f7c14, 0x00000000}, {0xa05f7c80, 0x67027f00}, {0xa05f6808, 0x00000000},
    {0xa05f6820, 0x00000000}, {0xa05f6c18, 0x00000000}, {0xa05f7418, 0x00000000}, {0xa05f7818, 0x00000000}, {0xa05f7838, 0x00000000},
    {0xa05f7858, 0x00000000}, {0xa05f7c18, 0x00000000}, {0xa05f6900, 0xffffffff}, {0xa05f6908, 0xffffffff}, {0, 0}
};
long sygIntMode = 0;
long sygIntStack = 0;

static __inline__ unsigned long syhw_get_sr(void) {
    unsigned long sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return sr;
}

static __inline__ void syhw_set_sr(unsigned long sr) {
    __asm__ volatile("ldc %0,sr" : : "r"(sr));
}

static __inline__ unsigned long syhw_get_imask(void) {
    return (syhw_get_sr() & 0xf0) >> 4;
}

static __inline__ void syhw_disable(void) {
    syhw_set_sr(syhw_get_sr() | 0xf0);
}

static __inline__ void syhw_set_imask(unsigned long imask) {
    syhw_set_sr((syhw_get_sr() & ~0xf0) | (imask << 4));
}

static void syHwInitRegs(void);
static void syHwCacheFlush(void);

void syHwInit(void) {
    syHwInitRegs();
    syIntInit(sygIntMode, sygIntStack);
    sySqInit();
    ((void (*)(long))((unsigned long)syCacheInit_P2_ | 0xa0000000))(sygCacheForm);
    syTmrInit();
}

void syHwInitIntTmr(void) {
    syIntInit(sygIntMode, sygIntStack);
    syTmrInit();
}

void syHwInit2(void) {
    syChainInit();
    syG2SysInit(0);
    syExtChkInit();
}

void syHwFinish(void) {
    unsigned long imask;
    imask = syhw_get_imask();
    syhw_disable();
    syExtChkExit();
    sySqFinish();
    syHwCacheFinish();
    syhw_set_imask(imask);
}

void syHwCacheFinish(void) {
    ((void (*)(void))((unsigned long)syHwCacheFlush | 0xa0000000))();
}

static void syHwCacheFlush(void) {
    long i;
    SYHW_CCR = 0;
    for (i = 0; i < 0x200; i++) {
        *(volatile unsigned long *)(SYHW_OC_ADDRESS_ARRAY + i * 32) = 0;
    }
    SYHW_CCR = 0x800;
    SYHW_CCR = 0;
}

static void syHwInitRegs(void) {
    const SYHWREG *reg;
    SYHW_INTC_ICR = 0;
    SYHW_INTC_IPRA = 0;
    SYHW_INTC_IPRB = 0;
    SYHW_INTC_IPRC = 0;
    SYHW_SCIF_SCFCR2 = 0xc0;
    for (reg = sygHwRegs; reg->addr; reg++) {
        *(volatile unsigned long *)reg->addr = reg->value;
    }
}

#endif
