#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <stddef.h>
#include <string.h>

typedef struct {
    char shortDescription[18];
    char longDescription[34];
    char applicationId[16];
    const unsigned short *palette;
    const void *icons;
    short iconCount;
    unsigned short iconSpeed;
    const void *eyecatch;
    short eyecatchType;
    const void *data;
    unsigned dataSize;
} BackupInfo;

typedef struct {
    char shortDescription[16];
    char longDescription[32];
    char applicationId[16];
    unsigned short iconCount;
    unsigned short iconSpeed;
    unsigned short eyecatchType;
    unsigned short crc;
    unsigned dataSize;
    unsigned char reserved[20];
    unsigned short palette[16];
} BackupHeader;

int buIconBytes[] = {0, 512, 1024, 1536};
int buEyecatchBytes[] = {0, 72 * 56 * 2, 512 + 72 * 56, 32 + 72 * 56 / 2};

unsigned buCalcCRC(const void *data, unsigned size);

#if !SHENMUE_S2_GCC295
static __inline__ void writeField(char *out, const char *in, int length) {
    while (length-- && *in)
        *out++ = *in++;
}

int buMakeBackupFileImage(unsigned char *image, const BackupInfo *info) {
    BackupHeader *header;
    int icons, eyecatch, eyecatchOffset, dataOffset;
    unsigned size;

    if (!info->iconCount)
        return -256;
    if ((unsigned)info->iconCount > 3)
        return -256;
    if ((unsigned)info->eyecatchType > 3)
        return -256;
    if (!info->palette)
        return -256;
    if (!info->icons)
        return -256;
    if (info->eyecatchType && !info->eyecatch)
        return -256;

    header = (BackupHeader *)image;
    memset(header, 0, offsetof(BackupHeader, palette));
    memset(header->shortDescription, ' ', 16);
    memset(header->longDescription, ' ', 32);
    memset(header->applicationId, 0, 16);
    writeField(header->shortDescription, info->shortDescription, 16);
    writeField(header->longDescription, info->longDescription, 32);
    writeField(header->applicationId, info->applicationId, 16);

    icons = buIconBytes[info->iconCount & 3];
    eyecatch = buEyecatchBytes[info->eyecatchType & 3];
    size = sizeof(BackupHeader) + icons + eyecatch + info->dataSize;
    header->iconSpeed = info->iconSpeed;
    header->iconCount = info->iconCount;

    if (info->eyecatchType && info->eyecatch) {
        header->eyecatchType = info->eyecatchType;
        eyecatchOffset = sizeof(BackupHeader) + icons;
    } else {
        header->eyecatchType = 0;
        eyecatchOffset = 0;
    }
    if (info->dataSize && info->data) {
        header->dataSize = info->dataSize;
        dataOffset = sizeof(BackupHeader) + icons + eyecatch;
    } else {
        dataOffset = 0;
        header->dataSize = 0;
    }
    if (icons) {
        memcpy(header->palette, info->palette, 32);
        memcpy(image + sizeof(BackupHeader), info->icons, icons);
    }
    if (eyecatch)
        memcpy(image + eyecatchOffset, info->eyecatch, eyecatch);
    if (info->dataSize)
        memcpy(image + dataOffset, info->data, info->dataSize);
    if (size & 511)
        memset(image + size, 0, 512 - (size & 511));
    header->crc = buCalcCRC(image, size);
    return (size >> 9) + ((size & 511) != 0);
}
#endif

int buCalcBackupFileSize(unsigned icons, unsigned eyecatch, unsigned dataSize) {
    unsigned size;
    if (!icons)
        return -256;
    if (icons > 3)
        return -256;
    if (eyecatch > 3)
        return -256;
    size = sizeof(BackupHeader) + buIconBytes[icons] + buEyecatchBytes[eyecatch] + dataSize;
    return (size >> 9) + ((size & 511) != 0);
}

int buAnalyzeBackupFileImage(BackupInfo *info, unsigned char *image) {
    BackupHeader *header = (BackupHeader *)image;
    unsigned size, crc;
    int icons, eyecatch;
    unsigned char *payload;
    unsigned short previous;
    char *dst;
    const char *src;
    int i;

    if (!header->iconCount)
        return -223;
    if ((unsigned)(short)header->iconCount > 3)
        return -223;
    if ((unsigned)(short)header->eyecatchType > 3)
        return -223;
    if (header->dataSize > 1800 * 512)
        return -223;
    icons = buIconBytes[header->iconCount];
    eyecatch = buEyecatchBytes[header->eyecatchType];
    size = sizeof(BackupHeader) + icons + eyecatch + header->dataSize;
    if (size > 1800 * 512)
        return -223;

    dst = info->shortDescription;
    src = header->shortDescription;
    for (i = 0; i < 16; ++i)
        *dst++ = *src++;
    *dst = 0;

    dst = info->longDescription;
    src = header->longDescription;
    for (i = 0; i < 32; ++i)
        *dst++ = *src++;
    *dst = 0;

    /* The native terminator lands on the first byte of palette, assigned below. */
    dst = (char *)info + offsetof(BackupInfo, applicationId);
    src = header->applicationId;
    for (i = 0; i < 16; ++i)
        *dst++ = *src++;
    *dst = 0;

    info->iconSpeed = header->iconSpeed;
    info->iconCount = header->iconCount;
    info->palette = (const unsigned short *)(image + offsetof(BackupHeader, palette));
    payload = image + sizeof(BackupHeader);
    info->icons = payload;
    payload += icons;
    info->eyecatchType = header->eyecatchType;
    if (!header->eyecatchType) {
        info->eyecatch = 0;
    } else {
        info->eyecatch = payload;
        payload += eyecatch;
    }
    info->dataSize = header->dataSize;
    if (!header->dataSize)
        info->data = 0;
    else
        info->data = payload;

    previous = header->crc;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!previous)
        return 0;
#endif
    header->crc = 0;
    crc = buCalcCRC(image, size);
    header->crc = previous;
    if (crc != previous)
        return -224;
    return 0;
}

unsigned buCalcCRC(const void *data, unsigned size) {
    const char *p = data;
    unsigned crc = 0;
    unsigned i;
    int bit;

    for (i = 0; i < size; ++i) {
        crc ^= (unsigned)*p++ << 8;
        for (bit = 0; bit < 8; ++bit) {
            if (crc & 0x8000)
                crc = (crc << 1) ^ 0x1021;
            else
                crc <<= 1;
        }
    }
    return (unsigned short)crc;
}

#endif
