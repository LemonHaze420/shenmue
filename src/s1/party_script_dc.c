#include "shenmue_dc.h"
#include "s1/party_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_keyframes_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <string.h>

void Script_ptmvControlTrailFollow(ScenarioContext *context, void *parameters) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(parameters))[1]);
    PartyWork *const work = ((PartyWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_PTMV))));
    PartyMotionWork *const motion = MOTN_getMOTM(character);
    if (*((const uint32_t *)(parameters)) == 0xffffffffU) {
        if (work->active == 1) {
            motion->motionFlags |= work->savedMotionFlags;
            motion->blendMode = work->savedBlendMode;
            motion->blendFrameCount = work->savedBlendFrames;
            motion->playbackRate = work->savedPlaybackRate;
            motion->interpolationAmount = work->savedInterpolationAmount;
            MOTM_SetActive(character, work->savedMotionEnabled);
            MOTI_SetPendingAnimation(motion, 236);
            SetPlayerSimpleStat(1, GetPlayerSimpleStat(1) & ~1U);
            work->active = 0;
        }
        return;
    }
    work->savedMotionFlags = motion->motionFlags & (0x40U | 0x100U);
    work->savedBlendMode = motion->blendMode;
    work->savedBlendFrames = motion->blendFrameCount;
    work->savedPlaybackRate = motion->playbackRate;
    work->savedInterpolationAmount = motion->interpolationAmount;
    work->savedMotionEnabled = MOTM_IsActive(character);
    motion->blendMode = 1;
    motion->blendFrameCount = 5;
    motion->motionFlags |= 0x40U;
    motion->playbackRate = 1.0f;
    MOTM_SetActive(character, 0);
    motion->interpolationAmount = 0.0f;
    work->source = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(parameters)));
    work->owner = character;
    work->mode = ((uint8_t)(((const uint32_t *)(parameters))[2]));
    work->animationId = MOTI_GetCurrentAnimationId(motion);
    work->moveState = 0;
    work->currentStep = 0.0f;
    work->runLatch = 0;
    if (work->needsPathInitialization) {
        Vector3 root;
        PTMV_ResetTrail(work);
        work->followSpeedScale = 1.0f;
        PTMV_UpdateCameraSpacing(work);
        work->lateralOffset = g_partyLateralOffset;
        work->forwardOffset = 0.0f;

        MOTN_ReadRootPositionAtStart(735, 0, &root);
        work->walkStep = -root.z;
        MOTN_ReadRootPositionAtStart(724, 0, &root);
        work->runStep = -root.z;
        work->needsPathInitialization = 0;
    } else {
        PTMV_SelectReachableTrail(character, work, 0);
    }
    work->followerYaw = CHAR_GetLocalYaw(character);
    SetPlayerSimpleStat(1, GetPlayerSimpleStat(1) | 1U);
    work->active = 1;
#if SHENMUE_IS_S1
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_PTMV), 1);
#else
    CHAR_SetComponentActive(character, COMPONENT_PTMV, 1);
#endif
}

void Script_ptmvSetFollowTuning(ScenarioContext *context, void *parameters) {
    const float *value;
    const uint32_t *const words = ((const uint32_t *)(parameters));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    PartyWork *const work = ((PartyWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_PTMV))));
    value = ((const float *)(&words[2]));
    switch (words[1]) {
    case 0:
        work->followSpeedScale = 1.0f > *value ? *value : 1.0f;
        if (work->followSpeedScale != 1.0f) {
            work->walkDistance = 1.5f;
            work->runDistance = 3.5f;
            work->lateralOffset = -0.39999998f;
            work->forwardOffset = 0.0f;
        }
        break;
    case 1:
        work->lateralOffset = *value;
        break;
    case 2:
        work->walkDistance = *value;
        work->runDistance = ((const float *)(words))[3];
        break;
    }
}

#endif
