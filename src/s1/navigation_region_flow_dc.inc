void navUpsertRegionTransform(uint32_t previousRegionId, uint32_t regionId, const Vector3 *origin, int32_t yaw, uint32_t flags) {
    NavRegion *region;
    NavRegion *reusable = nullptr;
    for (region = g_navRegionListHead; region; region = region->next) {
        if (region->id == regionId && region->origin.x == origin->x && region->origin.y == origin->y && region->origin.z == origin->z && region->yaw == yaw)
            return;
        if (!(flags & 1U)) {
            if (region->id != previousRegionId && region->active)
                reusable = region;
        } else if (region->id == previousRegionId) {
            reusable = region;
            break;
        }
    }
    if (reusable) {
        reusable->origin = *origin;
        reusable->yaw = yaw;
        navBindRegionSectionsById(reusable, regionId);
    } else {
        navCreateRegion(regionId, origin, yaw, 1);
    }
}

void navUpdateRegionsFromControlPoints() {
    const Vector3 origin = {0.0f, 0.0f, 0.0f};
    NavCircle circle;
    Vector3 player;
    NavRegion *region;
#if SHENMUE_IS_S1
    PushUnitMatrix();
#else
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
#endif
    CHAR_GetLocalPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &player);
    for (region = g_navRegionListHead; region; region = region->next) {
        uint32_t id;
        uint32_t index;
        const NavRegionControlPoint *point = ((const NavRegionControlPoint *)(region->controlPoints.data));
        id = region->id;
        for (index = 0; index < ((uint32_t)(region->controlPoints.count)); ++index, ++point) {
            circle.center = point->position;
            circle.radius = point->radius;
            if (IsPointInsideTransformedNavCircle(&origin, 0, &circle, &player))
                navUpsertRegionTransform(id, point->regionId, &point->origin, point->yaw, point->flags);
        }
    }
    Matrix4x4_Pop(1);
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
int32_t NAV_ReturnZero_0() {
    return 0;
}

int32_t NAV_ReturnOne_0() {
    return 1;
}
#endif

NavRegion *navBeginRegion() {
    if (g_skipNavRegionFiltering)
        return nullptr;
    g_currentNavRegion = g_navRegionListHead;
    return g_navRegionListHead;
}

NavRegion *navNextRegion() {
    if (g_skipNavRegionFiltering)
        return nullptr;
    if (g_currentNavRegion)
        g_currentNavRegion = g_currentNavRegion->next;
    return g_currentNavRegion;
}
