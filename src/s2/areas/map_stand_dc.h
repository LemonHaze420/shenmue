#ifndef SHENMUE_S2_MAP_STAND_DC_H
#define SHENMUE_S2_MAP_STAND_DC_H
#include "s2/event_queued_dc.h"
#include "s2/event_debug_dc.h"
#include "s2/event_library_tail_dc.h"
#define MAP_STAND_RYO SHEN_NAME4('R', 'Y', 'O', '_')
typedef struct MapStandEventWork {
    HLibTask *task;
    shen_name stand, map;
    int item, mode, reserved14;
    void *conversation;
    int phase, cost, initialChoice;
} MapStandEventWork;
typedef struct MapStandHandPose {
    int rotations[57];
} MapStandHandPose;
extern const MapStandHandPose mapStandRestingHand, mapStandBuyingHand;
int MapStandIntro(MapStandEventWork *work);
void MapStandGiveMap(void *item);
#endif
