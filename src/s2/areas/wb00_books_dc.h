#ifndef SHENMUE_AREA_WB00_BOOKS_DC_H
#define SHENMUE_AREA_WB00_BOOKS_DC_H

#include "s2/event_queued_dc.h"

typedef struct BookPartTransform {
    Vector3 position;
    Vector3i rotation;
    unsigned int following;
} BookPartTransform;

typedef struct BookPlacement {
    float offset, depth;
    int yaw;
    short index, reserved;
} BookPlacement;

extern BookPlacement bookPlacementSamples[];
extern BookPartTransform bookParts[];
extern Vector3 bookPositions[];
extern Vector3 bookSinglePositions[];

#endif
