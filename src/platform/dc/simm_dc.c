#include "platform/dc/simm_dc.h"
#include "common/types_dc.h"
#include <string.h>
#define SHENMUE_SIMM_MEMCPY memcpy
#define SHENMUE_SIMM_NULL 0

int32_t SIMM_CompareNames(const char *left, const char *right) {
    for (;;) {
        const int8_t a = (int8_t)(SIMM_UppercaseAscii((int8_t)(*left++)));
        const int8_t b = (int8_t)(SIMM_UppercaseAscii((int8_t)(*right++)));
        if (a > b)
            return 1;
        if (a < b)
            return -1;
        if (!a)
            return 0;
    }
}

int32_t SIMM_NamesEqual(const char *left, const char *right) {
    if (!SIMM_CompareNames(left, right))
        return 1;
    return 0;
}

const SimmEntry *SIMM_ResolveFile(const SHEN_BYTE *root, const char *directory, const char *filename) {
    const void *entry = SIMM_FindDirectory(root, directory);
    if (entry)
        entry = SIMM_FindEntry((const SHEN_BYTE *)(entry), filename);
    return (const SimmEntry *)(entry);
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SIMM_NoOp_0(void) {
}
#endif

int32_t SIMM_UppercaseAscii(int32_t value) {
    if (value >= 'a' && value <= 'z')
        value -= 'a' - 'A';
    return value;
}

const SimmEntry *SIMM_FindEntry(const SHEN_BYTE *table, const char *name) {
    while (*table != (SHEN_BYTE)(0)) {
        if (SIMM_NamesEqual(((const SimmEntry *)(table))->name, name))
            return (const SimmEntry *)(table);
        table += sizeof(SimmEntry);
    }
    return SHENMUE_SIMM_NULL;
}

const SHEN_BYTE *SIMM_FindDirectory(const SHEN_BYTE *root, const char *path) {
    const SHEN_BYTE *table;
    if (!path)
        path = "";
    else if (*path == '/' || *path == '\\')
        ++path;
    table = root;
    while (*path && table) {
        char component[16];
        int32_t length;
        for (length = 0; length < 13; ++length, ++path) {
            component[length] = *path;
            if (!component[length])
                break;
            if (component[length] == '/' || component[length] == '\\') {
                ++path;
                break;
            }
        }
        component[length] = '\0';
        table = (const SHEN_BYTE *)(SIMM_FindEntry(table, component));
        if (!table) {
            g_simmError = 1;
            break;
        }
        if (((const SimmEntry *)table)->type != 1) {
            g_simmError = 1;
            table = SHENMUE_SIMM_NULL;
            break;
        }
        table = root + ((const SimmEntry *)table)->offset;
    }
    return table;
}

const SHEN_BYTE *SIMM_GetRoot(const void *buffer) {
    union {
        char bytes[4];
        uint32_t value;
    } identifier;
    if (!buffer)
        return SHENMUE_SIMM_NULL;
    identifier.bytes[0] = 'S';
    identifier.bytes[1] = 'I';
    identifier.bytes[2] = 'M';
    identifier.bytes[3] = 'M';
    if (*(const uint32_t *)(buffer) != identifier.value)
        return SHENMUE_SIMM_NULL;
    return (const SHEN_BYTE *)(buffer) + 4;
}

int32_t SIMM_GetEntrySize(const void *buffer, const char *directory, const char *filename, uint32_t *size) {
    const SHEN_BYTE *const root = SIMM_GetRoot(buffer);
    const SimmEntry *const entry = root ? SIMM_ResolveFile(root, directory, filename) : SHENMUE_SIMM_NULL;
    if (!entry) {
        *size = 0;
        return 0;
    }
    if (entry->type == 3) {
        SHENMUE_SIMM_MEMCPY(size, root + entry->offset + entry->size - 4, sizeof(*size));
        return 3;
    }
    *size = entry->size;
    return 2;
}

const SHEN_BYTE *SIMM_GetEntryData(const void *buffer, const char *directory, const char *filename) {
    const SHEN_BYTE *const root = SIMM_GetRoot(buffer);
    if (root) {
        const SimmEntry *const entry = SIMM_ResolveFile(root, directory, filename);
        if (entry)
            return root + entry->offset;
    }
    g_simmError = 2;
    return SHENMUE_SIMM_NULL;
}

#undef SHENMUE_SIMM_MEMCPY
#undef SHENMUE_SIMM_NULL

