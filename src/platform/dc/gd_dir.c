#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "gd_driver.h"

#define GD_RECORD_MIN_SIZE 34

// @verified - d
static char gdFsToUpper(char c) {
    if (c >= 'a' && c <= 'z')
        c -= 32;
    return c;
}

// @verified - d
void gdFsCopy(const void *source, void *dest, Sint32 size) {
    const char *from = source;
    char *to = dest;
    while (size > 0) {
        *to++ = *from++;
        size--;
    }
}

// @verified - d
Sint32 gdFsCompare(const char *a, const char *b, Sint32 count) {
    for (; count > 0; count--) {
        if (*a) {
            if (gdFsToUpper(*a++) != gdFsToUpper(*b++))
                return 0;
        } else {
            if (!*b)
                return 1;
            return 0;
        }
    }
    return 1;
}

// @verified - d
static Sint32 gdFsStringEqual(const char *a, const char *b) {
    while (*a) {
        if (*a++ != *b++)
            return 0;
    }
    if (*b)
        return 0;
    return 1;
}

// @verified - d
static Sint32 gdFsStringEqualNoCase(const char *a, const char *b) {
    while (*a) {
        if (gdFsToUpper(*a++) != gdFsToUpper(*b++))
            return 0;
    }
    if (*b)
        return 0;
    return 1;
}

// @verified - d
Sint32 gdFsNameLength(const char *name, const char *stop) {
    Sint32 length = 0;
    const char *p;
    while (*name) {
        for (p = stop; *p; p++) {
            if (*name == *p)
                return length;
        }
        name++;
        length++;
    }
    return length;
}

// @verified - d
static Sint32 gdFsNameHash(const char *name) {
    Uint32 sum = 218;
    while (*name)
        sum += (Uint8)gdFsToUpper(*name++);
    return (sum >> 2) & 0xff;
}

// @verified - d
Sint32 gdFsParseRecord(const void *record, GDFS_DIRREC_ENT *entry) {
    const Uint8 *source = record;
    Sint32 length;
    if (*source < GD_RECORD_MIN_SIZE)
        return 0;
    gdFsCopy(source + 2, &entry->fad, 4);
    gdFsCopy(source + 10, &entry->fsize, 4);
    entry->flag = source[25];
    length = source[32];
    if (!(entry->flag & GDD_FF_DIRECTORY))
        length -= 2;
    gdFsCopy(source + 33, entry->fname, length);
    entry->fname[length] = 0;
    if (entry->flag & GDD_FF_DIRECTORY) {
        if (entry->fname[0] == 0) {
            entry->fname[0] = '.';
        } else if (entry->fname[0] == 1) {
            entry->fname[0] = '.';
            entry->fname[1] = '.';
            entry->fname[2] = 0;
        }
    }
    entry->sid = gdFsNameHash((char *)entry->fname);
    return *source;
}

// @verified - d
Sint32 gdFsFindRecord(const char *name, GDFS_DIRREC dir, Sint32 flag) {
    Sint32 count = dir->dir_num;
    GDFS_DIRREC_ENT *entry = dir->dirrec_tbl;
    Uint8 hash = gdFsNameHash(name);
    Sint32 i;
    for (i = 0; i < count; i++, entry++) {
        if (entry->sid == hash) {
            if (flag == 1) {
                if (gdFsStringEqual(name, (char *)entry->fname) == 1)
                    return i + 1;
            } else {
                if (gdFsStringEqualNoCase(name, (char *)entry->fname) == 1)
                    return i + 1;
            }
        }
    }
    return 0;
}

#endif
