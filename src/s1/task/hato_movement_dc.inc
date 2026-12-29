static float ApplyCharacterAvoidance(HatoEntity *entity, float *averageAngle) {
    Vector3 target;
    float result;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    register float fullTurn;
#endif
    const Vector3 *next;
    int32_t angleCount = 0;
    bool first = true;
    float angleSum = 0.0f;
    (*averageAngle) = 0.0f;

    navGetPlayerPosition(&target);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    fullTurn = 65535.0f;
#endif

    for (;;) {
        Vector3 position;
        position = entity->position;
        entity->pitch = 0;
        entity->roll = 0;
        result = DistanceXZ(target, position);
        if (2.5f > result) {
            float direction;
            if (entity->state != 4U) {
                if (1.5f > result) {
                    entity->state = 4;
                    if (!(g_hato_ticks > 0)) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
                        Execute3DSoundCommand(0x705a9U, 4U, &position, 4.0f, 40.0f, 0U);
#else
                        PlayTakeoffSound(&position);
#endif
                        g_hato_ticks = 15;
                    }
                } else {
                    entity->state = 2;
                }
            }
            direction = CalculatePigeonAngle(target, position, entity->yaw);
            angleSum += direction;
            ++angleCount;
            if (direction > 0.0f && 180.0f > direction) {
                entity->yaw = entity->yaw - (((int32_t)((180.0f - direction) / 5.0f * 8192.0f / 45.0f)) & 0xffffffff);
            } else {
                if (0.0f > direction)
                    direction += 360.0f;
                direction += -180.0f;
                entity->yaw += ((int32_t)(direction / 5.0f * 8192.0f / 45.0f)) & 0xffffffff;
            }
            if (0.0f > ((float)(entity->yaw)))
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
                entity->yaw = ((int32_t)(((float)(entity->yaw)) + fullTurn));
            else if (((float)(entity->yaw)) > fullTurn)
                entity->yaw = ((int32_t)(((float)(entity->yaw)) - fullTurn));
#else
                entity->yaw = ((int32_t)(((float)(entity->yaw)) + 65535.0f));
            else if (((float)(entity->yaw)) > 65535.0f)
                entity->yaw = ((int32_t)(((float)(entity->yaw)) - 65535.0f));
#endif
        } else {
            result = 255.0f;
        }
        if (first) {
            next = ((const Vector3 *)(GetFirstCollisionTransform()));
            first = false;
        } else {
            next = ((const Vector3 *)(GetNextCollisionTransform()));
        }
        if (!next)
            break;
        target = *next;
    }
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    if (angleCount)
        *averageAngle = angleSum / ((float)(angleCount));
    else
        *averageAngle = 0.0f;
#else
    (*averageAngle) = angleCount != 0 ? angleSum / ((float)(angleCount)) : 0.0f;
#endif
    return result;
}

static void UpdateEntity(register HatoEntity *entity, int32_t unused) {
    Vector3 center;
    Vector3 position;
    Vector3 ahead;
    Vector3 ryoPosition;
    float aheadX;
    float randomTurnDegrees;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    register float stepX;
#else
    float stepX;
#endif
    float averageAngle;
    float proportion;
    float lastAvoidanceDistance;
    float ryoDistance;
    float alphaStep;
    float centerDistance;
    register float targetAngle;
    float speed;
    float aheadZ;
    float stepZ;
    int32_t randomTurn;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    register int32_t randomDelta;
    randomTurn = 0;
    navGetPlayerPosition(&ryoPosition);
    ryoDistance = DistanceXZ(ryoPosition, entity->position);
    alphaStep = 0.05f;
    if (ryoDistance > 30.0f && entity->alpha > 0.0f) {
        if (!((entity->alpha -= alphaStep) > 0.0f)) {
            entity->alpha = 0.0f;
            entity->renderFlag = 1;
        } else {
            entity->renderFlag = 0;
        }
    } else if (28.0f > ryoDistance || entity->alpha > 0.0f) {
        if (!(1.0f > entity->alpha))
            entity->alpha = 1.0f;
        else
            entity->alpha += alphaStep;
#else
    int32_t randomDelta;
    randomTurn = 0;
    navGetPlayerPosition(&ryoPosition);
    ryoDistance = DistanceXZ(ryoPosition, entity->position);
    alphaStep = 0.049999997f;
    if (ryoDistance > 30.0f && entity->alpha > 0.0f) {
        if ((entity->alpha -= alphaStep) > 0.0f) {
            entity->renderFlag = 0;
        } else {
            entity->alpha = 0.0f;
            entity->renderFlag = 1;
        }
    } else if (28.0f > ryoDistance || entity->alpha > 0.0f) {
        if (1.0f > entity->alpha)
            entity->alpha += alphaStep;
        else
            entity->alpha = 1.0f;
#endif
        entity->renderFlag = 1;
    } else {
        entity->renderFlag = 0;
        return;
    }

    if (entity->state == 4U && entity->flightAngle > 180.0f) {
        entity->flightAngle = 0.0f;
        entity->state = 3;
    }
    if (entity->state != 4U) {
        entity->state = 3;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        if (((int8_t)(entity->avoidanceTimer)) <= 0)
            lastAvoidanceDistance = ApplyCharacterAvoidance(entity, &averageAngle);
        else
            --entity->avoidanceTimer;
    }

    position = entity->position;
    center = TempHATO->center;
#else
        if (((int8_t)(entity->avoidanceTimer)) > 0)
            --entity->avoidanceTimer;
        else
            lastAvoidanceDistance = ApplyCharacterAvoidance(entity, &averageAngle);
    }

    S1_COPY_VECTOR3(position, entity->position);
    S1_COPY_VECTOR3(center, TempHATO->center);
#endif
    entity->pitch = 0;
    entity->roll = 0;
    centerDistance = DistanceXZ(center, position);
    if (centerDistance > TempHATO->maxDistance || ((int8_t)(entity->turnTimer)) <= 0) {
        if ((centerDistance - TempHATO->maxDistance) + -1.0f > 2.0f) {
            proportion = 1.0f;
        } else if (centerDistance > TempHATO->maxDistance) {
            if (lastAvoidanceDistance > 255.0f) {
                proportion = 19.0f * RandomFloat() + 1.0f;
                entity->turnTimer = (int32_t)(10.0f * RandomFloat() + 10.0f);
            } else {
                proportion = RandomFloat();
                proportion = 5.0f * proportion + 3.0f;
                entity->avoidanceTimer = 30;
            }
        } else {
            randomTurn = 1;
            randomTurnDegrees = 4.0f * RandomFloat() + 3.0f;
        }
        targetAngle = CalculatePigeonAngle(center, position, entity->yaw);
        randomDelta = ((int32_t)(randomTurnDegrees * 8192.0f / 45.0f)) & 0xffffffff;
        if (targetAngle > 0.0f && 180.0f > targetAngle) {
            if (randomTurn)
                entity->yaw = entity->yaw + randomDelta;
            else
                entity->yaw = entity->yaw + (((int32_t)(targetAngle / proportion * 8192.0f / 45.0f)) & 0xffffffff);
        } else {
            if (0.0f > targetAngle)
                targetAngle += 360.0f;
            if (randomTurn)
                entity->yaw = entity->yaw - randomDelta;
            else
                entity->yaw = entity->yaw - (((int32_t)((360.0f - targetAngle) / proportion * 8192.0f / 45.0f)) & 0xffffffff);
        }
    }
    if (0.0f > ((float)(entity->yaw)))
        entity->yaw = ((int32_t)(((float)(entity->yaw)) + 65535.0f));
    else if (((float)(entity->yaw)) > 65535.0f)
        entity->yaw = ((int32_t)(((float)(entity->yaw)) - 65535.0f));

    if (entity->state == 4U) {
        aheadX = SinFixed(entity->yaw + 0x8000) * 4.0f;
        aheadZ = CosFixed(entity->yaw + 0x8000) * 4.0f;
        (&ahead)->x = entity->position.x + aheadX;
        (&ahead)->z = entity->position.z + aheadZ;
        if (IsPointNearSegmentXZ(entity->position, ahead, ryoPosition, 0.5f)) {
            targetAngle = CalculatePigeonAngle(ryoPosition, entity->position, entity->yaw);
            if (targetAngle > 0.0f && 180.0f > targetAngle)
                entity->yaw = entity->yaw - 1456;
            else
                entity->yaw = entity->yaw + 1456;
            if (0.0f > ((float)(entity->yaw)))
                entity->yaw = ((int32_t)(((float)(entity->yaw)) + 65535.0f));
            else if (((float)(entity->yaw)) > 65535.0f)
                entity->yaw = ((int32_t)(((float)(entity->yaw)) - 65535.0f));
        }
    }

    if (entity->state == 4U)
        speed = kStepSize;
    else if (255.0f > lastAvoidanceDistance || ((int8_t)(entity->avoidanceTimer)) > 0)
        speed = 0.089999996f;
    else
        speed = 0.015f;
    stepX = SinFixed(entity->yaw + 0x8000) * speed;
    stepZ = CosFixed(entity->yaw + 0x8000) * speed;
    entity->position.x += stepX;
    entity->position.z += stepZ;
    if (entity->state == 4U) {
        entity->flightAngle += 3.0f;
        entity->position.y = SinFixed(((int32_t)(entity->flightAngle * 8192.0f / 45.0f)) & 0xffff) + 0.11f;
    } else {
        entity->position.y = 0.11f;
    }
    if (((int8_t)(entity->turnTimer)) > 0)
        --entity->turnTimer;
    else
        entity->turnTimer = (int32_t)(10.0f * RandomFloat() + 10.0f);
}

static void AdvanceEntityAnimation(HatoEntity *entity) {
    if (entity->state & 3U) {
        entity->animationFrame += 0.3f;
        if (entity->animationFrame >= 7.0f)
            entity->animationFrame += -7.0f;
    } else if (entity->state & 2U) {
        entity->animationFrame += 1.0f;
        if (entity->animationFrame >= 7.0f)
            entity->animationFrame += -7.0f;
    } else if (entity->state & 4U) {
        entity->animationFrame += 2.0f;
        if (entity->animationFrame >= 12.0f)
            entity->animationFrame += -12.0f;
    }
}
