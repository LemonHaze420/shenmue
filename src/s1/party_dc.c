#include "shenmue_dc.h"
#include "s1/party_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_manager_dc.h"
#include <mathf.h>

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

void PTMV_Callback(Character *character, void *data) {
    PartyWork *const work = ((PartyWork *)(data));
    if (!work->needsPathInitialization)
        PTMV_UpdateSourceTrail(work, work->lateralOffset, work->forwardOffset);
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
    PTMV_UpdateOpacity(character, work);
}

#endif
