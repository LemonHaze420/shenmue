#include "shenmue_dc.h"
#include "s1/task/conv_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/retail_dc.h"
#include <string.h>

static int32_t conversationPairRefreshPending = 0;
static uint8_t conversationPairDistanceEnabled = 0;

void convSetComputeBetweenTwoEntities(int32_t enabled) {
    if (enabled)
        conversationPairRefreshPending = 1;
    conversationPairDistanceEnabled = ((uint8_t)(enabled));
}

ConversationCameraState g_Conv = SHEN_ZERO;
ConversationCameraCandidate g_recentConvCamSelections[4] = SHEN_ZERO;
ConversationCameraCandidate g_convCamCandidates[kConvCandidateCount] = SHEN_ZERO;
ConversationCameraPathSpan g_secondarySlotPathSpanEntries[32] = SHEN_ZERO;
ConversationCameraAnchorPair g_convActiveConversation[3] = SHEN_ZERO;
int8_t g_recentConvCamSelectionWriteCursor = 0;
int8_t g_recentConvCamSelectionReadCursor = 0;
int8_t g_recentConvCamAnchorPairWriteCursor = 0;
int8_t g_recentConvCamAnchorPairReadCursor = 0;
int8_t g_conversationCameraEnabled = 0;
uint8_t g_conversationCameraForced = 0;

void CONV_ResetCameraWork() {
    int32_t index;
    memset(&g_Conv, 0, sizeof(g_Conv));
    g_conversationCameraControlState = 0;
    {
        ConversationCameraCandidate *selection;
        for (selection = &g_recentConvCamSelections[0]; selection != &g_recentConvCamSelections[0] + sizeof(g_recentConvCamSelections) / sizeof(g_recentConvCamSelections[0]); ++selection) {
            selection->enabled = 1;
            selection->domain = 0;
            selection->index = 0;
            selection->reserved = 0;
        }
    }
    g_recentConvCamSelectionWriteCursor = 0;
    g_recentConvCamSelectionReadCursor = 0;
    for (index = 0; index < kConvPrimaryCandidateCount; ++index) {
        g_convCamCandidates[index].enabled = 1;
        g_convCamCandidates[index].domain = 0;
        g_convCamCandidates[index].index = ((uint8_t)(index));
        g_convCamCandidates[index].reserved = 48;
    }
    for (index = kConvPrimaryCandidateCount; index < kConvCandidateCount; ++index) {
        g_convCamCandidates[index].enabled = 1;
        g_convCamCandidates[index].domain = 1;
        g_convCamCandidates[index].index = ((uint8_t)(index - kConvPrimaryCandidateCount));
        g_convCamCandidates[index].reserved = 48;
    }
    for (index = 0; index < 32; ++index) {
        g_secondarySlotPathSpanEntries[index].domain = 1;
        g_secondarySlotPathSpanEntries[index].slot = ((uint8_t)(index));
        g_secondarySlotPathSpanEntries[index].type = 0;
    }
    {
        ConversationCameraAnchorPair *pair;
        for (pair = &g_convActiveConversation[0]; pair != &g_convActiveConversation[0] + sizeof(g_convActiveConversation) / sizeof(g_convActiveConversation[0]); ++pair)
        {
            (*pair).anchorB = 0;
            (*pair).anchorA = 0;
        }
    }
    g_recentConvCamAnchorPairWriteCursor = 0;
    g_recentConvCamAnchorPairReadCursor = 0;
    g_Conv.cueEndReached = 0;
    g_Conv.doorInteractionReadyFrameCount = 0;
    g_Conv.mirrorSign = 1;
    g_Conv.sideFlipSign = 1;
    g_Conv.cueStartCount = 0;
}

int32_t CONV_RestoreCharacterSimulation() {
    if (g_Conv.participantCount) {
        int32_t index;
        for (index = 0; index < g_Conv.participantCount; ++index) {
            Character *const character = g_Conv.participantEntities[index];
            if (cewpGetFlag(character)) {
                const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                if (((uint32_t)(SCEN_PromoteCharacterIndexNode(control->scenarioTask, character))) == SHEN_NAME_VALUE(CONVERSATION_PLAYER))
                    character->renderOpacity = 1.0f;
                else if (g_Conv.participantRestore[index].hadCpamBit0)
                    CPAM_SetEnabled(character, 1);
            }
        }
        g_Conv.participantCount = 0;
    }
    return 1;
}

#endif
