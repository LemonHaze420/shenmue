#pragma once

typedef struct {
    unsigned char unit;
    unsigned char partition;
    unsigned char connected;
    unsigned char status;
    unsigned type;
    unsigned char mounted;
    unsigned char volumeInfo[19];
    const int *lastBlock;
    unsigned char *root;
    unsigned char *fat;
    unsigned char *directory;
    unsigned reserved;
    unsigned operation;
    unsigned progress;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    unsigned work[68];
#else
    unsigned work[71];
#endif
} VMVolume;

extern VMVolume vmsfsVolumes[];
