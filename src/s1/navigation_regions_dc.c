#include "shenmue_dc.h"
#include "s1/navigation_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "common/matrix_stack_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/ctrl_dc.h"
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include <mathf.h>
#endif

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
bool navHasRegionData() {
    return g_navigationCollisionDataTable != nullptr;
}
#endif

NavRegion *g_navRegionListHead = nullptr;
const SHEN_BYTE *g_navigationCollisionDataTable = nullptr;
int32_t g_navigationRegionCount = 0;

int32_t g_skipNavRegionFiltering = 0;
int32_t g_navigationRegionsReady = 0;

void navRebuildTransformFor(NavRegion *region) {
    int32_t index;
    const int32_t count = region->anchors.count;
    const NavAnchorPoint *source = ((const NavAnchorPoint *)(region->anchors.data));
    NavAnchorPoint *destination = region->transformedAnchors;
    PushUnitMatrix();
    MATRIX_CALL(preTranslate)(region->origin.x, region->origin.y, region->origin.z);
    MATRIX_CALL(RotateAroundY_Wrapper)(region->yaw);
    for (index = 0; index < count; ++index, ++source, ++destination) {
        Matrix4x4_TransformPoint(((const Vector3 *)(source)), ((Vector3 *)(destination)));
        destination->radius = source->radius;
    }
    MATRIX_CALL(Pop)(1);
}

void navRebuildWorldGeometry(NavRegion *region) {
    if (!region->yaw && region->origin.x == 0.0f && region->origin.y == 0.0f && region->origin.z == 0.0f) {
        region->activeAnchors = ((NavAnchorPoint *)(region->anchors.data));
    } else {
        if (region->transformedAnchors)
            HLib_FreeTaskDataDefault(((TaskData *)(region->transformedAnchors)));
        region->transformedAnchors =
            ((NavAnchorPoint *)(HLib_AllocHeapMemBlock(((uint32_t)(region->anchors.count)) << 4, SHEN_NAME_VALUE(NAVIGATION_ALLOCATOR))));
        region->activeAnchors = region->transformedAnchors;
        navRebuildTransformFor(region);
    }
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void navEnableRegionFilterBypass() {
    g_skipNavRegionFiltering = 1;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void navClearSkipNavRegionFiltering() {
    g_skipNavRegionFiltering = 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t navGetSkipNavRegionFiltering() {
    return g_skipNavRegionFiltering;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NAV_NoOp_14() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NAV_NoOp_15() {
}
#endif

static SHEN_ARRAY(char *, 12, sNavSectionNameStrings) = {"PCCP", "PCCN", "PCPP", "PCTG", "PCMR", "PCMC", "PCNR", "PCNC", "PCCC", "PCWC", "PCWR", nullptr};

int32_t navBindRegionSectionsById(NavRegion *region, uint32_t regionId) {
    char name[8];
    char *text = name;
    SHEN_BYTE *section;
    SHEN_BYTE *base;
    char **names;
    NavSectionBinding *binding;
    text[0] = regionId;
    text[1] = regionId >> 8;
    text[2] = regionId >> 16;
    text[3] = regionId >> 24;
    text[4] = 0;
    section = MAPINFO_FindNativeChunk((const shen_name *)text, ((SHEN_BYTE *)(g_navigationCollisionDataTable)));
    if (!section)
        return 1;
    base = section;
    region->id = regionId;
    names = sNavSectionNameStrings;
    base += 8;
    for (binding = &region->anchors; *names; ++binding) {
        section = MAPINFO_FindNativeChunk((const shen_name *)*names, base);
        if (!section) {
            ++names;
            binding->count = 0;
            binding->data = nullptr;
        } else {
            ++names;
            section += 8;
            binding->count = *(int32_t *)section;
            section += 4;
            binding->data = section;
        }
    }
    navRebuildWorldGeometry(region);
    return 0;
}

NavRegion *navCreateRegion(uint32_t regionId, const Vector3 *origin, int32_t yaw, uint32_t active) {
    NavRegion *region;
    NavRegion **link;
    NavRegion *last = g_navRegionListHead;
    if (!g_navRegionListHead) {
        link = &g_navRegionListHead;
    } else {
        for (region = last; region; region = region->next) {
            if (region->id == regionId && origin != nullptr && region->origin.x == origin->x && region->origin.y == origin->y && region->origin.z == origin->z &&
                region->yaw == yaw)
                return region;
            last = region;
        }
        link = &last->next;
    }
    region = ((NavRegion *)(HLib_AllocHeapMemBlock(sizeof(NavRegion), ((int32_t)(regionId)))));
    region->transformedAnchors = nullptr;
    if (!origin) {
        region->origin.z = 0.0f;
        region->origin.y = 0.0f;
        region->origin.x = 0.0f;
        region->yaw = 0;
    } else {
        region->origin = *origin;
        region->yaw = yaw;
    }
    if (!navBindRegionSectionsById(region, regionId)) {
        *link = region;
        region->next = nullptr;
        region->active = active;
        ++g_navigationRegionCount;
    } else {
        HLib_FreeTaskDataDefault(((TaskData *)(region)));
        region = nullptr;
    }
    return region;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void navInitializeRegions(register void *mapInfo) {
#else
void navInitializeRegions(void *mapInfo) {
#endif
    g_skipNavRegionFiltering = 0;
    g_navRegionListHead = nullptr;
    g_navigationRegionCount = 0;
    if (!mapInfo)
        mapInfo = nullptr;
    else
        mapInfo = MAPINFO_FindNativeChunk(&MAPINFO_PCDT, mapInfo);
    if (!mapInfo) {
        g_navigationCollisionDataTable = nullptr;
        g_navigationRegionsReady = 1;
        return;
    }
    g_navigationCollisionDataTable = (SHEN_BYTE *)mapInfo + 8;
    navCreateRegion(*((const uint32_t *)(g_navigationCollisionDataTable)), nullptr, 0, 1);
    g_navigationRegionsReady = 1;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void navFreeRegions(void) {
    NavRegion *next = g_navRegionListHead;
    while (next) {
        NavRegion *region = next;
        next = next->next;
        if (region->transformedAnchors)
            HLib_FreeTaskDataDefault((TaskData *)region->transformedAnchors);
        HLib_FreeTaskDataDefault((TaskData *)region);
    }
    g_navRegionListHead = nullptr;
    g_navigationRegionCount = 0;
}

bool navHasRegionData() {
    if (!g_navigationCollisionDataTable)
        return false;
    return true;
}

#include "s1/navigation_region_flow_dc.inc"
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NAV_NoOp_4() {
}
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void navEnableRegionFilterBypass() {
    g_skipNavRegionFiltering = 1;
}
#endif

void navDisableRegionFilterBypass() {
    g_skipNavRegionFiltering = 0;
}

#if SHENMUE_S1_DC_WESTERN
int32_t navGetSkipNavRegionFiltering() {
    return g_skipNavRegionFiltering;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_JP)
int32_t navGetSkipNavRegionFiltering() {
    return g_skipNavRegionFiltering;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NAV_NoOp_5() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NAV_NoOp_6() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NAV_NoOp_7() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NAV_NoOp_8() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NAV_NoOp_9() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NAV_NoOp_10() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NAV_NoOp_11() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t NAV_ReturnZero_1() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t NAV_ReturnZero_2() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t NAV_ReturnZero_3() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t NAV_ReturnZero_4() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t NAV_ReturnZero_5() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NAV_NoOp_12() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NAV_NoOp_13() {
}
#endif
#if SHENMUE_IS_S1

int32_t navGetRegionFilterBypass() {
    return g_skipNavRegionFiltering;
}

#if defined(SHENMUE_S1_SHC)

void navSeekPolylineSegment(NavPolylineCursor *cursor) {
    const int32_t direction = cursor->distance < 0.0f ? -1 : 1;
    float distance;
    float before;
    const Vector3 *point;
    register const Vector3 *next;
    distance = before = 0.0f;
    point = cursor->base;
    cursor->state = 1;
    for (;;) {

        next = (const Vector3 *)((uintptr_t)point + (uint32_t)direction * sizeof(Vector3));
        if ((uintptr_t)next > (uintptr_t)cursor->last) {
            cursor->state = 2;
            point = cursor->last;
            next = point;
            distance = before = 0.0f;
            break;
        } else if ((uintptr_t)next < (uintptr_t)cursor->first) {
            cursor->state = 0;
            point = cursor->first;
            next = point;
            distance = before = 0.0f;
            break;
        } else {
            const float x = point->x - next->x;
            const float y = point->y - next->y;
            const float z = point->z - next->z;
            distance += SHEN_SQRT(x * x + y * y + z * z);
            if (distance > cursor->distance * direction)
                break;
            point += direction;
            before = distance;
        }
    }
    switch (direction) {
    case -1:
        cursor->segment = next;
        cursor->offset = cursor->distance + distance;
        break;
    case 1:
        cursor->segment = point;
        cursor->offset = cursor->distance - before;
        break;
    }
}
#else
int32_t NAV_ReturnZero_0() {
    return 0;
}

int32_t NAV_ReturnOne_0() {
    return 1;
}
#endif

#if SHENMUE_IS_S1
void NAV_NoOp_0() {
}
#endif

#if SHENMUE_IS_S1
void NAV_NoOp_1() {
}
#endif

#if defined(SHENMUE_S1_SHC)
void navResetPolylineOffset(NavPolylineCursor *cursor) {
    cursor->distance = 0.0f;
    cursor->state = 1;
    cursor->previous = cursor->first;
}

void navAdvancePolyline(NavPolylineCursor *cursor, float step) {
    cursor->distance += step;
    cursor->step = step;
    cursor->savedSegment = cursor->segment;
    cursor->savedOffset = cursor->offset;
    cursor->savedPrevious = cursor->previous;
    navSeekPolylineSegment(cursor);
    if (cursor->segment > cursor->first)
        cursor->previous = cursor->segment - 1;
    else
        cursor->previous = cursor->first;

    switch (cursor->mode) {
    case 0:
    case 1:
    case 2:
        break;
    }
}

void navFinishPolylineStep(NavPolylineCursor *cursor, int32_t action) {
    switch (action) {
    case 0:
        cursor->base = cursor->segment;
        cursor->distance = cursor->offset;
        break;
    case 1:
        cursor->distance -= cursor->step;
        cursor->segment = cursor->savedSegment;
        cursor->offset = cursor->savedOffset;
        cursor->previous = cursor->savedPrevious;
        break;
    }
}

Vector3 *navSamplePolyline(NavPolylineCursor *cursor) {

    static Vector3 sample;
    if (cursor->offset == 0.0f) {
        sample.x = cursor->segment->x;
        sample.y = cursor->segment->y;
        sample.z = cursor->segment->z;
        return &sample;
    }
    switch (cursor->mode) {
    case 0: {
        const Vector3 *point = cursor->segment;
        const Vector3 *next = point + 1;
        const float x = next->x - point->x;
        const float y = next->y - point->y;
        const float z = next->z - point->z;
        const float fraction = cursor->offset / SHEN_SQRT(x * x + y * y + z * z);
        sample.x = cursor->segment->x + fraction * x;
        sample.y = cursor->segment->y + fraction * y;
        sample.z = cursor->segment->z + fraction * z;
        break;
    }
    case 1:
    case 2:
        break;
    }
    cursor->position.x = sample.x;
    cursor->position.y = sample.y;
    cursor->position.z = sample.z;
    return &sample;
}

int32_t navGetPolylineState(const NavPolylineCursor *cursor) {
    return cursor->state;
}
#endif
#endif

#endif

const SHEN_ARRAY(uint32_t, 11, kNavSectionNames) = {SHEN_NAME4('P', 'C', 'C', 'P'), SHEN_NAME4('P', 'C', 'C', 'N'),
    SHEN_NAME4('P', 'C', 'P', 'P'), SHEN_NAME4('P', 'C', 'T', 'G'), SHEN_NAME4('P', 'C', 'M', 'R'), SHEN_NAME4('P', 'C', 'M', 'C'),
    SHEN_NAME4('P', 'C', 'N', 'R'), SHEN_NAME4('P', 'C', 'N', 'C'), SHEN_NAME4('P', 'C', 'C', 'C'), SHEN_NAME4('P', 'C', 'W', 'C'),
    SHEN_NAME4('P', 'C', 'W', 'R')};
