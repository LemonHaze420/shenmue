#if SHENMUE_IS_S1

static const float kMotionHeadAccelerationScales[12] = {
    1.19999994f, 1.28f, 1.2399999f, 1.07999993f, 1.14f, 1.1199999f, 1.06f, 1.09999991f, 1.09999991f, 1.05f, 1.1f, 1.05f};
static const int16_t kMotionHeadAccelerationLimits[12] = {640, 1024, 512, 384, 768, 352, 336, 640, 288, 256, 256, 256};
static const float kMotionHeadCurveBias[3] = {0.089999997f, 0.099999995f, 0.08f};

void MOTN_ReadHeadAngleAcceleration(
    int32_t type, int32_t direction, int16_t target, int16_t previous, int16_t current, int16_t decelerationOrigin, int16_t *limit, float *scale) {
    float positiveCurve;
    float brakingCurve;
    float negativeCurve;
    int16_t command;
    int16_t progressed;
    int32_t total;
    int16_t cutoff;
    float baseScale;
    int16_t baseLimit;
    float quarterTurn;
    brakingCurve = 0.0f;
    positiveCurve = 0.0f;
    negativeCurve = 0.0f;
    if (type > 2)
        return;
    command = g_pMotion->headLookAngleCommand;
    progressed = ((int16_t)(current - previous));
    total = target - previous;
    if ((command & 0x7fff) == 102) {
        baseScale = kMotionHeadAccelerationScales[type];
        baseLimit = kMotionHeadAccelerationLimits[type];
    } else if ((command & 0x7fff) == 104) {
        baseScale = kMotionHeadAccelerationScales[type + 3];
        baseLimit = kMotionHeadAccelerationLimits[type + 3];
    } else {
        baseScale = kMotionHeadAccelerationScales[type + 6];
        baseLimit = kMotionHeadAccelerationLimits[type + 6];
    }
    quarterTurn = 16384.0f;
    cutoff = ((int16_t)(total - ((int32_t)(((float)(decelerationOrigin)) * 0.32999998f))));
    if (((direction == 1 && progressed >= cutoff) || (direction == -1 && progressed <= cutoff)) && decelerationOrigin) {
        if (((direction == 1 && current >= 0) || (direction == -1 && current < 0)) && SHEN_FABS(((float)(target - current))) < quarterTurn)
            negativeCurve = -SHEN_FABS((kMotionHeadCurveBias[type] * CosFixed(((uint16_t)(target - current)))) * 0.5f);
    } else if ((direction == 1 && previous >= 0) || (direction == -1 && previous < 0)) {
        if (SHEN_FABS(((float)(previous))) < quarterTurn)
            positiveCurve = -SHEN_FABS(kMotionHeadCurveBias[type] * SinFixed(((uint16_t)(previous))));
    } else {
        brakingCurve = SHEN_FABS((kMotionHeadCurveBias[type] * SinFixed(((uint16_t)(previous)))) * 2.0f);
    }
    baseScale *= ((baseScale + positiveCurve) + brakingCurve) + negativeCurve;
    if (!(baseScale > 1.005f))
        baseScale = 1.005f;
    negativeCurve = SHEN_FMA(2.0f, brakingCurve, negativeCurve * 2.0f);
    *limit = ((int16_t)(((int32_t)(((float)(baseLimit)) * ((negativeCurve + positiveCurve) + 0.7f)))));
    *scale = baseScale;
}

int32_t MOTI_EstimateLookPointFrames(MotionInformationWork *motion) {
#else
int32_t MOTI_EstimateLookPointFrames(MotionInformationPrefix *motion) {
#endif
    int16_t current;
    int16_t target;
    int16_t acceleration;
    int16_t decelerationOrigin;
    int16_t velocity;
    int16_t previousTarget;
    int16_t previousCurrent;
    MotionHeadAngleRefs refs;
#if SHENMUE_IS_S1
    MotionInformationWork *previousMotion;
#else
    MotionInformationPrefix *previousMotion;
#endif
    uint32_t savedFlags;
    uint32_t savedState;
    int32_t frames = 0;
    if (!motion)
        return -1;
#if SHENMUE_IS_S1
    current = ((int16_t)(motion->lookAtFlags));
    target = motion->targetTurnAngle;
#if defined(SHENMUE_S1_SHC)
    acceleration = motion->turnCurveState.acceleration;
    decelerationOrigin = motion->turnCurveState.decelerationOrigin;
    velocity = motion->turnCurveState.velocity;
#else
    acceleration = motion->turnCurveState[1];
    decelerationOrigin = motion->turnCurveState[2];
    velocity = motion->turnCurveState[0];
#endif
    previousTarget = motion->currentTurnAngle;
    previousCurrent = ((int16_t)(motion->lookAtFlags));
#else
    current = motion->headLookScratch[3];
    target = motion->headLookFinalAngle;
    acceleration = motion->headLookScratch[6];
    decelerationOrigin = motion->headLookScratch[9];
    velocity = motion->headLookScratch[2];
    previousTarget = motion->savedHeadLookAngles[2];
    previousCurrent = motion->headLookScratch[3];
#endif
    refs.acceleration = &acceleration;
    refs.decelerationOrigin = &decelerationOrigin;
    refs.velocity = &velocity;
    refs.previousTarget = &previousTarget;
    refs.current = &previousCurrent;
    previousMotion = g_pMotion;
    g_pMotion = motion;
    savedFlags = motion->motionFlags;
#if SHENMUE_IS_S1
    savedState = motion->rootAngleFlags;
    if (!(g_pMotion->rootAngleFlags & 0x2000U) && target != current) {
#else
    savedState = motion->motionStateFlags;
    if (!(g_pMotion->motionStateFlags & 0x2000U) && target != current) {
#endif
        do {
            MOTN_UpdateHeadAngle(&refs, &target, &current, 0);
            previousCurrent = current;
            if (frames > 100)
                break;
            ++frames;
#if SHENMUE_IS_S1
            if (g_pMotion->rootAngleFlags & 0x2000U)
#else
            if (g_pMotion->motionStateFlags & 0x2000U)
#endif
                break;
        } while (target != current);
    }
    g_pMotion = previousMotion;
    motion->motionFlags = savedFlags;
#if SHENMUE_IS_S1
    motion->rootAngleFlags = savedState;
#else
    motion->motionStateFlags = savedState;
#endif
    return frames;
}

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void MOTN_UpdateHeadAngle(MotionHeadAngleRefs *refsPointer, SHEN_CONST int16_t *targetPointer, int16_t *outputPointer, int32_t type) {
    int16_t accelerationLimit;
    float accelerationScale;
    int16_t stopDistance;
    int32_t reset;
    int16_t previousTarget;
    int32_t total;
    int16_t progressed;
    int32_t remaining;
    int16_t step;
    int32_t direction;
#if defined(SHENMUE_S1_SHC)
    float stopAngle;
    float remainingAngle;
#endif
    stopDistance = 3072;
    reset = 0;
    previousTarget = *refsPointer->previousTarget;
    total = *targetPointer - previousTarget;
    progressed = ((int16_t)(*refsPointer->current - previousTarget));
    remaining = total - progressed;
    step = ((int16_t)(4 * ((*targetPointer - *refsPointer->current) / (((int16_t)g_pMotion->headLookAngleCommand & 0x7fff) - 100))));
    if (type == 2)
        stopDistance = 384;
    direction = remaining >= 0 ? 1 : -1;
    if (total != progressed && !MOTN_ProcessHeadStopFlag(g_pMotion, type, 2)) {
        MOTN_ReadHeadAngleAcceleration(type, direction, *targetPointer, previousTarget, *refsPointer->current, *refsPointer->decelerationOrigin, &accelerationLimit,
            &accelerationScale);
        if ((direction == 1 && progressed < (total >> 1)) || (direction == -1 && progressed > (total >> 1))) {
            if (((float)(accelerationLimit)) > SHEN_FABS(((float)(*refsPointer->velocity)))) {
                if (!MOTN_ProcessHeadAccelerationFlag(g_pMotion, type, 2)) {
                    *refsPointer->acceleration = ((int16_t)(direction * 12));
                    MOTN_ProcessHeadAccelerationFlag(g_pMotion, type, 1);
                }
                *refsPointer->acceleration = ((int16_t)(((int32_t)(((float)(*refsPointer->acceleration)) * accelerationScale))));
                step = *refsPointer->acceleration;
                if (SHEN_FABS(((float)(step))) > ((float)(accelerationLimit))) {
                    if (!MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 2)) {
                        MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 1);
                        *refsPointer->decelerationOrigin = progressed;
                    }
                    *refsPointer->acceleration = ((int16_t)(((int32_t)(((float)(*refsPointer->acceleration)) / accelerationScale))));
                    step = ((int16_t)(accelerationLimit * direction));
                }
            } else {
                if (SHEN_FABS(((float)(*refsPointer->velocity))) > ((float)(accelerationLimit))) {
                    *refsPointer->acceleration = ((int16_t)(accelerationLimit * direction));
                    step = *refsPointer->acceleration;
                } else {
                    step = *refsPointer->velocity;
                }
                if (!MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 2)) {
                    MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 1);
                    *refsPointer->decelerationOrigin = progressed;
                }
            }
        } else {
            if (!MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 2)) {
                MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 1);
                *refsPointer->decelerationOrigin = ((int16_t)(total >> 1));
            }
            if ((direction == 1 && progressed >= total - *refsPointer->decelerationOrigin) ||
                (direction == -1 && progressed <= total - *refsPointer->decelerationOrigin)) {
                if (SHEN_FABS(((float)(*refsPointer->velocity))) > 0.0f) {
                    if (SHEN_FABS(((float)(*refsPointer->acceleration))) / accelerationScale < 12.0f)
                        *refsPointer->acceleration = ((int16_t)(direction * 12));
                    else if (SHEN_FABS(((float)(*refsPointer->acceleration)) / accelerationScale) > ((float)(accelerationLimit)))
                        *refsPointer->acceleration = ((int16_t)(accelerationLimit * direction));
                    else
                        *refsPointer->acceleration = ((int16_t)(((int32_t)(((float)(*refsPointer->acceleration)) / accelerationScale))));
                }
                step = *refsPointer->acceleration;
            } else {
                if (SHEN_FABS(((float)(*refsPointer->velocity))) > ((float)(accelerationLimit))) {
                    *refsPointer->acceleration = ((int16_t)(accelerationLimit * direction));
                    step = *refsPointer->acceleration;
                } else {
                    step = *refsPointer->velocity;
                }
            }
        }
        if (SHEN_FABS(((float)(step))) > ((float)(accelerationLimit)))
            step = ((int16_t)(accelerationLimit * direction));
    }
#if defined(SHENMUE_S1_SHC)
    stopAngle = (float)stopDistance;
    remainingAngle = (float)remaining;
    if (MOTN_ProcessHeadStopFlag(g_pMotion, type, 2) && SHEN_FABS(remainingAngle) > stopAngle) {
#else
    if (MOTN_ProcessHeadStopFlag(g_pMotion, type, 2) && SHEN_FABS((float)remaining) > (float)stopDistance) {
#endif
        step = 0;
        *refsPointer->previousTarget = *refsPointer->current;
        MOTN_ProcessHeadAccelerationFlag(g_pMotion, type, 0);
        MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 0);
        MOTN_ProcessHeadStopFlag(g_pMotion, type, 0);
        reset = 1;
    }
    if (MOTN_ProcessHeadStopFlag(g_pMotion, type, 2)) {
        *outputPointer = *targetPointer;
    } else {
        if (*refsPointer->velocity * direction < 0 && reset != 1) {
#if defined(SHENMUE_S1_SHC)
            if (SHEN_FABS(remainingAngle) > stopAngle) {
#else
            if (SHEN_FABS((float)remaining) > (float)stopDistance) {
#endif
                *outputPointer = *refsPointer->current;
                *refsPointer->previousTarget = *outputPointer;
                MOTN_ProcessHeadAccelerationFlag(g_pMotion, type, 0);
                MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 0);
            } else {
                *outputPointer = *targetPointer;
                MOTN_ProcessHeadStopFlag(g_pMotion, type, 1);
            }
#if defined(SHENMUE_S1_SHC)
        } else if (SHEN_FABS(remainingAngle) < 12.0f) {
#else
        } else if (SHEN_FABS((float)remaining) < 12.0f) {
#endif
            *outputPointer = *targetPointer;
            MOTN_ProcessHeadStopFlag(g_pMotion, type, 1);
        } else {
            *outputPointer = ((int16_t)(*refsPointer->current + step));
            if ((*refsPointer->velocity * direction >= 0 && direction == 1 && *outputPointer > *targetPointer) || (direction == -1 && *outputPointer < *targetPointer)) {
                if (reset == 1)
                    *outputPointer = *refsPointer->current;
                else if (MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 2)) {
                    *outputPointer = *targetPointer;
                    MOTN_ProcessHeadStopFlag(g_pMotion, type, 1);
                }
            } else if (*refsPointer->velocity * direction < 0 && reset == 1) {
                *outputPointer = *refsPointer->current;
                *refsPointer->previousTarget = *outputPointer;
                MOTN_ProcessHeadAccelerationFlag(g_pMotion, type, 0);
                MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 0);
            }
        }
    }
    *refsPointer->velocity = step;
}
#endif
