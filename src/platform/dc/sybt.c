#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

#define SYBT_SYSTEM_VECTOR (*(long (*volatile *)(long))0x8c0000e0)
#define SYBT_BOOT_VECTOR (*(volatile long *)0x8c000064)
#define SYBT_RESET_STATE (*(volatile char *)0x8c0080fc)
#define SYBT_RESET_MODE (*(volatile char *)0x8c0080fe)
#define SYBT_G2_RESET (*(volatile long *)0xa05f811c)
#define SYBT_BOOT_ENTRY 0x8c008000
#define SYBT_RESET_ENTRY 0x8c008300

const char *const sygBtBuild = "\nsyBt Ver 1.07 Build:Feb 20 2001 11:44:58\n";

void syCachePurgeAll(void);

void syBtExit(void) {
    SYBT_G2_RESET = 0xff;
    if (SYBT_RESET_STATE == 1) {
        if (SYBT_RESET_MODE == 1) {
            ((void (*)(void))SYBT_RESET_ENTRY)();
        } else {
            SYBT_BOOT_VECTOR = SYBT_BOOT_ENTRY;
            SYBT_SYSTEM_VECTOR(3);
        }
    } else {
        SYBT_SYSTEM_VECTOR(1);
    }
}

long syBtCheckDisc(void) {
    syCachePurgeAll();
    return SYBT_SYSTEM_VECTOR(2);
}

#endif
