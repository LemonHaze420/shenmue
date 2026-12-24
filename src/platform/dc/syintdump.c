#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "syintchk.h"

#define SYINT_EXPEVT (*(volatile Uint32 *)0xff000024)

enum {
    SYINT_REG_DBR = 0,
    SYINT_REG_R15,
    SYINT_REG_BANK,
    SYINT_REG_FR = 10,
    SYINT_REG_XF = 26,
    SYINT_REG_FPUL = 42,
    SYINT_REG_FPSCR,
    SYINT_REG_R0 = 45,
    SYINT_REG_R8 = 53,
    SYINT_REG_MACL = 60,
    SYINT_REG_MACH,
    SYINT_REG_VBR,
    SYINT_REG_GBR,
    SYINT_REG_PR,
    SYINT_REG_PC,
    SYINT_REG_SR
};

const Uint32 sygIntAdrChk_adress[69] = {
    0xff000010, 0xff00001c, 0xff000038, 0xff00003c, 0xffa00000, 0xffa00004, 0xffa00010, 0xffa00014,
    0xffa0001c, 0xffa00020, 0xffa00028, 0xffa0002c, 0xffa00030, 0xffa00034, 0xffa0003c, 0xffa00040,
    0xa05f6800, 0xa05f6804, 0xa05f6810, 0xa05f6814, 0xa05f6c04, 0xa05f6c10, 0xa05f7404, 0xa05f7408,
    0xa05f740c, 0xa05f7800, 0xa05f7804, 0xa05f7808, 0xa05f780c, 0xa05f7810, 0xa05f7820, 0xa05f7824,
    0xa05f7828, 0xa05f782c, 0xa05f7830, 0xa05f7840, 0xa05f7844, 0xa05f7848, 0xa05f784c, 0xa05f7850,
    0xa05f7860, 0xa05f7864, 0xa05f7868, 0xa05f786c, 0xa05f7870, 0xa05f7c00, 0xa05f7c04, 0xa05f7c08,
    0xa05f7c0c, 0xa05f7c10, 0xa05f8020, 0xa05f802c, 0xa05f8044, 0xa05f8048, 0xa05f8050, 0xa05f8054,
    0xa05f8058, 0xa05f805c, 0xa05f8060, 0xa05f8064, 0xa05f8124, 0xa05f8128, 0xa05f812c, 0xa05f8130,
    0xa05f8134, 0xa05f8138, 0xa05f8148, 0xa05f814c, 0xa05f8150
};

Uint32 *syIntChkDumpWork;

static void syIntAdrChk_dumpline(const char *title, Sint32 first, Sint32 count);

// @verified - d
void syIntChkDump(Uint16 event, Uint32 *registers) {
    Sint32 port, i;
    Uint32 macl;
    switch (event) {
    case 0x300:
    case 0x340:
    case 0x380:
    case 0x3c0:
        syIntChkDumpWork = registers;
        port = syIntAdrChk_init();
        syIntAdrChk_prints("\r\n --- ADDRESS CHECKER TRAP --- \r\n");
        syIntAdrChk_dumpline("FR0-7:    ", SYINT_REG_FR, 8);
        syIntAdrChk_dumpline("FR8-15:   ", SYINT_REG_FR + 8, 8);
        syIntAdrChk_dumpline("FR0-7(B): ", SYINT_REG_XF, 8);
        syIntAdrChk_dumpline("FR8-15(B):", SYINT_REG_XF + 8, 8);
        syIntAdrChk_prints("FPUL: ");
        syIntAdrChk_printh(syIntChkDumpWork[SYINT_REG_FPUL]);
        syIntAdrChk_prints(" FPSCR: ");
        syIntAdrChk_printh(syIntChkDumpWork[SYINT_REG_FPSCR]);
        syIntAdrChk_dumpline("\r\nR0-7:     ", SYINT_REG_R0, 8);
        macl = syIntChkDumpWork[SYINT_REG_MACL];
        syIntChkDumpWork[SYINT_REG_MACL] = syIntChkDumpWork[SYINT_REG_R15];
        syIntAdrChk_dumpline("R8-15:    ", SYINT_REG_R8, 8);
        syIntChkDumpWork[SYINT_REG_MACL] = macl;
        syIntAdrChk_dumpline("\r\nR0-7(B):  ", SYINT_REG_BANK, 8);
        syIntAdrChk_prints("MACL: ");
        syIntAdrChk_printh(syIntChkDumpWork[SYINT_REG_MACL]);
        syIntAdrChk_prints(" MACH: ");
        syIntAdrChk_printh(syIntChkDumpWork[SYINT_REG_MACH]);
        syIntAdrChk_prints("\r\nVBR: ");
        syIntAdrChk_printh(syIntChkDumpWork[SYINT_REG_VBR]);
        syIntAdrChk_prints(" GBR: ");
        syIntAdrChk_printh(syIntChkDumpWork[SYINT_REG_GBR]);
        syIntAdrChk_prints(" DBR: ");
        syIntAdrChk_printh(syIntChkDumpWork[SYINT_REG_DBR]);
        syIntAdrChk_prints("\r\nPR: ");
        syIntAdrChk_printh(syIntChkDumpWork[SYINT_REG_PR]);
        syIntAdrChk_prints(" PC: ");
        syIntAdrChk_printh(syIntChkDumpWork[SYINT_REG_PC]);
        syIntAdrChk_prints(" SR: ");
        syIntAdrChk_printh(syIntChkDumpWork[SYINT_REG_SR]);
        for (i = 0; i < 69; i++) {
            Uint32 address;
            if (!(i & 3))
                syIntAdrChk_prints("\r\n");
            address = sygIntAdrChk_adress[i];
            syIntAdrChk_printh(address);
            syIntAdrChk_prints(":");
            syIntAdrChk_printh(*(Uint32 *)address);
            syIntAdrChk_prints(" ");
        }
        syIntAdrChk_prints("\r\n");
        if (port == 0)
            syIntAdrChk_prints("Please, cancel the interrupt from ADRESS CHECKER,\r\n then hit RETURN key.");
        else
            syIntAdrChk_prints("Please, cancel the interrupt from ADRESS CHECKER.");
        while (syIntAdrChk_getchar() != '\r')
            ;
        SYINT_EXPEVT = event;
        syIntAdrChk_finish();
        break;
    }
}

// @verified - d
static void syIntAdrChk_dumpline(const char *title, Sint32 first, Sint32 count) {
    Sint32 i;
    syIntAdrChk_prints(title);
    for (i = first; i < first + count; i++) {
        syIntAdrChk_printh(syIntChkDumpWork[i]);
        syIntAdrChk_prints(" ");
    }
    syIntAdrChk_prints("\r\n");
}

#endif
