#include "shenmue_dc.h"
#include "s1/navigation_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "common/matrix_stack_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/ctrl_dc.h"

bool navHasRegionData() {
    return g_navigationCollisionDataTable != nullptr;
}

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

void navEnableRegionFilterBypass() {
    g_skipNavRegionFiltering = 1;
}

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
        for (region = g_navRegionListHead; region; region = region->next) {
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

void navInitializeRegions(void *mapInfo) {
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

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NAV_NoOp_4() {
}
#endif

void navDisableRegionFilterBypass() {
    g_skipNavRegionFiltering = 0;
}

#if defined(SHENMUE_TARGET_S1_DC_US)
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

#if SHENMUE_IS_S1
int32_t NAV_ReturnZero_0() {
    return 0;
}
#endif

#if SHENMUE_IS_S1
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
#endif

#endif

const SHEN_ARRAY(uint32_t, 11, kNavSectionNames) = {SHEN_NAME4('P', 'C', 'C', 'P'), SHEN_NAME4('P', 'C', 'C', 'N'),
    SHEN_NAME4('P', 'C', 'P', 'P'), SHEN_NAME4('P', 'C', 'T', 'G'), SHEN_NAME4('P', 'C', 'M', 'R'), SHEN_NAME4('P', 'C', 'M', 'C'),
    SHEN_NAME4('P', 'C', 'N', 'R'), SHEN_NAME4('P', 'C', 'N', 'C'), SHEN_NAME4('P', 'C', 'C', 'C'), SHEN_NAME4('P', 'C', 'W', 'C'),
    SHEN_NAME4('P', 'C', 'W', 'R')};
