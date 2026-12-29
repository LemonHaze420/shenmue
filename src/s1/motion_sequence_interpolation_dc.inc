void MOTN_InitializeSequenceLiftCurve() {
    g_motnSequenceLiftCurve.present = 5;
    g_motnSequenceLiftCurve.block5Begin = kMotionSequenceLiftValues;
    g_motnSequenceLiftCurve.keyframeCount = 0;
    g_motnSequenceLiftCurve.block3Bytes = kMotionSequenceLiftFrames;
    g_motnSequenceLiftCurve.block4Data = kMotionSequenceLiftTypes;
    g_motnSequenceLiftCurve.block5Cursor = nullptr;
    g_motnSequenceLiftCurve.block5End = nullptr;
}

#if defined(SHENMUE_S1_SHC)
#if (defined(SHENMUE_TARGET_S1_DC_PASSPORT) || defined(SHENMUE_TARGET_S1_DC_EU))
#define MOTN_SEQUENCE_PROGRESS(work, value) \
    do { \
        (value) = (float)(work)->blendFramesTotal - (float)(work)->blendFramesRemaining; \
        if (g_framePresentationPermission > 0) \
            (value) += (float)g_framePresentationPermission * 0.199999996f; \
        (value) /= (float)(work)->blendFramesTotal; \
        (value) *= 2.0f; \
    } while (0)
#else
#define MOTN_SEQUENCE_PROGRESS(work, value) \
    do { \
        (value) = ((float)(work)->blendFramesTotal - (float)(work)->blendFramesRemaining) / (float)(work)->blendFramesTotal; \
        (value) *= 2.0f; \
    } while (0)
#endif
#define MOTN_SEQUENCE_LIFT(node) \
    SHEN_FMA(0.299999995f, MOTN_CalculateKeyframeForTime(&g_motnSequenceLiftCurve, (node)->interpolationAmount * 0.67499996f) - 0.13999999f, -0.01f)
#endif

void MOTN_ProcessSequenceInterpolation(MotionInformationWork *motion) {
    Vector3 delta;
    MotionNodeRuntime *active;
    MotionNodeRuntime *firstLeg;
    MotionNodeRuntime *blend;
    MotionNodeRuntime *leadArm;
    MotionNodeRuntime *head;
    MotionNodeRuntime *secondLeg;
    MotionNodeRuntime *trailArm;
    float progress;
    float rootDistance;
    float blendRise;
    float activeRise;
    float amount;
    float half;
    float blendWindow;
    float armProgress;
    float trail;
#if !defined(SHENMUE_S1_SHC)
    register float total;
    float riseDifference;
    float threshold;
    float limb;
    float distanceScale;
    float distance;
    float root;
    float lead;
    float trailing;
#endif

    MOTN_InitializeSequenceLiftCurve();
#if defined(SHENMUE_S1_SHC)
    g_motnSequenceTrailHandLift = 0.0f;
    g_motnSequenceLeadHandLift = 0.0f;
    g_motnSequenceRootLift = 0.0f;
    MOTN_SEQUENCE_PROGRESS(motion, progress);
    delta.x = ((MotionNodeRuntime *)motion->activeNodes)->effectorPosition.x - ((MotionNodeRuntime *)motion->blendTargetNodes)->effectorPosition.x;
    delta.y = ((MotionNodeRuntime *)motion->activeNodes)->effectorPosition.y - ((MotionNodeRuntime *)motion->blendTargetNodes)->effectorPosition.y;
    delta.z = ((MotionNodeRuntime *)motion->activeNodes)->effectorPosition.z - ((MotionNodeRuntime *)motion->blendTargetNodes)->effectorPosition.z;
    rootDistance = Vector3_CalcMagnitude(&delta);
    delta.x = delta.z = 0.0f;
    if (g_cubicSequenceDirection) {
        head = MOTN_FindNode(4, motion->blendTargetNodes);
        firstLeg = MOTN_FindNode(14, motion->blendTargetNodes);
        secondLeg = MOTN_FindNode(8, motion->blendTargetNodes);
        leadArm = MOTN_FindNode(30, motion->blendTargetNodes);
        trailArm = MOTN_FindNode(23, motion->blendTargetNodes);
    } else {
        head = MOTN_FindNode(4, motion->blendTargetNodes);
        firstLeg = MOTN_FindNode(8, motion->blendTargetNodes);
        secondLeg = MOTN_FindNode(14, motion->blendTargetNodes);
        leadArm = MOTN_FindNode(23, motion->blendTargetNodes);
        trailArm = MOTN_FindNode(30, motion->blendTargetNodes);
    }
    if (g_initializeCubicSequence) {
        active = MOTN_FindNode(6, motion->activeNodes);
        blend = MOTN_FindNode(6, motion->blendTargetNodes);
        active->effectorPosition.x = motion->rootOffsetPosition.x;
        active->effectorPosition.y = motion->rootOffsetPosition.y;
        active->effectorPosition.z = motion->rootOffsetPosition.z;
        blend->effectorPosition.x = motion->previousRootOffsetPosition.x;
        blend->effectorPosition.y = motion->previousRootOffsetPosition.y;
        blend->effectorPosition.z = motion->previousRootOffsetPosition.z;
    }
    activeRise = ((MotionNodeRuntime *)motion->activeNodes)->effectorPosition.y - motion->rootPreTranslate.y;
    blendRise = ((MotionNodeRuntime *)motion->blendTargetNodes)->effectorPosition.y - motion->rootBlendScratch[1];

    if ((((const MotionRigData *)kMotionRigData)[motion->basePoseTemplateIndex].nodes[0].position.y * 0.5f) / kMotionRigData[0].nodes[0].position.y >
        SHEN_FABS(blendRise - activeRise)) {
        amount = progress * 0.5f;
        MOTN_SetNodeInterpolation(motion->blendTargetNodes, amount > 1.0f ? 1.0f : amount);
    } else {
        if (activeRise - blendRise < 0.0f) {
            if (g_initializeCubicSequence) {
                motion->blendFrameCount = (uint16_t)(int32_t)((float)motion->blendFrameCount * 1.5f);
                motion->blendFramesRemaining = motion->blendFramesTotal = motion->blendFrameCount;
                if (motion->blendFramesRemaining)
                    --motion->blendFramesRemaining;
                MOTN_SEQUENCE_PROGRESS(motion, progress);
            }
            amount = progress * 0.5f;
            MOTN_SetNodeInterpolation(motion->blendTargetNodes, amount > 1.0f ? 1.0f : amount);
        } else {
            if (g_initializeCubicSequence) {
                motion->blendFrameCount = (uint16_t)(motion->blendFrameCount * 3U);
                motion->blendFramesRemaining = motion->blendFramesTotal = motion->blendFrameCount;
                if (motion->blendFramesRemaining)
                    --motion->blendFramesRemaining;
                MOTN_SEQUENCE_PROGRESS(motion, progress);
            }
            amount = progress - 1.0f;
            MOTN_SetNodeInterpolation(motion->blendTargetNodes, amount < 0.0f ? 0.0f : amount);
        }
    }
    half = progress * 0.5f;
    MOTN_SetBranchInterpolation(head, half > 1.0f ? 1.0f : half);
    MOTN_SetBranchInterpolation(firstLeg, half > 1.0f ? 1.0f : half);
    MOTN_SetBranchInterpolation(secondLeg, half > 1.0f ? 1.0f : half);
    blendWindow = motion->rootTransformBlend * 2.0f;
    armProgress = progress / blendWindow;
    MOTN_SetBranchInterpolation(leadArm, armProgress > 1.0f ? 1.0f : armProgress);
    trail = (2.0f - blendWindow) / blendWindow;
    trail = armProgress - trail;
    MOTN_SetBranchInterpolation(trailArm, trail < 0.0f ? 0.0f : trail);
    if (rootDistance > 0.7f)
        rootDistance = 1.0f;
    else
        rootDistance /= 0.7f;
    g_motnSequenceRootLift = (g_cubicSequenceDistance * rootDistance) * MOTN_SEQUENCE_LIFT((MotionNodeRuntime *)motion->blendTargetNodes);
    g_motnSequenceLeadHandLift = (g_cubicSequenceDistance * rootDistance) * MOTN_SEQUENCE_LIFT(leadArm);
    g_motnSequenceTrailHandLift = (g_cubicSequenceDistance * rootDistance) * MOTN_SEQUENCE_LIFT(trailArm);
#else
    g_motnSequenceRootLift = 0.0f;
    total = ((float)(motion->blendFramesTotal));
    progress = ((total - ((float)(motion->blendFramesRemaining))) / total) * 2.0f;
    active = ((MotionNodeRuntime *)(motion->activeNodes));
    blend = ((MotionNodeRuntime *)(motion->blendTargetNodes));
    delta.x = active->effectorPosition.x - blend->effectorPosition.x;
    delta.y = active->effectorPosition.y - blend->effectorPosition.y;
    delta.z = active->effectorPosition.z - blend->effectorPosition.z;
    g_motnSequenceTrailHandLift = g_motnSequenceRootLift;
    g_motnSequenceLeadHandLift = g_motnSequenceRootLift;
    rootDistance = Vector3_CalcMagnitude(&delta);
    head = MOTN_FindBranchNode(4, blend);
    firstLeg = MOTN_FindBranchNode(g_cubicSequenceDirection ? 14 : 8, blend);
    secondLeg = MOTN_FindBranchNode(g_cubicSequenceDirection ? 8 : 14, blend);
    leadArm = MOTN_FindBranchNode(g_cubicSequenceDirection ? 30 : 23, blend);
    trailArm = MOTN_FindBranchNode(g_cubicSequenceDirection ? 23 : 30, blend);
    if (g_initializeCubicSequence) {
        MOTN_FindBranchNode(6, active)->effectorPosition = motion->rootOffsetPosition;
        MOTN_FindBranchNode(6, blend)->effectorPosition = motion->previousRootOffsetPosition;
    }
    blendRise = blend->effectorPosition.y - motion->rootBlendScratch[1];
    activeRise = active->effectorPosition.y - motion->rootPreTranslate.y;
    riseDifference = SHEN_FABS(blendRise - activeRise);
    threshold = (kMotionRigRootHeights[motion->basePoseTemplateIndex] * 0.5f) / 1.1503999f;

    if (threshold > riseDifference) {
        amount = progress * 0.5f;
        if (amount > 1.0f)
            amount = 1.0f;
        MOTN_SetNodeInterpolation(amount, blend);
    } else {
        if (activeRise - blendRise >= 0.0f) {
            if (g_initializeCubicSequence) {
                motion->blendFrameCount = ((uint16_t)(motion->blendFrameCount * 3U));
                motion->blendFramesTotal = motion->blendFrameCount;
                motion->blendFramesRemaining = motion->blendFramesTotal;
                if (motion->blendFramesRemaining)
                    --motion->blendFramesRemaining;
                progress = ((((float)(motion->blendFramesTotal)) - ((float)(motion->blendFramesRemaining))) / ((float)(motion->blendFramesTotal))) * 2.0f;
            }
            amount = progress - 1.0f;
            if (amount < 0.0f)
                amount = 0.0f;
        } else {
            if (g_initializeCubicSequence) {
                motion->blendFrameCount = ((uint16_t)(((int32_t)(((float)(motion->blendFrameCount)) * 1.5f))));
                motion->blendFramesTotal = motion->blendFrameCount;
                motion->blendFramesRemaining = motion->blendFramesTotal;
                if (motion->blendFramesRemaining)
                    --motion->blendFramesRemaining;
                progress = ((((float)(motion->blendFramesTotal)) - ((float)(motion->blendFramesRemaining))) / ((float)(motion->blendFramesTotal))) * 2.0f;
            }
            amount = progress * 0.5f;
            if (amount > 1.0f)
                amount = 1.0f;
        }
        MOTN_SetNodeInterpolation(amount, blend);
    }
    half = progress * 0.5f;
    limb = half > 1.0f ? 1.0f : half;
    MOTN_SetBranchInterpolation(limb, head);
    MOTN_SetBranchInterpolation(limb, firstLeg);
    MOTN_SetBranchInterpolation(limb, secondLeg);
    blendWindow = motion->rootTransformBlend * 2.0f;
    armProgress = progress / blendWindow;
    MOTN_SetBranchInterpolation(armProgress > 1.0f ? 1.0f : armProgress, leadArm);
    trail = armProgress - (2.0f - blendWindow) / blendWindow;
    MOTN_SetBranchInterpolation(trail < 0.0f ? 0.0f : trail, trailArm);
    distanceScale = rootDistance > 0.7f ? 1.0f : rootDistance / 0.7f;
    distance = g_cubicSequenceDistance * distanceScale;
    root = MOTN_CalculateKeyframeForTime(&g_motnSequenceLiftCurve, blend->interpolationAmount * 0.67499995f);
    g_motnSequenceRootLift = SHEN_FMA(0.29999998f, root + -0.13999999f, -0.01f) * distance;
    lead = MOTN_CalculateKeyframeForTime(&g_motnSequenceLiftCurve, leadArm->interpolationAmount * 0.67499995f);
    g_motnSequenceLeadHandLift = SHEN_FMA(0.29999998f, lead + -0.13999999f, -0.01f) * distance;
    trailing = MOTN_CalculateKeyframeForTime(&g_motnSequenceLiftCurve, trailArm->interpolationAmount * 0.67499995f);
    g_motnSequenceTrailHandLift = SHEN_FMA(0.29999998f, trailing + -0.13999999f, -0.01f) * distance;
#endif
    g_motnSequencePreviousFrame = motion->previousFrameTimer;
    g_motnSequenceActiveFrame = motion->frameTimer;
}

#if defined(SHENMUE_S1_SHC)
#undef MOTN_SEQUENCE_PROGRESS
#undef MOTN_SEQUENCE_LIFT
#endif
