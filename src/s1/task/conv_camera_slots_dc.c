#include "shenmue_dc.h"
#include "s1/task/conv_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/matrix_stack_dc.h"
#include "s1/collision_dc.h"
#include "s1/hlib_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <string.h>

SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 16, kConvCamSlotFilterShortTransition) = {SHEN_ARRAY_BEGIN{0, 0, 4, 16}, {0, 0, 9, 16},
    {0, 0, 11, 16}, {0, 1, 5, 16}, {0, 1, 8, 16}, {0, 1, 11, 16}, {0, 1, 15, 16}, {0, 1, 16, 16}, {0, 1, 18, 16}, {0, 1, 19, 16}, {0, 1, 20, 16},
    {0, 1, 21, 16}, {0, 1, 22, 16}, {0, 1, 23, 16}, {0, 1, 24, 16}, {0, 1, 25, 16} SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 6, kConvCamSlotFilterUnused2) = {
    SHEN_ARRAY_BEGIN{0, 1, 15, 6}, {0, 1, 16, 6}, {0, 1, 25, 6}, {0, 1, 29, 6}, {0, 1, 30, 6}, {0, 1, 31, 6} SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 8, kConvCamSlotFilterMac2Class1) = {
    SHEN_ARRAY_BEGIN{0, 1, 0, 8}, {0, 1, 2, 8}, {0, 1, 12, 8}, {0, 1, 17, 8}, {0, 1, 18, 8}, {0, 1, 19, 8}, {0, 1, 20, 8}, {0, 1, 23, 8} SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 4, kConvCamSlotFilterMac2Class2) = {
    SHEN_ARRAY_BEGIN{0, 1, 0, 4}, {0, 1, 17, 4}, {0, 1, 20, 4}, {0, 1, 23, 4} SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 4, kConvCamSlotFilterMac2Class3) = {
    SHEN_ARRAY_BEGIN{0, 1, 2, 4}, {0, 1, 12, 4}, {0, 1, 18, 4}, {0, 1, 19, 4} SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 29, kConvCamSlotFilterMac2Class5) = {SHEN_ARRAY_BEGIN{0, 1, 0, 29}, {0, 1, 1, 29},
    {0, 1, 2, 29}, {0, 1, 3, 29}, {0, 1, 4, 29}, {0, 1, 5, 29}, {0, 1, 6, 29}, {0, 1, 7, 29}, {0, 1, 8, 29}, {0, 1, 12, 29}, {0, 1, 13, 29}, {0, 1, 14, 29},
    {0, 1, 15, 29}, {0, 1, 16, 29}, {0, 1, 17, 29}, {0, 1, 18, 29}, {0, 1, 19, 29}, {0, 1, 20, 29}, {0, 1, 21, 29}, {0, 1, 22, 29}, {0, 1, 23, 29},
    {0, 1, 24, 29}, {0, 1, 25, 29}, {0, 1, 26, 29}, {0, 1, 27, 29}, {0, 1, 28, 29}, {0, 1, 29, 29}, {0, 1, 30, 29}, {0, 1, 31, 29} SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 8, kConvCamSlotFilterCurrentCycleOwner) = {
    SHEN_ARRAY_BEGIN{0, 1, 3, 8}, {0, 1, 4, 8}, {0, 1, 6, 8}, {0, 1, 7, 8}, {0, 1, 9, 8}, {0, 1, 10, 8}, {0, 1, 11, 8}, {0, 1, 15, 8} SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 6, kConvCamSlotFilterCycleOwnerUnflagged) = {
    SHEN_ARRAY_BEGIN{0, 0, 9, 6}, {0, 0, 10, 6}, {0, 0, 11, 6}, {0, 0, 12, 6}, {0, 0, 13, 6}, {0, 0, 14, 6} SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 10, kConvCamSlotFilterUnused15) = {SHEN_ARRAY_BEGIN{0, 0, 0, 10}, {0, 0, 1, 10},
    {0, 0, 2, 10}, {0, 0, 3, 10}, {0, 0, 9, 10}, {0, 0, 10, 10}, {0, 0, 11, 10}, {0, 0, 12, 10}, {0, 0, 13, 10}, {0, 0, 14, 10} SHEN_ARRAY_END};

SHEN_INLINE SHEN_CONSTEXPR SHEN_ARRAY(const ConversationCameraSlotFilterEntry *, 17, kConvCamSlotFilterTableById) = {(&kConvCamSlotFilterShortTransition[0]),
    (&kConvCamSlotFilterNoMapRuntimeFlag[0]), (&kConvCamSlotFilterUnused2[0]), (&kConvCamSlotFilterTwoEntityConversation[0]),
    (&kConvCamSlotFilterShortOrMultiParticipantConversation[0]), (&kConvCamSlotFilterAnchorAMac2Class0[0]), (&kConvCamSlotFilterMac2Class1[0]),
    (&kConvCamSlotFilterMac2Class2[0]), (&kConvCamSlotFilterMac2Class3[0]), (&kConvCamSlotFilterAnchorAMac2Class4[0]), (&kConvCamSlotFilterMac2Class5[0]),
    (&kConvCamSlotFilterCurrentCycleOwner[0]), (&kConvCamSlotFilterDoorInteractionCue[0]), (&kConvCamSlotFilterCycleOwnerUnflagged[0]),
    (&kConvCamSlotFilterDefaultCyclePolicy[0]), (&kConvCamSlotFilterUnused15[0]), (&kConvCamSlotFilterCurrentStaticDoorActor[0])};

int8_t CONV_IsSelectedOtherKind5MoveObject() {
    MobjEntry *const entry = FindEntryByIdentifier(g_Conv.selectedOtherCharaId);
    if (entry && entry->ctx->moveObjRuntime && entry->ctx->moveObjRuntime->moveObjectKind == 5)
        return 1;
    return 0;
}

int8_t IsConvCamCandidateSlotEnabled(int8_t domain, int8_t index) {
    const ConversationCameraCandidate *const candidate = &g_convCamCandidates[index];
    if (!domain && ((int8_t)(candidate->enabled)) == 1)
        return 1;
    if (domain == kConvDomainCrossAxis && ((int8_t)(candidate[kConvPrimaryCandidateCount].enabled)) == 1)

        return 1;
    return 0;
}

void BuildEnabledConvCamCandidateList() {
    int8_t index;
    g_enabledConvCamCandidateCount = 0;
    g_enabledPrimaryConvCamCandidateCount = 0;
    g_enabledSecondaryConvCamCandidateCount = 0;
    for (index = 0; index < kConvCandidateCount; ++index) {
        if (((int8_t)(g_convCamCandidates[index].enabled)) == 1) {
            g_enabledConvCamSlotCandidates[g_enabledConvCamCandidateCount].domain = g_convCamCandidates[index].domain;
            g_enabledConvCamSlotCandidates[g_enabledConvCamCandidateCount].index = g_convCamCandidates[index].index;
            g_enabledConvCamSlotCandidates[g_enabledConvCamCandidateCount].enabled = 1;
            ++g_enabledConvCamCandidateCount;
        }
    }
    for (index = 0; index < g_enabledConvCamCandidateCount; ++index) {
        g_enabledConvCamSlotCandidates[index].reserved = g_enabledConvCamCandidateCount;
        if (((int8_t)(g_enabledConvCamSlotCandidates[index].domain)) == kConvDomainSameAxis)
            ++g_enabledPrimaryConvCamCandidateCount;
        if (((int8_t)(g_enabledConvCamSlotCandidates[index].domain)) == kConvDomainCrossAxis)
            ++g_enabledSecondaryConvCamCandidateCount;
    }
}

void SelectConversationCameraSlot() {
    switch ((int8_t)g_Conv.cueCameraSlotTable.domains[(int8_t)g_Conv.activeCueIndex]) {
    case 0:
        ++g_Conv.primarySlotCursor;
        if (((int8_t)g_Conv.primarySlotCursor) >= 15)
            g_Conv.primarySlotCursor = 0;
        if (!g_enabledPrimaryConvCamCandidateCount) {
            if (!g_Conv.dynamicInteractionCameraActive || !g_Conv.singleParticipantFallbackActive) {
                if ((isVerticalDifferenceLessThanHalf() || (DoesCycleEntryHaveFlagsSet(g_Conv.selectedOtherCharaId) && CheckPositionDifference())) &&
                    g_Conv.anchorCharaIdB == g_Conv.selectedOtherCharaId) {
                    if (g_Conv.anchorDistanceXZ < 0.78f)
                        g_Conv.cueCameraSlotTable.slots[(int8_t)g_Conv.activeCueIndex] = 5;
                    else
                        g_Conv.cueCameraSlotTable.slots[(int8_t)g_Conv.activeCueIndex] = 12;
                } else if (((int8_t)g_Conv.cueDoorInteractionFlags[(int8_t)g_Conv.activeCueIndex]) == 1) {
                    g_Conv.cueCameraSlotTable.slots[(int8_t)g_Conv.activeCueIndex] = 5;
                } else {
                    g_Conv.cueCameraSlotTable.slots[(int8_t)g_Conv.activeCueIndex] = ((int8_t)g_Conv.primarySlotCursor) % 2 ? 5 : 7;
                }
            } else if (((int8_t)g_Conv.cueDoorInteractionFlags[(int8_t)g_Conv.activeCueIndex]) == 1) {
                g_Conv.cueCameraSlotTable.slots[(int8_t)g_Conv.activeCueIndex] = 5;
            } else {
                g_Conv.cueCameraSlotTable.slots[(int8_t)g_Conv.activeCueIndex] = ((int8_t)g_Conv.primarySlotCursor) % 2 ? 5 : 7;
            }
        } else {
            g_Conv.cueCameraSlotTable.slots[(int8_t)g_Conv.activeCueIndex] =
                g_enabledConvCamSlotCandidates[((int8_t)g_Conv.primarySlotCursor) % g_enabledPrimaryConvCamCandidateCount].index;
        }
        break;
    case kConvDomainCrossAxis:
        ++g_Conv.secondarySlotCursor;
        if (((int8_t)g_Conv.secondarySlotCursor) >= 31)
            g_Conv.secondarySlotCursor = 0;
        if (!g_enabledSecondaryConvCamCandidateCount)
            g_Conv.cueCameraSlotTable.slots[(int8_t)g_Conv.activeCueIndex] = ((int8_t)g_Conv.secondarySlotCursor) % 2 ? 10 : 11;
        else
            g_Conv.cueCameraSlotTable.slots[(int8_t)g_Conv.activeCueIndex] =
                g_enabledConvCamSlotCandidates[((int8_t)g_Conv.secondarySlotCursor) % g_enabledSecondaryConvCamCandidateCount +
                                               g_enabledPrimaryConvCamCandidateCount]
                    .index;
        break;
    default:
        ++g_Conv.specialSlotCursor;
        if (((int8_t)g_Conv.specialSlotCursor) >= 15)
            g_Conv.specialSlotCursor = 0;
        g_Conv.cueCameraSlotTable.slots[(int8_t)g_Conv.activeCueIndex] = g_Conv.specialSlotCursor;
        break;
    }
}

void ResetConvCamCandidateAndPathSpanTables() {
    int8_t index;
    uint8_t slot;
    for (index = 0; index < kConvPrimaryCandidateCount; ++index) {
        g_convCamCandidates[index].enabled = 1;
        g_convCamCandidates[index].domain = kConvDomainSameAxis;
        g_convCamCandidates[index].index = index;
        g_convCamCandidates[index].reserved = 48;
    }
    slot = 0;
    for (index = kConvPrimaryCandidateCount; index < kConvCandidateCount; ++index) {
        g_convCamCandidates[index].enabled = 1;
        g_convCamCandidates[index].domain = kConvDomainCrossAxis;
        g_convCamCandidates[index].index = slot;
        g_convCamCandidates[index].reserved = 48;
        ++slot;
    }
    for (index = 0; index < 32; ++index) {
        g_secondarySlotPathSpanEntries[index].domain = kConvDomainCrossAxis;
        g_secondarySlotPathSpanEntries[index].slot = index;
        g_secondarySlotPathSpanEntries[index].type = kConvSpanNone;
    }
}

void ApplyConvCamAnchorAndMapCandidateFilters() {
    const int32_t mac2Class = GetEntityMac2Class(g_Conv.anchorEntityA);
    if (mac2Class == 0)
        DisableConvCamCandidatesByFilterId(5);
    if (mac2Class == 4)
        DisableConvCamCandidatesByFilterId(9);
    if ((MAPCTRL_GetRuntimeFlags() & 1U) == 0)
        DisableConvCamCandidatesByFilterId(1);
}

void ApplyConvCamConversationLengthCandidateFilters() {
    if (g_Conv.conversationCueCount < 5 || g_Conv.participantCount > 2 || g_Conv.activeCueDurationFrames30Hz <= 180.0)
        DisableConvCamCandidatesByFilterId(4);
}

void ApplyConvCamTimingAndHistoryCandidateFilters() {
    int8_t candidateIndex;
    int8_t selectionIndex;
    if (g_Conv.activeCueDurationFrames30Hz <= 180.0)
        DisableConvCamCandidatesByFilterId(0);
    if (CONV_IsCameraEnabled())
        DisableConvCamCandidatesByFilterId(3);
    for (candidateIndex = 0; candidateIndex < kConvCandidateCount; ++candidateIndex) {
        for (selectionIndex = 0; selectionIndex < 4; ++selectionIndex) {
            if (g_convCamCandidates[candidateIndex].domain == g_recentConvCamSelections[selectionIndex].domain &&
                g_convCamCandidates[candidateIndex].index == g_recentConvCamSelections[selectionIndex].index)
                g_convCamCandidates[candidateIndex].enabled = 0;
        }
    }
}

void ApplyConvCamDoorInteractionCueFilter() {
    if (((int8_t)(g_Conv.cueDoorInteractionFlags[g_Conv.activeCueIndex])) == 1)
        DisableConvCamCandidatesByFilterId(12);
}

void ApplyConvCamCyclePolicyCandidateFilters() {
    if (CONV_FindCyclePolicy(g_Conv.anchorCharaIdB)) {
        DisableConvCamCandidatesByFilterId(14);
        return;
    }
    if (g_Conv.dynamicInteractionCameraActive) {
        DisableConvCamCandidatesByFilterId(13);
        return;
    }
    DisableConvCamCandidatesByFilterId(g_Conv.selectedOtherCharaId == g_Conv.anchorCharaIdB && DoesCycleEntryHaveFlagsSet(g_Conv.selectedOtherCharaId) == 1 ? 14 : 13);
}

void ApplyCurrentCycleConvCamCandidateFilter() {
    if (g_Conv.anchorCharaIdA != g_Conv.selectedOtherCharaId)
        return;
    if (GetCycleFlagForSpecificChara(g_Conv.selectedOtherCharaId) || CONV_IsSelectedOtherKind5MoveObject() || isVerticalDifferenceLessThanHalf())
        DisableConvCamCandidatesByFilterId(11);
}

void ForcePrimaryConversationSlotByDistance() {
    int8_t index;
    const ConversationCameraState *state;
    if (!(isVerticalDifferenceLessThanHalf() || (DoesCycleEntryHaveFlagsSet(g_Conv.selectedOtherCharaId) && CheckPositionDifference())))
        return;
    state = &g_Conv;
    if (state->anchorCharaIdB == state->selectedOtherCharaId) {
        if (state->anchorDistanceXZ < 0.78f) {
            for (index = 0; index < kConvPrimaryCandidateCount; ++index) {
                if (index != 5)
                    g_convCamCandidates[index].enabled = 0;
            }
        } else {
            for (index = 0; index < kConvPrimaryCandidateCount; ++index) {
                if (index != 12)
                    g_convCamCandidates[index].enabled = 0;
            }
        }
    }
}

void ApplyConvCamStaticDoorActorFilter() {
    if (g_Conv.selectedOtherCharaId == SHEN_NAME4('D', 'O', 'O', 'R'))
        DisableConvCamCandidatesByFilterId(16);
}

int8_t isVerticalDifferenceLessThanHalf() {
    Vector3 root;
    Vector3 hand;

    mtwkGetCharaBonePosition(g_Conv.selectedOtherParticipant, kMotnRoot, &root);
    mtwkGetCharaBonePosition(g_Conv.selectedOtherParticipant, kMotnLeftHandEnd, &hand);
    if (SHEN_FABS(root.y - hand.y) < 0.5f)
        return 1;
    return 0;
}

#if defined(SHENMUE_S1_SHC)
float convAnchorDistanceXZ(const Vector3 *b, const Vector3 *a);
#endif

int8_t CheckDistanceBetweenCoordinates() {
    Vector3 root;
    Vector3 head;
    const MobjCycle *const cycle = FindCycleByIdentifier(g_Conv.selectedOtherCharaId);
    mtwkGetCharaBonePosition(g_Conv.selectedOtherParticipant, kMotnHeadBase, &head);
    mtwkGetCharaBonePosition(g_Conv.selectedOtherParticipant, kMotnRoot, &root);
#if defined(SHENMUE_S1_SHC)
    if ((int32_t)cycle->moveConfig->configWord2C > 50 && convAnchorDistanceXZ(&head, &root) > 0.2f)
#else
    if (((int32_t)(cycle->moveConfig->configWord2C)) > 50 && SHEN_SQRT(SHEN_FMA(head.x - root.x, head.x - root.x, (head.z - root.z) * (head.z - root.z))) > 0.19999998f)
#endif
        return 1;
    return 0;
}

int8_t CheckPositionDifference() {
    Vector3 ryoHead;
    Vector3 otherHead;
    Vector3 root;
    Vector3 shoulder;
    mtwkGetCharaBonePosition(g_Conv.cachedRyo, kMotnHeadBase, &ryoHead);
    mtwkGetCharaBonePosition(g_Conv.selectedOtherParticipant, kMotnHeadBase, &otherHead);
    mtwkGetCharaBonePosition(g_Conv.selectedOtherParticipant, kMotnRoot, &root);
    mtwkGetCharaBonePosition(g_Conv.selectedOtherParticipant, kMotnRightShoulder, &shoulder);
    return SHEN_FABS(ryoHead.y - otherHead.y) > 0.299999983f && SHEN_FABS(root.y - shoulder.y) < 0.29f;
}

int8_t DoesCycleEntryHaveFlagsSet(uint32_t token) {
    const MobjCycle *const cycle = FindCycleByIdentifier(token);
    if (!cycle->taggedPayloadList)

        return 0;
    return 1;
}

void DisableConvCamCandidatesByFilterId(int8_t filterId) {
    const ConversationCameraSlotFilterEntry *const filter = kConvCamSlotFilterTableById[filterId];
    int8_t candidateIndex;
    int8_t entry;
    for (candidateIndex = 0; candidateIndex < kConvCandidateCount; ++candidateIndex) {
        for (entry = 0; entry < ((int8_t)(filter[0].count)); ++entry) {
            if (g_convCamCandidates[candidateIndex].domain == filter[entry].domain && g_convCamCandidates[candidateIndex].index == filter[entry].index)
                g_convCamCandidates[candidateIndex].enabled = 0;
        }
    }
}

void CullPrimaryCandidateAgainstSecondaryPathSamples(int8_t filterId, uint8_t slot) {
    Vector3 local0;
    Vector3 local1;
    Vector3 local2;
    Vector3 eye0;
    Vector3 target0;
    Vector3 eye1;
    Vector3 target1;
    Vector3 eye2;
    Vector3 target2;
    CollisionPointQueryOutputs outputs;
    uint32_t value10;
    uint32_t valueC;
    uint32_t value8;
    int32_t mac2Class;
    const ConversationCameraSlotFilterEntry *const filter = kConvCamSlotFilterTableById[filterId];
    int8_t entry;
    float start;
    float end;
    float step;
    outputs.value4 = &mac2Class;
    outputs.value8 = &value8;
    outputs.valueC = &valueC;
    outputs.value10 = &value10;
    for (entry = 0; entry < ((int8_t)(filter[0].count)); ++entry) {
        if (IsConvCamCandidateSlotEnabled(kConvDomainCrossAxis, filter[entry].index) != 1)
            continue;
        switch (g_secondarySlotPathSpanEntries[(int8_t)filter[entry].index].type) {
        case kConvSpan00To25:
            start = 0.0f;
            end = 0.25f;
            break;
        case kConvSpan25To50:
            start = 0.25f;
            end = 0.25f;
            break;
        case kConvSpan50To75:
            start = 0.5f;
            end = 0.25f;
            break;
        case kConvSpan75To100:
            start = 0.75f;
            end = 0.25f;
            break;
        case kConvSpan00To75:
            start = 0.0f;
            end = 0.75f;
            break;
        case kConvSpan25To100:
            start = 0.25f;
            end = 0.75f;
            break;
        case kConvSpan00To50:
            start = 0.0f;
            end = 0.5f;
            break;
        case kConvSpan25To75:
            start = 0.25f;
            end = 0.5f;
            break;
        case kConvSpan50To100:
            start = 0.5f;
            end = 0.5f;
            break;
        default:
            start = 0.0f;
            end = 1.0f;
            break;
        }
        step = (end - start) / 4.0f;
        convBuildCamera(&eye0, &target0, kConvDomainCrossAxis, (int8_t)filter[entry].index, step * 0.0f + start);
        convBuildCamera(&eye1, &target1, kConvDomainCrossAxis, (int8_t)filter[entry].index, step * 2.0f + start);
        convBuildCamera(&eye2, &target2, kConvDomainCrossAxis, (int8_t)filter[entry].index, step * 4.0f + start);
        CHAR_WorldToLocalPoint(g_Conv.anchorEntityA, &eye0, &local0);
        CHAR_WorldToLocalPoint(g_Conv.anchorEntityA, &eye1, &local1);
        CHAR_WorldToLocalPoint(g_Conv.anchorEntityA, &eye2, &local2);
        if ((CheckIsPointIntersectWith(&local0, &outputs, SHEN_NAME_VALUE(CONVERSATION_CAMERA_REGION)) ||
                CheckIsPointIntersectWith(&local1, &outputs, SHEN_NAME_VALUE(CONVERSATION_CAMERA_REGION)) ||
                CheckIsPointIntersectWith(&local2, &outputs, SHEN_NAME_VALUE(CONVERSATION_CAMERA_REGION))) &&
            *((int32_t *)(outputs.value4)) == filterId - 5 && g_convCamCandidates[slot].domain == filter[entry].domain && g_convCamCandidates[slot].index == filter[entry].index)
            g_convCamCandidates[slot].enabled = 0;
    }
}

void DisableConvCamCandidateSlot(int8_t domain, int8_t index) {
    if (domain == kConvDomainCrossAxis)
        g_convCamCandidates[index + kConvPrimaryCandidateCount].enabled = 0;
    else if (domain == kConvDomainSameAxis)
        g_convCamCandidates[index].enabled = 0;
}

void CullPrimaryCandidatesAgainstSecondaryPathSpans() {
    int8_t slot;
    for (slot = kConvPrimaryCandidateCount; slot < kConvCandidateCount; ++slot) {
        if (IsConvCamCandidateSlotEnabled(kConvDomainCrossAxis, slot - kConvPrimaryCandidateCount) == 1) {
            CullPrimaryCandidateAgainstSecondaryPathSamples(5, slot);
            CullPrimaryCandidateAgainstSecondaryPathSamples(6, slot);
            CullPrimaryCandidateAgainstSecondaryPathSamples(7, slot);
            CullPrimaryCandidateAgainstSecondaryPathSamples(8, slot);
            CullPrimaryCandidateAgainstSecondaryPathSamples(9, slot);
            CullPrimaryCandidateAgainstSecondaryPathSamples(10, slot);
        }
    }
}

void CullSecondaryCandidatesByPathCollision() {
    Vector3 eye0;
    Vector3 target0;
    Vector3 eye4;
    Vector3 target4;
    Vector3 eye1;
    Vector3 target1;
    Vector3 eye2;
    Vector3 target2;
    Vector3 eye3;
    Vector3 target3;
    uint8_t mask[0x20];
    uint8_t temporary[0x20];
    register int32_t path01;
    register int32_t path12;
    int32_t path23;
    int32_t path34;
    int32_t eye0A;
    int32_t eye1A;
    int32_t eye2A;
    int32_t eye3A;
    int32_t eye4A;
    int32_t eye0B;
    int32_t eye1B;
    int32_t eye2B;
    register int32_t eye3B;
    int32_t eye4B;
    int32_t sight0;
    int32_t sight1;
    int32_t sight2;
    int32_t sight3;
    int32_t sight4;
    int8_t slot;
    int8_t entry;
    float start;
    float end;
    float step;
    if ((int8_t)g_Conv.cueDoorInteractionFlags[g_Conv.activeCueIndex] == 1) {
        CopyAndClearCollisionMaskBit(mask, MAPCTRL_GetCollisionMask(), 8);
        CopyAndClearCollisionMaskBit(temporary, mask, 9);
        CopyAndClearCollisionMaskBit(mask, temporary, 7);
        for (slot = 0; slot < 32; ++slot) {
            if (IsConvCamCandidateSlotEnabled(kConvDomainCrossAxis, slot) == 1) {
                switch (g_secondarySlotPathSpanEntries[slot].type) {
                case kConvSpan00To25:
                    start = 0.0f;
                    end = 0.25f;
                    break;
                case kConvSpan25To50:
                    start = 0.25f;
                    end = 0.25f;
                    break;
                case kConvSpan50To75:
                    start = 0.5f;
                    end = 0.25f;
                    break;
                case kConvSpan75To100:
                    start = 0.75f;
                    end = 0.25f;
                    break;
                case kConvSpan00To75:
                    start = 0.0f;
                    end = 0.75f;
                    break;
                case kConvSpan25To100:
                    start = 0.25f;
                    end = 0.75f;
                    break;
                case kConvSpan00To50:
                    start = 0.0f;
                    end = 0.5f;
                    break;
                case kConvSpan25To75:
                    start = 0.25f;
                    end = 0.5f;
                    break;
                case kConvSpan50To100:
                    start = 0.5f;
                    end = 0.5f;
                    break;
                case kConvSpan00To100:
                    start = 0.0f;
                    end = 1.0f;
                    break;
                default:
                    start = 0.0f;
                    end = 1.0f;
                    break;
                }
                step = (end - start) / 4.0f;
                convBuildCamera(&eye0, &target0, kConvDomainCrossAxis, slot, step * 0.0f + start);
                FinalizeWorldTransform(&target0, &target0, &eye0, &eye0, 0.0f, true);
                convBuildCamera(&eye1, &target1, kConvDomainCrossAxis, slot, step * 1.0f + start);
                FinalizeWorldTransform(&target1, &target1, &eye1, &eye1, 0.25f, true);
                convBuildCamera(&eye2, &target2, kConvDomainCrossAxis, slot, step * 2.0f + start);
                FinalizeWorldTransform(&target2, &target2, &eye2, &eye2, 0.5f, true);
                convBuildCamera(&eye3, &target3, kConvDomainCrossAxis, slot, step * 3.0f + start);
                FinalizeWorldTransform(&target3, &target3, &eye3, &eye3, 0.75f, true);
                convBuildCamera(&eye4, &target4, kConvDomainCrossAxis, slot, step * 4.0f + start);
                FinalizeWorldTransform(&target4, &target4, &eye4, &eye4, 1.0f, true);
                path01 = ctrlCheckColi(&eye0, &eye1, 0.22f, mask);
                path12 = ctrlCheckColi(&eye1, &eye2, 0.22f, mask);
                path23 = ctrlCheckColi(&eye2, &eye3, 0.22f, mask);
                path34 = ctrlCheckColi(&eye3, &eye4, 0.22f, mask);
                eye0A = ctrlCheckColi(&eye0, &g_Conv.smoothedAnchorA, 0.22f, mask);
                eye1A = ctrlCheckColi(&eye1, &g_Conv.smoothedAnchorA, 0.22f, mask);
                eye2A = ctrlCheckColi(&eye2, &g_Conv.smoothedAnchorA, 0.22f, mask);
                eye3A = ctrlCheckColi(&eye3, &g_Conv.smoothedAnchorA, 0.22f, mask);
                eye4A = ctrlCheckColi(&eye4, &g_Conv.smoothedAnchorA, 0.22f, mask);
                eye0B = ctrlCheckColi(&eye0, &g_Conv.smoothedAnchorB, 0.22f, mask);
                eye1B = ctrlCheckColi(&eye1, &g_Conv.smoothedAnchorB, 0.22f, mask);
                eye2B = ctrlCheckColi(&eye2, &g_Conv.smoothedAnchorB, 0.22f, mask);
                eye3B = ctrlCheckColi(&eye3, &g_Conv.smoothedAnchorB, 0.22f, mask);
                eye4B = ctrlCheckColi(&eye4, &g_Conv.smoothedAnchorB, 0.22f, mask);
                sight0 = ctrlCheckColi(&eye0, &target0, 0.22f, mask);
                sight1 = ctrlCheckColi(&eye1, &target1, 0.22f, mask);
                sight2 = ctrlCheckColi(&eye2, &target2, 0.22f, mask);
                sight3 = ctrlCheckColi(&eye3, &target3, 0.22f, mask);
                sight4 = ctrlCheckColi(&eye4, &target4, 0.22f, mask);
                if (path01 == 1 || path12 == 1 || path23 == 1 || path34 == 1 || eye0A == 1 || eye1A == 1 || eye2A == 1 || eye3A == 1 || eye4A == 1 ||
                    eye0B == 1 || eye1B == 1 || eye2B == 1 || eye3B == 1 || eye4B == 1 || sight0 == 1 || sight1 == 1 || sight2 == 1 || sight3 == 1 ||
                    sight4 == 1) {
                    for (entry = 0; entry < kConvCandidateCount; ++entry) {
                        if (g_convCamCandidates[entry].domain == kConvDomainCrossAxis && g_convCamCandidates[entry].index == slot)
                            g_convCamCandidates[entry].enabled = 0;
                    }
                }
            }
        }
    }
}

void CullConversationCameraSlotsByVerticalRange() {
    float lowMargin;
    Vector3 endTarget;
    Vector3 endEye;
    Vector3 startTarget;
    Vector3 startEye;
    Vector3 otherRoot;
    Vector3 ryoHead;
    register int8_t slot;
    float start;
    float end;
    float step;
    lowMargin = 0.59999996f;
    mtwkGetCharaBonePosition(g_Conv.selectedOtherParticipant, kMotnRoot, &otherRoot);
    mtwkGetCharaBonePosition(g_Conv.cachedRyo, kMotnHeadBase, &ryoHead);
    if ((MAPCTRL_GetRuntimeFlags() & 1U) == 0 || GetEntityMac2Class(g_Conv.anchorEntityA) != -1 || GetEntityMac2Class(g_Conv.anchorEntityB) != -1 ||
        (otherRoot.y < 0.86999995f && CheckPositionDifference())) {
        for (slot = 0; slot < 32; ++slot) {
            switch (g_secondarySlotPathSpanEntries[slot].type) {
            case kConvSpan00To25:
                start = 0.0f;
                end = 0.25f;
                break;
            case kConvSpan25To50:
                start = 0.25f;
                end = 0.25f;
                break;
            case kConvSpan50To75:
                start = 0.5f;
                end = 0.25f;
                break;
            case kConvSpan75To100:
                start = 0.75f;
                end = 0.25f;
                break;
            case kConvSpan00To75:
                start = 0.0f;
                end = 0.75f;
                break;
            case kConvSpan25To100:
                start = 0.25f;
                end = 0.75f;
                break;
            case kConvSpan00To50:
                start = 0.0f;
                end = 0.5f;
                break;
            case kConvSpan25To75:
                start = 0.25f;
                end = 0.5f;
                break;
            case kConvSpan50To100:
                start = 0.5f;
                end = 0.5f;
                break;
            case kConvSpan00To100:
            default:
                start = 0.0f;
                end = 1.0f;
                break;
            }
            step = (end - start) / 4.0f;
            convBuildCamera(&startEye, &startTarget, kConvDomainCrossAxis, slot, step * 0.0f + start);
            convBuildCamera(&endEye, &endTarget, kConvDomainCrossAxis, slot, step * 4.0f + start);
            if (ryoHead.y + 0.79999995f < startEye.y || startEye.y < ryoHead.y - lowMargin || ryoHead.y + 0.79999995f < endEye.y || endEye.y < ryoHead.y - lowMargin)
                g_convCamCandidates[kConvPrimaryCandidateCount + slot].enabled = 0;
        }
    }
}

void ComputeSecondarySlotPathSpans() {
    const ConversationCameraSlotFilterEntry *const shortTransition = kConvCamSlotFilterTableById[0];
    Vector3 eye0;
    Vector3 target0;
    Vector3 eye4;
    Vector3 target4;
    Vector3 eye1;
    Vector3 target1;
    Vector3 eye2;
    Vector3 target2;
    Vector3 eye3;
    Vector3 target3;
    uint8_t mask[0x20];
    uint8_t temporary[0x20];
    int8_t slot;
    int32_t hit;
    ConversationCameraCandidate *candidates;
    if (TestConversationParticipantLineCollision() == 1) {
        CopyAndClearCollisionMaskBit(mask, MAPCTRL_GetCollisionMask(), 8);
        CopyAndClearCollisionMaskBit(temporary, mask, 9);
        CopyAndClearCollisionMaskBit(mask, temporary, 7);
    } else {
        CopyAndClearCollisionMaskBit(temporary, MAPCTRL_GetCollisionMask(), 8);
        CopyAndClearCollisionMaskBit(mask, temporary, 9);
    }
    candidates = &g_convCamCandidates[0];
    for (slot = 0; slot < kConvPrimaryCandidateCount; ++slot) {
        convBuildCamera(&eye0, &target0, kConvDomainSameAxis, slot, 0.0f);
        convBuildCamera(&eye4, &target4, kConvDomainSameAxis, slot, 1.0f);
        hit = ctrlCheckColi(&eye0, &eye4, 0.22f, mask);
        if (hit)
            candidates[slot].enabled = 0;
    }
    for (slot = 0; slot < 32; ++slot) {
        if (IsConvCamCandidateSlotEnabled(kConvDomainCrossAxis, slot) == 1) {
            int32_t eye0A;
            int32_t eye1A;
            int32_t eye2A;
            int32_t eye3A;
            int32_t eye4A;
            int32_t eye0B;
            int32_t eye1B;
            int32_t eye2B;
            int32_t eye3B;
            int32_t eye4B;
            int32_t path01;
            int32_t path12;
            int32_t path23;
            int32_t path34;
            int32_t sight0;
            int32_t sight1;
            int32_t sight2;
            int32_t sight3;
            int32_t sight4;
            int8_t near0;
            int8_t near1;
            int8_t near2;
            int8_t near3;
            int8_t near4;
            int8_t first;
            int8_t second;
            int8_t third;
            int8_t fourth;
            int8_t entry;
            ConversationCameraPathSpan *span;
            convBuildCamera(&eye0, &target0, kConvDomainCrossAxis, slot, 0.0f);
            convBuildCamera(&eye1, &target1, kConvDomainCrossAxis, slot, 0.25f);
            convBuildCamera(&eye2, &target2, kConvDomainCrossAxis, slot, 0.5f);
            convBuildCamera(&eye3, &target3, kConvDomainCrossAxis, slot, 0.75f);
            convBuildCamera(&eye4, &target4, kConvDomainCrossAxis, slot, 1.0f);
            eye0A = ctrlCheckColi(&eye0, &g_Conv.smoothedAnchorA, 0.22f, mask);
            eye1A = ctrlCheckColi(&eye1, &g_Conv.smoothedAnchorA, 0.22f, mask);
            eye2A = ctrlCheckColi(&eye2, &g_Conv.smoothedAnchorA, 0.22f, mask);
            eye3A = ctrlCheckColi(&eye3, &g_Conv.smoothedAnchorA, 0.22f, mask);
            eye4A = ctrlCheckColi(&eye4, &g_Conv.smoothedAnchorA, 0.22f, mask);
            eye0B = ctrlCheckColi(&eye0, &g_Conv.smoothedAnchorB, 0.22f, mask);
            eye1B = ctrlCheckColi(&eye1, &g_Conv.smoothedAnchorB, 0.22f, mask);
            eye2B = ctrlCheckColi(&eye2, &g_Conv.smoothedAnchorB, 0.22f, mask);
            eye3B = ctrlCheckColi(&eye3, &g_Conv.smoothedAnchorB, 0.22f, mask);
            eye4B = ctrlCheckColi(&eye4, &g_Conv.smoothedAnchorB, 0.22f, mask);
            path01 = ctrlCheckColi(&eye0, &eye1, 0.22f, mask);
            path12 = ctrlCheckColi(&eye1, &eye2, 0.22f, mask);
            path23 = ctrlCheckColi(&eye2, &eye3, 0.22f, mask);
            path34 = ctrlCheckColi(&eye3, &eye4, 0.22f, mask);
            sight0 = ctrlCheckColi(&eye0, &target0, 0.22f, mask);
            sight1 = ctrlCheckColi(&eye1, &target1, 0.22f, mask);
            sight2 = ctrlCheckColi(&eye2, &target2, 0.22f, mask);
            sight3 = ctrlCheckColi(&eye3, &target3, 0.22f, mask);
            sight4 = ctrlCheckColi(&eye4, &target4, 0.22f, mask);
            near0 = IsNearSimSetObjectOrMapCircle(&eye0);
            near1 = IsNearSimSetObjectOrMapCircle(&eye1);
            near2 = IsNearSimSetObjectOrMapCircle(&eye2);
            near3 = IsNearSimSetObjectOrMapCircle(&eye3);
            near4 = IsNearSimSetObjectOrMapCircle(&eye4);
            first = 0;
            second = 0;
            third = 0;
            fourth = 0;
            if (!path01 && !sight0 && !sight1 && !eye0A && !eye1A && !eye0B && !eye1B && !near0 && !near1)
                first = 1;
            if (!path12 && !sight1 && !sight2 && !eye1A && !eye2A && !eye1B && !eye2B && !near1 && !near2)
                second = 2;
            if (!path23 && !sight2 && !sight3 && !eye2A && !eye3A && !eye2B && !eye3B && !near2 && !near3)
                third = 4;
            if (!path34 && !sight3 && !sight4 && !eye3A && !eye4A && !eye3B && !eye4B && !near3 && !near4)
                fourth = 8;
            for (entry = 0; entry < (int8_t)shortTransition[0].count; ++entry) {
                if ((int8_t)shortTransition[entry].domain == kConvDomainCrossAxis && (int8_t)shortTransition[entry].index == slot &&
                    (!first || !second || !third || !fourth)) {
                    first = 0;
                    second = 0;
                    third = 0;
                    fourth = 0;
                }
            }
            span = &g_secondarySlotPathSpanEntries[slot];
            switch (first | second | third | fourth) {
            case 0:
                span->type = kConvSpanNone;
                break;
            case 1:
                span->type = kConvSpan00To25;
                break;
            case 2:
                span->type = kConvSpan25To50;
                break;
            case 3:
                span->type = kConvSpan00To50;
                break;
            case 4:
                span->type = kConvSpan50To75;
                break;
            case 5:
                span->type = kConvSpan00To25;
                break;
            case 6:
                span->type = kConvSpan25To75;
                break;
            case 7:
                span->type = kConvSpan00To75;
                break;
            case 8:
                span->type = kConvSpan75To100;
                break;
            case 9:
                span->type = kConvSpan00To25;
                break;
            case 10:
                span->type = kConvSpan25To50;
                break;
            case 11:
                span->type = kConvSpan00To50;
                break;
            case 12:
                span->type = kConvSpan50To100;
                break;
            case 13:
                span->type = kConvSpan50To100;
                break;
            case 14:
                span->type = kConvSpan25To100;
                break;
            case 15:
                span->type = kConvSpan00To100;
                break;
            }
            g_secondarySlotPathSpanEntries[slot].domain = kConvDomainCrossAxis;
            g_secondarySlotPathSpanEntries[slot].slot = slot;
            if (g_secondarySlotPathSpanEntries[slot].type == kConvSpanNone) {
                for (entry = 0; entry < kConvCandidateCount; ++entry) {
                    if ((int8_t)candidates[entry].domain == kConvDomainCrossAxis && (int8_t)candidates[entry].index == slot)
                        candidates[entry].enabled = 0;
                }
            }
        }
    }
}

int8_t IsNearSimSetObject(const Vector3 *point) {
    const MobjEntry *entry;
    int8_t found = 0;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
        float radius;
        Vector3 local;
        ApplyEntityTransformWithInverse(entry->ctx->obj, point, &local);
        if (entry->ctx->steeringHalfDepth < entry->ctx->steeringHalfWidth)
            radius = entry->ctx->steeringHalfWidth;
        else
            radius = entry->ctx->steeringHalfDepth;
        local.y = 0.0f;
        if (njScalor(&local) <= radius) {
            found = 1;
            break;
        }
    }
    if (found == 1)
        return 1;
    return 0;
}

int8_t IsVectorWithinAngleThreshold(const Vector3 *point, float radius) {
    Vector3 local;
    CollisionQuery query;
    uint8_t mask[0x20];
    uint8_t temporary[0x20];
    CopyAndClearCollisionMaskBit(temporary, MAPCTRL_GetCollisionMask(), 8);
    CopyAndClearCollisionMaskBit(mask, temporary, 9);
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(g_Conv.cachedRyo));
    CHAR_WorldToLocalPoint(g_Conv.cachedRyo, point, &local);
    query.mode = CQ_Circle;
    query.shape.circle.radius = radius;
    query.shape.circle.center.x = local.x;
    query.shape.circle.center.y = local.z;
    if (!ExecuteMathFnWrapper((const CollisionLineQuery *)&query, mask))
        return 0;
    return 1;
}

int8_t IsNearSimSetObjectOrMapCircle(const Vector3 *point) {
    if (IsNearSimSetObject(point) || IsVectorWithinAngleThreshold(point, 0.25f))
        return 1;
    return 0;
}

int32_t CONV_IsConversationActive() {
    return g_Conv.conversationActive;
}

void convUpdateCharaSeqVisibility() {
    int32_t index;
    if (!g_Conv.participantCount)
        return;
    for (index = 0; index < ((int8_t)(g_Conv.participantCount)); ++index) {
        Character *const character = g_Conv.participantEntities[index];
        if (!cewpGetFlag(character))
            continue;
        if (ScenarioCharacterId(character) == SHEN_NAME4('A', 'K', 'I', 'R')) {
            character->renderOpacity = 1.0f;
            continue;
        }
        if (!(&(g_Conv.participantRestore)[0])[index].hadCpamBit0 || !character)
            continue;
        CPAM_SetEnabled(character, 1);
    }
    g_Conv.participantCount = 0;
}

int32_t GetEntityMac2Class(Character *character) {
    Vector3 position;
    Vector3 world;
    CollisionPointQueryOutputs outputs;
    uint32_t values[4];
    CHAR_GetPosition(character, &world);
    CHAR_WorldToLocalPoint(character, &world, &position);
    outputs.value4 = &values[0];
    outputs.value8 = &values[1];
    outputs.valueC = &values[2];
    outputs.value10 = &values[3];
    if (CheckIsPointIntersectWith(&position, &outputs, SHEN_NAME_VALUE(CONVERSATION_CAMERA_REGION)))
        return *((int32_t *)(&values[0]));
    return -1;
}

int8_t convGetCueEndReached() {
    return g_Conv.cueEndReached;
}

void convInitStates(int32_t state, Character *participantA, Character *participantB, float mirrorSign, float durationFrames30Hz) {
    volatile uint32_t *timer;
    g_Conv.activeCueDurationFrames30Hz = 0;
    g_Conv.activeCueBlendFrame = 0;
    g_Conv.activeCuePathAlpha = 0.0f;
    g_Conv.anchorDistanceXZ = 0.0f;
    g_Conv.anchorBSmoothingProgressFrames = 0;
    g_Conv.anchorBSmoothingStartFrame = 0;
    g_Conv.anchorBSmoothingActive = 0;
    g_Conv.anchorASmoothingProgressFrames = 0;
    g_Conv.anchorASmoothingStartFrame = 0;
    g_Conv.anchorASmoothingActive = 0;
    g_Conv.doorInteractionTransitionArmed = 1;
    g_Conv.conversationFrameCounter = 0;
    g_Conv.conversationDeltaFrameCounter = 0;
    g_Conv.transitionEaseYaw = 0.0f;
    g_Conv.elapsedCueFrames30Hz = 0.0f;
    g_Conv.mirrorSecondaryEnabled = 1;
    g_Conv.inversionBaseCueIndex = 0;
    g_Conv.totalConversationDurationFrames30Hz = 0;
    g_Conv.transitionStepCounter = 0;
    g_Conv.initialSideSelectionFlag = 1;
    g_Conv.invertedCueSetup = 0;
    g_Conv.dynamicInteractionCameraActive = 1;
    g_Conv.singleParticipantFallbackActive = 0;
    g_Conv.cachedRyo = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    g_Conv.activeCueIndex = 0;
    g_Conv.scriptedCameraSlotOverride = state;
    g_Conv.conversationCueCount = 1;
    g_Conv.participantCount = 2;
    g_Conv.conversationCues[0] = &g_tmpConversationCue;
    g_Conv.conversationCues[0]->durationSeconds = durationFrames30Hz / 30.0f;
    g_Conv.conversationCues[0]->actor0 = participantA;
    g_Conv.conversationCues[0]->actor1 = participantB;
    g_Conv.conversationCues[0]->flags = 0;
    g_Conv.participantEntities[0] = participantA;
    g_Conv.participantEntities[1] = participantB;
    if (mirrorSign == 0.0f)
        g_Conv.mirrorSign = ChooseConversationSideSignByCollision();
    else
        g_Conv.mirrorSign = (int8_t)(int32_t)mirrorSign;
    SetNewAuthorGameState(7);
    g_Conv.activeCueDurationFrames30Hz = ((int16_t)(((int32_t)(durationFrames30Hz))));
    timer = ((volatile uint32_t *)(kTimerCounterRegister));
    g_conversationCueStartTicks = *timer;
    CAME_SetConversationInactive(0);
    CAME_SetOverrideActive(1);
    CAME_GetEyePosition(&g_Conv.transitionStartEye);
    CAME_GetTargetPosition(&g_Conv.transitionStartTarget);
    g_Conv.transitionStartFovAngle16 = CAME_GetFieldOfView();
}

#endif
