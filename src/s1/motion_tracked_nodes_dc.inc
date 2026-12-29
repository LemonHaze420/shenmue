#if SHENMUE_IS_DEMO
void MOTN_CaptureTrackedNodePosition(MotionInformationPrefix *motion) {
#else
void MOTN_CaptureTrackedNodePosition(MotionInformationWork *motion) {
#endif
#if defined(SHENMUE_S1_SHC)
    int32_t index;
    MotionNodeRuntime *node;
    if (motion->updateMode) {
        motion->trackedNodeIndex = 10;
        return;
    }
    index = motion->trackedNodeIndex & 0x7fffffff;
    if (!(node = MOTN_FindNode(kMotionTrackedNodeIds[index], motion->previousNodes))) {
        motion->trackedNodeIndex = 10;
        return;
    }
    if ((int8_t)node->MNR_U_U bindFlags & 2) {
        g_motnTrackedNodePosition.x = node->effectorPosition.x;
        g_motnTrackedNodePosition.y = node->effectorPosition.y;
        g_motnTrackedNodePosition.z = node->effectorPosition.z;
    } else {
        motion->trackedNodeIndex = 10;
    }
#else
    if (!motion->updateMode) {
        const uint32_t index = ((uint32_t)(motion->trackedNodeIndex)) & 0x7fffffffU;
#if SHENMUE_IS_DEMO
        MotionNodeRuntime *const node = MOTN_FindNode(kMotionTrackedNodeIds[index], motion->previousNodes);
#else
        MotionNodeRuntime *const node = MOTN_FindNode(kMotionTrackedNodeIds[index], ((MotionNodeRuntime *)(motion->previousNodes)));
#endif
        if (node && node->MNR_U_U bindFlags & 2U) {
            g_motnTrackedNodePosition = node->effectorPosition;
            return;
        }
    }
    motion->trackedNodeIndex = 10;
#endif
}

#if SHENMUE_IS_DEMO
void MOTN_AlignNodesToTrackedNode(MotionInformationPrefix *motion, MotionNodeRuntime *nodes) {
#else
void MOTN_AlignNodesToTrackedNode(MotionInformationWork *motion, MotionNodeRuntime *nodes) {
#endif
#if defined(SHENMUE_S1_SHC)
    const int32_t index = motion->trackedNodeIndex & 0x7fffffff;
    MotionNodeRuntime *tracked;
    float offset[3];
    int32_t target;
#if defined(MOTN_UPDATE_EVALUATORS)
    const int32_t *trackedIds;
#else
    const int32_t *trackedIds = kMotionTrackedNodeIds;
#endif
    if (index >= 10)
        return;
#if defined(MOTN_UPDATE_EVALUATORS)
    if (!(tracked = MOTN_FindNode(kMotionTrackedNodeIds[index], nodes)))
#else
    if (!(tracked = MOTN_FindNode(trackedIds[index], nodes)))
#endif
        return;
    offset[0] = tracked->effectorPosition.x - g_motnTrackedNodePosition.x;
    offset[2] = tracked->effectorPosition.z - g_motnTrackedNodePosition.z;
    if (motion->trackedNodeIndex & 0x80000000U)
        offset[1] = tracked->effectorPosition.y - g_motnTrackedNodePosition.y;
    else
        offset[1] = 0.0f;
#if defined(MOTN_UPDATE_EVALUATORS)
    trackedIds = kMotionTrackedNodeIds;
#endif
    for (target = 0; target < 10; ++target) {
        if ((tracked = MOTN_FindNode(trackedIds[target], nodes)) != nullptr) {
            tracked->effectorPosition.x = tracked->effectorPosition.x - offset[0];
            tracked->effectorPosition.y = tracked->effectorPosition.y - offset[1];
            tracked->effectorPosition.z = tracked->effectorPosition.z - offset[2];
        }
    }
#else
    const uint32_t index = ((uint32_t)(motion->trackedNodeIndex)) & 0x7fffffffU;
    MotionNodeRuntime *tracked;
    float x;
    float z;
    float y;
    int32_t target;
    if (index >= 10U)
        return;
    tracked = MOTN_FindNode(kMotionTrackedNodeIds[index], nodes);
    if (!tracked)
        return;
    x = tracked->effectorPosition.x - g_motnTrackedNodePosition.x;
    z = tracked->effectorPosition.z - g_motnTrackedNodePosition.z;
    y = motion->trackedNodeIndex < 0 ? tracked->effectorPosition.y - g_motnTrackedNodePosition.y : 0.0f;
    for (target = 0; target < 10; ++target) {
        MotionNodeRuntime *const node = MOTN_FindNode(kMotionTrackedNodeIds[target], nodes);
        if (!node)
            continue;
        node->effectorPosition.x -= x;
        node->effectorPosition.y -= y;
        node->effectorPosition.z -= z;
    }
#endif
}
