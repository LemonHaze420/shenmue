#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .data.DAT_8c261350,"aw",@progbits
    .align 2
    .global _DAT_8c261350
    .type _DAT_8c261350,@object
_DAT_8c261350:
    .long	0x00000000
    .size _DAT_8c261350,.-_DAT_8c261350
#endif

#endif
