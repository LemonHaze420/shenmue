bool PTMV_UpdateFollowerMotion(Character *character, PartyWork *work, PartyMotionWork *motion) {
    Vector3 position;
    float amount;
    int32_t facing;
    int32_t difference;
    int32_t yaw;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    Vector3 target;
    Vector3 delta;
#else
    Vector3 delta;
    Vector3 target;
#endif
    const PartyTrailSegment *point;
    float distance;
    float scale, step;
    CHAR_GetPosition(character, &position);
    distance = CalculatePlanarMagnitude(work->latest.source.x - position.x, work->latest.source.z - position.z);
    if (work->followSpeedScale == 1.0f) {
        if (work->walkDistance - 0.5f > distance && work->averageSourceStep < 0.01f) {
            work->currentStep = 0.0f;
            motion->interpolationAmount = 0.0f;
            PTMV_RequestAnimation(motion, 89, work);
            return true;
        }
        if (work->walkDistance > distance) {
            step = work->averageSourceStep;
            scale = 0.79999995f;
        } else if (work->runDistance > distance) {
            step = work->averageSourceStep;
            scale = 1.0f;
        } else if (work->runDistance + 1.0f > distance) {
            step = work->averageSourceStep;
            scale = 1.1999999f;
        } else if (work->runDistance + 5.0f > distance) {
            step = work->runStep;
            scale = 1.1999999f;
        } else {
            step = work->runStep;
            scale = 2.0f;
        }
    } else {
        if (work->walkDistance > distance && work->averageSourceStep < 0.01f) {
            work->runLatch = 0;
            work->currentStep = 0.0f;
            motion->interpolationAmount = 0.0f;
            PTMV_RequestAnimation(motion, 89, work);
            return true;
        }
        if (work->runDistance > distance && !work->runLatch) {
            step = work->averageSourceStep;
        } else {
            if (work->walkDistance > distance)
                work->runLatch = 0;
            else
                work->runLatch = 1;
            step = work->runStep;
        }
        scale = work->followSpeedScale;
    }
    if (work->walkStep > step)
        step = work->walkStep;
    step *= scale;
    point = &work->trail[(int16_t)work->trailTargetIndex];
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    while (work->trailWriteIndex != work->trailTargetIndex) {
        distance = CalculatePlanarMagnitude(point->offset.x - position.x, point->offset.z - position.z);
        if (distance > 0.19999999f)
            break;
#else
    for (;;) {
        if (work->trailWriteIndex == work->trailTargetIndex)
            break;
        if (CalculatePlanarMagnitude(point->offset.x - position.x, point->offset.z - position.z) > 0.19999999f)
            break;
#endif
        if (++work->trailTargetIndex >= 50)
            work->trailTargetIndex = 0;
        point = &work->trail[(int16_t)work->trailTargetIndex];
    }
    target = point->offset;
    delta.x = target.x - position.x;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    delta.z = target.z - position.z;
    if (step > work->currentStep) {
        const float maximum = work->currentStep + 0.02f;
        if (step > maximum)
            step = maximum;
    }
    work->currentStep = step;
    yaw = ArcTan2Fixed(delta.x, delta.z) - 0x8000;
    difference = yaw - work->followerYaw;
    difference += 0x8000;
    difference &= 0xffff;
    difference -= 0x8000;
#else
    delta.y = 0.0f;
    delta.z = target.z - position.z;
    if (step > work->currentStep && step > work->currentStep + 0.02f)
        step = work->currentStep + 0.02f;
    work->currentStep = step;
    yaw = ((int32_t)(ArcTan2Fixed(delta.x, delta.z)));
    difference = ((uint16_t)(yaw - work->followerYaw)) - 0x8000;
#endif
    if (difference > 0)
        work->followerYaw += difference > 2730 ? 2730 : difference;
    else
        work->followerYaw += difference < -2730 ? -2730 : difference;
    if (difference < -2730 || difference > 2730) {
        step = work->walkStep;
        work->currentStep = step;
    }
    CHAR_SetLocalYaw(character, work->followerYaw);
    MOTM_SetActive(character, 0);
    facing = CHAR_GetLocalYaw(character) + 0x8000;
    position.x = SHEN_FMA(step, njSin(facing), position.x);
    position.z = SHEN_FMA(step, njCos(facing), position.z);
    CHAR_SetWorldPosition(character, &position);
    amount = (step - work->walkStep) * (1.0f / (work->runStep - work->walkStep));
    if (amount < 0.0f)
        amount = 0.0f;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    if (amount > motion->interpolationAmount) {
        const float next = motion->interpolationAmount + 0.049999997f;
        motion->interpolationAmount = amount > next ? next : amount;
    } else {
        const float next = motion->interpolationAmount + -0.049999997f;
        motion->interpolationAmount = next > amount ? next : amount;
    }
#else
    if (amount > motion->interpolationAmount) {
        const float next = motion->interpolationAmount + 0.049999997f;
        if (amount > next)
            motion->interpolationAmount = next;
        else
            motion->interpolationAmount = amount;
    } else {
        const float next = motion->interpolationAmount + -0.049999997f;
        if (next > amount)
            motion->interpolationAmount = next;
        else
            motion->interpolationAmount = amount;
    }
#endif
    motion->motionFlags |= 0x100U;
    PTMV_RequestAnimation(motion, 735, work);
    return false;
}
