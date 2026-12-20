#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define SYCHAIN_INTEVT (*(volatile unsigned long *)0xff000028)
#define SYCHAIN_ISTNRM (*(volatile unsigned long *)0xa05f6900)
#define SYCHAIN_ISTEXT (*(volatile unsigned long *)0xa05f6904)
#define SYCHAIN_IML6NRM (*(volatile unsigned long *)0xa05f6920)
#define SYCHAIN_IML6EXT (*(volatile unsigned long *)0xa05f6924)
#define SYCHAIN_KEYS 192
#define SYCHAIN_NODES 256
#define SYCHAIN_USED 0x80000000

typedef void (*SYCHAINFUNC)(void *arg);

typedef struct SYCHAINNODE {
    SYCHAINFUNC func;
    struct SYCHAINNODE *next;
    void *arg;
    unsigned long pri;
} SYCHAINNODE;

static __inline__ unsigned long sychain_get_sr(void) {
    unsigned long sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return sr;
}

static __inline__ void sychain_set_sr(unsigned long sr) {
    __asm__ volatile("ldc %0,sr" : : "r"(sr));
}

static __inline__ unsigned long sychain_get_vbr(void) {
    unsigned long vbr;
    __asm__("stc vbr,%0" : "=r"(vbr));
    return vbr;
}

static __inline__ unsigned long sychain_get_imask(void) {
    return (sychain_get_sr() & 0xf0) >> 4;
}

static __inline__ void sychain_set_imask(unsigned long imask) {
    sychain_set_sr((sychain_get_sr() & ~0xf0) | (imask << 4));
}

#define SYCHAIN_SET_LEVEL(level) \
    do { \
        unsigned long sr; \
        __asm__ volatile("stc sr,%0" : "=r"(sr)); \
        sr &= ~0xf0; \
        sr |= (level) << 4; \
        __asm__ volatile("ldc %0,sr" : : "r"(sr)); \
    } while (0)
#define SYCHAIN_GET_IMASK() sychain_get_imask()
#define SYCHAIN_SET_IMASK(imask) sychain_set_imask(imask)
#define SYCHAIN_DISABLE() sychain_set_imask(15)

void kmSetVSyncCallback(SYCHAINFUNC func, void *arg);
void kmSetHSyncCallback(SYCHAINFUNC func, void *arg);
void syIntBrkRteRte(void);

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
const char *const sygChainBuild = "\nsyChain Ver 1.50am_am2c Build:Oct 21 2000 19:30:15\n";
#else
const char *const sygChainBuild = "\nsyChain Ver 1.50am_am2c Build:Feb 20 2001 11:44:25\n";
#endif
const unsigned char sygChainVer[2] = {1, 5};

SYCHAINNODE *sygChainKeyTbl[SYCHAIN_KEYS];
SYCHAINNODE sygChainIsrPool[SYCHAIN_NODES];

void syChainMasterHandler(short code);
void syChainMasterHandlerPVR_V(void *arg);
void syChainMasterHandlerPVR_H(void *arg);
long syChainClx1Handler(void);

void syChainInit(void) {
    unsigned long imask;
    unsigned long i;
    imask = SYCHAIN_GET_IMASK();
    SYCHAIN_DISABLE();
    for (i = 0; i < SYCHAIN_NODES; i++) sygChainIsrPool[i].pri = 0;
    for (i = 0; i < SYCHAIN_KEYS; i++) sygChainKeyTbl[i] = 0;
    SYCHAIN_SET_IMASK(imask);
}

long syChainAddHandler(short code, SYCHAINFUNC func, unsigned long pri, void *arg) {
    unsigned long imask;
    SYCHAINNODE *prev;
    SYCHAINNODE *node;
    unsigned long id;
    long result;
    imask = SYCHAIN_GET_IMASK();
    SYCHAIN_DISABLE();
    prev = node = sygChainKeyTbl[code >> 4];
    if (node && node->pri < (pri | SYCHAIN_USED)) {
        do {
            prev = node;
            node = node->next;
        } while (node && node->pri < (pri | SYCHAIN_USED));
    }
    for (id = 1; id < SYCHAIN_NODES && (sygChainIsrPool[id].pri & SYCHAIN_USED); id++) {
    }
    if (id < SYCHAIN_NODES) {
        if (node == 0 && prev == 0) {
            if (code < 0x900) {
                *(void **)(((code - 0x200) >> 3) + sychain_get_vbr() + 0x200) = (void *)syChainMasterHandler;
            } else if (code == 0x900) {
                kmSetVSyncCallback(syChainMasterHandlerPVR_V, 0);
            } else if (code == 0x920) {
                kmSetHSyncCallback(syChainMasterHandlerPVR_H, 0);
            } else {
                *(void **)(sychain_get_vbr() + 0x22c) = (void *)syChainClx1Handler;
            }
            sygChainKeyTbl[code >> 4] = &sygChainIsrPool[id];
            sygChainIsrPool[id].next = 0;
            sygChainIsrPool[id].func = func;
            sygChainIsrPool[id].arg = arg;
            sygChainIsrPool[id].pri = pri | SYCHAIN_USED;
            if ((code >> 8) == 10) {
                SYCHAIN_IML6NRM |= 1 << (((code & 0xff) >> 5) + 12);
            } else if ((code >> 8) == 11) {
                SYCHAIN_IML6EXT |= 1 << ((code & 0xff) >> 5);
            }
        } else if (node == sygChainKeyTbl[code >> 4]) {
            sygChainIsrPool[id].next = node;
            sygChainKeyTbl[code >> 4] = &sygChainIsrPool[id];
            sygChainIsrPool[id].func = func;
            sygChainIsrPool[id].arg = arg;
            sygChainIsrPool[id].pri = pri | SYCHAIN_USED;
        } else {
            prev->next = &sygChainIsrPool[id];
            sygChainIsrPool[id].next = node;
            sygChainIsrPool[id].func = func;
            sygChainIsrPool[id].arg = arg;
            sygChainIsrPool[id].pri = pri | SYCHAIN_USED;
        }
        result = id;
    } else {
        result = 0;
    }
    SYCHAIN_SET_IMASK(imask);
    return result;
}

void syChainMasterHandler(short code) {
    SYCHAINNODE *node;
    for (node = sygChainKeyTbl[code >> 4]; node; node = node->next) node->func(node->arg);
}

static __inline__ void sychain_run(short code) {
    SYCHAINNODE *node;
    for (node = sygChainKeyTbl[code >> 4]; node; node = node->next) node->func(node->arg);
}

void syChainMasterHandlerPVR_V(void *arg) {
    SYCHAIN_SET_LEVEL(6);
    sychain_run(0x900);
}

void syChainMasterHandlerPVR_H(void *arg) {
    SYCHAIN_SET_LEVEL(6);
    sychain_run(0x920);
}

long syChainClx1Handler(void) {
    unsigned long status;
    unsigned long i;
    short code;
    code = SYCHAIN_INTEVT;
    switch (code >> 4) {
    case 0x32:
        break;
    case 0x36:
        SYCHAIN_SET_LEVEL(4);
        status = (SYCHAIN_ISTNRM & SYCHAIN_IML6NRM) >> 12;
        if (status) {
            for (i = 0; (1 << i) != 0x80; i++) {
                if (status & (1 << i)) syChainMasterHandler((short)(0xa00 + (i << 5)));
            }
        } else {
            status = SYCHAIN_ISTEXT & SYCHAIN_IML6EXT;
            for (i = 0; (1 << i) != 0x10; i++) {
                if (status & (1 << i)) syChainMasterHandler((short)(0xb00 + (i << 5)));
            }
        }
        break;
    case 0x3a:
        break;
    }
    return 0;
}

void syChainDeleteHandler(long id) {
    unsigned long imask;
    unsigned long i;
    short code;
    imask = SYCHAIN_GET_IMASK();
    SYCHAIN_DISABLE();
    for (i = 1; i < SYCHAIN_NODES; i++) {
        if (sygChainIsrPool[i].next == &sygChainIsrPool[id] && (sygChainIsrPool[i].pri & SYCHAIN_USED)) break;
    }
    if (i != SYCHAIN_NODES) {
        sygChainIsrPool[i].next = sygChainIsrPool[id].next;
        sygChainIsrPool[id].pri = 0;
    } else {
        for (i = 1; i < SYCHAIN_KEYS; i++) {
            if (sygChainKeyTbl[i] == &sygChainIsrPool[id]) {
                sygChainKeyTbl[i] = sygChainIsrPool[id].next;
                sygChainIsrPool[id].pri = 0;
                if (sygChainKeyTbl[i] == 0) {
                    if (i == 0x900 >> 4) {
                        kmSetVSyncCallback(0, 0);
                    } else if (i == 0x920 >> 4) {
                        kmSetHSyncCallback(0, 0);
                    } else {
                        code = (short)(i << 4);
                        if ((code >> 8) == 10) {
                            SYCHAIN_IML6NRM &= ~(1 << (((code & 0xf0) >> 5) + 12));
                        } else if ((code >> 8) == 11) {
                            SYCHAIN_IML6EXT &= ~(1 << ((code & 0xf0) >> 5));
                        }
                        *(void **)((((i << 4) - 0x200) >> 3) + sychain_get_vbr() + 0x200) = (void *)syIntBrkRteRte;
                    }
                }
                break;
            }
        }
    }
    SYCHAIN_SET_IMASK(imask);
}

#endif
