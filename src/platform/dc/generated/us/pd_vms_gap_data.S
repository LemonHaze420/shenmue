#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .data.DAT_8c1f6960,"aw",@progbits
    .align 5
    .global _DAT_8c1f6960
    .type _DAT_8c1f6960,@object
_DAT_8c1f6960:
    .long	_DAT_8c1f6960+4
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .size _DAT_8c1f6960,.-_DAT_8c1f6960
#endif

#endif
