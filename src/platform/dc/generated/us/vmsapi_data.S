#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .data.DAT_8c23b888,"aw",@progbits
    .align 2
    .global _DAT_8c23b888
    .type _DAT_8c23b888,@object
_DAT_8c23b888:
    .long	0x08070201
    .long	0x14130e0d
    .long	0x00000000
    .long	0x00000000
    .long	0xcccccccd
    .long	0x02010006
    .long	0xff050403
    .long	0x04030201
    .long	0xff000605
    .size _DAT_8c23b888,.-_DAT_8c23b888
#endif

#endif
