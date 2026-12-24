#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "gd_driver.h"

typedef struct {
    GDFS_DAINFO info;
    Sint32 index;
} GD_AUDIO_SUBCODE;

extern const Uint16 gdDecCrcTable[256];

// @verified - d
static Uint16 gdDecCrc(Uint16 crc, const char *data, Sint32 size) {
    while (size-- > 0)
        crc = ((crc << 8) & 0xff00) ^ gdDecCrcTable[(crc >> 8) ^ (Uint8)*data++];
    return crc;
}

// @verified - d
static Sint32 gdDecCheckCrc(const char *data, Uint16 crc) {
    if (crc != (Uint16)~gdDecCrc(0, data, 10))
        return -1;
    return 0;
}

// @verified - d
static Sint32 gdDecBcdToBin(char value) {
    return ((value & 0xf0) >> 4) * 10 + (value & 15);
}

// @verified - d
static Sint32 gdDecMsfToFad(const char *msf) {
    Sint32 minute = gdDecBcdToBin(*msf++);
    Sint32 second = gdDecBcdToBin(*msf++);
    return (minute * 60 + second) * 75 + gdDecBcdToBin(*msf);
}

// @verified - d
Sint32 gdFsDecodeAudio(void *sector, GD_AUDIO_SUBCODE *audio) {
    char *source = sector;
    char p[12];
    char q[12];
    Sint32 i, bit;
    if (*source)
        return -1;
    if ((source[2] << 8) + source[3] != 100)
        return -2;
    source += 4;
    for (i = 0; i < 12; i++) {
        p[i] = 0;
        q[i] = 0;
        for (bit = 7; bit >= 0; bit--) {
            if (bit == 7)
                q[i] |= (*source++ & 0x40) << 1;
            else
                q[i] |= (*source++ & 0x40) >> (6 - bit);
        }
        if ((q[0] & 15) != 1)
            return -5;
    }
    if (gdDecCheckCrc(q, (q[10] << 8) | (Uint8)q[11]))
        return -3;
    audio->info.track = gdDecBcdToBin(q[1]);
    audio->info.min = gdDecBcdToBin(q[3]);
    audio->info.sec = gdDecBcdToBin(q[4]);
    audio->info.frame = gdDecBcdToBin(q[5]);
    audio->info.fad = (q[0] << 24) | gdDecMsfToFad(q + 7);
    audio->index = gdDecBcdToBin(q[2]);
    return 0;
}

#endif
