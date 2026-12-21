#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .data.DAT_0c25a964,"aw",@progbits
    .align 2
    .global _DAT_0c25a964
    .type _DAT_0c25a964,@object
_DAT_0c25a964:
    .long	0x00000000
    .size _DAT_0c25a964,.-_DAT_0c25a964
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .data.DAT_0c25a968,"aw",@progbits
    .align 2
    .global _DAT_0c25a968
    .type _DAT_0c25a968,@object
_DAT_0c25a968:
    .long	0x00000001
    .size _DAT_0c25a968,.-_DAT_0c25a968
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .bss.DAT_0c2aa460,"aw",@nobits
    .align 2
    .global _DAT_0c2aa460
    .type _DAT_0c2aa460,@object
_DAT_0c2aa460:
    .space	116
    .size _DAT_0c2aa460,.-_DAT_0c2aa460
#endif

#endif
