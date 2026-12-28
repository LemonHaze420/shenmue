#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define SYG2_ISTNRM (*(volatile unsigned long *)0xa05f6900)
#define SYG2_FIFO (*(volatile long *)0xa05f688c)
#define SYG2_APRO (*(unsigned long *)0xa05f78bc)
#define SYG2_DMAREG 0xa05f7800
#define SYG2_DMACH 4
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define SYG2_AICA_TOP 0x7000000
#define SYG2_AICA_END 0x8800000
#define SYG2_IRQ_OFF (~2)
#define SYG2_TRIGGER_OFF (~1)
#else
#define SYG2_AICA_TOP 0x700000
#define SYG2_AICA_END 0x1000000
#define SYG2_IRQ_OFF (~1)
#define SYG2_TRIGGER_OFF (~4)
#endif

typedef void (*SYG2FUNC)(void *arg);

typedef struct SYG2DMAREG {
    volatile unsigned long stag;
    volatile unsigned long star;
    volatile unsigned long len;
    volatile unsigned long dir;
    volatile unsigned long tsel;
    volatile unsigned long en;
    volatile unsigned long st;
    volatile unsigned long susp;
} SYG2DMAREG;

typedef struct SYG2DMA {
    long ch;
    unsigned long stag;
    unsigned long star;
    unsigned long len;
    unsigned long dir;
    unsigned long mode;
    unsigned long tsel;
    SYG2FUNC func;
    void *arg;
    long chain;
    long open;
    long busy;
    long done;
} SYG2DMA;

typedef struct SYG2WORK {
    SYG2DMAREG *reg;
    SYG2DMA dma[SYG2_DMACH];
    long lock;
    long reserved;
    long trigger_count[SYG2_DMACH];
    long end_count[SYG2_DMACH];
    long stop_count[SYG2_DMACH];
    long fifo_wait_count;
    long aica_fifo_wait_count;
} SYG2WORK;

static __inline__ unsigned long syg2_get_sr(void) {
    unsigned long sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return sr;
}

static __inline__ void syg2_set_sr(unsigned long sr) {
    __asm__ volatile("ldc %0,sr" : : "r"(sr));
}

static __inline__ unsigned long syg2_get_imask(void) {
    return (syg2_get_sr() & 0xf0) >> 4;
}

static __inline__ void syg2_disable(void) {
    syg2_set_sr(syg2_get_sr() | 0xf0);
}

static __inline__ void syg2_set_imask(unsigned long imask) {
    syg2_set_sr((syg2_get_sr() & ~0xf0) | (imask << 4));
}


long syChainAddHandler(short code, SYG2FUNC func, unsigned long pri, void *arg);
void syCacheOCWB(void *addr, long size);
void *memset(void *dst, int c, unsigned long n);
unsigned long strlen(const char *s);

const long sygG2Retained = 1;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
char *volatile sygG2Build = "\nsyG2 Ver 1.01.10 Build:Oct 21 2000 19:30:43\n";
#else
char *volatile sygG2Build = "\nsyG2 Ver 1.02.02 Build:Feb 20 2001 11:44:39\n";
#endif
SYG2WORK *sygG2WrkPtr = 0;
long sygG2DmaSuspendAll;
char sygG2WrkImg[sizeof(SYG2WORK) + 32];
unsigned long sygG2DmaProtect = 0;

long syG2DmaSuspend(SYG2DMA *dma);
long syG2DmaResume(SYG2DMA *dma);
long syG2DmaReset(SYG2DMA *dma);
long syG2DmaSetProtect(unsigned long top, unsigned long bottom);
long syG2FifoIsEmpty(long *empty);
long syG2AicaFifoIsEmpty(long *empty);

long syG2DmaClose(SYG2DMA *dma) {
    long result = 0;
    unsigned long imask;
    imask = syg2_get_imask();
    syg2_disable();
    if (dma->open != 1) {
        result = 0x90102;
    } else {
        dma->open = 0;
    }
    syg2_set_imask(imask);
    return result;
}

void syG2DmaEndIntrruptHandler(SYG2DMA *dma) {
    unsigned long imask;
    SYG2WORK *wrk;
    SYG2DMAREG *reg;
    volatile unsigned long *istnrm = &SYG2_ISTNRM;
    volatile unsigned long dummy;
    imask = syg2_get_imask();
    syg2_disable();
    wrk = sygG2WrkPtr;
    reg = &wrk->reg[dma->ch];
    reg->en = 0;
    dma->busy = 0;
    dma->done = 1;
    wrk->end_count[dma->ch]++;
    *istnrm = 1 << (dma->ch + 15);
    dummy = *istnrm;
    dummy = *istnrm;
    if (dma->func) {
        dma->func(dma->arg);
    }
    syg2_set_imask(imask);
}

long syG2DmaIsBusy(SYG2DMA *dma, long *busy) {
    long result = 0;
    unsigned long imask;
    long ch;
    SYG2DMAREG *reg;
    imask = syg2_get_imask();
    syg2_disable();
    ch = dma->ch;
    reg = &sygG2WrkPtr->reg[ch];
    *busy = reg->st & 1;
    syg2_set_imask(imask);
    return result;
}

long syG2DmaOpen(SYG2DMA **handle, long ch) {
    long result = 0;
    unsigned long imask;
    SYG2DMA *dma;
    SYG2WORK *wrk;
    imask = syg2_get_imask();
    syg2_disable();
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    *handle = 0;
#endif
    dma = &sygG2WrkPtr->dma[ch];
    if (dma->open == 1) {
        result = 0x90101;
    } else {
        wrk = sygG2WrkPtr;
        wrk->dma[dma->ch].ch = dma->ch;
        wrk->dma[dma->ch].open = 0;
        wrk->dma[dma->ch].busy = 0;
        wrk->dma[dma->ch].done = 0;
        wrk->dma[dma->ch].stag = 0;
        wrk->dma[dma->ch].star = 0;
        wrk->dma[dma->ch].len = 0;
        wrk->dma[dma->ch].dir = 0;
        wrk->dma[dma->ch].mode = 0;
        wrk->dma[dma->ch].tsel = 3;
        wrk->dma[dma->ch].func = 0;
        wrk->dma[dma->ch].arg = 0;
        dma->open = 1;
        *handle = dma;
    }
    syg2_set_imask(imask);
    return result;
}

long syG2DmaSetPrm(SYG2DMA *dma, unsigned long stag, unsigned long star, unsigned long len, unsigned long dir, long irq, long trigger,
                   SYG2FUNC func, void *arg) {
    unsigned long imask;
    imask = syg2_get_imask();
    syg2_disable();
    dma->stag = stag & 0x1fffffe0;
    dma->star = star & 0x1fffffe0;
    dma->len = (len & 0x1ffffe0) | 0x80000000;
    dma->dir = dir & 1;
    if (irq == 1) {
        dma->mode |= 1;
    } else {
        dma->mode &= SYG2_IRQ_OFF;
    }
    if (trigger == 1) {
        dma->mode |= 4;
    } else {
        dma->mode &= SYG2_TRIGGER_OFF;
    }
    dma->mode &= 7;
    dma->func = func;
    dma->arg = arg;
    dma->done = 0;
    syg2_set_imask(imask);
    return 0;
}

long syG2DmaStop(SYG2DMA *dma) {
    long result = 0;
    unsigned long imask;
    SYG2WORK *wrk;
    SYG2DMAREG *reg;
    imask = syg2_get_imask();
    syg2_disable();
    wrk = sygG2WrkPtr;
    reg = &wrk->reg[dma->ch];
    reg->st = 0;
    dma->busy = 0;
    dma->done = 1;
    wrk->stop_count[dma->ch]++;
    syg2_set_imask(imask);
    return result;
}

long syG2DmaTrigger(SYG2DMA *handle, long suspend) {
    long result = 0;
    unsigned long imask;
    SYG2DMA *dma;
    SYG2DMAREG *reg;
    long busy;
    imask = syg2_get_imask();
    syg2_disable();
    dma = handle;
    reg = &sygG2WrkPtr->reg[dma->ch];
    syG2DmaIsBusy(handle, &busy);
    if (busy == 1) {
        result = 0x90180;
    } else {
        syCacheOCWB((void *)((dma->star & 0x1fffffff) | 0xa0000000), dma->len & 0x7fffffe0);
        reg->en = 0;
        reg->stag = dma->stag;
        reg->star = dma->star;
        reg->len = dma->len;
        reg->dir = dma->dir;
        reg->tsel = suspend ? dma->mode | 2 : dma->mode;
        reg->en = 1;
        dma->busy = 1;
        sygG2WrkPtr->trigger_count[dma->ch]++;
        reg->st = 1;
    }
    syg2_set_imask(imask);
    return result;
}

long syG2DmaSuspendAll(void);
long syG2DmaResumeAll(void);
long syG2FifoWaitEmpty(void);
long syG2AicaFifoWaitEmpty(void);

long syG2Read(void *src, void *dst, unsigned long size, long count, unsigned long srcinc, unsigned long dstinc) {
    unsigned long imask;
    long sstep;
    long dstep;
    long i;
    if (sygG2WrkPtr->lock == 1) {
        imask = syg2_get_imask();
        syg2_disable();
    }
    switch (srcinc) {
    case 0:
        sstep = 0;
        break;
    case 1:
        sstep = 1;
        break;
    case 2:
        sstep = -1;
        break;
    }
    switch (dstinc) {
    case 0:
        dstep = 0;
        break;
    case 1:
        dstep = 1;
        break;
    case 2:
        dstep = -1;
        break;
    }
    syG2DmaSuspendAll();
    syG2FifoWaitEmpty();
    if (((unsigned long)src & 0x1fffffff) >= SYG2_AICA_TOP && ((unsigned long)src & 0x1fffffff) <= SYG2_AICA_END) {
        syG2AicaFifoWaitEmpty();
    }
    switch (size) {
    case 1: {
        unsigned char *d = dst;
        unsigned char *s = src;
        for (i = 0; i < count; i++) {
            *d = *s;
            s += sstep;
            d += dstep;
        }
        break;
    }
    case 2: {
        unsigned short *d = dst;
        unsigned short *s = src;
        for (i = 0; i < count; i++) {
            *d = *s;
            s += sstep;
            d += dstep;
        }
        break;
    }
    case 4: {
        unsigned long *d = dst;
        unsigned long *s = src;
        for (i = 0; i < count; i++) {
            *d = *s;
            s += sstep;
            d += dstep;
        }
        break;
    }
    }
    syG2DmaResumeAll();
    if (sygG2WrkPtr->lock == 1) {
        syg2_set_imask(imask);
    }
    return 0;
}

long syG2Write(void *src, void *dst, unsigned long size, long count, unsigned long srcinc, unsigned long dstinc) {
    long sstep;
    long dstep;
    long i;
    unsigned long imask;
    if (sygG2WrkPtr->lock == 1) {
        imask = syg2_get_imask();
        syg2_disable();
    }
    switch (srcinc) {
    case 0:
        sstep = 0;
        break;
    case 1:
        sstep = 1;
        break;
    case 2:
        sstep = -1;
        break;
    }
    switch (dstinc) {
    case 0:
        dstep = 0;
        break;
    case 1:
        dstep = 1;
        break;
    case 2:
        dstep = -1;
        break;
    }
    syG2DmaSuspendAll();
    syG2FifoWaitEmpty();
    switch (size) {
    case 1: {
        unsigned char *d = dst;
        unsigned char *s = src;
        for (i = 0; i < count; i++) {
            if ((i & 7) == 0) {
                unsigned long addr = (unsigned long)d & 0x1fffffff;
                syG2FifoWaitEmpty();
                if (addr >= SYG2_AICA_TOP && addr <= SYG2_AICA_END) {
                    syG2AicaFifoWaitEmpty();
                }
            }
            *d = *s;
            s += sstep;
            d += dstep;
        }
        break;
    }
    case 2: {
        unsigned short *d = dst;
        unsigned short *s = src;
        for (i = 0; i < count; i++) {
            if ((i & 7) == 0) {
                unsigned long addr = (unsigned long)d & 0x1fffffff;
                syG2FifoWaitEmpty();
                if (addr >= SYG2_AICA_TOP && addr <= SYG2_AICA_END) {
                    syG2AicaFifoWaitEmpty();
                }
            }
            *d = *s;
            s += sstep;
            d += dstep;
        }
        break;
    }
    case 4: {
        unsigned long *d = dst;
        unsigned long *s = src;
        for (i = 0; i < count; i++) {
            if ((i & 7) == 0) {
                unsigned long addr = (unsigned long)d & 0x1fffffff;
                syG2FifoWaitEmpty();
                if (addr >= SYG2_AICA_TOP && addr <= SYG2_AICA_END) {
                    syG2AicaFifoWaitEmpty();
                }
            }
            *d = *s;
            s += sstep;
            d += dstep;
        }
        break;
    }
    }
    syG2DmaResumeAll();
    if (sygG2WrkPtr->lock == 1) {
        syg2_set_imask(imask);
    }
    return 0;
}

long syG2AicaFifoWaitEmpty(void) {
    long empty;
    do {
        syG2AicaFifoIsEmpty(&empty);
        if (empty == 1) {
            sygG2WrkPtr->aica_fifo_wait_count++;
        }
    } while (empty != 1);
    return 0;
}

long syG2DmaResumeAll(void) {
    long i;
    for (i = 0; i < SYG2_DMACH; i++) {
        syG2DmaResume(&sygG2WrkPtr->dma[i]);
    }
    sygG2DmaSuspendAll = 0;
    return 0;
}

long syG2DmaSuspendAll(void) {
    long i;
    for (i = 0; i < SYG2_DMACH; i++) {
        syG2DmaSuspend(&sygG2WrkPtr->dma[i]);
    }
    sygG2DmaSuspendAll = 1;
    return 0;
}

long syG2FifoWaitEmpty(void) {
    long empty;
    do {
        syG2FifoIsEmpty(&empty);
        if (empty == 1) {
            sygG2WrkPtr->fifo_wait_count++;
        }
    } while (empty != 1);
    return 0;
}

long syG2SysInit(void *param) {
    unsigned long imask;
    long i;
    SYG2WORK *wrk;
    imask = syg2_get_imask();
    syg2_disable();
    strlen(sygG2Build);
    sygG2WrkPtr = (SYG2WORK *)(((unsigned long)sygG2WrkImg + 31) & ~31);
    memset(sygG2WrkPtr, 0xff, sizeof(SYG2WORK));
    sygG2WrkPtr->reg = (SYG2DMAREG *)SYG2_DMAREG;
    sygG2WrkPtr->lock = 1;
    sygG2WrkPtr->reserved = 0;
    for (i = 0; i < SYG2_DMACH; i++) {
        sygG2WrkPtr->dma[i].ch = i;
        sygG2WrkPtr->dma[i].open = 0;
        sygG2WrkPtr->dma[i].busy = 0;
        sygG2WrkPtr->dma[i].done = 0;
        sygG2WrkPtr->dma[i].stag = 0;
        sygG2WrkPtr->dma[i].star = 0;
        sygG2WrkPtr->dma[i].len = 0;
        sygG2WrkPtr->dma[i].dir = 0;
        sygG2WrkPtr->dma[i].mode = 0;
        sygG2WrkPtr->dma[i].tsel = 3;
        sygG2WrkPtr->dma[i].func = 0;
        sygG2WrkPtr->dma[i].arg = 0;
        syG2DmaReset(&sygG2WrkPtr->dma[i]);
        sygG2WrkPtr->trigger_count[i] = 0;
        sygG2WrkPtr->stop_count[i] = 0;
        sygG2WrkPtr->end_count[i] = 0;
    }
    sygG2WrkPtr->fifo_wait_count = 0;
    sygG2WrkPtr->aica_fifo_wait_count = 0;
    syG2DmaSetProtect(0x0c000000, 0x0cffffff);
    sygG2WrkPtr->lock = 1;
    sygG2WrkPtr->dma[0].chain = syChainAddHandler(0xa60, (SYG2FUNC)syG2DmaEndIntrruptHandler, 16, &sygG2WrkPtr->dma[0]);
    sygG2WrkPtr->dma[1].chain = syChainAddHandler(0xa80, (SYG2FUNC)syG2DmaEndIntrruptHandler, 16, &sygG2WrkPtr->dma[1]);
    sygG2WrkPtr->dma[2].chain = syChainAddHandler(0xaa0, (SYG2FUNC)syG2DmaEndIntrruptHandler, 16, &sygG2WrkPtr->dma[2]);
    sygG2WrkPtr->dma[3].chain = syChainAddHandler(0xac0, (SYG2FUNC)syG2DmaEndIntrruptHandler, 16, &sygG2WrkPtr->dma[3]);
    sygG2DmaSuspendAll = 0;
    syg2_set_imask(imask);
    return 0;
}

long syG2AicaFifoIsEmpty(long *empty) {
    *empty = (SYG2_FIFO & 1) == 0;
    return 0;
}

long syG2DmaReset(SYG2DMA *dma) {
    long result = 0;
    unsigned long imask;
    SYG2WORK *wrk;
    SYG2DMAREG *reg;
    imask = syg2_get_imask();
    syg2_disable();
    wrk = sygG2WrkPtr;
    wrk->dma[dma->ch].ch = dma->ch;
    wrk->dma[dma->ch].open = 0;
    wrk->dma[dma->ch].busy = 0;
    wrk->dma[dma->ch].done = 0;
    wrk->dma[dma->ch].stag = 0;
    wrk->dma[dma->ch].star = 0;
    wrk->dma[dma->ch].len = 0;
    wrk->dma[dma->ch].dir = 0;
    wrk->dma[dma->ch].mode = 0;
    wrk->dma[dma->ch].tsel = 3;
    wrk->dma[dma->ch].func = 0;
    wrk->dma[dma->ch].arg = 0;
    reg = &wrk->reg[dma->ch];
    reg->en = 0;
    syg2_set_imask(imask);
    return result;
}

long syG2DmaResume(SYG2DMA *dma) {
    long result = 0;
    SYG2DMAREG *reg = &sygG2WrkPtr->reg[dma->ch];
    reg->susp = result;
    return 0;
}

long syG2DmaSetProtect(unsigned long top, unsigned long bottom) {
    long result = 0;
    unsigned long imask;
    imask = syg2_get_imask();
    syg2_disable();
    top = (top & 0x07f00000) >> 20;
    bottom = (bottom & 0x07f00000) >> 20;
    SYG2_APRO = 0x46590000 | (top << 8) | bottom;
    sygG2DmaProtect = SYG2_APRO;
    syg2_set_imask(imask);
    return result;
}

long syG2DmaSuspend(SYG2DMA *dma) {
    long result = 0;
    unsigned long imask;
    SYG2DMAREG *reg;
    imask = syg2_get_imask();
    syg2_disable();
    reg = &sygG2WrkPtr->reg[dma->ch];
    reg->susp = 1;
    syg2_set_imask(imask);
    return result;
}

long syG2FifoIsEmpty(long *empty) {
    *empty = (SYG2_FIFO & 0x10) == 0;
    return 0;
}

#endif
