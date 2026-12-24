#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "pdserver.h"

// @verified - d
Uint32 pdSwapButtons(Uint32 data) {
    Uint32 support = (data >> 10) & 0x3fff00;
    if (data & 0x20000)
        support |= 0xf0;
    if (data & 0x10000)
        support |= 0x0f;
    return support;
}

extern PDS_PERIPHERAL pdPeripherals[24];
extern Sint32 pdgPerError[24];
extern Sint32 pdGetResponseError(PDS_PERIPHERAL *peripheral, const PDS_PERIPHERALINFO *info, const PdResponse *response);
extern void pdReadController(PDS_PERIPHERAL *peripheral, const PDS_PERIPHERALINFO *info);
extern void pdReadPort(PDS_PERIPHERAL *peripheral, const PdResponse *response, Uint32 port);
extern void pdResetPeripheral(PDS_PERIPHERAL *peripheral);

// @verified - d
void pdExecPeripheralServerUser(void) {
    int port;
    for (port = 0; port < 24; port++) {
        const PdResponse *response = kdGetDevice(port);
        PDS_PERIPHERALINFO *info = (PDS_PERIPHERALINFO *)kdGetDeviceInfo(port);
        PDS_PERIPHERAL *peripheral = &pdPeripherals[port];
        peripheral->info = info;
        peripheral->old = peripheral->on;
        pdgPerError[port] = pdGetResponseError(peripheral, info, response);
        if (port % 6 == 0) {
            if ((info->type & 33) && !((char *)response)[2] && response->code == 8) {
                pdReadController(peripheral, info);
                pdReadPort(peripheral, response, port);
            } else {
                pdResetPeripheral(peripheral);
            }
            pdSetEdges(peripheral);
        } else {
            peripheral->name = info->product_name;
        }
    }
}

#endif
