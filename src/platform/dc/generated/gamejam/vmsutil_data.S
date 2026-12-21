#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .data.DAT_0c2300ac,"aw",@progbits
    .align 2
    .global _DAT_0c2300ac
    .type _DAT_0c2300ac,@object
_DAT_0c2300ac:
    .long	0xcccccccd
    .long	0x02010006
    .long	0xff050403
    .long	0x04030201
    .long	0xff000605
    .size _DAT_0c2300ac,.-_DAT_0c2300ac
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .data.DAT_0c2300f0,"aw",@progbits
    .align 1
    .global _DAT_0c2300f0
    .type _DAT_0c2300f0,@object
_DAT_0c2300f0:
    .long	0x4154414b
    .long	0x465f414e
    .long	0x4853414c
    .long	0x5f5f5f5f
    .byte	0x00
    .byte	0x00
    .size _DAT_0c2300f0,.-_DAT_0c2300f0
#endif

#endif
