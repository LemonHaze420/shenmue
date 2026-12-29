void forkAdjustCharacterMovementBasedOnDistance(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Vector3 position;
    Vector3 relative;
    Vector2 rotation;
    float distance;
    Vector2 *sinCos;
    int32_t direction;
    int32_t maximum;
    int32_t minimum;
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    ForkliftWork *const work = FLMW_GetWork(character);

    CHAR_GetLocalPosition(character, &position);
    position.x = position.x - work->goalPosition.x;
    position.z = position.z - work->goalPosition.z;
    sinCos = &rotation;
    CalculateFixedSinCos(((uint32_t)(-CHAR_GetLocalYaw(character))), sinCos);
    {
        const float *const sine = &sinCos->x;
        const float *const cosine = &sinCos->y;
        relative.z = position.z * *cosine - position.x * *sine;
        relative.x = SHEN_FMA(position.z, *sine, position.x * *cosine);
    }
    direction = ArcTan2Fixed(relative.x, relative.z);
    maximum = work->tuning->maxSteerFixed16;
    if ((int8_t)work->goalDriveMode == 10 || (int8_t)work->goalDriveMode == 11) {
        if (work->sideMode && g_flmwPlayerForkProximityFrames) {
            work->driveSpeed = 0.0f;
        } else {
            work->driveSpeed += work->goalDriveSpeedStep;
            if (work->goalDriveSpeedStep > 0.0f) {
                const float maximumSpeed = flmwGetMaximumForwardSpeed(work);
                if (work->driveSpeed > maximumSpeed)
                    work->driveSpeed = maximumSpeed;
            } else if (work->goalDriveSpeedStep < 0.0f) {
                const float minimumSpeed = 0.185199991f;
                if (work->driveSpeed < minimumSpeed)
                    work->driveSpeed = minimumSpeed;
            }
        }
    }
    minimum = -maximum;
    if (work->driveSpeed >= 0.0f) {
        if (direction > 0x8000) {
            if (direction <= 0xc71c) {
                if (work->steerOffsetAngle > minimum)
                    work->steerOffsetAngle -= work->tuning->steerStepFixed16;
                else
                    work->steerOffsetAngle = minimum;
            } else {
                work->steerOffsetAngle = -((0x10000 - direction) / 2);
            }
        } else if (direction >= 0x38e3) {
            if (work->steerOffsetAngle < maximum)
                work->steerOffsetAngle += work->tuning->steerStepFixed16;
            else
                work->steerOffsetAngle = maximum;
        } else {
            work->steerOffsetAngle = direction / 2;
        }
    } else if (direction > 0x8000) {
        if (direction >= 0x9c71) {
            if (work->steerOffsetAngle > minimum)
                work->steerOffsetAngle -= work->tuning->steerStepFixed16;
            else
                work->steerOffsetAngle = minimum;
        } else {
            work->steerOffsetAngle = -((direction - 0x8000) / 2);
        }
    } else if (direction < 0x638e) {
        if (work->steerOffsetAngle < maximum)
            work->steerOffsetAngle += work->tuning->steerStepFixed16;
        else
            work->steerOffsetAngle = maximum;
    } else {
        work->steerOffsetAngle = (0x8000 - direction) / 2;
    }

    flmwDistanceToGoal(character, work, &distance);
    flmwSetMotionDeltaFromThrottleAndSteer(context, character, work->driveSpeed, -work->steerOffsetAngle);
    flmwApplyMotionDeltaToActor(character);
    if (work->interactionProfile)
        flmwApplyForkliftSpacingAssist(context, character);
    else if (work->ownerCharacter == kForkliftPlayerId)
        flmwUpdateAuthoredCameraBlend(context, work);
    if (!(distance > 1.0f)) {
        if (work->stopOnGoalArrival) {
            work->driveSpeed = work->throttleDelta = 0.0f;
        }
        SCEN_WriteAccumulatorBoolean(context, 0);
    } else {
        SCEN_WriteAccumulatorBoolean(context, 1);
    }
#else
    Vector3 position;
    float x;
    float z;
    Vector2 rotation;
    float relativeZ;
    float relativeX;
    int32_t maximum;
    float distance;
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    Character *const character = SCEN_FindCharacterByFunctionId(context, (words ? words[0] : 0));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW))));

    CHAR_GetLocalPosition(character, &position);
    x = position.x - work->goalPosition.x;
    z = position.z - work->goalPosition.z;

    CalculateFixedSinCos(((uint32_t)(-CHAR_GetLocalYaw(character))), &rotation);
    relativeZ = z * rotation.y - x * rotation.x;
    relativeX = SHEN_FMA(rotation.x, z, x * rotation.y);
    {
const int32_t direction = Shenmue_Atan2Fixed(-relativeX, -relativeZ);
    maximum = work->tuning->maxSteerFixed16;
    if (work->driveSpeed < 0.0f) {
        if (direction <= 0x8000) {
            if (direction > 0x638d)
                work->steerOffsetAngle = (0x8000 - direction) / 2;
            else if (work->steerOffsetAngle >= maximum)
                work->steerOffsetAngle = maximum;
            else
                work->steerOffsetAngle += work->tuning->steerStepFixed16;
        } else if (direction < 0x9c71) {
            work->steerOffsetAngle = -((direction - 0x8000) / 2);
        } else if (work->steerOffsetAngle <= -maximum) {
            work->steerOffsetAngle = -maximum;
        } else {
            work->steerOffsetAngle -= work->tuning->steerStepFixed16;
        }
    } else if (direction <= 0x8000) {
        if (direction < 0x38e3)
            work->steerOffsetAngle = direction / 2;
        else if (work->steerOffsetAngle < maximum)
            work->steerOffsetAngle += work->tuning->steerStepFixed16;
        else
            work->steerOffsetAngle = maximum;
    } else if (direction > 0xc71c) {
        work->steerOffsetAngle = -((0x10000 - direction) / 2);
    } else if (work->steerOffsetAngle > -maximum) {
        work->steerOffsetAngle -= work->tuning->steerStepFixed16;
    } else {
        work->steerOffsetAngle = -maximum;
    }

    flmwDistanceToGoal(character, work, &distance);
    flmwSetMotionDeltaFromThrottleAndSteer(context, character, work->driveSpeed, -work->steerOffsetAngle);
    flmwApplyMotionDeltaToActor(character);
    if (distance > 1.0f) {
        if (context && context->stack)
            context->stack->accumulator = ((uint32_t)(((uint32_t)(0xffffffffU))));
    } else {
        if (work->stopOnGoalArrival == 0)
            work->driveSpeed = 0.0f;
        if (context && context->stack)
            context->stack->accumulator = ((uint32_t)(((uint32_t)(0))));
    }

}
#endif
}
