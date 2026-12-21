#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .data.DAT_8c1f6ce0,"aw",@progbits
    .align 5
    .global _DAT_8c1f6ce0
    .type _DAT_8c1f6ce0,@object
_DAT_8c1f6ce0:
    .long	_DAT_8c1f6ce0+4
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .size _DAT_8c1f6ce0,.-_DAT_8c1f6ce0
#endif

#endif
