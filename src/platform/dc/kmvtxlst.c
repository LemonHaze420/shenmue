#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define QACR ((volatile KMDWORD *)0xff000038)
#define STORE_QUEUE_BASE 0xe0000000

extern KMINT32 kmGetCurrentVertexOffset(KMDWORD list);

static __inline__ void prefetch(KMDWORD address) {
    __asm__ volatile("pref @%0" : : "r"(address));
}

#define COPY_TO_TA(address, source, size) \
    { \
        const void *data = source; \
        QACR[0] = (address) >> 24; \
        QACR[1] = (address) >> 24; \
        (address) = ((address) & 0x3ffffff) | STORE_QUEUE_BASE; \
        kmyMemCopy((void *)(address), data, size); \
        prefetch(address); \
        if ((size) == 64) prefetch((address) + 32); \
    }

static KMDWORD kmiDummyParameter[8] = {0xffffffff, 0x01000000, 0x00800440, 0, 0, 0, 0xffffffff, 0xffffffff};
static KMDWORD kmiDummyVertex[16] = {0xf0000000, 0xbfc00000, 0xbf800000, 0x3dcccccd, 0xbf000000, 0xbf800000, 0x3dcccccd, 0xbf000000,
                                     0xbf000000, 0x3dcccccd, 0xbfc00000, 0xbf000000, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff};

// @verified - d
KMSTATUS kmStartVertexStrip(KMVERTEXBUFFDESC *desc) {
    KMDWORD list = desc->pCurrentListState->ListType;
    KMDWORD size = desc->pCurrentListState->GlobalParamSize;
    KMDWORD address = (KMDWORD)desc->pCurrentPtr[list];
    COPY_TO_TA(address, desc->pGlobalParam, size);
    desc->pCurrentPtr[list] += size >> 2;
    return 0;
}

// @verified - d
KMSTATUS kmSetVertex(KMVERTEXBUFFDESC *desc, void *vertex, KMDWORD type, KMINT32 size) {
    KMDWORD list, address;
    kmiCurrentListState.VertexType = type;
    list = desc->pCurrentListState->ListType;
    address = (KMDWORD)desc->pCurrentPtr[list];
    COPY_TO_TA(address, vertex, size);
    desc->pCurrentPtr[list] = desc->pCurrentPtr[list] + (size >> 2);
    return 0;
}

// @verified - d
KMSTATUS kmSetUserClipping(KMVERTEXBUFFDESC *desc, KMDWORD list, KMDWORD minimumX, KMDWORD minimumY, KMDWORD maximumX, KMDWORD maximumY) {
    KMDWORD parameter[8];
    KMDWORD address, size;
    if (kmGetCurrentVertexOffset(list) != 8) {
        KMDWORD control = *desc->pGlobalParam;
        KMDWORD i;
        size = 32;
        if (list & 1) kmiDummyParameter[0] = (control & 0x830000) | 0x81000040;
        else kmiDummyParameter[0] = (control & 0x830000) | 0xa0000000;
        address = (KMDWORD)desc->pCurrentPtr[list];
        COPY_TO_TA(address, kmiDummyParameter, size);
        desc->pCurrentPtr[list] += 8;
        size = 64;
        for (i = 0; i <= 1; ++i) {
            address = (KMDWORD)desc->pCurrentPtr[list];
            COPY_TO_TA(address, kmiDummyVertex, size);
            desc->pCurrentPtr[list] += 16;
        }
    }
    size = 32;
    parameter[0] = 0x20000000;
    parameter[4] = minimumX;
    parameter[5] = minimumY;
    parameter[6] = maximumX;
    parameter[7] = maximumY;
    address = (KMDWORD)desc->pCurrentPtr[list];
    COPY_TO_TA(address, parameter, size);
    desc->pCurrentPtr[list] += 8;
    return 0;
}

#endif
