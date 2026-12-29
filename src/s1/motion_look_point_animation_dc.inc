#if SHENMUE_IS_S1
uint32_t MOTI_SelectLookPointAnimation(MotionInformationWork *motion, const Vector3 *target, int32_t upperBody) {
#else
uint32_t MOTI_SelectLookPointAnimation(MotionInformationPrefix *motion, const Vector3 *target, int32_t upperBody) {
#endif
    Vector3 delta;
    int16_t direction;
#if SHENMUE_IS_S1
    float epsilon;
#endif
    int32_t remainder;
    float magnitude;
    int32_t frames;
    uint32_t leftSide;
    register uint16_t animation;
    motion->secondaryBlendFrames = 15;
#if SHENMUE_IS_S1
    delta.x = target->x - motion->rootWorldPosition.x;
    delta.y = target->y - motion->rootWorldPosition.y;
    delta.z = target->z - motion->rootWorldPosition.z;
    epsilon = 0.0009999999f;
    if (!(SHEN_FABS(delta.x) < epsilon && SHEN_FABS(delta.z) < epsilon))
        direction = ((int16_t)(Shenmue_Atan2NegatedFixed(delta.x, delta.z) - ((int16_t)(motion->entityEuler.y))));
    else
        direction = 0;
#else
    delta.x = target->x - motion->currentRootPosition.x;
    delta.y = target->y - motion->currentRootPosition.y;
    delta.z = target->z - motion->currentRootPosition.z;
    direction = ((int16_t)(Shenmue_Atan2Fixed(delta.x, delta.z) - motion->rootRotation.y));
#endif
    remainder = ((int16_t)(((uintptr_t)(motion))));
    magnitude = SHEN_FABS(((float)(direction)));
    if (magnitude > 8192.0f) {
        if (direction < 0) {
            if (magnitude < 16384.0f) {
                remainder = ((int16_t)(-0x2000 - direction));
                direction = -0x2000;
            } else {
                remainder = -0x2000;
                direction = ((int16_t)(direction + 0x2000));
            }
        } else if (magnitude < 16384.0f) {
            remainder = ((int16_t)(direction - 0x2000));
            direction = 0x2000;
        } else {
            remainder = 0x2000;
            direction = ((int16_t)(direction - 0x2000));
        }
    }
    motion->headLookAngleCommand = 0x8066;
#if SHENMUE_IS_S1
    motion->targetTurnAngle = remainder;
#else
    motion->headLookFinalAngle = remainder;
#endif
    frames = MOTI_EstimateLookPointFrames(motion) + 5;
    if (frames > 15)
        motion->secondaryBlendFrames = ((uint8_t)(frames));
#if SHENMUE_IS_S1
    if (direction < 0) {
        leftSide = 0;
        direction = ((int16_t)(-direction));
    } else
        leftSide = 1;
#else
    leftSide = direction >= 0 ? 1U : 0U;
    if (direction < 0)
        direction = ((int16_t)(-direction));
#endif
    if (!upperBody) {
        Vector3 local;
        float horizontal;
        int16_t pitch;
#if SHENMUE_IS_S1
        Vector3 shoulder;
        const Matrix4x4 *shoulderFrame;
        const Matrix4x4 *frame;
        bool alternate;
#endif
#if SHENMUE_IS_S1
        alternate = false;
#endif
        Matrix4x4_Push(nullptr);
        local = *target;
#if SHENMUE_IS_S1
        shoulderFrame = MOTN_GetNodeTransform(leftSide ? 11 : 17, ((MotionNodeRuntime *)(motion->activeNodes)));
        shoulder.x = shoulderFrame->rows[3].x;
        shoulder.y = shoulderFrame->rows[3].y;
        shoulder.z = shoulderFrame->rows[3].z;
        frame = MOTN_GetNodeTransform(2, ((MotionNodeRuntime *)(motion->activeNodes)));
        WorldToMatrixLocalPoint(frame, &local);
        WorldToMatrixLocalPoint(frame, &shoulder);
        if (SHEN_FABS(shoulder.x) < 0.049999998f && shoulder.y > 0.099999995f && SHEN_FABS(shoulder.z) < 0.06999999f)
            alternate = true;
        if (!MOTN_GetDataForAnimId(0x615))
            alternate = false;
        if (!(SHEN_FABS(local.x) < epsilon && SHEN_FABS(SHEN_SQRT(SHEN_FMA(local.z, local.z, local.y * local.y))) < epsilon)) {
            horizontal = SHEN_SQRT(SHEN_FMA(local.z, local.z, local.y * local.y));
            pitch = ((int16_t)(0U - ArcTan2Fixed(local.x, horizontal)));
        } else
            pitch = 0;
#else
        WorldToMatrixLocalPoint(MOTN_GetNodeTransform(2, motion->cachedNodes), &local);
        horizontal = SHEN_SQRT(SHEN_FMA(local.z, local.z, local.y * local.y));
        pitch = ((int16_t)(0U - ArcTan2Fixed(local.x, horizontal)));
#endif
        Matrix4x4_Pop(1);
#if SHENMUE_IS_S1
        if (-((int32_t)(pitch)) >= 0xc00)
            animation = direction < 0 ? 0x2dd : direction < 0x1000 ? 0x5a9 : direction < 0x3000 ? 0x2db : 0x2dd;
        else {
            if (alternate)
                animation = direction < 0 ? 0x617 : direction < 0x1000 ? 0x615 : direction < 0x3000 ? 0x616 : 0x617;
            else
                animation = direction < 0 ? 0x2de : direction < 0x1000 ? 0x2da : direction < 0x3000 ? 0x2dc : 0x2de;
        }
#else
        if (-((int32_t)(pitch)) < 0xc00)
            animation = direction < 0 ? 0x2de : direction < 0x1000 ? 0x2da : direction < 0x3000 ? 0x2dc : 0x2de;
        else
            animation = direction < 0 ? 0x2dd : direction < 0x1000 ? 0x5a9 : direction < 0x3000 ? 0x2db : 0x2dd;
#endif
    } else {
        animation = direction < 0 ? 0x5d2 : direction < 0x1000 ? 0x5d0 : direction < 0x3000 ? 0x5d1 : 0x5d2;
    }
    MOTN_TryPlaySecondaryMotion(motion, animation, leftSide ? 7 : 13, 0.0f, leftSide);
#if SHENMUE_IS_DEMO
    motion->headLookModeOverride = 1;
#endif
    return leftSide;
}
