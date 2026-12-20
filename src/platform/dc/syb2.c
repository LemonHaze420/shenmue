#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

#define SYB2_BOOT_SYSTEM_ID 0x8c008000
#define SYB2_CURRENT_SYSTEM_ID 0x8c008100
#define SYB2_ISDIGIT(c) ((_ctype + 1)[(c)] & 4)

typedef struct {
    long number;
    long total;
    char product[10];
    char terminator;
} SYB2SYSTEMID;

extern const char _ctype[];
void *memcpy();

static long syBtReadSystemID(const char *src, SYB2SYSTEMID *id);
static long syBtParseDiscNumber(const char *src, long *total, long *number);

long syBtGetBootSystemID(SYB2SYSTEMID *id) {
    return syBtReadSystemID((const char *)SYB2_BOOT_SYSTEM_ID, id);
}

long syBtGetCurrentSystemID(SYB2SYSTEMID *id) {
    return syBtReadSystemID((const char *)SYB2_CURRENT_SYSTEM_ID, id);
}

static long syBtReadSystemID(const char *src, SYB2SYSTEMID *id) {
    const char *product;
    long total;
    long number;
    long result;
    if (id == 0) {
        return 0;
    }
    product = src + 64;
    result = syBtParseDiscNumber(src + 43, &total, &number);
    id->total = total;
    id->number = number;
    memcpy(id->product, product, 10);
    id->terminator = 0;
    return result;
}

static long syBtParseDiscNumber(const char *src, long *total, long *number) {
    long valid;
    long totalValue;
    long numberValue;
    long i;
    long count;
    valid = 1;
    totalValue = 0;
    numberValue = 0;
    for (i = 0; i < 2 && src[i] != '/'; i++) {
        if (!SYB2_ISDIGIT(src[i])) {
            valid = 0;
        }
        numberValue = numberValue * 10 + (src[i] - '0');
    }
    i++;
    for (count = 0; count < 2 && src[i] != ' '; i++, count++) {
        if (!SYB2_ISDIGIT(src[i])) {
            valid = 0;
        }
        totalValue = totalValue * 10 + (src[i] - '0');
    }
    *total = totalValue;
    *number = numberValue;
    return valid;
}

void syBtGetSystemIDAddress(long *boot, long *current) {
    *boot = SYB2_BOOT_SYSTEM_ID;
    *current = SYB2_CURRENT_SYSTEM_ID;
}

#endif
