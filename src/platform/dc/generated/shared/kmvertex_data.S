#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .data.kmiGlobalNum,"aw",@progbits
    .align 2
    .global _kmiGlobalNum
    .type _kmiGlobalNum,@object
_kmiGlobalNum:
    .long	0x00000000
    .size _kmiGlobalNum,.-_kmiGlobalNum

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .data.kmiGlobalWork,"aw",@progbits
    .align 4
    .global _kmiGlobalWork
    .type _kmiGlobalWork,@object
_kmiGlobalWork:
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0xffffffff
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000001
    .long	0x00000002
    .long	0x00000000
    .long	0x00000000
    .long	0x00000003
    .long	0x00000003
    .long	0x00000003
    .long	0x00000003
    .long	0x00000004
    .long	0x00000004
    .long	0x00000003
    .long	0x00000003
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000020
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x00000010
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .long	0x000000ff
    .size _kmiGlobalWork,.-_kmiGlobalWork
#endif

#endif
