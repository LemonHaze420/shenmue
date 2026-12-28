#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define SYBTCFG_FM_PARTITION 2
#define SYBTCFG_FM_BLOCK 5
#define SYBTCFG_FM_UNFORMATTED -8
#define SYBTCFG_FM_BUSY 2
#define SYBTCFG_FM_DONE 1

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *syBtCfggBuild = "\nsyBtCfg Ver 1.03 Build:Oct 21 2000 19:30:14\n";
#else
const char *syBtCfggBuild = "\nsyBtCfg Ver 1.03 Build:Feb 20 2001 11:44:25\n";
#endif

long fmMngInit(long partition, void *work);
long fmMngFormat(long mode);
long fmMngRead(long block, unsigned char *buffer);
long fmMngWrite(long block, unsigned char *buffer);
long fmMngExecServer(void);
unsigned char *kbCfgGetId(void);

long syBtCfgSet(long mode, void *work) {
    unsigned char buffer[60];
    unsigned char *dst;
    unsigned char *src;
    unsigned char *field;
    long result;
    long count;
    long i;
    result = fmMngInit(SYBTCFG_FM_PARTITION, work);
    if (result == SYBTCFG_FM_UNFORMATTED) {
        result = fmMngFormat(0);
    }
    if (result != 0) {
        return -1;
    }
    if (fmMngRead(SYBTCFG_FM_BLOCK, buffer) != 0) {
        return -1;
    }
    do {
        result = fmMngExecServer();
    } while (result == SYBTCFG_FM_BUSY);
    if (result != SYBTCFG_FM_DONE) {
        return -1;
    }
    dst = kbCfgGetId() + 16;
    if (mode == 0) {
        src = buffer;
        for (count = 0; count < 8; count++) {
            *dst++ = *src++;
        }
    } else {
        field = buffer + 7;
        dst += 7;
        for (i = 0; i < 5; i++) {
            if (mode & 1) {
                *field = *dst;
                if (i == 4) {
                    *--field = *--dst;
                    *--field = *--dst;
                    *--field = *--dst;
                }
            }
            mode >>= 1;
            field--;
            dst--;
        }
        if (fmMngWrite(SYBTCFG_FM_BLOCK, buffer) != 0) {
            return -1;
        }
        do {
            result = fmMngExecServer();
        } while (result == SYBTCFG_FM_BUSY);
        if (result != SYBTCFG_FM_DONE) {
            return -1;
        }
    }
    return 0;
}

#endif
