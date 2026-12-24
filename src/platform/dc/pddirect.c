#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

#include "pdserver.h"

extern void pdClearPeripheral(PDS_PERIPHERAL *peripheral);
extern void pdConvertCondition(PDS_PERIPHERAL *peripheral, const void *data, Uint32 port);

// @verified - d
static Uint32 pdSwapDirectButtons(Uint32 data) {
    Uint32 support = (data >> 10) & 0x3fff00;
    if (data & 0x20000)
        support |= 0xf0;
    if (data & 0x10000)
        support |= 0x0f;
    return support;
}

// @verified - d
static void pdReadPeripheralSupport(PDS_PERIPHERAL *peripheral, const PDS_PERIPHERALINFO *info) {
    Uint32 support;
    if ((info->type & PDD_DEVTYPE_CONTROLLER) && kdDevGetControllerInfo(&support, info) < 0) {
        peripheral->id = peripheral->support = 0;
        return;
    }
    if (kdGetDriverMode(KD_SWAPMODE) == 1)
        peripheral->support = pdSwapDirectButtons(support);
    else
        peripheral->support = support;
    peripheral->id = peripheral->support;
}

// @verified - d
const PDS_PERIPHERAL *pdGetPeripheralDirect(Uint32 port, PDS_PERIPHERAL *peripheral, void *rawdata, void *rawinfo) {
    const PdResponse *response;
    PDS_PERIPHERALINFO *info;
    if (!peripheral)
        return pdGetPeripheral(port);
    if (rawdata)
        response = rawdata;
    else
        response = kdGetDevice(port);
    if (rawinfo)
        info = rawinfo;
    else
        info = (PDS_PERIPHERALINFO *)kdGetDeviceInfo(port);
    peripheral->info = info;
    peripheral->old = peripheral->on;
    if ((info->type & 33) && !((char *)response)[2] && response->code == 8) {
        pdReadPeripheralSupport(peripheral, info);
        pdConvertCondition(peripheral, response->data, port);
    } else {
        pdClearPeripheral(peripheral);
    }
    pdSetEdges(peripheral);
    peripheral->name = info->product_name;
    return peripheral;
}

#endif
