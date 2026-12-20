#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

void kbCfgIni(long mode);
char *kbCfgGetId(void);
long syCblCheckCable(void);

long syCblCheckBroadcast(void) {
    char *id;
    kbCfgIni(0);
    id = kbCfgGetId();
    switch (id[12]) {
    case '1':
        return 1;
    case '2':
        return 2;
    case '3':
        return 3;
    case '0':
    default:
        return 0;
    }
}

long syCblCheck(void) {
    long cable;
    long broadcast;
    cable = syCblCheckCable();
    broadcast = syCblCheckBroadcast();
    if (cable == 0) {
        return 1;
    }
    switch (broadcast) {
    case 1:
    case 3:
        return 2;
    case 0:
    case 2:
    default:
        return 0;
    }
}

#endif
