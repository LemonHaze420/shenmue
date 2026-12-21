#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .data.DAT_0c1ee120,"aw",@progbits
    .align 5
    .global _DAT_0c1ee120
    .type _DAT_0c1ee120,@object
_DAT_0c1ee120:
    .long	_DAT_0c1ee120+4
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .size _DAT_0c1ee120,.-_DAT_0c1ee120
#endif

#endif
