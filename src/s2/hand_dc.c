#include "shenmue.h"
#include "s2/hand_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

void *memset(void *destination, int value, unsigned int size);
float fabsf(float value);

unsigned char g_searchHandPairedTarget __asm__("__Q27shenmue2s2.g_searchHandPairedTarget");
Matrix4x4 g_searchHandPairTransform __asm__("__Q27shenmue2s2.g_searchHandPairTransform");
static Vector3 g_searchHandDefaultTargetOffset = {0.09f, 0, 0};
unsigned char searchHandSide;
Matrix4x4 searchHandChestReference, searchHandChestPrevious;
Vector3 searchHandChestPosition;
Vector3i searchHandChestRotation;

Vector3 HandMatrixRow(const Matrix4x4 *matrix, long row) {
    Vector3 result;
    switch (row) {
    case 0:
        result.x = matrix->rows[0].x;
        result.y = matrix->rows[0].y;
        result.z = matrix->rows[0].z;
        break;
    case 1:
        result.x = matrix->rows[1].x;
        result.y = matrix->rows[1].y;
        result.z = matrix->rows[1].z;
        break;
    case 2:
        result.x = matrix->rows[2].x;
        result.y = matrix->rows[2].y;
        result.z = matrix->rows[2].z;
        break;
    }
    return result;
}

/* @verified - d */
int mtwkIsSearchHandActive(const MotionWork *work) {
    if (work == g_searchHandMotionWork) {
        if ((work->sequenceFlags & MSF_SearchHand) == 0)
            return 0;
        return 1;
    }
    return 0;
}

/* @verified - d */
int mtwkClearSearchHandRequests(MotionWork *work) {
    long region, target;
    if (!mtwkIsSearchHandActive(work))
        return 0;
    for (region = 0; region < 5; ++region) {
        work->queuedMotionId[region] = 0;
        work->pendingLayerStartFrame[region] = -1.0f;
        work->layerLoopStartTime[region] = -1.0f;
        work->layerEndFrame[region] = -1.0f;
        work->parentBoneSelector = 9;
        work->requestedRootYawOffset = 0;
        work->overrideBlendTime = -1.0f;
    }
    for (target = 0; target < 9; ++target) {
        work->activeConstraintTarget[target] = 0;
        work->latchedConstraintTarget[target] = 0;
    }
    return 1;
}

/* @verified - d */
void mtwkAssignCallbacks(MotionWork *work) {
    if (mtwkIsSearchHandActive(work))
        SetCustomMotionOverride(&g_searchHandMotionOverride);
    g_searchHandPreviousSolveStatus = g_searchHandSolveStatus;
    g_searchHandSolveStatus = 0;
}

/* @verified - d */
long mtwkGetCustomOverrideFlags(const MotionWork *work) {
    if (!work || !g_searchHandMotionWork || !mtwkIsSearchHandActive(work) || !g_searchHandOverrideEnabled)
        return 0;
    return g_searchHandMotionOverride.flags;
}

/* @verified - d */
void GetSearchHandWristAngles(MotionWork *work, short *angles) {
    g_motionInterpolationType = (work->sequenceFlags >> 24U) & MI_Linear;
    if (mtwkIsSearchHandActive(work)) {
        if (g_searchHandMotionOverride.flags & 1U) {
            angles[0] = (short)(long)(g_searchHandConfigurations[0].jointAngles[7] * 57.29578f * 182.04443f);
            angles[1] = (short)(long)(g_searchHandConfigurations[0].jointAngles[6] * 57.29578f * 182.04443f);
        } else {
            g_motionCurrentAnimTime = ((MotionWorkBindings *)work)->rig.rightArm.clock.current.ticksTime * 0.033333335f;
            g_motionMaximumAnimTime = ((MotionWorkBindings *)work)->rig.rightArm.clock.authored.maxTime * 0.033333335f;
            angles[0] =
                (short)(long)(SampleMotionRigChannelAdvance(&((MotionWorkBindings *)work)->rig.rightArm.wristRotation[2].channel) * 57.29578f * 182.04443f);
            angles[1] =
                (short)(long)(SampleMotionRigChannelAdvance(&((MotionWorkBindings *)work)->rig.rightArm.wristRotation[1].channel) * 57.29578f * 182.04443f);
        }
        if (g_searchHandMotionOverride.flags & 2U) {
            angles[2] = (short)(long)(g_searchHandConfigurations[1].jointAngles[7] * 57.29578f * 182.04443f);
            angles[3] = (short)(long)(g_searchHandConfigurations[1].jointAngles[6] * 57.29578f * 182.04443f);
        } else {
            g_motionCurrentAnimTime = ((MotionWorkBindings *)work)->rig.leftArm.clock.current.ticksTime * 0.033333335f;
            g_motionMaximumAnimTime = ((MotionWorkBindings *)work)->rig.leftArm.clock.authored.maxTime * 0.033333335f;
            angles[2] =
                (short)(long)(SampleMotionRigChannelAdvance(&((MotionWorkBindings *)work)->rig.leftArm.wristRotation[2].channel) * 57.29578f * 182.04443f);
            angles[3] =
                (short)(long)(SampleMotionRigChannelAdvance(&((MotionWorkBindings *)work)->rig.leftArm.wristRotation[1].channel) * 57.29578f * 182.04443f);
        }
    } else {
        g_motionCurrentAnimTime = ((MotionWorkBindings *)work)->rig.rightArm.clock.current.ticksTime * 0.033333335f;
        g_motionMaximumAnimTime = ((MotionWorkBindings *)work)->rig.rightArm.clock.authored.maxTime * 0.033333335f;
        angles[0] = (short)(long)(SampleMotionRigChannelAdvance(&((MotionWorkBindings *)work)->rig.rightArm.wristRotation[2].channel) * 57.29578f * 182.04443f);
        angles[1] = (short)(long)(SampleMotionRigChannelAdvance(&((MotionWorkBindings *)work)->rig.rightArm.wristRotation[1].channel) * 57.29578f * 182.04443f);
        g_motionCurrentAnimTime = ((MotionWorkBindings *)work)->rig.leftArm.clock.current.ticksTime * 0.033333335f;
        g_motionMaximumAnimTime = ((MotionWorkBindings *)work)->rig.leftArm.clock.authored.maxTime * 0.033333335f;
        angles[2] = (short)(long)(SampleMotionRigChannelAdvance(&((MotionWorkBindings *)work)->rig.leftArm.wristRotation[2].channel) * 57.29578f * 182.04443f);
        angles[3] = (short)(long)(SampleMotionRigChannelAdvance(&((MotionWorkBindings *)work)->rig.leftArm.wristRotation[1].channel) * 57.29578f * 182.04443f);
    }
}

/* @verified - d */
int BeginSearchHand(Character *character, long handSelection, unsigned long jointTable) {
    long region, joint;
    unsigned long models;
    CharacterHandComponent *hand;
    if (!character)
        return 0;
    g_searchHandCharacter = character;
    g_searchHandMotionWork = charFindMotionwork(character);
    if (!g_searchHandMotionWork) {
        g_searchHandCharacter = 0;
        return 0;
    }
    if (g_searchHandMotionWork->sequenceFlags & MSF_SearchHand)
        return 1;
    for (region = 0; region < 5; ++region)
        if (g_searchHandMotionWork->regionFlags[region] & 0x10)
            return 0;
    if (jointTable > 3)
        jointTable = 0;
    g_searchHandMotionWork->sequenceFlags |= MSF_SearchHand;
    g_searchHandMotionOverride.flags = (unsigned long)(handSelection + 1);
    g_searchHandMotionOverride.evaluate = MotionCommonCallback;
    memset(&g_searchHandConfigurations[0], 0, sizeof(HandIKConfig));
    memset(&g_searchHandConfigurations[1], 0, sizeof(HandIKConfig));
    g_searchHandConfigurations[0].mode = HandIK_HoldTransform;
    g_searchHandConfigurations[1].mode = HandIK_HoldTransform;
    g_searchHandConfigurations[0].localTargetOffset = g_searchHandDefaultTargetOffset;
    g_searchHandConfigurations[1].localTargetOffset = g_searchHandDefaultTargetOffset;
    g_searchHandConfigurations[0].jointTable = (unsigned char)jointTable;
    g_searchHandConfigurations[1].jointTable = (unsigned char)jointTable;
    g_searchHandConfigurations[0].pathBias = 0;
    g_searchHandConfigurations[1].pathBias = 0;
    for (joint = 0; joint < 8; ++joint) {
        g_searchHandConfigurations[0].jointAngles[joint] = searchHandJointTables[g_searchHandConfigurations[0].jointTable][0][joint];
        g_searchHandConfigurations[1].jointAngles[joint] = searchHandJointTables[g_searchHandConfigurations[1].jointTable][1][joint];
    }
    UpdateAnimRate(&g_searchHandConfigurations[0].path[0].channel, 1.0f, 0.0f);
    UpdateAnimRate(&g_searchHandConfigurations[0].path[1].channel, 1.0f, 0.0f);
    UpdateAnimRate(&g_searchHandConfigurations[0].path[2].channel, 1.0f, 0.0f);
    UpdateAnimRate(&g_searchHandConfigurations[1].path[0].channel, 1.0f, 0.0f);
    UpdateAnimRate(&g_searchHandConfigurations[1].path[1].channel, 1.0f, 0.0f);
    UpdateAnimRate(&g_searchHandConfigurations[1].path[2].channel, 1.0f, 0.0f);
    models = SetLowQualityHands(g_searchHandCharacter);
    if (g_searchHandMotionOverride.flags & 1) {
        searchHandSide = 0;
        Matrix4x4_Push(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.chest.upperChestWorld);
        srchArmEvaluate(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.rightArm, 0, g_searchHandConfigurations[searchHandSide].jointAngles);
        Matrix4x4_TransformPoint(&g_searchHandConfigurations[searchHandSide].localTargetOffset, &g_searchHandConfigurations[searchHandSide].currentTarget);
        g_searchHandConfigurations[searchHandSide].currentAxisX = HandMatrixRow(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.rightArm.handWorld, 0);
        g_searchHandConfigurations[searchHandSide].currentAxisZ = HandMatrixRow(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.rightArm.handWorld, 2);
        PopCurrentMatrix(1);
        (searchHandSide + g_searchHandConfigurations)->flags |= HandIKEnabled;
        if (models) {
            hand = AllocateHNDR(g_searchHandCharacter);
            if (hand)
                SetCharacterHandRegionEnabled(hand, 1, 0, 1);
        }
        g_searchHandConfigurations[searchHandSide].commandDelay = 0;
        g_searchHandConfigurations[searchHandSide].beginPoseCommand = 0;
        g_searchHandConfigurations[searchHandSide].endPoseCommand = 0;
        (searchHandSide + g_searchHandConfigurations)->flags &= ~HandIKFastCommandTiming;
    }
    if (g_searchHandMotionOverride.flags & 2) {
        searchHandSide = 1;
        Matrix4x4_Push(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.chest.upperChestWorld);
        srchArmEvaluate(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.leftArm, 0, g_searchHandConfigurations[searchHandSide].jointAngles);
        Matrix4x4_TransformPoint(&g_searchHandConfigurations[searchHandSide].localTargetOffset, &g_searchHandConfigurations[searchHandSide].currentTarget);
        g_searchHandConfigurations[searchHandSide].currentAxisX = HandMatrixRow(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.leftArm.handWorld, 0);
        g_searchHandConfigurations[searchHandSide].currentAxisZ = HandMatrixRow(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.leftArm.handWorld, 2);
        PopCurrentMatrix(1);
        (searchHandSide + g_searchHandConfigurations)->flags |= HandIKEnabled;
        if (models) {
            hand = AllocateHNDL(g_searchHandCharacter);
            if (hand)
                SetCharacterHandRegionEnabled(hand, 1, 0, 1);
        }
        g_searchHandConfigurations[searchHandSide].commandDelay = 0;
        g_searchHandConfigurations[searchHandSide].beginPoseCommand = 0;
        g_searchHandConfigurations[searchHandSide].endPoseCommand = 0;
        (searchHandSide + g_searchHandConfigurations)->flags &= ~HandIKFastCommandTiming;
    }
    g_searchHandSolveStatus = 0;
    g_searchHandPreviousSolveStatus = 0;
    setSearchIKFlag(1.0f);
    return 1;
}

/* @verified - d */
void mtwkResetBlends(void) {
    CharacterHandComponent *hand;
    if (g_searchHandMotionWork) {
        MotionWork *work = g_searchHandMotionWork;
        work->sequenceFlags &= ~MSF_SearchHand;
        work->lowerBodyClock.playbackSpeed = 1.0f;
        work->chestClock.playbackSpeed = 1.0f;
        work->headClock.playbackSpeed = 1.0f;
        work->rightArmClock.playbackSpeed = 1.0f;
        work->leftArmClock.playbackSpeed = 1.0f;
    }
    if (g_searchHandCharacter) {
        if (g_searchHandMotionOverride.flags & 1U) {
            if ((hand = AllocateHNDR(g_searchHandCharacter)) != 0)
                SetCharacterHandRegionEnabled(hand, 0, 0, 1);
        }
        if (g_searchHandMotionOverride.flags & 2U) {
            if ((hand = AllocateHNDL(g_searchHandCharacter)) != 0)
                SetCharacterHandRegionEnabled(hand, 0, 0, 1);
        }
    }
    g_searchHandCharacter = 0;
    g_searchHandMotionWork = 0;
    g_searchHandOverrideEnabled = 0;
    g_searchHandChestOverrideEnabled = 0;
}

/* @verified - d */
void ResetSearchHandState(void) {
    g_searchHandCharacter = 0;
    g_searchHandMotionWork = 0;
    g_searchHandOverrideEnabled = 0;
    g_searchHandChestOverrideEnabled = 0;
}

float HandPathLength(const MotionRigAxis *path, float limit);

int srchSetTargetsWithParams(long side, const Matrix4x4 *transform, const Vector3 *tangentOrigin, const Vector3 *pathOrigin, unsigned char ticks) {
    Vector3 outgoing, incoming, start, blend, tangent, destination;
    const unsigned char hand = (unsigned char)side;
    float tangentLength, scale, pathLength, blendLength, total;
    long axis;
    if (!g_searchHandMotionWork || !transform)
        return 0;
    g_searchHandConfigurations[hand].destinationAxisX = HandMatrixRow(transform, 0);
    g_searchHandConfigurations[hand].destinationAxisZ = HandMatrixRow(transform, 2);
    destination.x = transform->rows[3].x;
    destination.y = transform->rows[3].y;
    destination.z = transform->rows[3].z;
    g_searchHandConfigurations[hand].totalTicks = g_searchHandConfigurations[hand].ticksRemaining = ticks;
    (hand + g_searchHandConfigurations)->flags |= HandIKPathActive;
    if (pathOrigin) {
        incoming = destination;
        if (tangentOrigin) {
            incoming.x -= tangentOrigin->x;
            incoming.y -= tangentOrigin->y;
            incoming.z -= tangentOrigin->z;
        } else {
            incoming.x -= pathOrigin->x;
            incoming.y -= pathOrigin->y;
            incoming.z -= pathOrigin->z;
        }
        outgoing = *pathOrigin;
        outgoing.x -= g_searchHandConfigurations[hand].currentTarget.x;
        outgoing.y -= g_searchHandConfigurations[hand].currentTarget.y;
        outgoing.z -= g_searchHandConfigurations[hand].currentTarget.z;
        start = *pathOrigin;
        blend = outgoing;
        tangent = incoming;
        (hand + g_searchHandConfigurations)->flags |= HandIKBlendToPath;
    } else {
        incoming = destination;
        if (tangentOrigin) {
            incoming.x -= tangentOrigin->x;
            incoming.y -= tangentOrigin->y;
            incoming.z -= tangentOrigin->z;
        } else {
            incoming.x -= g_searchHandConfigurations[hand].currentTarget.x;
            incoming.y -= g_searchHandConfigurations[hand].currentTarget.y;
            incoming.z -= g_searchHandConfigurations[hand].currentTarget.z;
        }
        outgoing = destination;
        outgoing.x -= g_searchHandConfigurations[hand].currentTarget.x;
        outgoing.y -= g_searchHandConfigurations[hand].currentTarget.y;
        outgoing.z -= g_searchHandConfigurations[hand].currentTarget.z;
        tangent = incoming;
        start = g_searchHandConfigurations[hand].currentTarget;
        (hand + g_searchHandConfigurations)->flags &= ~HandIKBlendToPath;
    }
    tangentLength = Vector3_CalcMagnitude(&tangent);
    scale = Vector3_CalcMagnitude(&outgoing);
    if (scale > 0.00000011920929f)
        scale = tangentLength * 2.5f / scale;
    else
        scale = 0.0f;
    outgoing.x *= scale;
    outgoing.y *= scale;
    outgoing.z *= scale;
    scale = Vector3_CalcMagnitude(&incoming);
    if (scale > 0.00000011920929f)
        scale = tangentLength * 2.5f / scale;
    else
        scale = 0.0f;
    incoming.x *= scale;
    incoming.y *= scale;
    incoming.z *= scale;
    g_searchHandConfigurations[hand].destination = destination;
    for (axis = 0; axis < 3; ++axis) {
        g_searchHandConfigurations[hand].path[axis].channel.current.timeSeconds = 0.0f;
        g_searchHandConfigurations[hand].path[axis].channel.current.tangentIn = 0.0f;
        g_searchHandConfigurations[hand].path[axis].channel.current.tangentOut = (&outgoing.x)[axis];
        g_searchHandConfigurations[hand].path[axis].channel.current.value = (&start.x)[axis];
        g_searchHandConfigurations[hand].path[axis].channel.next.timeSeconds = 1.0f;
        g_searchHandConfigurations[hand].path[axis].channel.next.tangentIn = (&incoming.x)[axis];
        g_searchHandConfigurations[hand].path[axis].channel.next.tangentOut = 0.0f;
        g_searchHandConfigurations[hand].path[axis].channel.next.value = (&destination.x)[axis];
        g_searchHandConfigurations[hand].path[axis].channel.inverseDuration = 1.0f / g_searchHandConfigurations[hand].path[axis].channel.next.timeSeconds;
        g_searchHandConfigurations[hand].path[axis].channel.keysRemaining = 0;
        g_searchHandConfigurations[hand].path[axis].channel.frameCursor = 0;
    }
    g_searchHandConfigurations[hand].pathLength = HandPathLength(g_searchHandConfigurations[hand].path, 1.0f);
    pathLength = g_searchHandConfigurations[hand].pathLength;
    do {
        if (g_searchHandConfigurations[hand].flags & HandIKBlendToPath) {
            blendLength = Vector3_CalcMagnitude(&blend);
            total = pathLength + blendLength;
            if (total > 0.00000011920929f) {
                g_searchHandConfigurations[hand].blendTotalTicks = (unsigned char)((float)ticks * (blendLength / total));
                do {
                    g_searchHandConfigurations[hand].blendTicksRemaining = g_searchHandConfigurations[hand].blendTotalTicks;
                } while (0);
            } else {
                g_searchHandConfigurations[hand].blendTotalTicks = 0;
                g_searchHandConfigurations[hand].blendTicksRemaining = 0;
            }
        } else {
            g_searchHandConfigurations[hand].blendTotalTicks = 0;
            g_searchHandConfigurations[hand].blendTicksRemaining = 0;
        }
    } while (0);
    g_searchHandConfigurations[hand].commandDelay = 0;
    g_searchHandConfigurations[hand].beginPoseCommand = 0;
    g_searchHandConfigurations[hand].endPoseCommand = 0;
    (hand + g_searchHandConfigurations)->flags &= ~HandIKFastCommandTiming;
    (hand + g_searchHandConfigurations)->flags &= ~HandIKRotatingTarget;
    return 1;
}

/* @verified - d */
int SetSearchHandRotatingTarget(
    unsigned char side, const Matrix4x4 *transform, const Matrix4x4 *rotationTransform, unsigned char axis, long angle, unsigned char ticks) {
    Vector3 axisX, axisZ;
    HandIKConfig *configs;
    if (!g_searchHandMotionWork || !transform || !rotationTransform)
        return 0;
    axisX = HandMatrixRow(transform, 0);
    configs = g_searchHandConfigurations;
    configs[side].destinationAxisX = axisX;
    axisZ = HandMatrixRow(transform, 2);
    *&configs[side].destinationAxisZ = axisZ;
    configs[side].totalTicks = configs[side].ticksRemaining = ticks;
    configs[side].rotationAngle = angle;
    configs[side].rotationAxis = axis;
    configs[side].rotationTransform = *rotationTransform;
    configs[side].flags |= HandIKPathActive;
    Matrix4x4_Push(mtwkGetSearchArmTransform(side));
    Matrix4x4_preTranslate(g_searchHandConfigurations[side].localTargetOffset.x, g_searchHandConfigurations[side].localTargetOffset.y,
        g_searchHandConfigurations[side].localTargetOffset.z);
    GetTranslation(&g_searchHandConfigurations[side].rotationOrigin);
    LoadMatrix(&g_searchHandConfigurations[side].rotationTransform);
    InvertMatrix(0);
    Matrix4x4_TransformPoint(&g_searchHandConfigurations[side].rotationOrigin, &g_searchHandConfigurations[side].rotationOrigin);
    PopCurrentMatrix(1);
    configs[side].commandDelay = 0;
    g_searchHandConfigurations[side].beginPoseCommand = 0;
    g_searchHandConfigurations[side].endPoseCommand = 0;
    configs[side].flags &= ~HandIKFastCommandTiming;
    configs[side].flags &= ~HandIKBlendToPath;
    configs[side].flags |= HandIKRotatingTarget;
    return 1;
}

/* @verified - d */
int srchSetSearchJointAngles(unsigned char side, unsigned char *beginCommand, unsigned char *endCommand, long fastTiming) {
    if (!g_searchHandMotionWork || !beginCommand || !g_searchHandConfigurations[side].ticksRemaining)
        return 0;
    if (fastTiming) {
        g_searchHandConfigurations[side].commandDelay = 5;
        (side + g_searchHandConfigurations)->flags |= HandIKFastCommandTiming;
    } else {
        g_searchHandConfigurations[side].commandDelay = 0;
        (side + g_searchHandConfigurations)->flags &= ~HandIKFastCommandTiming;
    }
    g_searchHandConfigurations[side].beginPoseCommand = beginCommand;
    g_searchHandConfigurations[side].endPoseCommand = endCommand;
    return 1;
}

/* @verified - d */
int mtwkApplyHand(unsigned char mode, unsigned char side) {
    if (!g_searchHandMotionWork)
        return 0;
    switch (mode) {
    case HandIK_Disabled:
    case HandIK_HoldTransform:
    case HandIK_DeltaVector:
        g_searchHandMotionWork->lowerBodyClock.playbackSpeed = 1.0f;
        g_searchHandMotionWork->chestClock.playbackSpeed = 1.0f;
        g_searchHandMotionWork->headClock.playbackSpeed = 1.0f;
        g_searchHandMotionWork->rightArmClock.playbackSpeed = 1.0f;
        g_searchHandMotionWork->leftArmClock.playbackSpeed = 1.0f;
        g_searchHandConfigurations[side].mode = mode;
        break;
    case HandIK_Unblended:
        g_searchHandMotionWork->lowerBodyClock.playbackSpeed = 0.0f;
        g_searchHandMotionWork->chestClock.playbackSpeed = 0.0f;
        g_searchHandMotionWork->headClock.playbackSpeed = 0.0f;
        g_searchHandMotionWork->rightArmClock.playbackSpeed = 0.0f;
        g_searchHandMotionWork->leftArmClock.playbackSpeed = 0.0f;
        g_searchHandConfigurations[side].mode = mode;
        break;
    case HandIK_PathFollow:
        if ((side + g_searchHandConfigurations)->flags & HandIKPathActive) {
            g_searchHandConfigurations[side].pendingMode = g_searchHandConfigurations[side].mode;
            g_searchHandConfigurations[side].mode = mode;
        }
        break;
    case HandIK_HandPose:
        if (g_searchHandConfigurations[side].mode != HandIK_PathFollow)
            g_searchHandConfigurations[side].pendingMode = g_searchHandConfigurations[side].mode;
        (side + g_searchHandConfigurations)->flags &= ~HandIKPathActive;
        g_searchHandConfigurations[side].mode = mode;
        g_searchHandConfigurations[side].ticksRemaining = g_searchHandConfigurations[side].totalTicks;
        break;
    }
    return 1;
}

/* @verified - d */
enum HandIKMode getSearchHandConfigModeFor(unsigned char side) {
    return g_searchHandMotionWork ? (enum HandIKMode)g_searchHandConfigurations[side].mode : HandIK_Unavailable;
}

/* @verified - d */
int srchSetXformFor(const Vector3 *targetOffset, unsigned char side) {
    if (!g_searchHandMotionWork)
        return 0;
    if (!targetOffset)
        g_searchHandConfigurations[side].localTargetOffset = g_searchHandDefaultTargetOffset;
    else
        g_searchHandConfigurations[side].localTargetOffset = *targetOffset;
    return 1;
}

/* @verified - d */
int get_x_from_target(Vector3 *targetOffset, unsigned char side) {
    if (!g_searchHandMotionWork || !targetOffset)
        return 0;
    *targetOffset = g_searchHandConfigurations[side].localTargetOffset;
    return 1;
}

/* @verified - d */
int SetSearchHandCurrentTransform(const Matrix4x4 *transform, unsigned char side) {
    HandIKConfig *configs;
    if (!g_searchHandMotionWork)
        return 0;
    configs = g_searchHandConfigurations;
    g_searchHandConfigurations[side].currentTarget.x = transform->rows[3].x;
    g_searchHandConfigurations[side].currentTarget.y = transform->rows[3].y;
    g_searchHandConfigurations[side].currentTarget.z = transform->rows[3].z;
    configs[side].currentAxisX = HandMatrixRow(transform, 0);
    configs[side].currentAxisZ = HandMatrixRow(transform, 2);
    return 1;
}

/* @verified - d */
const Matrix4x4 *mtwkGetSearchArmTransform(unsigned char side) {
    if (!g_searchHandMotionWork)
        return 0;
    return mtwkGetBoneTransform(g_searchHandMotionWork, side ? 21 : 14);
}

/* @verified - d */
void GetSearchHandJointRotation(unsigned char side, Vector3i *rotation) {
    const float fixedRadians = 10430.3779296875f;
    if (!g_searchHandMotionWork)
        return;
    rotation->x = (long)(g_searchHandConfigurations[side].jointAngles[5] * fixedRadians) & 0xffff;
    rotation->y = (long)(g_searchHandConfigurations[side].jointAngles[7] * fixedRadians) & 0xffff;
    rotation->z = (long)(g_searchHandConfigurations[side].jointAngles[6] * fixedRadians) & 0xffff;
}

void SetSearchHandJointRotation(unsigned char side, const Vector3i *rotation) {
    const float fixedRadians = 10430.3779296875f;
    if (!g_searchHandMotionWork)
        return;
    g_searchHandConfigurations[side].jointAngles[5] = rotation->x / fixedRadians;
    g_searchHandConfigurations[side].jointAngles[7] = rotation->y / fixedRadians;
    g_searchHandConfigurations[side].jointAngles[6] = rotation->z / fixedRadians;
}

/* @verified - d */
void SetSearchHandOverrideEnabled(unsigned char enabled) {
    if (g_searchHandMotionWork) {
        if (enabled)
            g_searchHandOverrideEnabled = 1;
        else
            g_searchHandOverrideEnabled = 0;
    }
}

/* @verified - d */
int IsSearchHandOverrideEnabled(void) {
    if (!g_searchHandMotionWork)
        return 0;
    if (g_searchHandOverrideEnabled)
        return 1;
    return 0;
}

void SetSearchHandChestTransform(const Vector3 *position, const Vector3i *rotation) {
    IKRig *rig;
    Matrix4x4 relative;
    if (!g_searchHandMotionWork)
        return;
    searchHandChestPosition = *position;
    searchHandChestRotation = *rotation;
    rig = &((MotionWorkBindings *)g_searchHandMotionWork)->rig;
    Matrix4x4_Push(&rig->chest.upperChestWorld);
    if (!g_searchHandChestOverrideEnabled) {
        GetMatrix(&searchHandChestPrevious);
        GetMatrix(&searchHandChestReference);
    }
    LoadMatrix(&searchHandChestReference);
    InvertMatrix(0);
    Matrix4x4_MultiplyWithPrePassMatrix(&searchHandChestPrevious);
    GetMatrix(&relative);
    UnitCurrentMatrix();
    Matrix4x4_preTranslate(searchHandChestPosition.x, searchHandChestPosition.y, searchHandChestPosition.z);
    Matrix4x4_RotateAroundY(searchHandChestRotation.y);
    Matrix4x4_RotateAroundX(searchHandChestRotation.x);
    Matrix4x4_RotateAroundX(0x4000);
    Matrix4x4_RotateAroundY(0x4000);
    Matrix4x4_MultiplyWithPrePassMatrix(&relative);
    if (g_searchHandMotionOverride.flags & 1) {
        searchHandSide = 0;
        g_searchHandConfigurations[searchHandSide].flags &= ~HandIKEnabled;
        Matrix4x4_Push(0);
        srchArmEvaluate(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.rightArm, 0, g_searchHandConfigurations[searchHandSide].jointAngles);
        Matrix4x4_TransformPoint(&g_searchHandConfigurations[searchHandSide].localTargetOffset, &g_searchHandConfigurations[searchHandSide].currentTarget);
        g_searchHandConfigurations[searchHandSide].currentAxisX = HandMatrixRow(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.rightArm.handWorld, 0);
        g_searchHandConfigurations[searchHandSide].currentAxisZ = HandMatrixRow(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.rightArm.handWorld, 2);
        g_searchHandConfigurations[searchHandSide].flags |= HandIKEnabled;
        PopCurrentMatrix(1);
    }
    if (g_searchHandMotionOverride.flags & 2) {
        searchHandSide = 1;
        g_searchHandConfigurations[searchHandSide].flags &= ~HandIKEnabled;
        Matrix4x4_Push(0);
        srchArmEvaluate(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.leftArm, 0, g_searchHandConfigurations[searchHandSide].jointAngles);
        Matrix4x4_TransformPoint(&g_searchHandConfigurations[searchHandSide].localTargetOffset, &g_searchHandConfigurations[searchHandSide].currentTarget);
        g_searchHandConfigurations[searchHandSide].currentAxisX = HandMatrixRow(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.leftArm.handWorld, 0);
        g_searchHandConfigurations[searchHandSide].currentAxisZ = HandMatrixRow(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.leftArm.handWorld, 2);
        g_searchHandConfigurations[searchHandSide].flags |= HandIKEnabled;
        PopCurrentMatrix(1);
    }
    PopCurrentMatrix(1);
    g_searchHandChestOverrideEnabled = 1;
}

long GetSearchHandChestTransform(Vector3 *position, Vector3i *rotation) {
    long result, enabled;
    if (!g_searchHandMotionWork)
        return 0;
    enabled = g_searchHandChestOverrideEnabled;
    if (!enabled) {
        mtwkGetBonePosition(g_searchHandMotionWork, 3, position);
        rotation->y = g_searchHandMotionWork->entityYaw;
        rotation->z = 0;
        rotation->x = 0;
        result = 0;
    } else {
        *position = searchHandChestPosition;
        *rotation = searchHandChestRotation;
        result = 1;
    }
    return result;
}

void ClearSearchHandChestTransform(void) {
    if (!g_searchHandMotionWork)
        return;
    g_searchHandChestOverrideEnabled = 0;
    if (g_searchHandMotionOverride.flags & 1) {
        searchHandSide = 0;
        (searchHandSide + g_searchHandConfigurations)->flags &= ~HandIKEnabled;
        Matrix4x4_Push(&searchHandChestPrevious);
        srchArmEvaluate(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.rightArm, 0, g_searchHandConfigurations[searchHandSide].jointAngles);
        Matrix4x4_TransformPoint(&g_searchHandConfigurations[searchHandSide].localTargetOffset, &g_searchHandConfigurations[searchHandSide].currentTarget);
        g_searchHandConfigurations[searchHandSide].currentAxisX = HandMatrixRow(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.rightArm.handWorld, 0);
        g_searchHandConfigurations[searchHandSide].currentAxisZ = HandMatrixRow(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.rightArm.handWorld, 2);
        PopCurrentMatrix(1);
        (searchHandSide + g_searchHandConfigurations)->flags |= HandIKEnabled;
    }
    if (g_searchHandMotionOverride.flags & 2) {
        searchHandSide = 1;
        (searchHandSide + g_searchHandConfigurations)->flags &= ~HandIKEnabled;
        Matrix4x4_Push(&searchHandChestPrevious);
        srchArmEvaluate(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.leftArm, 0, g_searchHandConfigurations[searchHandSide].jointAngles);
        Matrix4x4_TransformPoint(&g_searchHandConfigurations[searchHandSide].localTargetOffset, &g_searchHandConfigurations[searchHandSide].currentTarget);
        g_searchHandConfigurations[searchHandSide].currentAxisX = HandMatrixRow(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.leftArm.handWorld, 0);
        g_searchHandConfigurations[searchHandSide].currentAxisZ = HandMatrixRow(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.leftArm.handWorld, 2);
        PopCurrentMatrix(1);
        (searchHandSide + g_searchHandConfigurations)->flags |= HandIKEnabled;
    }
}

float srchSetPathBiasFor(unsigned char side, float bias) {
    float previous;
    if (!g_searchHandMotionWork)
        return -1.0f;
    previous = g_searchHandConfigurations[side].pathBias;
    g_searchHandConfigurations[side].pathBias = bias;
    return previous;
}

float srchGetPathBiasFor(unsigned char side) {
    if (!g_searchHandMotionWork)
        return -1.0f;
    return g_searchHandConfigurations[side].pathBias;
}

/* @verified - d */
unsigned char srchSetJointTable(unsigned char table, unsigned char side) {
    unsigned char previous;
    if (!g_searchHandMotionWork)
        return 4;
    previous = g_searchHandConfigurations[side].jointTable;
    if (table < 4)
        g_searchHandConfigurations[side].jointTable = table;
    return previous;
}

unsigned char srchGetJointTable(unsigned char side) {
    if (!g_searchHandMotionWork)
        return 4;
    return g_searchHandConfigurations[side].jointTable;
}

/* @verified - d */
int srchSetNewTicksTimeFor(long ticks, unsigned char side) {
    if (!g_searchHandMotionWork)
        return 0;
    if (g_searchHandConfigurations[side].mode != HandIK_PathFollow && g_searchHandConfigurations[side].mode != HandIK_HandPose)
        g_searchHandConfigurations[side].pendingMode = g_searchHandConfigurations[side].mode;
    (side + g_searchHandConfigurations)->flags &= ~HandIKPathActive;
    g_searchHandConfigurations[side].mode = HandIK_HandPose;
    g_searchHandConfigurations[side].ticksRemaining = ticks;
    g_searchHandConfigurations[side].totalTicks = ticks;
    return 1;
}

/* @verified - d */
long srchGetTicksDifference(unsigned char side) {
    if (g_searchHandMotionWork) {
        if (g_searchHandConfigurations[side].mode == HandIK_PathFollow || g_searchHandConfigurations[side].mode == HandIK_HandPose)
            return g_searchHandConfigurations[side].totalTicks - g_searchHandConfigurations[side].ticksRemaining;
    }
    return 0;
}

/* @verified - d */
long srchGetCurrentTotalTicks(unsigned char side) {
    if (g_searchHandMotionWork) {
        if (g_searchHandConfigurations[side].mode == HandIK_PathFollow || g_searchHandConfigurations[side].mode == HandIK_HandPose)
            return g_searchHandConfigurations[side].totalTicks;
    }
    return 0;
}

/* @verified - d */
int SearchIK_SetTarget(const Matrix4x4 *transform) {
    if (g_searchHandMotionWork && transform && (g_searchHandConfigurations[0].flags & HandIKEnabled) &&
        ((g_searchHandConfigurations + 1)->flags & HandIKEnabled)) {
        g_searchHandPairTransform = *transform;
        g_searchHandPairedTarget = 1;
        return 1;
    }
    return 0;
}

signed char srchGetSolveStatus(void) {
    if (!g_searchHandMotionWork)
        return -1;
    return (signed char)g_searchHandSolveStatus;
}

/* @verified - d */
float HandPathLength(const MotionRigAxis *path, float limit) {
    float step = 0.01f;
    float length = 0.0f;
    float time;
    long sample;
    Vector3 velocity;
    for (sample = 0; sample < 100 && (time = (float)sample / 100.0f) <= limit; ++sample) {
        velocity.x = EvaluateCurveSlopeCubic(&path[0].channel.current, &path[0].channel.next, time);
        velocity.y = EvaluateCurveSlopeCubic(&path[1].channel.current, &path[1].channel.next, time);
        velocity.z = EvaluateCurveSlopeCubic(&path[2].channel.current, &path[2].channel.next, time);
        length += Vector3_CalcMagnitude(&velocity) * step;
    }
    return length;
}

float FindSearchHandPathTime(const MotionRigAxis *path, float target) {
    float sampleInterval = 0.01f;
    float length = 0, time = 0;
    float step;
    int i;
    Vector3 velocity;
    for (i = 0; i <= 100; ++i) {
        time = (float)i / 100.0f;
        velocity.x = EvaluateCurveSlopeCubic(&path[0].channel.current, &path[0].channel.next, time);
        velocity.y = EvaluateCurveSlopeCubic(&path[1].channel.current, &path[1].channel.next, time);
        velocity.z = EvaluateCurveSlopeCubic(&path[2].channel.current, &path[2].channel.next, time);
        step = Vector3_CalcMagnitude(&velocity) * sampleInterval;
        length += step;
        if (length > target) {
            if (step > SEARCH_HAND_EPSILON)
                time += (target - (length - step)) * sampleInterval / step;
            break;
        }
    }
    return time;
}

float Ease(float time, float bias) {
    if (time < 0.0f)
        time = 0.0f;
    else if (time > 1.0f)
        time = 1.0f;
    return time < 0.5f ? (1.0f - bias) * 2.0f * time * time + bias * time : (1.0f - bias) * -2.0f * time * time + (4.0f - bias * 3.0f) * time + (bias - 1.0f);
}

void SamplePath(Vector3 *result, float fraction, unsigned char side) {
    const float time = FindSearchHandPathTime(g_searchHandConfigurations[side].path, g_searchHandConfigurations[side].pathLength * fraction);
    result->x =
        EvaluateCurveSegmentCubic(&g_searchHandConfigurations[side].path[0].channel.current, &g_searchHandConfigurations[side].path[0].channel.next, time);
    result->y =
        EvaluateCurveSegmentCubic(&g_searchHandConfigurations[side].path[1].channel.current, &g_searchHandConfigurations[side].path[1].channel.next, time);
    result->z =
        EvaluateCurveSegmentCubic(&g_searchHandConfigurations[side].path[2].channel.current, &g_searchHandConfigurations[side].path[2].channel.next, time);
}

void LerpSearchHandPath(Vector3 *result, float blend, unsigned char side) {
    const float inverse = 1.0f - blend;
    result->x = inverse * g_searchHandConfigurations[side].currentTarget.x + blend * g_searchHandConfigurations[side].path[0].channel.current.value;
    result->y = inverse * g_searchHandConfigurations[side].currentTarget.y + blend * g_searchHandConfigurations[side].path[1].channel.current.value;
    result->z = inverse * g_searchHandConfigurations[side].currentTarget.z + blend * g_searchHandConfigurations[side].path[2].channel.current.value;
}

void RotateTransformSearchHandPoint(Vector3 *result, float time, unsigned char side) {
    Matrix4x4_Push(&g_searchHandConfigurations[side].rotationTransform);
    switch (g_searchHandConfigurations[side].rotationAxis) {
    case 0:
        Matrix4x4_RotateAroundX((long)((short)g_searchHandConfigurations[side].rotationAngle * time));
        break;
    case 1:
        Matrix4x4_RotateAroundY((long)((short)g_searchHandConfigurations[side].rotationAngle * time));
        break;
    case 2:
        Matrix4x4_RotateAroundZ((long)((short)g_searchHandConfigurations[side].rotationAngle * time));
        break;
    }
    Matrix4x4_TransformPoint(&g_searchHandConfigurations[side].rotationOrigin, result);
    PopCurrentMatrix(1);
}

void SampleBasis(Matrix4x4 *result, float time, unsigned char side) {
    const float oldTime = g_motionCurrentAnimTime, oldMaximum = g_motionMaximumAnimTime;
    MotionRotationBasis basis;
    Vector3 targetAxisY, sourceAxisY;
    g_motionMaximumAnimTime = 1.0f;
    g_motionCurrentAnimTime = time;
    am2Vector3Cross(&g_searchHandConfigurations[side].currentAxisZ, &g_searchHandConfigurations[side].currentAxisX, &sourceAxisY);
    am2Vector3Cross(&g_searchHandConfigurations[side].destinationAxisZ, &g_searchHandConfigurations[side].destinationAxisX, &targetAxisY);
    basis.sourceAxis.x = g_searchHandConfigurations[side].currentAxisX.x;
    basis.sourceAxis.y = sourceAxisY.x;
    basis.sourceAxis.z = g_searchHandConfigurations[side].currentAxisZ.x;
    basis.sourceTangent.x = g_searchHandConfigurations[side].currentAxisX.y;
    basis.sourceTangent.y = sourceAxisY.y;
    basis.sourceTangent.z = g_searchHandConfigurations[side].currentAxisZ.y;
    basis.targetAxis.x = g_searchHandConfigurations[side].destinationAxisX.x;
    basis.targetAxis.y = targetAxisY.x;
    basis.targetAxis.z = g_searchHandConfigurations[side].destinationAxisZ.x;
    basis.targetTangent.x = g_searchHandConfigurations[side].destinationAxisX.y;
    basis.targetTangent.y = targetAxisY.y;
    basis.targetTangent.z = g_searchHandConfigurations[side].destinationAxisZ.y;
    PushUnitMatrix();
    AxisAngleToBasisSlerp(&basis);
    GetMatrix(result);
    PopCurrentMatrix(1);
    g_motionMaximumAnimTime = oldMaximum;
    g_motionCurrentAnimTime = oldTime;
}

static __inline__ HandIKConfig *SearchHandConfig(unsigned char side) {
    return &g_searchHandConfigurations[side];
}

/* @verified - d */
int AdvancePath(Vector3 *position, Matrix4x4 *target, unsigned char side) {
    CharacterHandComponent *hand;
    int ticks;
    int threshold;
    float time;
    Vector3 axisX, axisZ;
    if (!position || !target || !(SearchHandConfig(side)->flags & HandIKPathActive))
        return 0;
    if (g_searchHandConfigurations[side].beginPoseCommand) {
        hand = GetCharacterHand(g_searchHandCharacter, side);
        ticks = g_searchHandConfigurations[side].ticksRemaining;
        if (g_searchHandConfigurations[side].flags & HandIKFastCommandTiming) {
            ticks += g_searchHandConfigurations[side].commandDelay;
            ticks /= 4;
        }
        if (hand)
            ParseHandPoseCommand(hand, g_searchHandConfigurations[side].beginPoseCommand, ticks);
        g_searchHandConfigurations[side].beginPoseCommand = 0;
    }
    if (g_searchHandConfigurations[side].commandDelay) {
        --g_searchHandConfigurations[side].commandDelay;
        if (g_searchHandConfigurations[side].blendTicksRemaining)
            LerpSearchHandPath(position, 0, side);
        else
            SamplePath(position, 0, side);
        SampleBasis(target, 0, side);
        return 1;
    }
    if (g_searchHandConfigurations[side].endPoseCommand) {
        threshold = g_searchHandConfigurations[side].totalTicks >> 2;
        if (g_searchHandConfigurations[side].flags & HandIKFastCommandTiming)
            threshold *= 3;
        if (g_searchHandConfigurations[side].ticksRemaining < threshold) {
            hand = GetCharacterHand(g_searchHandCharacter, side);
            if (hand)
                ParseHandPoseCommand(hand, g_searchHandConfigurations[side].endPoseCommand, g_searchHandConfigurations[side].ticksRemaining);
            g_searchHandConfigurations[side].endPoseCommand = 0;
        }
    }
    time = (float)(g_searchHandConfigurations[side].totalTicks - g_searchHandConfigurations[side].ticksRemaining) /
        g_searchHandConfigurations[side].totalTicks;
    time = Ease(time, g_searchHandConfigurations[side].pathBias);
    SampleBasis(target, time, side);
    if (g_searchHandConfigurations[side].flags & HandIKRotatingTarget) {
        time = (float)(g_searchHandConfigurations[side].totalTicks - g_searchHandConfigurations[side].ticksRemaining) /
            g_searchHandConfigurations[side].totalTicks;
        time = Ease(time, g_searchHandConfigurations[side].pathBias);
        RotateTransformSearchHandPoint(position, time, side);
        axisX = HandMatrixRow(target, 0);
        SearchHandConfig(side)->destinationAxisX = axisX;
        axisZ = HandMatrixRow(target, 2);
        SearchHandConfig(side)->destinationAxisZ = axisZ;
        SearchHandConfig(side)->destination = *position;
    } else if (g_searchHandConfigurations[side].blendTicksRemaining) {
        time = (float)(g_searchHandConfigurations[side].blendTotalTicks - g_searchHandConfigurations[side].blendTicksRemaining) /
            g_searchHandConfigurations[side].blendTotalTicks;
        time = Ease(time, g_searchHandConfigurations[side].pathBias);
        LerpSearchHandPath(position, time, side);
        --g_searchHandConfigurations[side].blendTicksRemaining;
        --g_searchHandConfigurations[side].ticksRemaining;
        return 1;
    } else {
        time = (float)(g_searchHandConfigurations[side].totalTicks - g_searchHandConfigurations[side].blendTotalTicks -
                   g_searchHandConfigurations[side].ticksRemaining) /
            (float)(g_searchHandConfigurations[side].totalTicks - g_searchHandConfigurations[side].blendTotalTicks);
        time = Ease(time, g_searchHandConfigurations[side].pathBias);
        SamplePath(position, time, side);
    }
    if (g_searchHandConfigurations[side].ticksRemaining) {
        --g_searchHandConfigurations[side].ticksRemaining;
        return 1;
    }
    return 0;
}

void BuildJacobian(float jacobian[6][8]) {
    const float(*dimensions)[6] = g_motionConstData.dimensions;
    Matrix4x4 matrix;
    Vector3 axes[8], lever[4], position;
    HandIKConfig *config;
    Vector3 offset;
    Vector3 direction;
    const Matrix4x4 *bone;
    long joint, index;
    Vector3 *levers;
    offset = (config = &g_searchHandConfigurations[searchHandSide])->localTargetOffset;
    Matrix4x4_Push(0);
    bone = mtwkGetBoneTransform(g_searchHandMotionWork, searchHandSide ? 21 : 14);
    LoadMatrix(bone);
    Matrix4x4_TransformPoint(&offset, &position);
    Matrix4x4_Transform(&offset, &offset);
    PopCurrentMatrix(1);
    levers = lever;
    levers[0] = position;
    levers[1] = position;
    levers[2] = position;
    levers[3] = offset;
    mtwkGetBonePosition(g_searchHandMotionWork, searchHandSide ? 15 : 8, &position);
    lever[0].x -= position.x;
    lever[0].y -= position.y;
    lever[0].z -= position.z;
    mtwkGetBonePosition(g_searchHandMotionWork, searchHandSide ? 16 : 9, &position);
    lever[1].x -= position.x;
    lever[1].y -= position.y;
    lever[1].z -= position.z;
    mtwkGetBonePosition(g_searchHandMotionWork, searchHandSide ? 19 : 12, &position);
    lever[2].x -= position.x;
    lever[2].y -= position.y;
    lever[2].z -= position.z;
    GetMatrix(&matrix);
    axes[0] = HandMatrixRow(&matrix, 0);
    Matrix4x4_Push(0);
    Matrix4x4_RotateAroundZ(0xc000);
    direction.y = -dimensions[g_searchHandMotionWork->rigBoneId][3];
    direction.x = direction.z = 0;
    AlignFrameToTarget_Vector(&direction);
    GetMatrix(&matrix);
    axes[1] = HandMatrixRow(&matrix, 2);
    Matrix4x4_RotateAroundZ((long)(g_searchHandConfigurations[searchHandSide].jointAngles[1] * 57.29578f * 182.04443f));
    GetMatrix(&matrix);
    PopCurrentMatrix(1);
    axes[2] = HandMatrixRow(&matrix, 1);
    bone = mtwkGetBoneTransform(g_searchHandMotionWork, searchHandSide ? 16 : 9);
    axes[3] = HandMatrixRow(bone, 0);
    bone = mtwkGetBoneTransform(g_searchHandMotionWork, searchHandSide ? 19 : 12);
    axes[4] = HandMatrixRow(bone, 2);
    bone = mtwkGetBoneTransform(g_searchHandMotionWork, searchHandSide ? 20 : 13);
    axes[5] = HandMatrixRow(bone, 0);
    axes[6] = HandMatrixRow(bone, 2);
    bone = mtwkGetBoneTransform(g_searchHandMotionWork, searchHandSide ? 21 : 14);
    axes[7] = HandMatrixRow(bone, 1);
    for (joint = 0; joint < 8; ++joint) {
        if (joint == 0)
            index = 0;
        else if (joint < 4)
            index = 1;
        else if (joint == 4)
            index = 2;
        else
            index = 3;
        am2Vector3Cross(&axes[joint], &lever[index], &offset);
        jacobian[0][joint] = offset.x;
        jacobian[1][joint] = offset.y;
        jacobian[2][joint] = offset.z;
        jacobian[3][joint] = axes[joint].x;
        jacobian[4][joint] = axes[joint].y;
        jacobian[5][joint] = axes[joint].z;
    }
}

void CopyMatrixMinor(const float *matrix, float *minor, long order, long column) {
    long index, current, at;
    for (index = order, current = 0, at = 0; index < order * order; ++index, ++current) {
        if (current == order)
            current = 0;
        if (column != current)
            minor[at++] = matrix[index];
    }
}

float handDeterminantMinor5[25], handDeterminantMinor4[16], handDeterminantMinor3[9];
float *handDeterminantMinorBuffers[3] = {handDeterminantMinor3, handDeterminantMinor4, handDeterminantMinor5};

/* @verified - d */
float Determinant(const float *matrix, unsigned int order) {
    const long dimension = (long)order;
    float result = 0;
    float negative, sign, minor;
    long col;
    switch (dimension) {
    case 3:
        result += (matrix[4] * matrix[8] - matrix[5] * matrix[7]) * matrix[0];
        negative = -matrix[1];
        result += negative * (matrix[3] * matrix[8] - matrix[5] * matrix[6]);
        result += matrix[2] * (matrix[3] * matrix[7] - matrix[4] * matrix[6]);
        break;
    case 4:
    case 5:
    case 6:
        for (col = 0; col < dimension; ++col) {
            sign = col & 1 ? -1.0f : 1.0f;
            CopyMatrixMinor(matrix, handDeterminantMinorBuffers[dimension - 4], dimension, col);
            minor = Determinant(handDeterminantMinorBuffers[dimension - 4], dimension - 1);
            result += sign * matrix[col] * minor;
        }
        break;
    }
    return result;
}

int InvertSix(float matrix[6][6]) {
    int order = 6;
    float work[6][6], inverse[6][6];
    int i, k;
    int col, row;
    float pivot, value, inverseValue, factor;
    memset(work, 0, order * order * sizeof(float));
    memset(inverse, 0, order * order * sizeof(float));
    for (i = 0; i < order; ++i)
        for (k = 0; k < order; ++k) {
            work[0][i * order + k] = matrix[0][i * order + k];
            if (i == k)
                inverse[0][i * order + i] = 1.0f;
        }
    for (col = 0; col < order; ++col) {
        pivot = work[0][col * order + col];
        if (fabsf(pivot) < SEARCH_HAND_EPSILON) {
            for (row = col + 1;; ++row) {
                if (row == order)
                    return 0;
                if (fabsf(work[0][row * order + col]) > SEARCH_HAND_EPSILON) {
                    for (k = 0; k < order; ++k) {
                        value = work[0][row * order + k];
                        inverseValue = inverse[0][row * order + k];
                        work[0][row * order + k] = work[0][col * order + k];
                        inverse[0][row * order + k] = inverse[0][col * order + k];
                        work[0][col * order + k] = value;
                        inverse[0][col * order + k] = inverseValue;
                    }
                    pivot = work[0][col * order + col];
                    break;
                }
            }
        }
        for (row = col + 1; row < order; ++row)
            if (fabsf(work[0][row * order + col]) > SEARCH_HAND_EPSILON && fabsf(work[0][row * order + col]) < fabsf(pivot)) {
                for (k = 0; k < order; ++k) {
                    value = work[0][row * order + k];
                    inverseValue = inverse[0][row * order + k];
                    work[0][row * order + k] = work[0][col * order + k];
                    inverse[0][row * order + k] = inverse[0][col * order + k];
                    work[0][col * order + k] = value;
                    inverse[0][col * order + k] = inverseValue;
                }
                pivot = work[0][col * order + col];
            }
        for (k = 0; k < order; ++k) {
            work[0][col * order + k] /= pivot;
            inverse[0][col * order + k] /= pivot;
        }
        for (row = 0; row < order; ++row)
            if (row != col) {
                factor = work[0][row * order + col];
                for (k = 0; k < order; ++k) {
                    work[0][row * order + k] -= factor * work[0][col * order + k];
                    inverse[0][row * order + k] -= factor * inverse[0][col * order + k];
                }
            }
    }
    for (i = 0; i < order; ++i)
        for (k = 0; k < order; ++k)
            matrix[0][i * order + k] = inverse[0][i * order + k];
    return 1;
}

/* @verified - d */
float SolveWeighted(float jacobian[6][8], const float *weights, float *delta, const float *error, long computeDeterminant) {
    float normal[6][6], inverseWeights[8], solved[6];
    float determinant = 0;
    long i, j, k;
    for (i = 0; i < 8; ++i)
        inverseWeights[i] = 1.0f / weights[i];
    for (i = 0; i < 6; ++i)
        for (j = 0; j < 6; ++j) {
            normal[0][i * 6 + j] = 0;
            for (k = 0; k < 8; ++k)
                normal[0][i * 6 + j] += (jacobian[0][i * 8 + k] * jacobian[0][j * 8 + k]) * inverseWeights[k];
        }
    if (computeDeterminant)
        determinant = Determinant(&normal[0][0], 6);
    if (InvertSix(normal)) {
        for (i = 0; i < 6; ++i) {
            solved[i] = 0;
            for (j = 0; j < 6; ++j)
                solved[i] += normal[0][i * 6 + j] * error[j];
        }
        for (i = 0; i < 8; ++i) {
            delta[i] = 0;
            for (j = 0; j < 6; ++j)
                delta[i] += jacobian[0][j * 8 + i] * solved[j];
            delta[i] *= inverseWeights[i];
        }
    }
    return determinant;
}

void BuildError(float *error, const Matrix4x4 *current, const Matrix4x4 *target) {
    Vector3 currentAxisX, targetAxisX, currentAxisZ, targetAxisZ, axis, axisZ;
    float magnitude;
    Matrix4x4 rotated;
    error[0] = target->rows[3].x - current->rows[3].x;
    error[1] = target->rows[3].y - current->rows[3].y;
    error[2] = target->rows[3].z - current->rows[3].z;
    currentAxisX = HandMatrixRow(current, 0);
    targetAxisX = HandMatrixRow(target, 0);
    am2Vector3Cross(&currentAxisX, &targetAxisX, &axis);
    magnitude = Vector3_CalcMagnitude(&axis);
    if (magnitude > SEARCH_HAND_EPSILON) {
        PushUnitMatrix();
        Matrix4x4_ApplyAngleRotationToVector(&axis, (unsigned short)(long)(magnitude * 10430.3779296875f));
        Matrix4x4_MultiplyWithPrePassMatrix(current);
        GetMatrix(&rotated);
        PopCurrentMatrix(1);
        currentAxisZ = HandMatrixRow(&rotated, 2);
    } else
        currentAxisZ = HandMatrixRow(current, 2);
    targetAxisZ = HandMatrixRow(target, 2);
    am2Vector3Cross(&currentAxisZ, &targetAxisZ, &axisZ);
    error[3] = axis.x + axisZ.x;
    error[4] = axis.y + axisZ.y;
    error[5] = axis.z + axisZ.z;
}

void BuildTargetError(float *error) {
    Matrix4x4 current;
    Matrix4x4 target;
    Matrix4x4 *matrix;
    Vector3 tangent;
    Vector3 position;
    float magnitude;
    if (g_searchHandConfigurations[searchHandSide].mode) {
        Matrix4x4_Push(0);
        if (searchHandSide)
            LoadMatrix(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.leftArm.handWorld);
        else
            LoadMatrix(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.rightArm.handWorld);
        Matrix4x4_preTranslate(g_searchHandConfigurations[searchHandSide].localTargetOffset.x, g_searchHandConfigurations[searchHandSide].localTargetOffset.y,
            g_searchHandConfigurations[searchHandSide].localTargetOffset.z);
        GetMatrix(&current);
        PopCurrentMatrix(1);
        if (g_searchHandPairedTarget && searchHandSide == 1) {
            Matrix4x4_Push(0);
            LoadMatrix(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.rightArm.handWorld);
            Matrix4x4_preTranslate(g_searchHandConfigurations[0].localTargetOffset.x, g_searchHandConfigurations[0].localTargetOffset.y,
                g_searchHandConfigurations[0].localTargetOffset.z);
            Matrix4x4_MultiplyWithPrePassMatrix(&g_searchHandPairTransform);
            GetMatrix(&target);
            PopCurrentMatrix(1);
            BuildError(error, &current, &target);
            g_searchHandConfigurations[searchHandSide].currentTarget.x = target.rows[3].x;
            g_searchHandConfigurations[searchHandSide].currentTarget.y = target.rows[3].y;
            g_searchHandConfigurations[searchHandSide].currentTarget.z = target.rows[3].z;
            {
                Vector3 axisX, axisZ;
                HandIKConfig *configX, *configZ;
                axisX = HandMatrixRow(&target, 0);
                configX = &g_searchHandConfigurations[searchHandSide];
                configX->currentAxisX = axisX;
                axisZ = HandMatrixRow(&target, 2);
                configZ = &g_searchHandConfigurations[searchHandSide];
                configZ->currentAxisZ = axisZ;
            }
        } else {
            switch (g_searchHandConfigurations[searchHandSide].mode) {
            case HandIK_PathFollow:
                if (AdvancePath(&position, &target, searchHandSide)) {
                    target.rows[3].x = position.x;
                    target.rows[3].y = position.y;
                    target.rows[3].z = position.z;
                    BuildError(error, &current, &target);
                    break;
                }
                {
                    HandIKConfig *configurations = g_searchHandConfigurations;
                    const unsigned char side = searchHandSide;
                    Vector3 *const currentTarget = &configurations[side].currentTarget;
                    Vector3 *currentAxisX, *currentAxisZ;
                    unsigned char *mode;
                    *currentTarget = configurations[side].destination;
                    currentAxisX = &configurations[side].currentAxisX;
                    *currentAxisX = configurations[side].destinationAxisX;
                    currentAxisZ = &configurations[side].currentAxisZ;
                    *currentAxisZ = *&configurations[side].destinationAxisZ;
                    mode = &configurations[side].mode;
                    *mode = configurations[side].pendingMode;
                    configurations[side].flags &= ~HandIKPathActive;
                }
            case HandIK_HoldTransform:
            case HandIK_Unblended:
            default:
                matrix = &target;
                matrix->rows[0].w = matrix->rows[1].w = matrix->rows[2].w = 0;
                matrix->rows[3].x = g_searchHandConfigurations[searchHandSide].currentTarget.x;
                matrix->rows[3].y = g_searchHandConfigurations[searchHandSide].currentTarget.y;
                matrix->rows[3].z = g_searchHandConfigurations[searchHandSide].currentTarget.z;
                matrix->rows[3].w = 1;
                matrix->rows[0].x = g_searchHandConfigurations[searchHandSide].currentAxisX.x;
                matrix->rows[0].y = g_searchHandConfigurations[searchHandSide].currentAxisX.y;
                matrix->rows[0].z = g_searchHandConfigurations[searchHandSide].currentAxisX.z;
                am2Vector3Cross(&g_searchHandConfigurations[searchHandSide].currentAxisZ, &g_searchHandConfigurations[searchHandSide].currentAxisX, &tangent);
                matrix->rows[1].x = tangent.x;
                matrix->rows[1].y = tangent.y;
                matrix->rows[1].z = tangent.z;
                matrix->rows[2].x = g_searchHandConfigurations[searchHandSide].currentAxisZ.x;
                matrix->rows[2].y = g_searchHandConfigurations[searchHandSide].currentAxisZ.y;
                matrix->rows[2].z = g_searchHandConfigurations[searchHandSide].currentAxisZ.z;
                BuildError(error, &current, matrix);
                break;
            case HandIK_DeltaVector:
                error[0] = g_searchHandConfigurations[searchHandSide].currentTarget.x - current.rows[3].x;
                error[1] = g_searchHandConfigurations[searchHandSide].currentTarget.y - current.rows[3].y;
                error[2] = g_searchHandConfigurations[searchHandSide].currentTarget.z - current.rows[3].z;
                break;
            }
        }
    }
    magnitude = Vector3_CalcMagnitude((Vector3 *)&error[0]);
    if (magnitude > 0.03f) {
        magnitude = 0.03f / magnitude;
        error[0] *= magnitude;
        error[1] *= magnitude;
        error[2] *= magnitude;
    }
    magnitude = Vector3_CalcMagnitude((Vector3 *)&error[3]);
    if (magnitude > 0.17453294f) {
        magnitude = 0.17453294f / magnitude;
        error[3] *= magnitude;
        error[4] *= magnitude;
        error[5] *= magnitude;
    }
}

float g_searchHandSingularDeterminant __asm__("__Q27shenmue2s2.g_searchHandSingularDeterminant") = 0.5f;
float g_searchHandWeakDeterminant __asm__("__Q27shenmue2s2.g_searchHandWeakDeterminant") = 1.5f;

void SolveSearchHand(void) {
    float jacobian[6][8];
    float weights[8];
    float delta[8];
    float error[6] = {0, 0, 0, 0, 0, 0};
    long i;
    float magnitude, determinant;
    BuildTargetError(error);
    magnitude = 0;
    for (i = 0; i < 6; ++i)
        magnitude += error[i] * error[i];
    if (magnitude < SEARCH_HAND_EPSILON) {
        g_searchHandSolveStatus = g_searchHandPreviousSolveStatus;
        return;
    }
    BuildJacobian(jacobian);
    for (i = 0; i < 8; ++i) {
        weights[i] = searchHandJointTables[g_searchHandConfigurations[searchHandSide].jointTable][searchHandSide][i] -
            g_searchHandConfigurations[searchHandSide].jointAngles[i];
        if (weights[i] > 0)
            weights[i] = fabsf(weights[i]) /
                (searchHandJointTables[g_searchHandConfigurations[searchHandSide].jointTable][searchHandSide][i] - searchHandJointLimits[searchHandSide][i][0]);
        else
            weights[i] = fabsf(weights[i]) /
                (searchHandJointLimits[searchHandSide][i][1] - searchHandJointTables[g_searchHandConfigurations[searchHandSide].jointTable][searchHandSide][i]);
        weights[i] = weights[i] * 0.9f + 0.1f;
        delta[i] = 0;
    }
    determinant = fabsf(SolveWeighted(jacobian, weights, delta, error, 1));
    if (determinant < g_searchHandWeakDeterminant) {
        if (determinant < g_searchHandSingularDeterminant)
            g_searchHandSolveStatus = 2;
        else if (!g_searchHandSolveStatus)
            g_searchHandSolveStatus = 1;
    }
    for (i = 0; i < 8; ++i) {
        weights[i] = searchHandJointTables[g_searchHandConfigurations[searchHandSide].jointTable][searchHandSide][i] -
            g_searchHandConfigurations[searchHandSide].jointAngles[i];
        if (delta[i] * weights[i] < 0) {
            if (weights[i] > 0)
                weights[i] = fabsf(weights[i]) /
                    (searchHandJointTables[g_searchHandConfigurations[searchHandSide].jointTable][searchHandSide][i] -
                        searchHandJointLimits[searchHandSide][i][0]);
            else
                weights[i] = fabsf(weights[i]) /
                    (searchHandJointLimits[searchHandSide][i][1] -
                        searchHandJointTables[g_searchHandConfigurations[searchHandSide].jointTable][searchHandSide][i]);
            weights[i] = weights[i] * 0.45f + 0.55f;
        } else {
            if (weights[i] > 0)
                weights[i] = fabsf(weights[i]) /
                    (searchHandJointTables[g_searchHandConfigurations[searchHandSide].jointTable][searchHandSide][i] -
                        searchHandJointLimits[searchHandSide][i][0]);
            else
                weights[i] = fabsf(weights[i]) /
                    (searchHandJointLimits[searchHandSide][i][1] -
                        searchHandJointTables[g_searchHandConfigurations[searchHandSide].jointTable][searchHandSide][i]);
            weights[i] = 0.55f - weights[i] * 0.45f;
        }
        delta[i] = 0;
    }
    if (fabsf(SolveWeighted(jacobian, weights, delta, error, 1)) > 0.01f) {
        for (i = 0; i < 8; ++i) {
            g_searchHandConfigurations[searchHandSide].jointAngles[i] += delta[i];
            if (g_searchHandConfigurations[searchHandSide].jointAngles[i] < searchHandJointLimits[searchHandSide][i][0])
                g_searchHandConfigurations[searchHandSide].jointAngles[i] = searchHandJointLimits[searchHandSide][i][0];
            else if (g_searchHandConfigurations[searchHandSide].jointAngles[i] > searchHandJointLimits[searchHandSide][i][1])
                g_searchHandConfigurations[searchHandSide].jointAngles[i] = searchHandJointLimits[searchHandSide][i][1];
        }
    }
}

void TickSearchHandPose(void) {
    Matrix4x4 matrix;
    CharacterHandComponent *hand;
    int ticks, threshold, joint;
    float weight, delta;
    if (!g_searchHandConfigurations[searchHandSide].ticksRemaining) {
        Matrix4x4_Push(0);
        if (searchHandSide)
            LoadMatrix(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.leftArm.handWorld);
        else
            LoadMatrix(&((MotionWorkBindings *)g_searchHandMotionWork)->rig.rightArm.handWorld);
        Matrix4x4_preTranslate(g_searchHandConfigurations[searchHandSide].localTargetOffset.x, g_searchHandConfigurations[searchHandSide].localTargetOffset.y,
            g_searchHandConfigurations[searchHandSide].localTargetOffset.z);
        GetMatrix(&matrix);
        PopCurrentMatrix(1);
        g_searchHandConfigurations[searchHandSide].currentAxisX = HandMatrixRow(&matrix, 0);
        g_searchHandConfigurations[searchHandSide].currentAxisZ = HandMatrixRow(&matrix, 2);
        g_searchHandConfigurations[searchHandSide].currentTarget.x = matrix.rows[3].x;
        g_searchHandConfigurations[searchHandSide].currentTarget.y = matrix.rows[3].y;
        g_searchHandConfigurations[searchHandSide].currentTarget.z = matrix.rows[3].z;
        g_searchHandConfigurations[searchHandSide].mode = g_searchHandConfigurations[searchHandSide].pendingMode;
        return;
    }
    if (g_searchHandConfigurations[searchHandSide].beginPoseCommand) {
        hand = GetCharacterHand(g_searchHandCharacter, searchHandSide);
        ticks = g_searchHandConfigurations[searchHandSide].ticksRemaining;
        if (g_searchHandConfigurations[searchHandSide].flags & HandIKFastCommandTiming)
            ticks = (ticks + g_searchHandConfigurations[searchHandSide].commandDelay) / 4;
        if (hand)
            ParseHandPoseCommand(hand, g_searchHandConfigurations[searchHandSide].beginPoseCommand, ticks);
        g_searchHandConfigurations[searchHandSide].beginPoseCommand = 0;
    }
    if (g_searchHandConfigurations[searchHandSide].commandDelay) {
        --g_searchHandConfigurations[searchHandSide].commandDelay;
        return;
    }
    if (g_searchHandConfigurations[searchHandSide].endPoseCommand) {
        threshold = g_searchHandConfigurations[searchHandSide].totalTicks >> 2;
        if (g_searchHandConfigurations[searchHandSide].flags & HandIKFastCommandTiming)
            threshold *= 3;
        if (g_searchHandConfigurations[searchHandSide].ticksRemaining < threshold) {
            hand = GetCharacterHand(g_searchHandCharacter, searchHandSide);
            if (hand)
                ParseHandPoseCommand(
                    hand, g_searchHandConfigurations[searchHandSide].endPoseCommand, g_searchHandConfigurations[searchHandSide].ticksRemaining);
            g_searchHandConfigurations[searchHandSide].endPoseCommand = 0;
        }
    }
    weight = (float)(g_searchHandConfigurations[searchHandSide].ticksRemaining - 1);
    weight /= (float)g_searchHandConfigurations[searchHandSide].ticksRemaining;
    for (joint = 0; joint < 8; ++joint) {
        delta = g_searchHandConfigurations[searchHandSide].jointAngles[joint] -
            searchHandJointTables[g_searchHandConfigurations[searchHandSide].jointTable][searchHandSide][joint];
        g_searchHandConfigurations[searchHandSide].jointAngles[joint] =
            delta * weight + searchHandJointTables[g_searchHandConfigurations[searchHandSide].jointTable][searchHandSide][joint];
    }
    --g_searchHandConfigurations[searchHandSide].ticksRemaining;
}

void srchArmEvaluate(MotionArmRig *arm, unsigned long interpolationMode, const float *angles) {
    const float(*dimensions)[6] = g_motionConstData.dimensions;
    Vector3 axis;
    g_motionInterpolationType = interpolationMode;
    g_motionCurrentAnimTime = arm->clock.current.ticksTime * 0.033333335f;
    g_motionMaximumAnimTime = arm->clock.authored.maxTime * 0.033333335f;
    if (arm->poseMode == MP_FromAxisAngle)
        g_motionMaximumAnimTime = arm->clock.current.maxTime * 0.033333335f;
    Matrix4x4_preTranslate(arm->shoulder.axes[0].dimensions[0], 0, arm->shoulder.axes[2].dimensions[0]);
    if ((g_searchHandConfigurations + searchHandSide)->flags & HandIKEnabled) {
        if ((g_searchHandConfigurations + searchHandSide)->mode == HandIK_HandPose)
            TickSearchHandPose();
        else
            SolveSearchHand();
    }
    Matrix4x4_RotateAroundX((long)(angles[0] * 57.29578f * 182.04443f));
    GetMatrixPairs(&arm->shoulderWorld);
    Matrix4x4_preTranslate(0, 0, arm->elbow.axes[2].dimensions[0]);
    Matrix4x4_RotateAroundZ(0xc000);
    axis.y = -dimensions[g_searchHandMotionWork->rigBoneId][3];
    axis.z = 0;
    axis.x = 0;
    AlignFrameToTarget_Vector(&axis);
    Matrix4x4_RotateAroundZ((long)(angles[1] * 57.29578f * 182.04443f));
    Matrix4x4_RotateAroundY((long)(angles[2] * 57.29578f * 182.04443f));
    Matrix4x4_RotateAroundX((long)(angles[3] * 57.29578f * 182.04443f));
    GetMatrixPairs(&arm->upperArmWorld);
    Matrix4x4_preTranslate(arm->target.axes[1].dimensions[0], 0, 0);
    Matrix4x4_RotateAroundZ((long)(angles[4] * 57.29578f * 182.04443f));
    GetMatrixPairs(&arm->forearmWorld);
    Matrix4x4_preTranslate(arm->wristRotation[1].dimensions[0], 0, 0);
    Matrix4x4_RotateAroundX((long)(angles[5] * 57.29578f * 182.04443f));
    GetMatrixPairs(&arm->wristWorld);
    Matrix4x4_preTranslate(arm->wristRotation[0].dimensions[0], 0, 0);
    Matrix4x4_RotateAroundZ((long)(angles[6] * 57.29578f * 182.04443f));
    Matrix4x4_RotateAroundY((long)(angles[7] * 57.29578f * 182.04443f));
    GetMatrixPairs(&arm->handWorld);
}

/* @verified - d */
void MotionCommonCallback(long mode, long interpolationMode) {
    IKRig *rig;
    searchHandSide = (unsigned char)(mode - 1);
    if (g_searchHandChestOverrideEnabled) {
        Matrix4x4 relative;
        GetMatrix(&searchHandChestPrevious);
        LoadMatrix(&searchHandChestReference);
        InvertMatrix(0);
        Matrix4x4_MultiplyWithPrePassMatrix(&searchHandChestPrevious);
        GetMatrix(&relative);
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(searchHandChestPosition.x, searchHandChestPosition.y, searchHandChestPosition.z);
        Matrix4x4_RotateAroundY(searchHandChestRotation.y);
        Matrix4x4_RotateAroundX(searchHandChestRotation.x);
        Matrix4x4_RotateAroundX(0x4000);
        Matrix4x4_RotateAroundY(0x4000);
        Matrix4x4_MultiplyWithPrePassMatrix(&relative);
        rig = &((MotionWorkBindings *)g_searchHandMotionWork)->rig;
        GetMatrix(&rig->chest.upperChestWorld);
    }
    if (mode & 1)
        srchArmEvaluate(
            &((MotionWorkBindings *)g_searchHandMotionWork)->rig.rightArm, interpolationMode, g_searchHandConfigurations[searchHandSide].jointAngles);
    if (mode & 2) {
        srchArmEvaluate(
            &((MotionWorkBindings *)g_searchHandMotionWork)->rig.leftArm, interpolationMode, g_searchHandConfigurations[searchHandSide].jointAngles);
        g_searchHandPairedTarget = 0;
    }
}

#endif
