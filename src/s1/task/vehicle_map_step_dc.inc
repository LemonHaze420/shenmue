#define VEHI_SET_XZ(point, xValue, zValue) \
    do { \
        (point)->x = (xValue); \
        (point)->y = (zValue); \
    } while (0)

int32_t VEHI_TestMapStep(const Vector3 *position, const Vector3 *step) {
    Vector2 start;
    Vector2 end;
    VEHI_SET_XZ(&start, position->x, position->z);
    VEHI_SET_XZ(&end, position->x + step->x, position->z + step->z);
    if (COLS_TestMapSegment(&start, &end, MAPCTRL_GetCollisionMask()))
        return 1;
    return 0;
}

#undef VEHI_SET_XZ
