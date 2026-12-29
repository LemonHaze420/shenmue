void MOTN_ApplyArmAimOffsetWithDamping(
    float radiusBias, float amount, MotionNodeRuntime *ankle, SHEN_CONST MotionContactTarget *target, Vector3 *current, Vector3 *damping, int32_t changed) {
    float distance;
    float scale;
    float reach;
    Vector3 delta;
    Vector3 push;
    delta.x = ankle->effectorPosition.x - target->position.x;
    delta.y = ankle->effectorPosition.y - target->position.y;
    delta.z = ankle->effectorPosition.z - target->position.z;
    distance = Vector3_CalcMagnitude(&delta);
    reach = radiusBias + target->radius;

    if (distance < 1.1920929e-07f)
        scale = 0.0f;
    else if (distance < reach / 2.0f)
        scale = (reach - distance) / distance;
    else
        scale = (reach * reach) / ((distance * distance) * 4.0f);
    push.x = delta.x * scale;
    push.y = delta.y * scale;
    push.z = delta.z * scale;
    if (changed) {
        damping->x += current->x - push.x;
        damping->y += current->y - push.y;
        damping->z += current->z - push.z;
    }
    if (SHEN_FABS(damping->x) > 0.001f)
        damping->x *= 0.9f;
    else
        damping->x = 0.0f;
    if (SHEN_FABS(damping->y) > 0.001f)
        damping->y *= 0.9f;
    else
        damping->y = 0.0f;
    if (SHEN_FABS(damping->z) > 0.001f)
        damping->z *= 0.9f;
    else
        damping->z = 0.0f;
    ankle->effectorPosition.x = SHEN_FMA(amount, push.x + damping->x, ankle->effectorPosition.x);
    ankle->effectorPosition.y = SHEN_FMA(amount, push.y + damping->y, ankle->effectorPosition.y);
    ankle->effectorPosition.z = SHEN_FMA(amount, push.z + damping->z, ankle->effectorPosition.z);
    current->x = push.x;
    current->y = push.y;
    current->z = push.z;
}

void MOTN_ProjectToMaxDistance(float maximum, MotionNodeRuntime *ankle, MotionNodeRuntime *thigh) {
    float distance;
    Vector3 delta;
    delta.x = thigh->transform->rows[3].x - ankle->effectorPosition.x;
    delta.y = thigh->transform->rows[3].y - ankle->effectorPosition.y;
    delta.z = thigh->transform->rows[3].z - ankle->effectorPosition.z;
    distance = Vector3_CalcMagnitude(&delta);
    if (distance > maximum && distance > 1.1920929e-07f) {
        const float scale = (distance - maximum) / distance;
        ankle->effectorPosition.x = ankle->effectorPosition.x + scale * delta.x;
        ankle->effectorPosition.y = ankle->effectorPosition.y + scale * delta.y;
        ankle->effectorPosition.z = ankle->effectorPosition.z + scale * delta.z;
    }
}

#if defined(SHENMUE_S1_SHC)
void MOTN_RestoreAnklePositions(MotionNodeRuntime *source, MotionNodeRuntime *active) {
#else
void MOTN_RestoreAnklePositions(MotionNodeRuntime *source) {
#endif
    if (!g_motnRightAnkleNode)
        return;
    if (!g_motnLeftAnkleNode)
        return;
    g_motnRightAnkleNode->effectorPosition.x = g_motnRightAnkleSampled.x;
    g_motnRightAnkleNode->effectorPosition.y = g_motnRightAnkleSampled.y;
    g_motnRightAnkleNode->effectorPosition.z = g_motnRightAnkleSampled.z;
    g_motnLeftAnkleNode->effectorPosition.x = g_motnLeftAnkleSampled.x;
    g_motnLeftAnkleNode->effectorPosition.y = g_motnLeftAnkleSampled.y;
    g_motnLeftAnkleNode->effectorPosition.z = g_motnLeftAnkleSampled.z;
    if (source) {
        if (!g_motnRightAnkleSourceNode)
            return;
        if (!g_motnLeftAnkleSourceNode)
            return;
        g_motnRightAnkleSourceNode->effectorPosition.x = g_motnRightAnkleSourceSampled.x;
        g_motnRightAnkleSourceNode->effectorPosition.y = g_motnRightAnkleSourceSampled.y;
        g_motnRightAnkleSourceNode->effectorPosition.z = g_motnRightAnkleSourceSampled.z;
        g_motnLeftAnkleSourceNode->effectorPosition.x = g_motnLeftAnkleSourceSampled.x;
        g_motnLeftAnkleSourceNode->effectorPosition.y = g_motnLeftAnkleSourceSampled.y;
        g_motnLeftAnkleSourceNode->effectorPosition.z = g_motnLeftAnkleSourceSampled.z;
    }
    g_pMotion->appliedPositionOffset.x = 0.0f;
    g_pMotion->appliedPositionOffset.y = 0.0f;
    g_pMotion->appliedPositionOffset.z = 0.0f;
}

#if defined(SHENMUE_S1_SHC)
#define MOTN_FIND_CONTACT_NODE MOTN_FindNode
#define MOTN_ACCUMULATE_SQUARE(total, delta) ((total) += (delta) * (delta))
#else
#define MOTN_FIND_CONTACT_NODE MOTN_FindBranchNode
#define MOTN_ACCUMULATE_SQUARE(total, delta) ((total) = SHEN_FMA(delta, delta, total))
#endif

void MOTN_ApplyArmTargetsAndLengthClamp(MotionNodeRuntime *source, MotionNodeRuntime *active) {
    MotionNodeRuntime *rightThigh;
    MotionNodeRuntime *leftThigh;
    MotionContactTarget *target;
    int32_t index;
    Vector3 delta;
    float contactBlend;
    float rightLength;
    float leftLength;
    float rightBest;
    float leftBest;
    float amount;
    float inverse;
    int32_t rightIndex;
    int32_t leftIndex;
    Vector3 *rightCubic;
    Vector3 *leftCubic;
    g_motnRightAnkleNode = nullptr;
    g_motnLeftAnkleNode = nullptr;
    g_motnRightAnkleSourceNode = nullptr;
    g_motnLeftAnkleSourceNode = nullptr;
    if ((g_pMotion->interpolationMode == 11 || g_pMotion->interpolationMode == 7) && !g_motnArmBlendMode) {
        g_motnArmBlendMode = 1;
        return;
    }
    contactBlend = g_pMotion->contactIKBlend;
    g_pMotion->contactIKBlend = 0.0f;
    if (!(rightThigh = MOTN_FIND_CONTACT_NODE(14, active)))
        return;
    if (!(leftThigh = MOTN_FIND_CONTACT_NODE(8, active)))
        return;
    if (!(g_motnRightAnkleNode = MOTN_FIND_CONTACT_NODE(17, rightThigh)))
        return;
    if (!(g_motnLeftAnkleNode = MOTN_FIND_CONTACT_NODE(11, leftThigh)))
        return;
    g_motnRightAnkleSampled.x = g_motnRightAnkleNode->effectorPosition.x;
    g_motnRightAnkleSampled.y = g_motnRightAnkleNode->effectorPosition.y;
    g_motnRightAnkleSampled.z = g_motnRightAnkleNode->effectorPosition.z;
    g_motnLeftAnkleSampled.x = g_motnLeftAnkleNode->effectorPosition.x;
    g_motnLeftAnkleSampled.y = g_motnLeftAnkleNode->effectorPosition.y;
    g_motnLeftAnkleSampled.z = g_motnLeftAnkleNode->effectorPosition.z;
    rightCubic = &g_motnRightAnkleCubic;
    leftCubic = &g_motnLeftAnkleCubic;
    if (source) {
        if (!(g_motnRightAnkleSourceNode = MOTN_FIND_CONTACT_NODE(17, source)))
            return;
        if (!(g_motnLeftAnkleSourceNode = MOTN_FIND_CONTACT_NODE(11, source)))
            return;
        if (g_motnIgnoreArmIK) {
            g_motnRightAnkleSourceNode->effectorPosition.x = g_pMotion->cachedAnklePosition[1].x;
            g_motnRightAnkleSourceNode->effectorPosition.y = g_pMotion->cachedAnklePosition[1].y;
            g_motnRightAnkleSourceNode->effectorPosition.z = g_pMotion->cachedAnklePosition[1].z;
            g_motnLeftAnkleSourceNode->effectorPosition.x = g_pMotion->cachedAnklePosition[0].x;
            g_motnLeftAnkleSourceNode->effectorPosition.y = g_pMotion->cachedAnklePosition[0].y;
            g_motnLeftAnkleSourceNode->effectorPosition.z = g_pMotion->cachedAnklePosition[0].z;
        }
        g_motnRightAnkleSourceSampled.x = g_motnRightAnkleSourceNode->effectorPosition.x;
        g_motnRightAnkleSourceSampled.y = g_motnRightAnkleSourceNode->effectorPosition.y;
        g_motnRightAnkleSourceSampled.z = g_motnRightAnkleSourceNode->effectorPosition.z;
        g_motnLeftAnkleSourceSampled.x = g_motnLeftAnkleSourceNode->effectorPosition.x;
        g_motnLeftAnkleSourceSampled.y = g_motnLeftAnkleSourceNode->effectorPosition.y;
        g_motnLeftAnkleSourceSampled.z = g_motnLeftAnkleSourceNode->effectorPosition.z;
        if (g_pMotion->interpolationMode == 11 || g_pMotion->interpolationMode == 7) {
            MOTN_InterpolateCubicPosition(g_motnRightAnkleSourceNode->interpolationAmount, rightCubic, g_motnRightAnkleSourceNode, g_motnRightAnkleNode);
            g_motnRightAnkleNode->effectorPosition.x = rightCubic->x;
            g_motnRightAnkleNode->effectorPosition.y = rightCubic->y;
            g_motnRightAnkleNode->effectorPosition.z = rightCubic->z;
            MOTN_InterpolateCubicPosition(g_motnLeftAnkleSourceNode->interpolationAmount, leftCubic, g_motnLeftAnkleSourceNode, g_motnLeftAnkleNode);
            g_motnLeftAnkleNode->effectorPosition.x = leftCubic->x;
            g_motnLeftAnkleNode->effectorPosition.y = leftCubic->y;
            g_motnLeftAnkleNode->effectorPosition.z = leftCubic->z;
        } else {
            float *component;
            amount = g_motnRightAnkleSourceNode->interpolationAmount;
            inverse = 1.0f - amount;
            component = &g_motnRightAnkleNode->effectorPosition.x;
            *component = SHEN_FMA(inverse, g_motnRightAnkleSourceNode->effectorPosition.x, amount * *component);
            component = &g_motnRightAnkleNode->effectorPosition.y;
            *component = SHEN_FMA(inverse, g_motnRightAnkleSourceNode->effectorPosition.y, amount * *component);
            component = &g_motnRightAnkleNode->effectorPosition.z;
            *component = SHEN_FMA(inverse, g_motnRightAnkleSourceNode->effectorPosition.z, amount * *component);
            amount = g_motnLeftAnkleSourceNode->interpolationAmount;
            inverse = 1.0f - amount;
            component = &g_motnLeftAnkleNode->effectorPosition.x;
            *component = SHEN_FMA(inverse, g_motnLeftAnkleSourceNode->effectorPosition.x, amount * *component);
            component = &g_motnLeftAnkleNode->effectorPosition.y;
            *component = SHEN_FMA(inverse, g_motnLeftAnkleSourceNode->effectorPosition.y, amount * *component);
            component = &g_motnLeftAnkleNode->effectorPosition.z;
            *component = SHEN_FMA(inverse, g_motnLeftAnkleSourceNode->effectorPosition.z, amount * *component);
        }
    }
    g_pMotion->cachedAnklePosition[1].x = g_motnRightAnkleNode->effectorPosition.x;
    g_pMotion->cachedAnklePosition[1].y = g_motnRightAnkleNode->effectorPosition.y;
    g_pMotion->cachedAnklePosition[1].z = g_motnRightAnkleNode->effectorPosition.z;
    g_pMotion->cachedAnklePosition[0].x = g_motnLeftAnkleNode->effectorPosition.x;
    g_pMotion->cachedAnklePosition[0].y = g_motnLeftAnkleNode->effectorPosition.y;
    g_pMotion->cachedAnklePosition[0].z = g_motnLeftAnkleNode->effectorPosition.z;
    if (g_currentMotionUpdateMode)
        return;
    if (g_motnIsRyo == 1)
        return;
    if (g_pMotion->updateMode)
        return;
    if (!(g_pMotion->rootAngleFlags & 0x800U))
        return;
    if (!g_pMotion->frameContactOverlay)
        return;
    if (!((MotionContactTargetList *)(g_pMotion->frameContactOverlay))->entries)
        return;
    g_pMotion->contactIKBlend = contactBlend;
    if (!g_pMotion->contactIKEnabled && g_pMotion->contactIKBlend < 1.1920929e-07f)
        return;
    delta.x = rightThigh->transform->rows[3].x - g_motnRightAnkleNode->effectorPosition.x;
    delta.y = rightThigh->transform->rows[3].y - g_motnRightAnkleNode->effectorPosition.y;
    delta.z = rightThigh->transform->rows[3].z - g_motnRightAnkleNode->effectorPosition.z;
    rightLength = Vector3_CalcMagnitude(&delta);
    delta.x = leftThigh->transform->rows[3].x - g_motnLeftAnkleNode->effectorPosition.x;
    delta.y = leftThigh->transform->rows[3].y - g_motnLeftAnkleNode->effectorPosition.y;
    delta.z = leftThigh->transform->rows[3].z - g_motnLeftAnkleNode->effectorPosition.z;
    leftLength = Vector3_CalcMagnitude(&delta);
    if (g_motnCubicScratch) {
        target = ((MotionContactTargetList *)(g_pMotion->frameContactOverlay))->entries;
        for (index = 0; index < ((MotionContactTargetList *)(g_pMotion->frameContactOverlay))->count; ++index, ++target) {
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_EU) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
            if (target->type >= 7 && target->type <= 18)
                continue;
            target->position.x -= g_pMotion->appliedPositionOffset.x;
            target->position.y -= g_pMotion->appliedPositionOffset.y;
            target->position.z -= g_pMotion->appliedPositionOffset.z;
#else
            if (target->type < 7 || target->type > 18) {
                target->position.x -= g_pMotion->appliedPositionOffset.x;
                target->position.y -= g_pMotion->appliedPositionOffset.y;
                target->position.z -= g_pMotion->appliedPositionOffset.z;
            }
#endif
        }
    }
    rightBest = 10000.0f;
    leftBest = 10000.0f;
    g_motnContactRadiusBias = g_pMotion->contactTargetRadiusBias;
    target = ((MotionContactTargetList *)(g_pMotion->frameContactOverlay))->entries;
    for (index = 0; index < ((MotionContactTargetList *)(g_pMotion->frameContactOverlay))->count; ++index, ++target) {
        float difference;
        float distance;
        if (target->type >= 7 && target->type <= 18)
            continue;
        difference = g_motnRightAnkleNode->effectorPosition.y - target->position.y;
        distance = difference * difference;
        if (distance < rightBest) {
            difference = g_motnRightAnkleNode->effectorPosition.x - target->position.x;
            MOTN_ACCUMULATE_SQUARE(distance, difference);
            if (distance < rightBest) {
                difference = g_motnRightAnkleNode->effectorPosition.z - target->position.z;
                MOTN_ACCUMULATE_SQUARE(distance, difference);
                if (distance < rightBest) {
                    rightBest = distance;
                    rightIndex = index;
                }
            }
        }
        difference = g_motnLeftAnkleNode->effectorPosition.y - target->position.y;
        distance = difference * difference;
        if (distance < leftBest) {
            difference = g_motnLeftAnkleNode->effectorPosition.x - target->position.x;
            MOTN_ACCUMULATE_SQUARE(distance, difference);
            if (distance < leftBest) {
                difference = g_motnLeftAnkleNode->effectorPosition.z - target->position.z;
                MOTN_ACCUMULATE_SQUARE(distance, difference);
                if (distance < leftBest) {
                    leftBest = distance;
                    leftIndex = index;
                }
            }
        }
    }
    if (g_pMotion->contactIKEnabled && g_pMotion->contactIKBlend < 1.0f)
        g_pMotion->contactIKBlend += 0.099999995f;
    else if (!g_pMotion->contactIKEnabled)
        g_pMotion->contactIKBlend -= 0.099999995f;
    if (g_pMotion->contactIKBlend > 1.0f)
        g_pMotion->contactIKBlend = 1.0f;
    else if (g_pMotion->contactIKBlend < 0.0f)
        g_pMotion->contactIKBlend = 0.0f;
#if defined(SHENMUE_S1_SHC)
    {
        int32_t previousIndex;
        target = ((MotionContactTargetList *)(g_pMotion->frameContactOverlay))->entries + rightIndex;
        previousIndex = g_pMotion->previousFootContactTargetIndex[1];
        MOTN_ApplyArmAimOffsetWithDamping(g_motnContactRadiusBias, g_pMotion->contactIKBlend, g_motnRightAnkleNode, target,
            &g_pMotion->footTargetCurrent[1], &g_pMotion->footTargetDamping[1], previousIndex != rightIndex && previousIndex != -1);
        g_pMotion->previousFootContactTargetIndex[1] = rightIndex;
        target = ((MotionContactTargetList *)(g_pMotion->frameContactOverlay))->entries + leftIndex;
        previousIndex = g_pMotion->previousFootContactTargetIndex[0];
        MOTN_ApplyArmAimOffsetWithDamping(g_motnContactRadiusBias, g_pMotion->contactIKBlend, g_motnLeftAnkleNode, target,
            &g_pMotion->footTargetCurrent[0], &g_pMotion->footTargetDamping[0], previousIndex != leftIndex && previousIndex != -1);
    }
#else
    MOTN_ApplyArmAimOffsetWithDamping(g_motnContactRadiusBias, g_pMotion->contactIKBlend, g_motnRightAnkleNode,
        ((MotionContactTargetList *)(g_pMotion->frameContactOverlay))->entries + rightIndex, &g_pMotion->footTargetCurrent[1],
        &g_pMotion->footTargetDamping[1],
        rightIndex != g_pMotion->previousFootContactTargetIndex[1] && g_pMotion->previousFootContactTargetIndex[1] != -1);
    g_pMotion->previousFootContactTargetIndex[1] = rightIndex;
    MOTN_ApplyArmAimOffsetWithDamping(g_motnContactRadiusBias, g_pMotion->contactIKBlend, g_motnLeftAnkleNode,
        ((MotionContactTargetList *)(g_pMotion->frameContactOverlay))->entries + leftIndex, &g_pMotion->footTargetCurrent[0],
        &g_pMotion->footTargetDamping[0],
        leftIndex != g_pMotion->previousFootContactTargetIndex[0] && g_pMotion->previousFootContactTargetIndex[0] != -1);
#endif
    g_pMotion->previousFootContactTargetIndex[0] = leftIndex;
    MOTN_ProjectToMaxDistance(rightLength, g_motnRightAnkleNode, rightThigh);
    MOTN_ProjectToMaxDistance(leftLength, g_motnLeftAnkleNode, leftThigh);
    if (source) {
#if defined(SHENMUE_S1_SHC)
        g_motnRightAnkleSourceNode->effectorPosition.x = g_motnRightAnkleNode->effectorPosition.x;
        g_motnRightAnkleSourceNode->effectorPosition.y = g_motnRightAnkleNode->effectorPosition.y;
        g_motnRightAnkleSourceNode->effectorPosition.z = g_motnRightAnkleNode->effectorPosition.z;
#else
        g_motnRightAnkleSourceNode->effectorPosition = g_motnRightAnkleNode->effectorPosition;
#endif
        g_motnLeftAnkleSourceNode->effectorPosition.x = g_motnLeftAnkleNode->effectorPosition.x;
        g_motnLeftAnkleSourceNode->effectorPosition.y = g_motnLeftAnkleNode->effectorPosition.y;
        g_motnLeftAnkleSourceNode->effectorPosition.z = g_motnLeftAnkleNode->effectorPosition.z;
    }
    if (g_pMotion->interpolationMode == 11 || g_pMotion->interpolationMode == 7) {
        g_motnArmBlendMode = 2;
        rightCubic->x = g_motnRightAnkleNode->effectorPosition.x;
        rightCubic->y = g_motnRightAnkleNode->effectorPosition.y;
        rightCubic->z = g_motnRightAnkleNode->effectorPosition.z;
        leftCubic->x = g_motnLeftAnkleNode->effectorPosition.x;
        leftCubic->y = g_motnLeftAnkleNode->effectorPosition.y;
        leftCubic->z = g_motnLeftAnkleNode->effectorPosition.z;
    }
}

#undef MOTN_ACCUMULATE_SQUARE
#undef MOTN_FIND_CONTACT_NODE
