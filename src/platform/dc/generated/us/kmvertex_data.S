#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .data.DAT_8c264804,"aw",@progbits
    .align 2
    .global _DAT_8c264804
    .type _DAT_8c264804,@object
_DAT_8c264804:
    .long	0x00000000
    .size _DAT_8c264804,.-_DAT_8c264804
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .data.DAT_8c264808,"aw",@progbits
    .align 2
    .global _DAT_8c264808
    .type _DAT_8c264808,@object
_DAT_8c264808:
    .long	0x00000001
    .size _DAT_8c264808,.-_DAT_8c264808
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .bss.DAT_8c2c0350,"aw",@nobits
    .align 2
    .global _DAT_8c2c0350
    .type _DAT_8c2c0350,@object
_DAT_8c2c0350:
    .space	116
    .size _DAT_8c2c0350,.-_DAT_8c2c0350
#endif

#endif
