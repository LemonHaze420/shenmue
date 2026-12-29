#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/face_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/pack_retail_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/cloth_model_dc.h"
#include "s1/osage_dc.h"
#include <string.h>
#else
#include "s1/task/pack_base_dc.h"
#include "s1/motion_dc.h"
#endif

HumansEntry *HumansIndexTable;
PackOwner *HUMANS_AFS_Ptr;
uint32_t g_scriptHumanCharacterId;
CyclePackName g_cyclePackName = {SHEN_ZERO, {'.', 'b', 'i', 'n', '\0'}};

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/task/cycle_release_face_dc.inc"
#endif

void ReleaseCycleModel(MobjCycle *cycle) {
#if SHENMUE_IS_S1
    if (cycle->filename) {
        if (cycle->environmentSoundBanks[0] >= 0) {
            ReleaseEnvironmentAicaBank(cycle->environmentSoundBanks[0]);
            cycle->environmentSoundBanks[0] = -1;
        }
        if (cycle->environmentSoundBanks[1] >= 0) {
            ReleaseEnvironmentAicaBank(cycle->environmentSoundBanks[1]);
            cycle->environmentSoundBanks[1] = -1;
        }
        RestoreCycleGroundTransform(cycle, 0);
#else
    if (cycle->pack) {
#endif
        ReleaseCycleFace(cycle);
#if SHENMUE_IS_S1
        PACK_LoadFile(cycle->filename);
        cycle->filename = nullptr;
#else
        PACK_FreeSlot(cycle->pack);
        cycle->pack = nullptr;
#endif
    }
#if SHENMUE_IS_S1
    cycle->obj = nullptr;
    cycle->mot = nullptr;
#else
    cycle->object = nullptr;
    cycle->motion = nullptr;
#endif
    cycle->loadedBinHandle = nullptr;
#if SHENMUE_IS_S1
    cycle->modelState = 0;
#endif
}

#if SHENMUE_IS_S1
#include "s1/task/cycle_human_packages_dc.h"
void ApplyOutsideRadiusFallbackNullsub(void);

#endif
#if SHENMUE_IS_S1

uint32_t ReplayCycleCommand(MobjCycle *cycle, int32_t time, int32_t *commandState) {

    uint32_t keepParsing;
    uint32_t *command = (uint32_t *)cycle->cycleCommandPtr;
    const int32_t opcode = (int32_t)*command;
    if (!opcode || opcode >= 62) {
        cycle->currentOpcode = CycleOpcode_RemoveCharacter;
        return 0;
    } else {
        cycle->currentOpcode = ((CycleOpcode)(opcode));
        keepParsing = 1;
        if (!ReplayMnrBCommand(cycle, time, &command, &keepParsing)) {
            switch (opcode) {
            case CycleOpcode_InitTimedPath:
                keepParsing = RestoreTimedPath(cycle, command, time, commandState);
                SHEN_ATTR(fallthrough);
            case CycleOpcode_InitTimedPathIfAreaMatches:
                command += 4;
                break;
            case CycleOpcode_WalkPath3D:
            case CycleOpcode_WalkPath3DIfAreaMatches:
                command += 3;
                break;
            case CycleOpcode_SetActiveAnimAndMotionVariant:
                ApplyActiveAnimAndMotionVariant(cycle, (uint16_t)((const struct ReplayCommand *)command)->first, 0);
#if !defined(SHENMUE_S1_SHC)
                SHEN_ATTR(fallthrough);
            case CycleOpcode_WaitSecondsIfAreaMatches:
#endif
                command += 2;
                break;
            case CycleOpcode_SetPositionAndHeading: {
                const uint32_t *record = command;
                Vector3 *pos = &cycle->pos;
                pos->x = ((const float *)record)[1];
                pos->y = ((const float *)record)[2];
                pos->z = ((const float *)record)[3];
                cycle->desiredPathYaw = ((int16_t)(record[4]));
                command += 5;
            }
                break;
            case CycleOpcode_ScheduleBoundary:
                command += 2;
                keepParsing = 0;
                break;
            case CycleOpcode_WaitSeconds:
#if defined(SHENMUE_S1_SHC)
                *commandState += ((const struct ReplayCommand *)command)->first;
#else
                *commandState = ((int32_t)(((uint32_t)(*commandState)) + command[1]));
#endif
                command += 2;
                if (*commandState > time)
                    keepParsing = 0;
                break;
#if defined(SHENMUE_S1_SHC)
            case CycleOpcode_WaitSecondsIfAreaMatches:
                command += 2;
                break;
#endif
            case CycleOpcode_RideVehiclePath2D:
                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                command += 6;
                break;
            case CycleOpcode_DriveForkliftPath2D:
                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                command += 7;
                break;
            case CycleOpcode_SetAreaTag: {
                const struct ReplayCommand *record = (const struct ReplayCommand *)command;
                if (SHEN_NAME_VALUE(cycle->areaID) != record->first) {
                    SHEN_NAME_VALUE(cycle->areaID) = record->first;
                    cycle->pos.x = 10000.0f;
                    cycle->pos.y = 10000.0f;
                    cycle->pos.z = 10000.0f;
                }
                command += 2;
                break;
            }
            case CycleOpcode_SetActionMode:
                cycle->modeValue = ((const struct ReplayCommand *)command)->first;
                command += 2;
                break;
            case CycleOpcode_SetCollisionSection:
                cycle->proximityGroup = (uint8_t)((const struct ReplayCommand *)command)->first;
                command += 2;
                break;
            case CycleOpcode_BeginTalkMoveToTaggedPosition:
                command += 6;
                break;
            case CycleOpcode_WaitForTaggedCycleInRadius:
            case CycleOpcode_WaitForTaggedTalkMoveInRadius:
                command += 3;
                break;
            case CycleOpcode_SetTalkStatus:
                cycle->scriptContextValue = (int32_t)((const struct ReplayCommand *)command)->first;
                command += 2;
                break;
            case CycleOpcode_BeginObjectInteraction:
                QueueObjectInteraction_MobjCycle(cycle, command);
                command += 12;
                break;
            case CycleOpcode_EndObjectInteraction:
                RemoveObjectInteraction(cycle, ((const struct ReplayCommand *)command)->first);
                command += 2;
                break;
            case CycleOpcode_Transform:
                TransformObjectInteraction(cycle, command);
                command += 3;
                break;
            case CycleOpcode_WaitHold:
                keepParsing = 0;
                ++command;
                break;
            case CycleOpcode_RemoveCharacter:
            case CycleOpcode_RequestNearestDoorTransition:
            case CycleOpcode_WaitTurnAnimation:
            case CycleOpcode_WaitOutsideRadius:
            case CycleOpcode_FalseReturnMarker:
                ++command;
                break;
            case CycleOpcode_PayloadYield:
                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                command += 5;
                break;
            case CycleOpcode_StartLinkedCycle:
                if (IsCurrentTimetableRow(command, time, *commandState)) {
                    if (InitializeMoveObjContext_MobjCycle_int32_t(cycle, command, 1))
                        keepParsing = 0;
                } else if (InitializeMoveObjContext_MobjCycle_int32_t(cycle, command, 1)) {
#if defined(SHENMUE_S1_SHC)
                    EndMoveObjForHistory_MobjCycle_uint32_t(cycle, command, time);
#else
                    EndMoveObjForHistory_MobjCycle_uint32_t(cycle, command);
#endif
                }
                command += ((const struct ReplayCommand *)command)->fourth;
                break;
            case CycleOpcode_PlayRootedAnim:
                if (cycle->motnSteeringActive == 1)
                    FreeIfDoorOpeningAnim_MobjCycle(cycle);
                ApplySecondaryMotionCommand(cycle, command);
                command += 6;
                break;
            case CycleOpcode_SetAuxiliaryAnim:
                ApplyAuxiliaryMotionCommand(cycle, command);
                command += 4;
                break;
            case CycleOpcode_SetAnimationState:
                ApplyAnimationStateCommand(cycle, command);
                command += 4;
                break;
            case CycleOpcode_FollowStairPath2D:
                command += 5;
                break;
            case CycleOpcode_DriveVehiclePath2D:
                command += 5;
                break;
            case CycleOpcode_ArmOutsideRadiusFallback:
                ApplyOutsideRadiusFallbackNullsub();
                command += 9;
                break;
            case CycleOpcode_SavePointerMarker:
                ++command;
                cycle->branchResumeCommandPtr = ((char *)(command));
                break;
            case CycleOpcode_SetVehicleActiveState:
                BeginVehicleActiveState(cycle, command, 1);
                command += 7;
                break;
            case CycleOpcode_SetShopShutterState:
                DispatchCycleShutterCommand(cycle, command, *commandState);
                command += 9;
                break;
            case CycleOpcode_GetOtherChara:
                cycle->humansIdx = GetHumanIndex(((const struct ReplayCommand *)command)->first);
                command += 2;
                break;
            case CycleOpcode_CreateCharacter:
                InitializeCycleCharacter(cycle, command);
                command += 5;
                break;
            case CycleOpcode_SetPositionAndHeadingImmediate:
                cycle->pos.x = ((const float *)command)[1];
                cycle->pos.y = ((const float *)command)[2];
                cycle->pos.z = ((const float *)command)[3];
                cycle->desiredPathYaw = (int16_t)((const struct ReplayCommand *)command)->fourth;
                command += 5;
                cycle->currentOpcode = CycleOpcode_AdvanceScript;
                break;
            case CycleOpcode_SetForcedMotionToken:
                cycle->forcedMotionToken = ((const struct ReplayCommand *)command)->first;
                command += 2;
                break;
            case CycleOpcode_SetSteeringProfile:
                if (((const struct ReplayCommand *)command)->first)
                    cycle->steeringProfile = 1;
                else
                    cycle->steeringProfile = 0;
                RecomputeSteeringExtents(cycle);
                command += 2;
                break;
            case CycleOpcode_Reserved3A:
            case CycleOpcode_Reserved3B:
                ++command;
                break;
            default:
                RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
                break;
            }
        }
        cycle->cycleCommandPtr = ((char *)(command));
    }
    return keepParsing;
}

#endif
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/task/cycle_release_face_dc.inc"
#endif

int32_t GetHumanIndex(uint32_t identifier) {
#if SHENMUE_IS_S1
    int32_t index;
    const uint32_t *entry = ((const uint32_t *)(HumansIndexTable));
    const int32_t count = ((int32_t)(*entry++));
    for (index = 0; index < count; ++index) {
        if (identifier == *entry++)
            return index;
    }
#else
    int32_t index;
    for (index = 0; index < HumansIndexTable->count; ++index) {
        if (SHEN_NAME_VALUE(HumansIndexTable->identifiers[index]) == identifier)
            return index;
    }
    RecordDebugIdentifier(identifier);
#endif
    return 0;
}

const char *MakePackName(uint32_t identifier) {
    SHEN_NAME_VALUE(g_cyclePackName.identifier) = identifier;
    return ((const char *)(&g_cyclePackName));
}

void InitializeCycleFace(MobjCycle *cycle)
#if SHENMUE_IS_S1
{
    Character *character;
    character = cycle->obj;
    cycle->face = (FaceWork *)0x0;
    if ((character != (Character *)0x0) && MOTM_HasComponent(character)) {
        if ((cycle->face = FACE_GetWork(character)) != (FaceWork *)0x0) {
            PACK_SetCacheEnabled(1);
            facemot(cycle->face);
            FACE_SetExpressionState(cycle->face,1,0,2);
            PACK_SetCacheEnabled(0);
            FACE_SetBlinkState(&(cycle->face->u).blink,'\0',10,'\x01');
            return;
        }
    }
}
#else
{
    Character *const character = cycle->object;
    FaceWork *face;
    if (!character || !MOTM_HasComponent(character))
        return;
    face = FACE_GetWork(character);
    if (!face)
        return;
    PACK_SetCacheEnabled(1);
    facemot(face);
    FACE_SetExpressionState(face, 1, 0, 2);
    PACK_SetCacheEnabled(0);
    FACE_SetBlinkState(&face->u.blink, 0, 10, 1);
}
#endif

#if SHENMUE_IS_S1

void ApplyCycleCharacterModel(MobjCycle *cycle) {
    int32_t previousPose;
    Character *const character = cycle->obj;
    if (!character || !strcmp(cycle->create_chara_name, ""))
        return;
    previousPose = IMGM_GetBasePoseId(character);
    IMGM_Create(character, ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->modelLoaderTask, cycle->create_chara_name, 0);
    if (MOTM_HasComponent(character)) {
        if (IMGM_GetBasePoseId(character) != previousPose)
            MOTM_Reinitialize(character);
#if defined(SHENMUE_S1_SHC)
        CLMD_RequestRebind(character);
        OSAG_Refresh(character);
#else
        CLMD_Flag(character);
        OSAG_Allocate(character);
#endif
    }
}

void InitializeCycleCharacter(MobjCycle *cycle, const uint32_t *command) {
    if (strlen(((const char *)(command + 1))) < 12) {
        strcpy(cycle->create_chara_name, ((const char *)(command + 1)));
        if (cycle->filename)
            ApplyCycleCharacterModel(cycle);
        if (!command[4])
            strcpy(cycle->create_chara_name, "");
    }
}

void ResumeCycleFace(MobjCycle *cycle) {
    if (cycle->face)
        FACE_SetExpressionState(cycle->face, 1, 0, 2);
}

void SuspendCycleFace(MobjCycle *cycle) {
    if (cycle->face)
        FACE_SetExpressionState(cycle->face, 0, 0, 0);
}
#endif

#if SHENMUE_IS_DEMO
PackSlot *SetCyclePtrByCharaID(uint32_t identifier) {
    PackSlot *slot;
    if (!HUMANS_AFS_Ptr || g_loadingActive || PACK_HasValidPack())
        return nullptr;
    {
        const uint32_t index = ((uint32_t)(GetHumanIndex(identifier))) * 2U;
        slot = PACK_LoadHumanByIndex(HUMANS_AFS_Ptr, index, index + 1U);
        if (slot) {
            g_loadingActive = 1;
            g_scriptHumanCharacterId = identifier;
        }
        return slot;
    }
}

int32_t GetNextTaskPointer(PackSlot *slot) {
    const int32_t ready = PACK_IsReady(slot);
    if (ready) {
        MobjEntry *entry;
        g_loadingActive = 0;
        for (entry = g_RunningPrograms; entry; entry = entry->nextDormantProgram) {
            const MapControlData *control;
            MobjCycle *const cycle = entry->cycle;
            const uint32_t name = cycle->moveConfig->identifier;
            if (name != g_scriptHumanCharacterId)
                continue;
            cycle->pack = slot;
            cycle->loadedBinHandle = PACK_FindChunk(slot, MakePackName(cycle->moveConfig->identifier), PACK_BIN);
            MakePackName(cycle->moveConfig->identifier);
            control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            cycle->object = CHID_Find(control->scenarioTask, cycle->moveConfig->identifier);
            cycle->motion = MOTN_getMOTM(cycle->object);
            InitializeCycleFace(cycle);
            break;
        }
    }
    return ready;
}

void ReleaseHumanPack(PackSlot *slot) {
    MobjEntry *entry;
    for (entry = g_RunningPrograms; entry; entry = entry->nextDormantProgram) {
        MobjCycle *const cycle = entry->cycle;
        if (cycle->pack == slot) {
            ReleaseCycleModel(cycle);
            cycle->object = nullptr;
            cycle->motion = nullptr;
            return;
        }
    }
    PACK_FreeSlot(slot);
}
#endif

#endif
