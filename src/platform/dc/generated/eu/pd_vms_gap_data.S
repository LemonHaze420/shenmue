#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .data.DAT_8c1f7ee0,"aw",@progbits
    .align 5
    .global _DAT_8c1f7ee0
    .type _DAT_8c1f7ee0,@object
_DAT_8c1f7ee0:
    .long	_DAT_8c1f7ee0+4
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .size _DAT_8c1f7ee0,.-_DAT_8c1f7ee0
#endif

#endif
