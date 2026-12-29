#include "shenmue_dc.h"
#include "s1/party_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_manager_dc.h"
#include <mathf.h>

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/task/came_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/ctrl_dc.h"
#include <string.h>

#include "s1/party_animation_dc.inc"

#include "s1/party_trace_dc.inc"

#include "s1/party_follower_dc.inc"

#include "s1/party_trail_dc.inc"

#include "s1/party_camera_dc.inc"

void CPCT_SetCameraHeightFlag(void) {
    uint32_t flags = GetPlayerSimpleStat(1);
    flags |= 1U;
    SetPlayerSimpleStat(1, flags);
}

void CPCT_ClearCameraHeightFlag() {
    uint32_t flags = GetPlayerSimpleStat(1);
    flags &= ~1U;
    SetPlayerSimpleStat(1, flags);
}
#endif

void PTMV_Allocate(Character *character) {
    PartyWork *const work = ((PartyWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_PTMV), sizeof(PartyWork), PTMV_Callback)));
    work->active = 0;
    work->needsPathInitialization = 1;
#if SHENMUE_IS_S1
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_PTMV), 0);
#else
    CHAR_SetComponentActive(character, COMPONENT_PTMV, 0);
#endif
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/party_follow_script_dc.inc"
#endif

void PTMV_Callback(Character *character, void *data) {
    PartyWork *const work = ((PartyWork *)(data));
    if (!work->needsPathInitialization)
        PTMV_UpdateSourceTrail(work, work->lateralOffset, work->forwardOffset);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    if ((int8_t)work->active == 1) {
        Vector3 previous;
        PartyMotionWork *motion;
        Vector3 position;
        float distance;
        CHAR_GetPosition(character, &previous);
        PTMV_UpdateCameraSpacing(work);
        work->lateralOffset = g_partyLateralOffset;
        motion = MOTN_getMOTM(character);
        switch (work->moveState) {
        case 0: {
            float spacing;
            float margin;
            PTMV_RequestAnimation(motion, 89, work);

            CHAR_GetPosition(character, &position);
            distance = CalculatePlanarMagnitude(work->latest.source.x - position.x, work->latest.source.z - position.z);
            margin = 0.5f;
            spacing = work->followSpeedScale == 1.0f ? work->runDistance : work->walkDistance;
            if (distance > spacing + margin) {
                work->moveState = 1;
                PTMV_SelectReachableTrail(character, work, 0);
            }
            break;
        }
        case 1:
            if (PTMV_UpdateFollowerMotion(character, work, motion))
                work->moveState = 0;
            PTMV_SelectReachableTrail(character, work, 1);
            break;
        }
        CHAR_GetPosition(character, &position);
        position.x -= work->latest.offset.x;
        position.z -= work->latest.offset.z;
        distance = CalculatePlanarMagnitude(position.x, position.z);
        if (1.0f > distance) {
            float inverse = 1.0f;
            inverse /= distance;
            position.x = SHEN_FMA(inverse, position.x, work->latest.offset.x);
            position.z = SHEN_FMA(inverse, position.z, work->latest.offset.z);
            CHAR_SetWorldPosition(character, &position);
        }
        CHAR_GetPosition(character, &position);
        position.x -= previous.x;
        position.y -= previous.y;
        position.z -= previous.z;
        CHAR_SetWorldPosition(character, &previous);
        CHAR_AddAccumulatedDisplacement(character, &position);
    }
#else
    if (work->active == 1) {
        float x;
        float z;
        Vector3 displacement;
        Vector3 previous;
        PartyMotionWork *motion;
        Vector3 position;
        float distance;
        CHAR_GetPosition(character, &previous);
        PTMV_UpdateCameraSpacing(work);
        work->lateralOffset = g_partyLateralOffset;
        motion = MOTN_getMOTM(character);
        if (work->moveState == 0) {
            Vector3 position;
            float distance;
            float spacing;
            PTMV_RequestAnimation(motion, 89, work);

            CHAR_GetPosition(character, &position);
            distance = CalculatePlanarMagnitude(work->latest.source.x - position.x, work->latest.source.z - position.z);
            spacing = work->followSpeedScale == 1.0f ? work->runDistance : work->walkDistance;
            if (distance > spacing + 0.5f) {
                work->moveState = 1;
                PTMV_SelectReachableTrail(character, work, 0);
            }
        } else if (work->moveState == 1) {
            if (PTMV_UpdateFollowerMotion(character, work, motion))
                work->moveState = 0;
            PTMV_SelectReachableTrail(character, work, 1);
        }
        CHAR_GetPosition(character, &position);
        x = position.x - work->latest.offset.x;
        z = position.z - work->latest.offset.z;
        distance = CalculatePlanarMagnitude(x, z);
        if (1.0f > distance) {
            const float inverse = 1.0f / distance;
            position.x = SHEN_FMA(inverse, x, work->latest.offset.x);
            position.z = SHEN_FMA(inverse, z, work->latest.offset.z);
            CHAR_SetWorldPosition(character, &position);
        }
        CHAR_GetPosition(character, &position);
        displacement.x = position.x - previous.x;
        displacement.y = position.y - previous.y;
        displacement.z = position.z - previous.z;
        CHAR_SetWorldPosition(character, &previous);
        CHAR_AddAccumulatedDisplacement(character, &displacement);
    }
#endif
    PTMV_UpdateOpacity(character, work);
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/party_tuning_script_dc.inc"
#endif

#endif
