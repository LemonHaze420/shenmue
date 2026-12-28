#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define SYCBL_PDTRA (*(volatile short *)0xff800030)

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *const sygCblBuild = "\nsyCbl Ver 1.10 Build:Oct 21 2000 19:30:36\n";
#else
const char *const sygCblBuild = "\nsyCbl Ver 1.10 Build:Feb 20 2001 11:44:35\n";
#endif

long syCblCheckCableType(void);

long syCblCheckCable(void) {
    return (syCblCheckCableType() >> 8) & 3;
}

long syCblCheckCableType(void) {
    return SYCBL_PDTRA & 0x300;
}

#endif
