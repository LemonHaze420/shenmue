#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <mathf.h>

void MOTI_NormalizeHeadLookCommand(MotionInformationWork *motion) {
    const int16_t command = ((int16_t)(motion->headLookAngleCommand));
    int32_t kind;
    int16_t normalized;
    if (!(command & 0x8000)) {
        if (command >= 0x500 && command < 0x900)
            normalized = (int16_t)0x8068;
        else if (command >= 0x900)
            normalized = (int16_t)0x8066;
        else
            normalized = (int16_t)0x806a;
    } else {
        kind = command & 0x7fff;
#if MATCHING
        (void)&kind;
#endif
        if (kind < 101 || kind > 106) {
            const int32_t folded = ((int16_t)(command & 0x7fff));
            if (folded <= 4)
                normalized = (int16_t)0x8066;
            else if (folded <= 10)
                normalized = (int16_t)0x8068;
            else
                normalized = (int16_t)0x806a;
        } else {
            normalized = command;
            if ((command & 0x7fff) == 100)
                normalized = (int16_t)0x8068;
        }
    }
    if (motion->motionControlLock)
        normalized = (int16_t)0x8066;
    motion->headLookAngleCommand = normalized;
}

void MOTI_ResetHeadLookTransition(MotionInformationWork *motion) {
    motion->motionFlags |= 0x4000U;
    motion->rootAngleFlags &= ~0x40U;
    motion->headLookAngleBase = motion->headLookCurrentYaw;
    motion->lookAtMode = motion->lookAtState;
    motion->currentTurnAngle = ((int16_t)(motion->lookAtFlags));
    motion->u.headLookBlendState[0] = 0;
    motion->u1.headLookHoldState[0] = 0;
    motion->turnCurveState[1] = 0;
    motion->headLookPreviousTimer = 0;
    motion->lookAtModeBackup = 0;
    motion->turnCurveState[0] = 0;
    motion->u.headLookBlendState[1] = 0;
    motion->u1.headLookHoldState[1] = 0;
    motion->turnCurveState[2] = 0;
    motion->rootAngleFlags &= ~0x200U;
    motion->rootAngleFlags &= ~0x400U;
    motion->rootAngleFlags &= ~0x8000U;
    motion->rootAngleFlags &= ~0x40000U;
    motion->rootAngleFlags &= ~0x80000U;
    motion->rootAngleFlags &= ~0x100000U;
    motion->rootAngleFlags &= ~1U;
    motion->rootAngleFlags &= ~2U;
    motion->rootAngleFlags &= ~0x2000U;
}

void MOTI_SetHeadLookMode(MotionInformationWork *motion, int32_t mode) {
    if (mode == 1) {
        motion->motionFlags = (motion->motionFlags | 0x400000U) & ~0x800000U;
        motion->rootAngleFlags &= ~0x20000U;
    } else if (mode == 2) {
        motion->motionFlags |= 0xc00000U;
        motion->rootAngleFlags &= ~0x20000U;
    } else if (mode == 3) {
        motion->motionFlags |= 0xc00000U;
        motion->rootAngleFlags |= 0x20000U;
    } else {
        motion->motionFlags &= ~0xc00000U;
        motion->rootAngleFlags &= ~0x20000U;
    }
}

void LKPT_Callback(Character *character, void *payload) {
    MotionInformationWork *motion;
    LookPointWork *const work = ((LookPointWork *)(payload));
    if (!work->active)
        return;
    motion = MOTN_getMOTM(character);
    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    if (!(motion->motionFlags & 0x4000U)) {
        work->active = 0;
        return;
    }
    MOTM_SetWorldTarget(character, 6, &work->target);
    motion->motionFlags &= ~0x08000000U;
}

void SetCharaLookAtPosition(Character *character, int32_t angle, const Vector3 *target, int32_t mode) {
    LookPointWork *work;
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    if (!motion) {
        SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    } else {
    if (motion->motionControlLock == 1)
        return;
    motion->motionFlags &= ~0x08000000U;
    work = ((LookPointWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LKPT))));
    if (!work) {
        work = ((LookPointWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_LKPT), sizeof(LookPointWork), LKPT_Callback)));
        work->active = 0;
    }
    work->moveRequestLook = 0;
    if (!work->active)
        motion->headLookTimer = 0;
    if (angle >= 0 || (!(motion->rootAngleFlags & 0x40U) && work->active == 1)) {
        int32_t magnitude;
        if (target) {
            work->target.x = target->x;
            work->target.y = target->y;
            work->target.z = target->z;
        } else {
            work->target.x = motion->rootOffsetPosition.x;
            work->target.y = motion->rootOffsetPosition.y;
            work->target.z = motion->rootOffsetPosition.z;
        }
        MOTI_ResetHeadLookTransition(motion);
        MOTM_SetWorldTarget(character, 6, &work->target);
        if (angle >= 0) {
            if (angle >= 0x10000)
                motion->headLookAngleCommand = ((uint16_t)(angle));
            else
                motion->headLookAngleCommand = ((uint16_t)(kHeadLookCommands[angle]));
            MOTI_NormalizeHeadLookCommand(motion);
            work->active = 1;
            motion->rootAngleFlags |= 0x200000U;
            MOTI_SetHeadLookMode(motion, mode);
        } else {
            magnitude = ((int32_t)(SHEN_FABS(((float)(angle)))));
            if (angle == -1)
                magnitude = 12;
            if (magnitude >= 0x10000)
                motion->headLookAngleCommand = ((uint16_t)(magnitude));
            else
                motion->headLookAngleCommand = ((uint16_t)(kHeadLookCommands[magnitude]));
            MOTI_NormalizeHeadLookCommand(motion);
            work->active = 0;
            motion->headLookTimer = 0;
            motion->rootAngleFlags |= 0x40U;
        }
    }
    }
}

void SetLookPointDetails(Character *character, int32_t angle, const Vector3 *target, int32_t mode) {
    LookPointWork *work;
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    if (motion->motionControlLock == 1)
        return;
    work = ((LookPointWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LKPT))));
    if (!work || !work->active || (motion->rootAngleFlags & 0x40U)) {
        SetCharaLookAtPosition(character, angle, target, mode);
        return;
    }
    if (!target) {
        work->target = motion->rootOffsetPosition;
    } else {
        if (work->currentCommand == 0x8065)
            motion->headLookAngleCommand = work->savedCommand;
        if (motion->headLookAngleCommand != 0x8065)
            work->savedCommand = motion->headLookAngleCommand;
        work->currentCommand = motion->headLookAngleCommand;
        work->target = *target;
    }
    work->moveRequestLook = 0;
}

#endif
