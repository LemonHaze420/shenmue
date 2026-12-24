#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <sg_pad.h>

typedef struct {
    Uint32 type;
    Uint32 reserved;
    Uint8 data[8];
} PdConditionData;

extern Sint32 pdgLogic;
extern Uint8 pdgThOn;
extern Uint8 pdgThOff;
const char pdgNoneName[] = "(no device)";
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
char pdgAnalogL[24];
char pdgAnalogR[24];
const char pdgUnknownName[] = "(no device)";
const Sint32 pdgIntHandlerNo = 5;
#endif

// @verified - d
PDS_PERIPHERAL *pdClearPeripheral(PDS_PERIPHERAL *peripheral) {
    Uint32 idle;

    peripheral->id = 0;
    peripheral->support = 0;
    idle = pdgLogic;
    if (!idle) {
        peripheral->on = idle;
        peripheral->off = 0xffffffff;
    } else {
        idle = 0xffffffff;
        peripheral->on = idle;
        peripheral->off = 0;
    }
    peripheral->release = peripheral->press = idle;
    peripheral->x1 = peripheral->y1 = peripheral->x2 = peripheral->y2 = peripheral->l = peripheral->r = 0;
    peripheral->extend = 0;
    peripheral->name = pdgNoneName;
    return peripheral;
}

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
void pdConvertCondition(PDS_PERIPHERAL *peripheral, const PdConditionData *condition, Uint32 port) {
    const Uint8 *data = condition->data;
    Uint32 on;
    Uint32 high;

    on = data[0];
    high = (data[1] << 8) | 0xffff0000;
    on |= high;
    if (data[3] >= pdgThOn) {
        on &= ~PDD_DGT_TL;
        pdgAnalogL[port] = 1;
    } else if (data[3] <= pdgThOff) {
        on |= PDD_DGT_TL;
        pdgAnalogL[port] = 0;
    } else if (pdgAnalogL[port]) {
        on &= ~PDD_DGT_TL;
    }
    if (data[2] >= pdgThOn) {
        on &= ~PDD_DGT_TR;
        pdgAnalogR[port] = 1;
    } else if (data[2] <= pdgThOff) {
        on |= PDD_DGT_TR;
        pdgAnalogR[port] = 0;
    } else if (pdgAnalogR[port]) {
        on &= ~PDD_DGT_TR;
    }
    if (!pdgLogic)
        on = ~on;
    peripheral->on = on;
    peripheral->r = peripheral->support & PDD_DEV_SUPPORT_AR ? data[2] : 0;
    peripheral->l = peripheral->support & PDD_DEV_SUPPORT_AL ? data[3] : 0;
    peripheral->x1 = peripheral->support & PDD_DEV_SUPPORT_AX1 ? data[4] - 128 : 0;
    peripheral->y1 = peripheral->support & PDD_DEV_SUPPORT_AY1 ? data[5] - 128 : 0;
    peripheral->x2 = peripheral->support & PDD_DEV_SUPPORT_AX2 ? data[6] - 128 : 0;
    peripheral->y2 = peripheral->support & PDD_DEV_SUPPORT_AY2 ? data[7] - 128 : 0;
}

// @verified - d
PDS_PERIPHERAL *pdResetPeripheral(PDS_PERIPHERAL *peripheral) {
    Uint32 idle;

    peripheral->id = 0;
    peripheral->support = 0;
    idle = pdgLogic;
    if (!idle) {
        peripheral->on = idle;
        peripheral->off = 0xffffffff;
    } else {
        idle = 0xffffffff;
        peripheral->on = idle;
        peripheral->off = 0;
    }
    peripheral->release = peripheral->press = idle;
    peripheral->x1 = peripheral->y1 = peripheral->x2 = peripheral->y2 = peripheral->l = peripheral->r = 0;
    peripheral->extend = 0;
    peripheral->name = pdgUnknownName;
    return peripheral;
}
#endif

#endif
