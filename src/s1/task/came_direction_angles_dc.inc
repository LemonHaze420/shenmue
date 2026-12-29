float CAME_GetDirectionAngles(const Vector3 *direction, int32_t *yaw, int32_t *pitch) {
    const float distance = Vector3_CalcMagnitude(direction);
    if (distance > 0.001f) {
#if SHENMUE_IS_S1
        *yaw = -((int16_t)(Shenmue_Atan2Fixed(direction->x, -direction->z)));
#else
        *yaw = -((int16_t)(Shenmue_Atan2DirectFixed(direction->x, -direction->z)));
#endif
        *pitch = ((int16_t)(ArcSinFixed(direction->y / distance)));
    } else {
        *yaw = 0;
        *pitch = 0;
    }
    return distance;
}
