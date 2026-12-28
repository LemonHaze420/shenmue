#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define TMU_TOCR (*(volatile char *)0xffd80000)
#define TMU_TSTR (*(volatile char *)0xffd80004)
#define TMU_TCOR0 (*(volatile unsigned long *)0xffd80008)
#define TMU_TCNT0 (*(volatile unsigned long *)0xffd8000c)
#define TMU_TCR0 (*(volatile short *)0xffd80010)
#define TMU_TCOR1 (*(volatile unsigned long *)0xffd80014)
#define TMU_TCNT1 (*(volatile unsigned long *)0xffd80018)
#define TMU_TCR1 (*(volatile short *)0xffd8001c)
#define TMU_TCOR2 (*(volatile unsigned long *)0xffd80020)
#define TMU_TCNT2 (*(volatile unsigned long *)0xffd80024)
#define TMU_TCR2 (*(volatile short *)0xffd80028)
#define INTC_IPRA (*(volatile short *)0xffd00004)
#define TMU1_VECTOR 0x244
#define TMU2_VECTOR 0x248

typedef void (*SYTMRFUNC)(void *arg);

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
const char *const sygTmrBuild = "\nsyTmr Ver 1.04am_am2c Build:Oct 21 2000 19:30:50\n";
#else
const char *const sygTmrBuild = "\nsyTmr Ver 1.04am_am2c Build:Feb 20 2001 11:44:45\n";
#endif

static SYTMRFUNC sytmr_int1_func;
static void *sytmr_int1_arg;
static SYTMRFUNC sytmr_gen_func;
static void *sytmr_gen_arg;

static int sytmr_int1_handler(void);
static int sytmr_gen_handler(void);

// @verified - d
void syTmrInit(void) {
    TMU_TOCR = 0;
    TMU_TSTR &= ~1;
    TMU_TCR0 = 2;
    TMU_TCOR0 = 0xffffffff;
    TMU_TCNT0 = 0xffffffff;
    TMU_TSTR |= 1;
}

// @verified - d
unsigned long syTmrGetCount(void) {
    return ~TMU_TCNT0;
}

// @verified - d
unsigned long syTmrDiffCount(unsigned long count1, unsigned long count2) {
    return count2 - count1;
}

// @verified - d
unsigned long syTmrCountToMicro(unsigned long count) {
    return count / 100 * 128 + count % 100 * 128 / 100;
}

// @verified - d
unsigned long syTmrMicroToCount(unsigned long micro) {
    return (micro >> 7) * 100 + ((micro & 0x7f) * 100 >> 7);
}

int syTmrInt1SetEx(unsigned long count, SYTMRFUNC func, void *arg, unsigned short clock);

// @verified - d
int syTmrInt1Set(unsigned long count, SYTMRFUNC func, void *arg) {
    return syTmrInt1SetEx(count, func, arg, 2);
}

// @verified - d
int syTmrInt1SetEx(unsigned long count, SYTMRFUNC func, void *arg, unsigned short clock) {
    char *vbr;

    if (TMU_TSTR & 2) {
        return -1;
    }
    TMU_TOCR = 0;
    TMU_TSTR &= ~2;
    TMU_TCR1 = clock;
    if (func) {
        __asm__ volatile("stc vbr,%0" : "=z"(vbr));
        *(int (**)(void))(vbr + TMU1_VECTOR) = sytmr_int1_handler;
        sytmr_int1_func = func;
        sytmr_int1_arg = arg;
        TMU_TCR1 |= 0x20;
        INTC_IPRA = (INTC_IPRA & ~0x0f00) | 0x0f00;
        TMU_TCR1 &= ~0x0100;
    }
    TMU_TCOR1 = count;
    TMU_TCNT1 = count;
    TMU_TSTR |= 2;
    if (!func) {
        while (!(TMU_TCR1 & 0x100)) {
        }
        TMU_TSTR &= ~2;
        TMU_TCR1 &= ~0x0100;
    }
    return 0;
}

// @verified - d
void syTmrInt1Cancel(void) {
    TMU_TSTR &= ~2;
    TMU_TCR1 &= ~0x20;
}

// @verified - d
static int sytmr_int1_handler(void) {
    TMU_TSTR &= ~2;
    TMU_TCR1 &= ~0x20;
    TMU_TCR1 &= ~0x0100;
    sytmr_int1_func(sytmr_int1_arg);
    return 0;
}

// @verified - d
static int sytmr_gen_handler(void) {
    TMU_TSTR &= ~4;
    TMU_TCR2 &= ~0x20;
    TMU_TCR2 &= ~0x0100;
    sytmr_gen_func(sytmr_gen_arg);
    return 0;
}

// @verified - d
void syTmrGenStart(void) {
    TMU_TOCR = 0;
    TMU_TSTR |= 4;
}

// @verified - d
void syTmrGenStop(void) {
    TMU_TSTR &= ~4;
}

// @verified - d
void syTmrGenSetInt(SYTMRFUNC func, void *arg) {
    unsigned char tstr = TMU_TSTR;
    char *vbr;

    TMU_TSTR &= ~4;
    if (func) {
        __asm__ volatile("stc vbr,%0" : "=z"(vbr));
        *(int (**)(void))(vbr + TMU2_VECTOR) = sytmr_gen_handler;
        sytmr_gen_func = func;
        sytmr_gen_arg = arg;
        TMU_TCR2 |= 0x20;
        INTC_IPRA |= 0xf0;
        TMU_TCR2 &= ~0x0100;
    }
    TMU_TSTR = tstr;
    if (!func) {
        TMU_TOCR = 0;
        TMU_TSTR |= 4;
        while (!(TMU_TCR2 & 0x100)) {
        }
        TMU_TSTR &= ~4;
        TMU_TCR2 &= ~0x0100;
    }
}

// @verified - d
void syTmrGenCancelInt(void) {
    unsigned char tstr = TMU_TSTR;

    TMU_TSTR &= ~4;
    TMU_TCR2 &= ~0x20;
    TMU_TSTR = tstr;
}

// @verified - d
void syTmrGenSetClock(unsigned short clock) {
    unsigned char tstr;

    if (clock > 4) {
        clock = 2;
    }
    tstr = TMU_TSTR;
    TMU_TSTR &= ~4;
    TMU_TCR2 = (TMU_TCR2 & ~7) | clock;
    TMU_TSTR = tstr;
}

// @verified - d
void syTmrGenSetCount(unsigned long count) {
    unsigned char tstr = TMU_TSTR;

    TMU_TSTR &= ~4;
    TMU_TCOR2 = 0xffffffff;
    TMU_TCNT2 = -count;
    TMU_TSTR = tstr;
}

// @verified - d
unsigned long syTmrGenGetCount(void) {
    return ~TMU_TCNT2;
}

// @verified - d
unsigned long syTmrGenCountToMicro(unsigned long count, unsigned short clock) {
    unsigned long scale;

    switch (clock) {
    case 0:
        scale = 8;
        break;
    case 1:
        scale = 32;
        break;
    case 3:
        scale = 512;
        break;
    case 4:
        scale = 2048;
        break;
    default:
        scale = 128;
        break;
    }
    return count / 100 * scale + count % 100 * scale / 100;
}

// @verified - d
unsigned long syTmrGenMicroToCount(unsigned long micro, unsigned short clock) {
    unsigned long scale;

    switch (clock) {
    case 0:
        scale = 8;
        break;
    case 1:
        scale = 32;
        break;
    case 3:
        scale = 512;
        break;
    case 4:
        scale = 2048;
        break;
    default:
        scale = 128;
        break;
    }
    return micro / scale * 100 + micro % scale * 100 / scale;
}

// @verified - d
unsigned long syTmrGenDiffCount(unsigned long count1, unsigned long count2) {
    return syTmrDiffCount(count1, count2);
}

#endif
