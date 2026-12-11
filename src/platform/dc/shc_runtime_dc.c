#include "shenmue_dc.h"

#if defined(SHENMUE_S1_SHC) && !defined(__GNUC__) && !defined(__cplusplus)

#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include "common/matrix_stack_dc.h"

uint8_t g_CurrentMatrixStackIdx;
MatrixStackTable g_matrixStack;
#pragma section ALIGN32
TemporaryMatrixStacks g_temporaryMatrixStacks = {0};
#pragma section
#pragma section ALIGN32END
unsigned char g_shcImageEnd[32];
#pragma section

void shenmue_dc_runtime_initialize(void);
int shenmue_dc_entry(void);

void InitializeTransformConstants(void);

void shenmue_dc_signed_divide(void);

void shenmue_dc_signed_modulo(void);

int32_t shenmue_dc_execute_scn3(void *entrypoint, void *context, void *functionInfo, void *stack, void *window);

void ShcPurgeCacheLine(uintptr_t address);

void ShcNop8(void);

void ShcNop9(void);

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

int snprintf(char *destination, size_t size, const char *format, ...) {
    char buffer[1024];
    va_list arguments;
    int length;
    size_t count;
    size_t index;
    va_start(arguments, format);
    length = vsprintf(buffer, format, arguments);
    va_end(arguments);
    if (size) {
        count = length < 0 ? 0 : (size_t)(length);
        if (count > size - 1)
            count = size - 1;
        for (index = 0; index < count; ++index)
            destination[index] = buffer[index];
        destination[count] = 0;
    }
    return length;
}

void abort(void) {
    for (;;) {
    }
}

int32_t shenmue_sdk_vsprintf(char *destination, const char *format, const void *arguments) {
    return vsprintf(destination, format, (char *)(arguments));
}

int main(void) {
    shenmue_dc_runtime_initialize();
    return shenmue_dc_entry();
}

#endif
