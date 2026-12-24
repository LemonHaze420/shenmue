#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "syintchk.h"

#define SYINT_STBCR (*(volatile Uint8 *)0xffc00004)

#define SCI_SMR (*(volatile Uint8 *)(syIntAdrChk_sci + 0))
#define SCI_BRR (*(volatile Uint8 *)(syIntAdrChk_sci + 4))
#define SCI_SCR (*(volatile Uint8 *)(syIntAdrChk_sci + 8))
#define SCI_TDR (*(volatile Uint8 *)(syIntAdrChk_sci + 12))
#define SCI_SSR (*(volatile Uint8 *)(syIntAdrChk_sci + 16))
#define SCI_SPTR (*(volatile Uint8 *)(syIntAdrChk_sci + 28))

#define SCIF_SMR (*(volatile Uint16 *)(syIntAdrChk_scif + 0))
#define SCIF_BRR (*(volatile Uint8 *)(syIntAdrChk_scif + 4))
#define SCIF_SCR (*(volatile Uint16 *)(syIntAdrChk_scif + 8))
#define SCIF_FTDR (*(volatile Uint8 *)(syIntAdrChk_scif + 12))
#define SCIF_FSR (*(volatile Uint16 *)(syIntAdrChk_scif + 16))
#define SCIF_FRDR (*(volatile Uint8 *)(syIntAdrChk_scif + 20))
#define SCIF_FCR (*(volatile Uint16 *)(syIntAdrChk_scif + 24))
#define SCIF_FDR (*(volatile Uint16 *)(syIntAdrChk_scif + 28))
#define SCIF_SPTR (*(volatile Uint16 *)(syIntAdrChk_scif + 32))
#define SCIF_LSR (*(volatile Uint16 *)(syIntAdrChk_scif + 36))

enum { SYINT_PORT_SCIF = 0, SYINT_PORT_SCI };

Uint8 *syIntAdrChk_sci;
Uint8 *syIntAdrChk_scif;
Sint32 syIntAdrChk_port;

// @verified - d
Sint32 syIntAdrChk_init(void) {
    volatile Sint32 wait;
    SYINT_STBCR &= 0xfe;
    wait = SYINT_STBCR;
    for (wait = 0; wait < 0x50000; wait++)
        ;
    if (SCI_SPTR & 4)
        syIntAdrChk_port = SYINT_PORT_SCIF;
    else
        syIntAdrChk_port = SYINT_PORT_SCI;
    switch (syIntAdrChk_port) {
    case SYINT_PORT_SCIF:
        syIntAdrChk_scif = (Uint8 *)0xffe80000;
        SCIF_SCR = 0;
        SCIF_FCR = 6;
        SCIF_SCR = 0;
        SCIF_SMR = 0;
        SCIF_BRR = 40;
        for (wait = 0; wait < 0x80000; wait++)
            ;
        SCIF_FCR = 0x308;
        SCIF_SCR = 0x30;
        break;
    case SYINT_PORT_SCI:
    default:
        syIntAdrChk_sci = (Uint8 *)0xffe00000;
        SCI_SCR = 0;
        SCI_SCR = 0;
        SCI_SMR = 0;
        SCI_BRR = 40;
        for (wait = 0; wait < 0x80000; wait++)
            ;
        SCI_SCR = 0x30;
        break;
    }
    return syIntAdrChk_port;
}

// @verified - d
void syIntAdrChk_putchar(char character) {
    switch (syIntAdrChk_port) {
    case SYINT_PORT_SCIF:
        while (!(SCIF_FSR & 0x20))
            ;
        SCIF_FTDR = character;
        SCIF_FSR &= ~0x20;
        SCIF_FSR &= ~0x40;
        while (!(SCIF_FSR & 0x40))
            ;
        break;
    case SYINT_PORT_SCI:
        while (!(SCI_SSR & 0x80))
            ;
        SCI_TDR = character;
        SCI_SSR &= 0x7f;
        while (!(SCI_SSR & 4))
            ;
        break;
    }
}

// @verified - d
char syIntAdrChk_getchar(void) {
    char character;
    switch (syIntAdrChk_port) {
    case SYINT_PORT_SCIF:
        while (!(SCIF_FDR & 0xff))
            ;
        character = SCIF_FRDR;
        break;
    case SYINT_PORT_SCI:
        if (SCI_SPTR & 4)
            character = '\r';
        break;
    }
    return character;
}

// @verified - d
void syIntAdrChk_finish(void) {
    switch (syIntAdrChk_port) {
    case SYINT_PORT_SCIF:
        SCIF_SCR = 0;
        SCIF_FCR = 6;
        SCIF_SMR = 0;
        SCIF_BRR = 0xff;
        SCIF_SCR = 0;
        SCIF_FSR = 0;
        SCIF_FCR = 0;
        SCIF_SPTR = 0;
        SCIF_LSR = 0;
        break;
    case SYINT_PORT_SCI:
        break;
    }
    SYINT_STBCR |= 1;
}

// @verified - d
void syIntAdrChk_prints(const char *text) {
    while (*text)
        syIntAdrChk_putchar(*text++);
}

// @verified - d
void syIntAdrChk_printh(Uint32 value) {
    Sint32 shift;
    for (shift = 28; shift >= 0; shift -= 4) {
        Uint8 digit = (value >> shift) & 15;
        if (digit > 9)
            digit += 'A' - 10;
        else
            digit += '0';
        syIntAdrChk_putchar(digit);
    }
}

#endif
