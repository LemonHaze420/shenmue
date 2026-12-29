NavNamedPoint *navFindNamedPoint(const Vector3 *position) {
    NavNamedPoint *selected = nullptr;
    NavRegion *region = navBeginRegion();
    PushUnitMatrix();
    while (region) {
        Vector3 local;
        int32_t index;
        const int32_t count = region->namedCircles.count;
        const NavNamedPoint *point = ((const NavNamedPoint *)(region->namedCircles.data));
        UnitCurrentMatrix();
#if SHENMUE_IS_S1
        Matrix4x4_RotateAroundY_Wrapper((int16_t)-region->yaw);
#else
        Matrix4x4_RotateAroundY_Wrapper(-((int16_t)(region->yaw)));
#endif
        Matrix4x4_preTranslate(-region->origin.x, -region->origin.y, -region->origin.z);
        Matrix4x4_TransformPoint(position, &local);
        for (index = 0; index < count; ++index, ++point) {
#if SHENMUE_IS_S1
            const float distance = CalculateDistanceBetweenPoints(&local, &point->position);
            if (0.1f > distance) {
#else
            if (0.099999995f > CalculateDistanceBetweenPoints(&local, &point->position)) {
#endif
                UnitCurrentMatrix();
                Matrix4x4_preTranslate(region->origin.x, region->origin.y, region->origin.z);
                Matrix4x4_RotateAroundY_Wrapper(region->yaw);
                Matrix4x4_TransformPoint(&point->position, &g_navigationSelectedNamedPoint.position);
                g_navigationSelectedNamedPoint.yaw = ((int16_t)(point->yaw + region->yaw));
                g_navigationSelectedNamedPoint.code = point->code;
                selected = &g_navigationSelectedNamedPoint;
            }
        }
        region = navNextRegion();
    }
    Matrix4x4_Pop(1);
    return selected;
}
