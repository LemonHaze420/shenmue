#ifndef SHENMUE_DC_SYINTCHK_H
#define SHENMUE_DC_SYINTCHK_H

#include <sg_xpt.h>

Sint32 syIntAdrChk_init(void);
void syIntAdrChk_putchar(char character);
char syIntAdrChk_getchar(void);
void syIntAdrChk_finish(void);
void syIntAdrChk_prints(const char *text);
void syIntAdrChk_printh(Uint32 value);

#endif
