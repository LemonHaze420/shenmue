#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define SYEXTCHK_G2_ISTERR (*(volatile unsigned long *)0xa05f6908)
#define SYEXTCHK_G2_TIMEOUT 0x8000000
#define SYEXTCHK_MODEM_ID 0xa0600004
#define SYEXTCHK_MODEM_INFO 0xa0600000
#define SYEXTCHK_MMB_ZIP 0xa1000400
#define SYEXTCHK_MMB_USB 0xa1000800
#define SYEXTCHK_LAN 0xa1001400
#define SYEXTCHK_SYNC_DEV_ID 0x53504147

long syG2Read(void *src, void *dst, unsigned long size, long count, long srcinc, long dstinc);
long syG2Write(void *src, void *dst, unsigned long size, long count, long srcinc, long dstinc);
void syExtChkClearG2TimeOut(void);
long syExtChkConnectSyncDev(unsigned long addr);
long syExtChkDisableInterrupt(unsigned long addr);
long syExtChkDisableSyncDev(unsigned long addr);

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *const sygExtChkBuild = "\nsyExtChk Ver 2.02 Build:Oct 21 2000 19:30:17\n";
#else
const char *const sygExtChkBuild = "\nsyExtChk Ver 2.02 Build:Feb 20 2001 11:44:26\n";
#endif
long sygExtChkInitFlg = 0;
long sygExtChkModemSpeed = -2;
long sygExtChkModemCountry = -2;
long sygExtChkConnectModem = 0;
long sygExtChkConnectMMBZip = 0;
long sygExtChkConnectMMBUSB = 0;
long sygExtChkConnectLAN = 0;

static __inline__ unsigned long syextchk_get_sr(void) {
    unsigned long sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return sr;
}

static __inline__ void syextchk_set_sr(unsigned long sr) {
    __asm__ volatile("ldc %0,sr" : : "r"(sr));
}

static __inline__ unsigned long syextchk_get_imask(void) {
    return (syextchk_get_sr() & 0xf0) >> 4;
}

static __inline__ void syextchk_disable(void) {
    syextchk_set_sr(syextchk_get_sr() | 0xf0);
}

static __inline__ void syextchk_set_imask(unsigned long imask) {
    syextchk_set_sr((syextchk_get_sr() & ~0xf0) | (imask << 4));
}

long syExtChkInit(void) {
    unsigned char id[2];
    unsigned long type;
    unsigned long addr;
    if (sygExtChkInitFlg != 0) {
        return -1;
    }
    syExtChkClearG2TimeOut();
    if (syG2Read((void *)SYEXTCHK_MODEM_ID, &id[0], 1, 1, 0, 0) != 0) {
        return -1;
    }
    if (syG2Read((void *)SYEXTCHK_MODEM_INFO, &id[1], 1, 1, 0, 0) != 0) {
        return -1;
    }
    if (id[0] == 0x10) {
        sygExtChkConnectModem = -1;
        type = id[1] & 0xc0;
        if (type == 0x00) {
            sygExtChkModemSpeed = 1;
        } else if (type == 0x40) {
            sygExtChkModemSpeed = 2;
        } else {
            sygExtChkModemSpeed = -1;
        }
        type = id[1] & 0x0f;
        if (type == 0) {
            sygExtChkModemCountry = 1;
        } else if (type == 2) {
            sygExtChkModemCountry = 2;
        } else if (type == 6) {
            sygExtChkModemCountry = 3;
        } else if (type == 13) {
            sygExtChkModemCountry = 4;
        } else {
            sygExtChkModemCountry = -1;
        }
    }
    addr = SYEXTCHK_MMB_ZIP;
    if (syExtChkConnectSyncDev(addr) == 1) {
        syExtChkDisableInterrupt(addr);
        syExtChkDisableSyncDev(addr);
        sygExtChkConnectMMBZip = -1;
    }
    addr = SYEXTCHK_MMB_USB;
    if (syExtChkConnectSyncDev(addr) == 1) {
        syExtChkDisableInterrupt(addr);
        syExtChkDisableSyncDev(addr);
        sygExtChkConnectMMBUSB = -1;
    }
    addr = SYEXTCHK_LAN;
    if (syExtChkConnectSyncDev(addr) == 1) {
        syExtChkDisableInterrupt(addr);
        syExtChkDisableSyncDev(addr);
        sygExtChkConnectLAN = -1;
    }
    syExtChkClearG2TimeOut();
    sygExtChkInitFlg = -1;
    return 0;
}

long syExtChkExit(void) {
    unsigned long addr;
    if (sygExtChkInitFlg != -1) {
        return -1;
    }
    if (sygExtChkConnectMMBZip == -1) {
        addr = SYEXTCHK_MMB_ZIP;
        syExtChkDisableInterrupt(addr);
        syExtChkDisableSyncDev(addr);
    }
    if (sygExtChkConnectMMBUSB == -1) {
        addr = SYEXTCHK_MMB_USB;
        syExtChkDisableInterrupt(addr);
        syExtChkDisableSyncDev(addr);
    }
    if (sygExtChkConnectLAN == -1) {
        addr = SYEXTCHK_LAN;
        syExtChkDisableInterrupt(addr);
        syExtChkDisableSyncDev(addr);
    }
    syExtChkClearG2TimeOut();
    sygExtChkInitFlg = 0;
    sygExtChkModemSpeed = -2;
    sygExtChkModemCountry = -2;
    sygExtChkConnectModem = 0;
    sygExtChkConnectMMBZip = 0;
    sygExtChkConnectMMBUSB = 0;
    sygExtChkConnectLAN = 0;
    return 0;
}

long syExtChkConnect(long device) {
    if (sygExtChkInitFlg == -1) {
        if (device == 1) {
            if (sygExtChkConnectModem == -1) {
                return 0;
            }
            return -1;
        } else if (device == 2) {
            if (sygExtChkConnectMMBZip == -1) {
                return 0;
            }
            return -1;
        } else if (device == 3) {
            if (sygExtChkConnectMMBUSB == -1) {
                return 0;
            }
            return -1;
        } else if (device == 4) {
            if (sygExtChkConnectLAN == -1) {
                return 0;
            }
            return -1;
        }
    }
    return -2;
}

long syExtChkModemCountry(void) {
    return sygExtChkModemCountry;
}

long syExtChkModemSpeed(void) {
    return sygExtChkModemSpeed;
}

void syExtChkClearG2TimeOut(void) {
    unsigned long imask;
    imask = syextchk_get_imask();
    syextchk_disable();
    SYEXTCHK_G2_ISTERR |= SYEXTCHK_G2_TIMEOUT;
    syextchk_set_imask(imask);
}

long syExtChkConnectSyncDev(unsigned long addr) {
    unsigned long id;
    unsigned long status;
    unsigned long imask;
    id = 0;
    syExtChkClearG2TimeOut();
    if (syG2Read((void *)addr, &id, 4, 1, 1, 1) != 0) {
        return 0;
    }
    imask = syextchk_get_imask();
    syextchk_disable();
    status = SYEXTCHK_G2_ISTERR;
    syextchk_set_imask(imask);
    if (status & SYEXTCHK_G2_TIMEOUT) {
        syExtChkClearG2TimeOut();
        return 0;
    }
    if (id == SYEXTCHK_SYNC_DEV_ID) {
        return 1;
    }
    return 0;
}

long syExtChkDisableInterrupt(unsigned long addr) {
    unsigned long value;
    unsigned long imask;
    long result;
    value = 0;
    imask = syextchk_get_imask();
    syextchk_disable();
    result = syG2Write(&value, (void *)(addr + 20), 4, 1, 1, 1);
    syextchk_set_imask(imask);
    if (result != 0) {
        return 0;
    }
    return 1;
}

long syExtChkDisableSyncDev(unsigned long addr) {
    unsigned long value;
    unsigned long imask;
    long result;
    value = ((addr & 0xff00) << 8) | 0x5a00a500;
    imask = syextchk_get_imask();
    syextchk_disable();
    result = syG2Write(&value, (void *)(addr + 24), 4, 1, 1, 1);
    syextchk_set_imask(imask);
    if (result != 0) {
        return 0;
    }
    return 1;
}

#endif
