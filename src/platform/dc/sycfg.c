#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define SYCFG_LANGUAGE (*(volatile char *)0x8c00007d)
#define SYCFG_SOUND_MODE (*(volatile char *)0x8c00007e)
#define SYCFG_READ 0
#define SYCFG_WRITE_SOUND_MODE 2

void *sygCfgBufAddr = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *sygCfgBuild = "\nsyCfg Ver 1.15 Build:Oct 21 2000 19:31:08\n";
#else
const char *sygCfgBuild = "\nsyCfg Ver 1.15 Build:Feb 20 2001 11:44:59\n";
#endif

long syBtCfgSet(long mode, void *buffer);
long kbCfgIni(long mode);
unsigned char *kbCfgGetId(void);
void *memcpy();

long syCfgGetDefaultLanguage(long *language);
unsigned char *syCfgGetIDAddress(void);
long syCfgIIDCheckSum(unsigned char *id);

long syCfgInit(void *buffer) {
    if (buffer == 0) {
        return -1;
    }
    sygCfgBufAddr = buffer;
    return 0;
}

long syCfgExit(void) {
    sygCfgBufAddr = 0;
    return 0;
}

long syCfgSetSoundMode(unsigned long mode) {
    if (sygCfgBufAddr == 0 || mode > 1) {
        return -1;
    }
    SYCFG_SOUND_MODE = mode;
    if (syBtCfgSet(SYCFG_WRITE_SOUND_MODE, sygCfgBufAddr) == -1) {
        return -1;
    }
    return 0;
}

long syCfgGetSoundMode(long *mode) {
    char sound;
    if (mode == 0) {
        return -1;
    }
    *mode = 0;
    if (sygCfgBufAddr == 0) {
        return -1;
    }
    if (syBtCfgSet(SYCFG_READ, sygCfgBufAddr) == -1) {
        return -1;
    }
    sound = SYCFG_SOUND_MODE;
    if (sound == 0) {
        *mode = sound;
    } else if (sound == 1) {
        *mode = 1;
    } else {
        return -1;
    }
    return 0;
}

long syCfgGetCountryCode(long *code) {
    unsigned char *id;
    if (code == 0) {
        return -1;
    }
    *code = '0';
    id = syCfgGetIDAddress();
    if (id == 0) {
        return -1;
    }
    *code = (char)id[10];
    return 0;
}

static long syCfgDefaultToLanguage(long code) {
    return code - '0';
}

long syCfgGetLanguage(long *language) {
    long code;
    char value;
    if (language == 0) {
        return -1;
    }
    *language = 0;
    if (sygCfgBufAddr == 0) {
        return -1;
    }
    if (syBtCfgSet(SYCFG_READ, sygCfgBufAddr) == -1) {
        return -1;
    }
    value = SYCFG_LANGUAGE;
    if (value == -1) {
        syCfgGetDefaultLanguage(&code);
        if (code == -1) {
            *language = 1;
        } else {
            *language = syCfgDefaultToLanguage(code);
        }
    } else {
        *language = value;
    }
    return 0;
}

long syCfgGetDefaultLanguage(long *language) {
    unsigned char *id;
    if (language == 0) {
        return -1;
    }
    *language = 0;
    id = syCfgGetIDAddress();
    if (id == 0) {
        return -1;
    }
    *language = (char)id[11];
    return 0;
}

long syCfgGetBroadcastType(long *type) {
    unsigned char *id;
    if (type == 0) {
        return -1;
    }
    *type = '0';
    id = syCfgGetIDAddress();
    if (id == 0) {
        return -1;
    }
    *type = (char)id[12];
    return 0;
}

// @verified - d
long syCfgGetIndividualID(unsigned char *individual) {
    unsigned char *id;
    unsigned char *source;
    unsigned long size;
    if (individual == 0) {
        return 0;
    }
    kbCfgIni(0);
    source = kbCfgGetId();
    id = source;
    source += 2;
    size = 6;
    memcpy(individual, source, size);
    return syCfgIIDCheckSum(id) ? 1 : 2;
}

unsigned char *syCfgGetIDAddress(void) {
    if (kbCfgIni(0) != 0) {
        return 0;
    }
    return kbCfgGetId();
}

long syCfgIIDCheckSum(unsigned char *id) {
    unsigned char check;
    unsigned char sum;
    long total;
    long i;
    check = id[0];
    sum = id[1];
    total = 0;
    for (i = 0; i < 6; i++) {
        total += id[i + 2];
    }
    if ((unsigned char)total == sum && (unsigned char)~sum == check) {
        return 1;
    }
    return 0;
}

#endif
