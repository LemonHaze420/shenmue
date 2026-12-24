#ifndef SHENMUE_DC_PDSERVER_H
#define SHENMUE_DC_PDSERVER_H

#include "peripheral.h"

typedef struct {
    Uint32 header;
    Uint8 code;
    Uint8 reserved[3];
    void *data;
} PdResponse;

extern Sint32 pdgLogic;
extern const PdResponse *kdGetDevice(Uint32 port);
extern Sint32 kdDevGetControllerInfo(Uint32 *support, const PDS_PERIPHERALINFO *info);

static __inline__ void pdSetEdges(PDS_PERIPHERAL *peripheral) {
    Uint32 changed;
    peripheral->off = ~peripheral->on;
    if (!pdgLogic) {
        changed = peripheral->on ^ peripheral->old;
        peripheral->press = changed & peripheral->on;
        peripheral->release = changed & peripheral->off;
    } else {
        changed = ~(peripheral->on ^ peripheral->old);
        peripheral->press = changed | peripheral->on;
        peripheral->release = peripheral->off | changed;
    }
}

#endif
