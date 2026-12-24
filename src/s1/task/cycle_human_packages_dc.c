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

HumansEntry *HumansIndexTable = nullptr;
PackOwner *HUMANS_AFS_Ptr = nullptr;
uint32_t g_scriptHumanCharacterId = 0;
CyclePackName g_cyclePackName = {SHEN_ZERO, {'.', 'b', 'i', 'n', '\0'}};

void ReleaseCycleFace(MobjCycle *cycle) {
#if SHENMUE_IS_S1
    Character *const character = cycle->obj;
#else
    Character *const character = cycle->object;
#endif
    FaceWork *face;
    if (!character || !MOTM_HasComponent(character))
        return;
    if ((face = FACE_GetWork(character)) != nullptr) {
        FACE_SetExpressionState(face, 0, 0, 0);
        FACE_ReleaseCacheReference(face, 0, ((int8_t)(face->cacheIndex)));
    }
}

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
        CLMD_Flag(character);
        OSAG_Allocate(character);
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

#if SHENMUE_IS_S1

PackSlot *ParseForScript_InternalForHuman(uint32_t identifier) {
    MobjEntry **const sources[] = {&g_SimSetHead, &g_PromoteList, &g_MidQueue};
    int32_t index;
    for (index = 0; index < 3; ++index) {
        MobjEntry **source = sources[index];
        MobjEntry *entry;
        for (entry = *source; entry; entry = entry->nextDormantProgram) {
            MobjEntry *next;
            MobjCycle *const cycle = entry->ctx;
            if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) != identifier)
                continue;
            cycle->currentOpcode = CycleOpcode_RemoveCharacter;
            next = entry->nextDormantProgram;
            MoveQueueEntry(entry, &(next), source, &(g_RunningPrograms));
            CHAR_SetMotionFlags(cycle->obj, 0, 1);
            ResumeCycleFace(cycle);
            return cycle->filename;
        }
    }
    ParseForScript(identifier, 1);
    return nullptr;
}

#endif

PackSlot *SetCyclePtrByCharaID(uint32_t identifier) {
#if SHENMUE_IS_S1
    uint32_t index;
    const MobjCycle *cycle;
    PackSlot *slot;
    if (HUMANS_AFS_Ptr && !g_loadingActive && !PACK_HasValidPack()) {
        cycle = FindCycleByIdentifier(identifier);
        if (cycle)
            index = cycle->humansIdx;
        else
            index = GetHumanIndex(identifier);
        index += index;
        slot = PACK_LoadHumanByIndex(HUMANS_AFS_Ptr, index, index + 1U);
        if (slot) {
            g_loadingActive = 1;
            g_scriptHumanCharacterId = identifier;
        }
        return slot;
    }
    return nullptr;
#else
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
#endif
}

int32_t GetNextTaskPointer(PackSlot *slot) {
#if SHENMUE_IS_S1
    const int32_t ready = PACK_IsValidSlot(slot);
#else
    const int32_t ready = PACK_IsReady(slot);
#endif
    if (ready) {
        MobjEntry *entry;
        g_loadingActive = 0;
        for (entry = g_RunningPrograms; entry; entry = entry->nextDormantProgram) {
#if SHENMUE_IS_S1
            uint32_t name;
#endif
#if SHENMUE_IS_S1
            uint32_t characterName;
#endif
            const MapControlData *control;
#if SHENMUE_IS_S1
            MobjCycle *const cycle = entry->ctx;
            name = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
#else
            MobjCycle *const cycle = entry->cycle;
            const uint32_t name = cycle->moveConfig->identifier;
#endif
            if (name != g_scriptHumanCharacterId)
                continue;
#if SHENMUE_IS_S1
            cycle->filename = slot;
            cycle->loadedBinHandle = LoadFileIntoHeapMem(slot, MakePackName(SHEN_NAME_VALUE(cycle->moveConfig->obj_id)), SHEN_NAME_VALUE(CYCLE_BINARY));
            characterName = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
#else
            cycle->pack = slot;
            cycle->loadedBinHandle = PACK_FindChunk(slot, MakePackName(cycle->moveConfig->identifier), PACK_BIN);
            MakePackName(cycle->moveConfig->identifier);
#endif
            control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
#if SHENMUE_IS_S1
            cycle->obj = CHID_Find(control->scenarioTask, characterName);
            cycle->mot = MOTN_getMOTM(cycle->obj);
#else
            cycle->object = CHID_Find(control->scenarioTask, cycle->moveConfig->identifier);
            cycle->motion = MOTN_getMOTM(cycle->object);
#endif
            InitializeCycleFace(cycle);
            break;
        }
    }
    return ready;
}

void ReleaseHumanPack(PackSlot *slot) {
    MobjEntry *entry;
    for (entry = g_RunningPrograms; entry; entry = entry->nextDormantProgram) {
#if SHENMUE_IS_S1
        MobjCycle *const cycle = entry->ctx;
        if (cycle->filename == slot) {
            ReleaseCycleModel(cycle);
            cycle->obj = nullptr;
            cycle->mot = nullptr;
#else
        MobjCycle *const cycle = entry->cycle;
        if (cycle->pack == slot) {
            ReleaseCycleModel(cycle);
            cycle->object = nullptr;
            cycle->motion = nullptr;
#endif
            return;
        }
    }
#if SHENMUE_IS_S1
    PACK_LoadFile(slot);
#else
    PACK_FreeSlot(slot);
#endif
}

#endif
