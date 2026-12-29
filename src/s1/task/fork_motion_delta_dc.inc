void flmwSetMotionDeltaFromThrottleAndSteer(ScenarioContext *unused0, Character *character, float speed, int32_t steer) {
    Vector3 position;
    int32_t yaw;
#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    Vector2 direction;
#endif
    ForkliftWork *work;
    if (g_framePresentationPermission > 0)
        speed *= 1.1875f;
    else if (g_framePresentationPermission == 0)
        speed *= 0.0625f;
    work = FLMW_GetWork(character);

    CHAR_GetLocalPosition(character, &position);
    work->throttleDelta = speed;
    yaw = CHAR_GetLocalYaw(character);
    work->sourcePositionX = position.x;
    work->sourcePositionZ = position.z;
    work->sourceYaw = yaw;
    if (steer) {
        const float radius = SHEN_FABS(work->tuning->effectiveWheelbase / TanFixed(steer));
        const int32_t turn = ArcTan2Fixed(speed, radius);
        if (steer < 0)
            yaw += turn;
        else if (steer > 0)
            yaw -= turn;
    }

#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    CalculateHeadingDeltaXZ(&work->moveDeltaX, yaw, work->throttleDelta);
#else
    CalculateFixedSinCos(((uint32_t)(yaw)), &direction);
    work->moveDeltaX = -(direction.x * work->throttleDelta);
    work->moveDeltaZ = -(direction.y * work->throttleDelta);
#endif
    position.x += work->moveDeltaX;
    position.z += work->moveDeltaZ;
    work->moveYaw = yaw;
    if (yaw & 0x8000)
        work->moveYaw |= 0xffff0000U;
    else
        work->moveYaw &= 0xffff;
}
