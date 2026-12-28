#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define SYINT_CCR (*(volatile unsigned long *)0xff00001c)
#define SYINT_STACK_MODE 0x80000000

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *const sygIntBuild = "\nsyInt Ver 1.50am_am2c Build:Oct 21 2000 19:30:28\n";
#else
const char *const sygIntBuild = "\nsyInt Ver 1.50am_am2c Build:Feb 20 2001 11:44:30\n";
#endif
const unsigned char sygIntVer[2] = {1, 5};
static long syIntStack = 0;
static long syIntSystemStack = 0;

void syIntEnableBlock(void);

static __inline__ unsigned long syint_get_sr(void) {
    unsigned long sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return sr;
}

static __inline__ void syint_set_sr(unsigned long sr) {
    __asm__ volatile("ldc %0,sr" : : "r"(sr));
}

static __inline__ unsigned long syint_get_imask(void) {
    return (syint_get_sr() & 0xf0) >> 4;
}

static __inline__ void syint_disable(void) {
    syint_set_sr(syint_get_sr() | 0xf0);
}

static __inline__ void syint_set_imask(unsigned long imask) {
    syint_set_sr((syint_get_sr() & ~0xf0) | (imask << 4));
}

#define SYINT_CHANGE_STACK(result, stack) \
    do { \
        long *syint_result = &(result); \
        register long syint_func __asm__("r4") = 1; \
        register long syint_arg __asm__("r5") = (stack); \
        __asm__ volatile("trapa #35\n\tmov.l r0,@%0" : : "r"(syint_result), "r"(syint_func), "r"(syint_arg) : "r0", "memory"); \
    } while (0)

static void syIntSetStack(long stack);

void syIntInit(long mode, long stack) {
    unsigned long imask;
    imask = syint_get_imask();
    syint_disable();
    SYINT_CCR |= 0x800;
    if (mode == SYINT_STACK_MODE) {
        syIntSetStack(stack);
    }
    syint_set_imask(imask);
    syIntEnableBlock();
}

static void syIntSetStack(long stack) {
    unsigned long imask;
    imask = syint_get_imask();
    syint_disable();
    if (stack == 0) {
        if (syIntStack == 0) {
            goto end;
        }
        stack = syIntSystemStack;
    }
    if (syIntStack == 0) {
        SYINT_CHANGE_STACK(syIntSystemStack, stack);
    }
    syIntStack = stack;
end:
    syint_set_imask(imask);
}

__asm__("\t.align 2\n"
        "\t.type _syIntEnableBlock,@function\n"
        "_syIntEnableBlock:\n"
        "\tstc sr,r0\n"
        "\tmov.l 1f,r1\n"
        "\tand r1,r0\n"
        "\tldc r0,sr\n"
        "\trts\n"
        "\tnop\n"
        "\t.align 2\n"
        "1:\t.long 0xefffffff\n"
        "\t.size _syIntEnableBlock,.-_syIntEnableBlock\n"
        "\t.global _syIntEnableInt\n"
        "\t.type _syIntEnableInt,@function\n"
        "_syIntEnableInt:\n"
        "\tshll r4\n"
        "\tshll r4\n"
        "\tshll r4\n"
        "\tshll r4\n"
        "\tstc sr,r0\n"
        "\tmov.l 2f,r1\n"
        "\tand r1,r0\n"
        "\tor r4,r0\n"
        "\tldc r0,sr\n"
        "\trts\n"
        "\tnop\n"
        "\t.align 2\n"
        "2:\t.long 0xefffff0f\n"
        "\t.size _syIntEnableInt,.-_syIntEnableInt\n");

#endif
