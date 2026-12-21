#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .data.DAT_8c264770,"aw",@progbits
    .align 2
    .global _DAT_8c264770
    .type _DAT_8c264770,@object
_DAT_8c264770:
    .long	0x00000000
    .size _DAT_8c264770,.-_DAT_8c264770
#endif

#endif
