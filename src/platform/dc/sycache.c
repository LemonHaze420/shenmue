#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define CACHE_CCR (*(volatile unsigned long *)0xff00001c)
#define CACHE_OC_ADDRESS 0xf4000000
#define CACHE_P2 0xa0000000
#define CACHE_ADDRESS_MASK 0x9fffffe0
#define CACHE_TAG_MASK 0x1fffffe0
#define CACHE_RAM_PAGES 8

static __inline__ unsigned long sycache_get_sr(void) {
    unsigned long sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return sr;
}

static __inline__ void sycache_set_sr(unsigned long sr) {
    __asm__ volatile("ldc %0,sr" : : "r"(sr));
}

static __inline__ unsigned long sycache_get_imask(void) {
    return (sycache_get_sr() & 0xf0) >> 4;
}

static __inline__ void sycache_set_imask(unsigned long imask) {
    sycache_set_sr((sycache_get_sr() & ~0xf0) | (imask << 4));
}

#define SYCACHE_DISABLE(imask) \
    do { \
        (imask) = sycache_get_imask(); \
        sycache_set_imask(15); \
    } while (0)
#define SYCACHE_RESTORE(imask) sycache_set_imask(imask)

typedef void (*SYCACHERANGEFUNC)(void *address, unsigned long size);
typedef void (*SYCACHEINDEXFUNC)(unsigned long start, unsigned long end, unsigned long oix);

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
char *sygCacheBuild = "\nsyCache Ver 2.01 Build:Oct 21 2000 19:30:13\n";
#else
char *sygCacheBuild = "\nsyCache Ver 2.01 Build:Feb 20 2001 11:44:24\n";
#endif
const unsigned short sygCacheVer[2] = {2, 1};

static long sycache_ram_pages;
static unsigned short sycache_ram_owner[CACHE_RAM_PAGES];

void syCachePurgeAll(void);
void syCacheOCBI_s(void *address, unsigned long size);
void syCacheOCBP_s(void *address, unsigned long size);
void syCacheOCWB_s(void *address, unsigned long size);
void syCachePREF_s(void *address, unsigned long size);
void syCacheOCBI_OC0_s(unsigned long start, unsigned long end, unsigned long oix);
void syCacheOCBI_OCRAM_s(unsigned long start, unsigned long end, unsigned long oix);
void syCacheOCBI_OC1_s(unsigned long start, unsigned long end, unsigned long oix);
void syCacheOCBP_OC0_s(unsigned long start, unsigned long end, unsigned long oix);
void syCacheOCBP_OCRAM_s(unsigned long start, unsigned long end, unsigned long oix);
void syCacheOCBP_OC1_s(unsigned long start, unsigned long end, unsigned long oix);
void syCacheOCWB_OC0_s(unsigned long start, unsigned long end, unsigned long oix);
void syCacheOCWB_OCRAM_s(unsigned long start, unsigned long end, unsigned long oix);
void syCacheOCWB_OC1_s(unsigned long start, unsigned long end, unsigned long oix);

// @verified - d
void syCacheInit_P2_(unsigned long form) {
    unsigned long imask;
    SYCACHE_DISABLE(imask);
    syCachePurgeAll();
    CACHE_CCR = (form & ~0x800) | 0x808;
    SYCACHE_RESTORE(imask);
}

// @verified - d
void syCacheFinish_P2_(void) {
    unsigned long form = 0;
    unsigned long imask;
    SYCACHE_DISABLE(imask);
    syCachePurgeAll();
    CACHE_CCR = form;
    SYCACHE_RESTORE(imask);
}

// @verified - d
unsigned long syCacheGetForm_P2_(void) {
    return CACHE_CCR;
}

// @verified - d
void syCacheSetForm_P2_(unsigned long form) {
    unsigned long imask;
    SYCACHE_DISABLE(imask);
    syCachePurgeAll();
    CACHE_CCR = (form & ~0x800) | 0x808;
    SYCACHE_RESTORE(imask);
}

// @verified - d
void syCacheICI_P2_(void) {
    CACHE_CCR |= 0x800;
}

// @verified - d
void syCacheOCI_P2_(void) {
    CACHE_CCR |= 0x8;
}

// @verified - d
void syCacheOCBI_P2_(void *address, unsigned long size) {
    unsigned long imask, start, end, oix, ocram, ccr;
    if (size == 0)
        return;
    if (size <= 0x2ffff) {
        syCacheOCBI_s((void *)((unsigned long)address & CACHE_ADDRESS_MASK), size + ((unsigned long)address & 31));
        return;
    }
    SYCACHE_DISABLE(imask);
    start = (unsigned long)address & CACHE_ADDRESS_MASK;
    end = ((unsigned long)address + size - 1) & CACHE_TAG_MASK;
    ccr = CACHE_CCR;
    oix = (ccr >> 5) & 1;
    ocram = (ccr >> 7) & 1;
    syCacheOCBI_OC0_s(start, end, oix);
    if (ocram)
        syCacheOCBI_OCRAM_s(start, end, oix);
    else
        syCacheOCBI_OC1_s(start, end, oix);
    SYCACHE_RESTORE(imask);
}

// @verified - d
void syCacheOCBI(void *address, unsigned long size) {
    ((SYCACHERANGEFUNC)((unsigned long)syCacheOCBI_P2_ | CACHE_P2))(address, size);
}

// @verified - d
void syCacheOCBP_P2_(void *address, unsigned long size) {
    unsigned long imask, start, end, oix, ocram, ccr;
    if (size == 0)
        return;
    if (size <= 0xffff) {
        syCacheOCBP_s((void *)((unsigned long)address & CACHE_ADDRESS_MASK), size + ((unsigned long)address & 31));
        return;
    }
    SYCACHE_DISABLE(imask);
    start = (unsigned long)address & CACHE_ADDRESS_MASK;
    end = ((unsigned long)address + size - 1) & CACHE_TAG_MASK;
    ccr = CACHE_CCR;
    oix = (ccr >> 5) & 1;
    ocram = (ccr >> 7) & 1;
    syCacheOCBP_OC0_s(start, end, oix);
    if (ocram)
        syCacheOCBP_OCRAM_s(start, end, oix);
    else
        syCacheOCBP_OC1_s(start, end, oix);
    SYCACHE_RESTORE(imask);
}

// @verified - d
void syCacheOCBP(void *address, unsigned long size) {
    ((SYCACHERANGEFUNC)((unsigned long)syCacheOCBP_P2_ | CACHE_P2))(address, size);
}

// @verified - d
void syCacheOCWB_P2_(void *address, unsigned long size) {
    unsigned long imask, start, end, oix, ocram, ccr;
    if (size == 0)
        return;
    if (size <= 0xffff) {
        syCacheOCWB_s((void *)((unsigned long)address & CACHE_ADDRESS_MASK), size + ((unsigned long)address & 31));
        return;
    }
    SYCACHE_DISABLE(imask);
    start = (unsigned long)address & CACHE_ADDRESS_MASK;
    end = ((unsigned long)address + size - 1) & CACHE_TAG_MASK;
    ccr = CACHE_CCR;
    oix = (ccr >> 5) & 1;
    ocram = (ccr >> 7) & 1;
    syCacheOCWB_OC0_s(start, end, oix);
    if (ocram)
        syCacheOCWB_OCRAM_s(start, end, oix);
    else
        syCacheOCWB_OC1_s(start, end, oix);
    SYCACHE_RESTORE(imask);
}

// @verified - d
void syCacheOCWB(void *address, unsigned long size) {
    ((SYCACHERANGEFUNC)((unsigned long)syCacheOCWB_P2_ | CACHE_P2))(address, size);
}

// @verified - d
void syCachePREF(void *address, unsigned long size) {
    syCachePREF_s((void *)((unsigned long)address & CACHE_ADDRESS_MASK), size + ((unsigned long)address & 31));
}

// @verified - d
void syCachePurgeAll_P2_(void) {
    unsigned long imask, entry;
    SYCACHE_DISABLE(imask);
    if ((CACHE_CCR >> 5) & 1) {
        for (entry = 0; entry <= 0x7f; entry++)
            *(volatile unsigned long *)((entry << 5) | CACHE_OC_ADDRESS) = 0;
        for (entry = 0x100; entry <= 0x17f; entry++)
            *(volatile unsigned long *)((entry << 5) | CACHE_OC_ADDRESS) = 0;
    } else {
        for (entry = 0; entry <= 0x1ff; entry++)
            *(volatile unsigned long *)((entry << 5) | CACHE_OC_ADDRESS) = 0;
    }
    SYCACHE_RESTORE(imask);
    __asm__ volatile("nop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop");
}

// @verified - d
void syCachePurgeAll(void) {
    ((void (*)(void))((unsigned long)syCachePurgeAll_P2_ | CACHE_P2))();
}

// @verified - d
void syCacheAllocCacheRAM(unsigned long *address, unsigned long pages) {
    unsigned long page;
    for (page = sycache_ram_pages; page < sycache_ram_pages + pages && page < CACHE_RAM_PAGES; page++)
        sycache_ram_owner[page] = (unsigned short)page * 1024;
    if (page == CACHE_RAM_PAGES)
        return;
    *address = (sycache_ram_pages << 10) | 0x7c000000;
    sycache_ram_pages += pages;
}

// @verified - d
void syCacheFreeCacheRAM(unsigned long address) {
    long page;
    for (page = sycache_ram_pages; page > 0; page--)
        if (sycache_ram_owner[page] == ((address >> 10) & 7))
            sycache_ram_pages--;
}

#endif
