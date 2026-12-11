#include "shenmue_dc.h"
#include <stdarg.h>
#include <stdio.h>
#include "common/matrix_stack_dc.h"
#include "dc_host_cpu.h"

uint8_t g_CurrentMatrixStackIdx;
MatrixStackTable g_matrixStack;
TemporaryMatrixStacks g_temporaryMatrixStacks = {0};
unsigned char g_shcImageEnd[32];
float dc_host_xmtrx[4][4];

int strcasecmp(const char *a, const char *b) {
    int left;
    int right;
    do {
        left = (unsigned char)(*a++);
        right = (unsigned char)(*b++);
        if (left >= 'A' && left <= 'Z')
            left += 'a' - 'A';
        if (right >= 'A' && right <= 'Z')
            right += 'a' - 'A';
    } while (left && left == right);
    return left - right;
}

int32_t shenmue_sdk_vsprintf(char *destination, const char *format, const void *arguments) {
    return vsprintf(destination, format, (va_list)(arguments));
}

void mwRnaSetupSnd(const void *interface, void *object) {
}

unsigned s2_host_get_status(void);
void s2_host_set_status(unsigned value);
void s2_host_flush_store_queue(const volatile void *memory);
static uint32_t g_hostFpscr = 0x00040001U;

uint32_t dc_host_get_cr(void) {
    return s2_host_get_status();
}

void dc_host_set_cr(uint32_t value) {
    s2_host_set_status(value);
}

uint32_t dc_host_get_fpscr(void) {
    return g_hostFpscr;
}

void dc_host_set_fpscr(uint32_t value) {
    g_hostFpscr = value;
}

void dc_host_trapa(uint32_t number) {
    fprintf(stderr, "dc host: trapa %u\n", number);
    abort();
}

void dc_host_prefetch(const void *address) {
    if ((((uintptr_t)(address)) & 0xfc000000U) == 0xe0000000U)
        s2_host_flush_store_queue(address);
}

void ShcPurgeCacheLine(uintptr_t address) {
}

void ShcNop8(void) {
}

void ShcNop9(void) {
}

int32_t kmfSetFatalErrorCallback(void (*callback)(void)) {
    return 0;
}

void njInitPrint(uint32_t *texture, uint32_t size, uint32_t attributes) {
}

void njPrintC(int32_t location, const char *text) {
}
