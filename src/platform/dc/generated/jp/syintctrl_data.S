#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .data.DAT_8c265b18,"aw",@progbits
    .align 2
    .global _DAT_8c265b18
    .type _DAT_8c265b18,@object
_DAT_8c265b18:
    .long	0x00000000
    .size _DAT_8c265b18,.-_DAT_8c265b18
#endif

#endif
