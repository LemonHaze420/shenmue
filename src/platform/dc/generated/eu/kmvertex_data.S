#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .data.DAT_8c2613e4,"aw",@progbits
    .align 2
    .global _DAT_8c2613e4
    .type _DAT_8c2613e4,@object
_DAT_8c2613e4:
    .long	0x00000000
    .size _DAT_8c2613e4,.-_DAT_8c2613e4
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .data.DAT_8c2613e8,"aw",@progbits
    .align 2
    .global _DAT_8c2613e8
    .type _DAT_8c2613e8,@object
_DAT_8c2613e8:
    .long	0x00000001
    .size _DAT_8c2613e8,.-_DAT_8c2613e8
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .bss.DAT_8c2c5970,"aw",@nobits
    .align 2
    .global _DAT_8c2c5970
    .type _DAT_8c2c5970,@object
_DAT_8c2c5970:
    .space	116
    .size _DAT_8c2c5970,.-_DAT_8c2c5970
#endif

#endif
