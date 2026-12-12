#include "shenmue_dc.h"

#include "s1/task/cycle_man_dc.h"
#include "s1/task/ctrl_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/drwp_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/player_control_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/motion_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/map_frustum_dc.h"
#include "platform/dc/ninja_dc.h"
#define CYCLE_LIST_INSERT_VALUE(name) name
#define ID_VALUE(name) name
#include "common/float_bits_dc.h"

static void MoveQueueEntry(MobjEntry *entry, MobjEntry *next, MobjEntry **source, MobjEntry **destination) {
    MobjEntry *const previous = entry->previous;
    if (!previous)
        (*source) = next;
    else {
        previous->nextDormantProgram = next;
        entry->previous = nullptr;
    }
    if (next)
        next->previous = previous;
    entry->nextDormantProgram = (*destination);
    if ((*destination))
        (*destination)->previous = entry;
    (*destination) = entry;
}

static void QueueCycleAtTail(MobjEntry *entry, MobjEntry *next, MobjEntry **source, MobjEntry **destination) {
    MobjEntry *const previous = entry->previous;
    if (!previous)
        (*source) = next;
    else {
        previous->nextDormantProgram = next;
        entry->previous = nullptr;
    }
    if (next)
        next->previous = previous;
    if (!(*destination))
        (*destination) = entry;
    else {
        MobjEntry *tail = (*destination);
        while (tail->nextDormantProgram)
            tail = tail->nextDormantProgram;
        tail->nextDormantProgram = entry;
        entry->previous = tail;
    }
    entry->nextDormantProgram = nullptr;
}

static bool CycleVisible(const MobjCycle *cycle, float radius) {
    return MT5_TestPrimaryClipSphere(&cycle->position, radius) && COLS_TestWorldOcclusionSphere(&cycle->position, cycle->retained12c);
}

void ProcessCharaCycles() {
    int32_t maximum;
    uint32_t holdAllowed;
    int32_t activeCount;
    float previousX, previousZ;
    Vector3 playerBone;
    float dx, dz;
    int32_t time;
    MobjEntry *entry;
    g_bGlobalFlag = 1;
    maximum = DRWP_SetMaximumCharacters(MaxNearNPCs);
    DRWP_SetMaximumCharacters(maximum);
    if (maximum > MaxNearNPCs)
        maximum = MaxNearNPCs;
    CAME_GetEyePosition(&g_cycleEyePosition);
    holdAllowed = SCEN_CycleHoldAllowed();
    {
MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;
    BeginTaggedPayloadFrame();
    BeginDynamicObjectFrame();
    activeCount = numCharactersSimulated + g_promoteListCycleCount + g_midQueueCycleCount + g_farQueueCycleCount + g_perFrameNpcWorkCnt;
    g_cycleDormantCount = 0;
    g_nearQueueCycleCount = 0;
    numCharactersSimulated = 0;
    g_promoteListCycleCount = 0;
    g_midQueueCycleCount = 0;
    g_farQueueCycleCount = 0;
    g_perFrameNpcWorkCnt = 0;
    g_cycleScriptCount = 0;
    g_cycleLoadState = Weather_GetCurrentWeatherEffectMode() == 2;
    if (g_cycleRenderFrame) {
        g_cycleRenderFrame = TickPlayerAvoidance(ryo);
        if (!SCEN_CycleHoldRequested()) {
            SCEN_SetCycleHold(0);
            ryoReleaseControlBlock();
            g_cycleRenderFrame = 0;
        }
    } else if (SCEN_CycleHoldRequested()) {
        if (!g_bGlobalFlag && g_areaIdCopy != SHEN_NAME4('J', 'O', 'M', 'O')) {
            g_cycleRenderFrame = BeginPlayerAvoidance(ryo);
            if (g_cycleRenderFrame)
                SCEN_SetCycleHold(1);
        }
    } else if (!g_cycleActiveFlag && !CVWK_IsSlotActive(((CVWKRuntimeSlot *)(g_cycleCollisionFunction)))) {
        if (g_cycleRetainedFlag) {
            g_cycleCollisionFunction = CVWK_OpenSequenceVoice(((const char *)(((uintptr_t)(g_cycleRetainedFlag)))));
            g_cycleRetainedFlag = 0;
        } else {
            g_cycleActiveFlag = 1;
        }
    }
    previousX = g_cyclePlayerPosition.x, previousZ = g_cyclePlayerPosition.z;
    CHAR_GetPosition(ryo, &g_cyclePlayerPosition);

    MOTM_GetWorldNodePosition(ryo, 6, &playerBone);
    dx = previousX - g_cyclePlayerPosition.x, dz = previousZ - g_cyclePlayerPosition.z;
    g_cyclePlayerMoved = !(0.00043402772f > SHEN_DC_FMAF(dx, dx, dz * dz));
    ResetCollisionObjectCount();
    time = GetCurrentTimeAndRefresh();
    for (entry = g_DormantPrograms; entry;) {
        MobjEntry *const next = entry->nextDormantProgram;
        const CycleTimetableRow *const row = ((CycleTimetableRow *)(entry->program));
        if (row && row->time < time && row->time != -1) {
            entry->program = ((CycleTimetableRow *)(row + 1));
            entry->cycle->commands = row->commands;
            if (ParseCycleCommands(entry, time, 0, 0))
                MoveQueueEntry(entry, next, &(g_DormantPrograms), &(g_NearQueue));
        }
        ++g_cycleDormantCount;
        entry = next;
    }
    if (!g_scntReferencedCycleHeld) {
        g_PromoteList = nullptr;
        { MobjEntry *entry = g_FarQueue;
for (; entry;) {
            MobjEntry *const next = entry->nextDormantProgram;
            MobjCycle *const cycle = entry->cycle;
            if (!ParseCycleCommands(entry, time, 0, 0)) {
                MoveQueueEntry(entry, next, &(g_FarQueue), &(g_DormantPrograms));
                ReleaseCycleModel(cycle);
            } else {
                CHAR_SetLocalPosition(cycle->object, &cycle->position);
                if (CycleVisible(cycle, cycle->retained12c) && !IsPointWithinSquaredDistance(&cycle->position, &g_cyclePlayerPosition, 2.25f)) {
                    if (IsCycleInSimSet(cycle->u3.linkedCycle))
                        MoveQueueEntry(entry, next, &(g_FarQueue), &(g_PromoteList));
                } else if (!IsPointWithinSquaredDistance(&cycle->position, &g_cycleEyePosition, 225.0f) && !CycleVisible(cycle, cycle->retained128)) {
                    MoveQueueEntry(entry, next, &(g_FarQueue), &(g_NearQueue));
                    ReleaseCycleModel(cycle);
                }
            }
            ++g_farQueueCycleCount;
            entry = next;
        }
}
    }
    {
    MobjEntry *const entry = g_LoadQueue;
    if (entry) {
        uint32_t running;
        bool visible;
        MobjEntry *next = entry->nextDormantProgram;
        MobjCycle *const cycle = entry->cycle;
        running = ParseCycleCommands(entry, time, 0, 0);
        visible = running && CycleVisible(cycle, cycle->retained128);
        if (visible && g_loadingActive && g_loadedHumanSchedule) {
            if (PACK_IsReady(((PackSlot *)(g_loadedHumanSchedule)))) {
                if (cycle->streamState) {
                    MoveQueueEntry(entry, next, &(g_LoadQueue), (cycle->streamState == 1 ? &(g_RunningPrograms) : &(g_NearQueue)));
                    cycle->streamState = 0;
                    PACK_FreeSlot(((PackSlot *)(g_loadedHumanSchedule)));
                    g_loadedHumanSchedule = nullptr;
                } else {
                    int32_t kind;
                    ResetGroundTransformState(cycle);
                    kind = cycle->moveConfig->cycleClass;
                    if (kind == 4 || kind == 5 || kind == 6) {
                        if (CycleVisible(cycle, cycle->retained12c))
                            MoveQueueEntry(entry, next, &(g_LoadQueue), &(g_MidQueue));
                        else
                            MoveQueueEntry(entry, next, &(g_LoadQueue), &(g_FarQueue));
                    } else {
                        MoveQueueEntry(entry, next, &(g_LoadQueue), &(g_FarQueue));
                    }
                    cycle->pack = ((PackSlot *)(g_loadedHumanSchedule));
                    g_loadedHumanSchedule = nullptr;
                    {
MapControlData *const currentControl = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                    cycle->object = CHID_Find(currentControl->scenarioTask, (cycle->moveConfig->identifier));
                    if (!cycle->object)
                        RecordDebugIdentifier((cycle->moveConfig->identifier));
                    cycle->motion = MOTN_getMOTM(cycle->object);
                    if (cycle->motion) {
                        MOTI_InitializeIdleLook(cycle->motion);
                        SetTransitionParameters(cycle);
                        MOTI_SetPendingAnimation(cycle->motion, ((uint16_t)(cycle->activeAnimationId)));
                        cycle->motion->motionFlags |= 0x10000000U;
                        if (cycle->secondaryMotionId)
                            ApplySecondaryMotionCommand(cycle, cycle->secondaryCommand);
                        CHAR_ResetAttachedSimulation(cycle->object);
                    }
                    cycle->loadedBinHandle = PACK_FindChunk(cycle->pack, MakePackName((cycle->moveConfig->identifier)), PACK_BIN);
                    InitializeCycleFace(cycle);
                    CHAR_SetAttachedControlFlags(cycle->object, 8, 1);
                    ccowDisableCharaFlags(cycle->object, 6);
                    CHAR_SetWorldPosition(cycle->object, &cycle->position);
                    CHAR_SetWorldYaw(cycle->object, cycle->desiredPathYaw);
                    SetCharacterSuspended(cycle->object, 1);
                
}
}
                g_loadingActive = 0;
            }
        } else if (visible) {
            if (cycle->streamState) {
                MoveQueueEntry(entry, next, &(g_LoadQueue), (cycle->streamState == 1 ? &(g_RunningPrograms) : &(g_NearQueue)));
                cycle->streamState = 0;
            } else if (!PACK_HasValidPack()) {
                uint32_t total, largest, fragmented;
                HLib_GetHeapStats(&total, &largest, &fragmented);
                {
KMUINT32 textureTotal, textureLargest;
                kmGetFreeTextureMem(&textureTotal, &textureLargest);
                if (largest > 0x32400U && textureLargest > 0x32400U) {
                    const uint32_t index = ((uint32_t)(cycle->modelIndex)) * 2U;
                    g_loadedHumanSchedule = PACK_LoadHumanByIndex(HUMANS_AFS_Ptr, index, index + 1U);
                    if (g_loadedHumanSchedule)
                        g_loadingActive = 1;
                }
            
}
}
        } else if (g_loadingActive && g_loadedHumanSchedule) {
            if (PACK_IsReady(((PackSlot *)(g_loadedHumanSchedule)))) {
                PACK_FreeSlot(((PackSlot *)(g_loadedHumanSchedule)));
                g_loadedHumanSchedule = nullptr;
                MoveQueueEntry(entry, next, &(g_LoadQueue), (cycle->streamState == 1 ? &(g_RunningPrograms) : (running ? &(g_NearQueue) : &(g_DormantPrograms))));
                cycle->streamState = 0;
                g_loadingActive = 0;
            }
        } else {
            MoveQueueEntry(entry, next, &(g_LoadQueue), (cycle->streamState == 1 ? &(g_RunningPrograms) : (running ? &(g_NearQueue) : &(g_DormantPrograms))));
            cycle->streamState = 0;
        }
        ++g_perFrameNpcWorkCnt;
        if (next) {
            MobjEntry *remaining;
            if (g_LoadQueue == next) {
                next = SortQueueDistancePass(next);
                g_LoadQueue = next;
            } else {
                next = SortQueueDistancePass(next);
                g_LoadQueue->nextDormantProgram = next;
            }
            for (remaining = next; remaining;) {
                MobjEntry *const after = remaining->nextDormantProgram;
                MobjCycle *const pending = remaining->cycle;
                if (!CycleVisible(pending, pending->retained128))
                    MoveQueueEntry(remaining, after, &(g_LoadQueue), &(g_NearQueue));
                ++g_perFrameNpcWorkCnt;
                remaining = after;
            }
        }
    }
}
    if (!g_scntReferencedCycleHeld) {
        const bool loadingEnabled = g_cm_unk_flag != 0;
        { MobjEntry *entry = g_NearQueue;
for (; entry;) {
            MobjEntry *const next = entry->nextDormantProgram;
            MobjCycle *const cycle = entry->cycle;
            if (!ParseCycleCommands(entry, time, 0, 0))
                MoveQueueEntry(entry, next, &(g_NearQueue), &(g_DormantPrograms));
            else if (loadingEnabled && cycle->areaId == g_areaIdCopy && CycleVisible(cycle, cycle->retained128) && activeCount < 10) {
                MapControlData *const currentControl = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                cycle->object = CHID_Find(currentControl->scenarioTask, (cycle->moveConfig->identifier));
                if (cycle->object) {
                    cycle->motion = MOTN_getMOTM(cycle->object);
                    if (!cycle->motion)
                        RecordDebugIdentifier((cycle->moveConfig->identifier));
                    MoveQueueEntry(entry, next, &(g_NearQueue), &(g_FarQueue));
                    cycle->pack = nullptr;
                } else {
                    QueueCycleAtTail(entry, next, &(g_NearQueue), &(g_LoadQueue));
                    ++activeCount;
                }
            }
            ++g_nearQueueCycleCount;
            entry = next;
        }
}
    }
    g_scntReferencedCycleHeld = 0;
    { MobjEntry *entry = g_SimSetHead;
for (; entry;) {
        int32_t held;
        MobjEntry *const next = entry->nextDormantProgram;
        MobjCycle *const cycle = entry->cycle;
        held = 0;
        if (holdAllowed) {
            if (SCEN_GetCharacterReferenceList((cycle->moveConfig->identifier))) {
                held = 1;
                cycle->xmResumeState = 1;
                g_scntReferencedCycleHeld = 1;
            }
        } else {
            g_cycleConversationHoldActive = 0;
        }
        if (!held && cycle->xmResumeState) {
            if (!holdAllowed)
                cycle->xmResumeState = 0;
            held = 1;
        }
        if (ParseCycleCommands(entry, time, 1, held)) {
            const bool keep = (cycle->areaId == g_areaIdCopy && CycleVisible(cycle, cycle->retained12c)) || held ||
                IsPointWithinSquaredDistance(&cycle->position, &g_cyclePlayerPosition, 16.0f);
            if (!keep && cycle->currentOpcode != 14) {
                if (cycle->streamState) {
                    MoveQueueEntry(entry, next, &(g_SimSetHead), (cycle->streamState == 1 ? &(g_RunningPrograms) : &(g_NearQueue)));
                    cycle->streamState = 0;
                    ReleaseCycleModel(cycle);
                } else {
                    MoveQueueEntry(entry, next, &(g_SimSetHead), &(g_FarQueue));
                    SetCharacterSuspended(cycle->object, 1);
                }
            }
            ++numCharactersSimulated;
        } else if (cycle->currentOpcode != 14) {
            MoveQueueEntry(entry, next, &(g_SimSetHead), (cycle->streamState == 1 ? &(g_RunningPrograms) : &(g_DormantPrograms)));
            cycle->streamState = 0;
            ReleaseCycleModel(cycle);
        }
        entry = next;
    }
}
    g_SimSetHead = SortQueueByDistance(g_SimSetHead);
    numCharactersSimulated = 0;
    { MobjEntry *entry;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram)
        if (entry->cycle->u14.modelState || entry->cycle->xmResumeState)
            ++numCharactersSimulated;
    }
    {
int32_t index = 0;
    { MobjEntry *entry = g_SimSetHead;
for (; entry; entry = entry->nextDormantProgram, ++index) {
        MobjCycle *const cycle = entry->cycle;
        if (cycle->u14.modelState || cycle->xmResumeState) {
            if (index >= maximum) {
                const float opacity = cycle->object->renderOpacity - 0.099999994f;
                if (opacity < 0.0f && !cycle->xmResumeState) {
                    cycle->u14.modelState = 0;
                    SetCharacterSuspended(cycle->object, 1);
                    cycle->object->renderOpacity = 0.0f;
                } else {
                    cycle->object->renderOpacity = opacity;
                }
            }
        } else if (numCharactersSimulated < maximum) {
            SetCharacterSuspended(cycle->object, 0);
            cycle->u14.modelState = 1;
            CHAR_SetWorldPosition(cycle->object, &cycle->position);
            CHAR_SetWorldYaw(cycle->object, cycle->desiredPathYaw);
            ++numCharactersSimulated;
        }
        if (cycle->u14.modelState) {
            if (g_cycleLoadState)
                DebugUpdateNoOp();
            if (cycle->taggedPayloadList)
                SubmitTaggedPayloads(cycle->object, cycle);
            if (cycle->moveObjectRuntime)
                SubmitVehicleRuntime(cycle);
        } else {
            SetCharacterSuspended(cycle->object, 1);
            cycle->object->renderOpacity = 0.0f;
            ++g_midQueueCycleCount;
        }
    }
}
    { MobjEntry *entry = g_PromoteList;
for (; entry;) {
        MobjEntry *const next = entry->nextDormantProgram;
        MobjCycle *const cycle = entry->cycle;
        MoveQueueEntry(entry, next, &(g_PromoteList), &(g_SimSetHead));
        SetCharacterTaskSuspended(cycle->object, 0);
        CHAR_SetWorldPosition(cycle->object, &cycle->position);
        CHAR_SetWorldYaw(cycle->object, cycle->desiredPathYaw);
        cycle->object->renderOpacity = 0.0f;
        cycle->u14.modelState = 0;
        ++g_promoteListCycleCount;
        entry = next;
    }
}
    { MobjEntry *entry = g_MidQueue;
for (; entry;) {
        MobjEntry *const next = entry->nextDormantProgram;
        MobjCycle *const cycle = entry->cycle;
        if (!ParseCycleCommands(entry, time, 0, 0)) {
            MoveQueueEntry(entry, next, &(g_MidQueue), &(g_DormantPrograms));
            ReleaseCycleModel(cycle);
        } else if (!CycleVisible(cycle, cycle->retained12c)) {
            MoveQueueEntry(entry, next, &(g_MidQueue), &(g_FarQueue));
            SetCharacterSuspended(cycle->object, 1);
        }
        ++g_midQueueCycleCount;
        entry = next;
    }
}
    if (g_PromoteList) {
        if (!g_MidQueue)
            g_MidQueue = g_PromoteList;
        else {
            MobjEntry *tail = g_MidQueue;
            while (tail->nextDormantProgram)
                tail = tail->nextDormantProgram;
            tail->nextDormantProgram = g_PromoteList;
            g_PromoteList->previous = tail;
        }
    }
    { MobjEntry *entry = g_RunningPrograms;
for (; entry; entry = entry->nextDormantProgram) {
        MobjCycle *const cycle = entry->cycle;
        if (cycle->object)
            CHAR_GetPosition(cycle->object, &cycle->position);
        if (!holdAllowed)
            g_cycleConversationHoldActive = 0;
        else if (SCEN_GetCharacterReferenceList((cycle->moveConfig->identifier)))
            g_cycleConversationHoldActive = 1;
        ++g_cycleScriptCount;
    }
}

}

}
}

uint32_t IsPointWithinSquaredDistance(const Vector3 *first, const Vector3 *second, float squaredDistance) {
    const float dx = first->x - second->x;
    const float dy = first->y - second->y;
    const float dz = first->z - second->z;
    const float distance = SHEN_DC_FMAF(dz, dz, SHEN_DC_FMAF(dx, dx, dy * dy));
    return squaredDistance > distance ? 1U : 0U;
}

static MobjEntry *SortCycleQueue(MobjEntry *head, bool simulated) {
    Vector3 eye;
    MobjEntry *entry;
    int32_t pass;
    MobjEntry *current;
    if (!head || !head->nextDormantProgram || (simulated && head == head->nextDormantProgram))
        return head;
    eye = g_cycleEyePosition;
    for (entry = head; entry; entry = entry->nextDormantProgram) {
        float dy, dx, dz;
        MobjCycle *const cycle = entry->cycle;
        dy = cycle->position.y - eye.y, dx = cycle->position.x - eye.x, dz = cycle->position.z - eye.z;
        cycle->u5.cameraSortDistanceSq = SHEN_DC_FMAF(dz, dz, SHEN_DC_FMAF(dx, dx, dy * dy));
    }
    pass = 0;
    for (current = head; current;) {
        const MobjCycle *best = current->cycle;
        MobjEntry *const before = current->previous;
        { MobjEntry *entry = current->nextDormantProgram;
for (; entry; entry = entry->nextDormantProgram) {
            if (!(best->u5.cameraSortDistanceSq > entry->cycle->u5.cameraSortDistanceSq))
                continue;
            {
MobjEntry *const previous = entry->previous;
            MobjEntry *const old = current;
            MobjEntry *const next = current->nextDormantProgram;
            current = entry;
            if (old == previous)
                old->previous = entry;
            else {
                old->previous = previous;
                previous->nextDormantProgram = old;
            }
            old->nextDormantProgram = entry->nextDormantProgram;
            if (old->nextDormantProgram)
                old->nextDormantProgram->previous = old;
            entry->previous = before;
            if (simulated && before)
                before->nextDormantProgram = entry;
            if (entry == next)
                entry->nextDormantProgram = old;
            else {
                entry->nextDormantProgram = next;
                next->previous = entry;
            }
            best = entry->cycle;
            entry = old;
            if (!pass)
                head = current;
        
}
}
}
        if (!simulated)
            break;
        ++pass;
        current = current->nextDormantProgram;
    }
    return head;
}

MobjEntry *SortQueueDistancePass(MobjEntry *head) {
    return SortCycleQueue(head, false);
}

MobjEntry *SortQueueByDistance(MobjEntry *head) {
    return SortCycleQueue(head, true);
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/drwp_dc.h"
#include "s1/task/cycle_file_retail_dc.h"
#include "s1/task/cycle_shutter_retail_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/legacy_renderer_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/map_frustum_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/cycle_human_packages_dc.h"
#include "s1/collision_dc.h"
#include "s1/face_dc.h"
#include "s1/initialization_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/osage_dc.h"
#include "s1/task/wexe_dc.h"
#include "platform/dc/ninja_dc.h"
#include <mathf.h>

Vector3 g_cycleEyePosition = SHEN_ZERO;
Vector3 g_cycleLastPlayerPosition = SHEN_ZERO;
int16_t g_cycleLastPlayerYaw = 0;
int32_t g_cyclePlayerMoved = 0;
int32_t g_cycleDormantCount = 0;
int32_t g_cycleScriptCount = 0;
const int32_t *g_cycleCollisionFunction = nullptr;

void AttachEntityAndInitCycle(Character *character, int32_t hidden) {
    Task *const task = CHAR_GetOwnerTask(character);
    if (!task)
        return;
    if (hidden == 1) {
        CHAR_SetMotionFlags(character, 0, 0);
        HLib_DelayTask(task, 0);
    } else {
        HLib_ResumeTask(task);
        CHAR_SetMotionFlags(character, 0, 1);
    }
}

int32_t Weather_ProcessRain();
void AttachEntityAndInitCycle(Character *character, int32_t hidden);
void MaterializeCycle(MobjCycle *cycle, int32_t raining);
void InitializeLoadedCycleMotion(MobjCycle *cycle);
bool IsVehicleCycleBlocked(MobjCycle *cycle);
void UpdateShopShutters();
uint32_t GetHumanResourceBytes(int32_t index);
void HideVehicleNode(Character *character, int32_t node);
void PublishVisibleMoveObject(MobjCycle *cycle);
void PublishVisibleParkedMoveObjects();
void AppendParkedVehicleSteeringVolumes();
void UpdateDobuitaContainment();
void UpdateClass6DoorNodes();
void UpdateVehicleWheelNodes(MobjEntry *entry);
MobjEntry *SortCycleQueue(MobjEntry *entry, int32_t simulated);
int32_t GetBikeSoundsForArea(MobjCycle *cycle);

void ApplyUmbrellaWalk(MobjCycle *cycle);
void MOTM_ResetCycleRequests(Character *character);

bool IsVehicleCycleBlocked(MobjCycle *cycle) {
    return false;
}

uint32_t GetHumanResourceBytes(int32_t index) {
    const uint32_t *sizes;
    if (HumansIndexTable->count <= index)
        return 0x28400;
    sizes = ((const uint32_t *)(HumansIndexTable->identifiers + HumansIndexTable->count));
    return sizes[index] + 0xc18U;
}

void HideVehicleNode(Character *character, int32_t kind) {
    Mt5Object *const node = shenGetNodeByChildIdx(*((Mt5Object **)(((uintptr_t)(character)) + offsetof(Character, model))), kind);
    if (node)
        node->mesh = nullptr;
}

void MOTM_ResetCycleRequests(Character *character) {
    intptr_t activeCookie;
    intptr_t blendCookie;
    CharacterMoveRequestWork *request;
    MotionPointWork *point;
    MotionSequenceWork *sequence;
    LookPointWork *look;
    void *active;
    void *blend;
    void *matrices;
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    request = ((CharacterMoveRequestWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_XMPT))));
    if (request && request->state)
        request->state = 0;
    point = ((MotionPointWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_WMPT))));
    if (point && point->state)
        point->state = 0;
    sequence = ((MotionSequenceWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_YMPT))));
    if (sequence && sequence->state)
        sequence->state = 0;
    look = ((LookPointWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LKPT))));
    if (look && look->active) {
        look->active = 0;
        look->moveRequestLook = 0;
    }
    active = motion->activeNodes;
    blend = motion->blendTargetNodes;
    matrices = motion->nodeMatrixPool;
    activeCookie = motion->activeNodesCookie;
    blendCookie = motion->blendTargetNodesCookie;
    MOTN_FreeNodesAndMatrixPool(&(motion->transitionNodes), &(motion->transitionNodesCookie), nullptr);
    MOTN_FreeNodesAndMatrixPool(&(motion->secondaryNodes), &(motion->secondaryNodesCookie), nullptr);
    UNFO_Init(motion);
    motion->activeNodes = active;
    motion->blendTargetNodes = blend;
    motion->nodeMatrixPool = matrices;
    motion->activeNodesCookie = activeCookie;
    motion->blendTargetNodesCookie = blendCookie;
    ((MotionNodeRuntime *)(motion->activeNodes))->nodeId = 0xff;
    ((MotionNodeRuntime *)(motion->blendTargetNodes))->nodeId = 0xff;
}

void ApplyUmbrellaWalk(MobjCycle *cycle) {
    int32_t useDefault;
    if (!cycle->currentAnimToken) {
        if (!cycle->mot)
            return;
        if (cycle->mot->secondaryAnimId)
            MOTN_ClearSecondaryMotion(cycle->mot);
        useDefault = 1;
    } else {
        if (!cycle->animHandleActive)
            return;
        if (cycle->mot)
            MOTN_ClearSecondaryMotion(cycle->mot);
        useDefault = 0;
    }
    if (StartUmbrellaOverlay(cycle, useDefault))
        RecomputeSteeringExtents(cycle);
}

void MaterializeCycle(MobjCycle *cycle, int32_t raining) {
    MotionInformationWork *motion;
    AttachEntityAndInitCycle(cycle->obj, 0);
    cycle->modelState = 1;
    CHAR_SetWorldPosition(cycle->obj, &cycle->pos);
    CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
    motion = cycle->mot;
    if (motion) {
        MOTM_ResetCycleRequests(cycle->obj);
        motion->headLookAngleCommand = 0x8068;
        motion->activeBasePoseAnimIndex = 5;
        motion->motionFlags &= ~0x100U;
        motion->poseEvaluationStage = 0;
        MOTI_SetPendingAnimation(motion, cycle->activeAnimId);
        motion->motionFlags |= 0x10000000U;
        OSAG_Refresh(cycle->obj);
    }
    if (cycle->currentAnimToken && cycle->secondaryCommand) {
        if (*cycle->secondaryCommand == CycleOpcode_PlayRootedAnim)
            ApplySecondaryMotionCommand(cycle, cycle->secondaryCommand);
        else
            ApplyAuxiliaryMotionCommand(cycle, cycle->secondaryCommand);
    }
    if (!cycle->mot)
        return;
    if (raining && cycle->modeValue == 1) {
        ApplyUmbrellaWalk(cycle);
        return;
    }
    FreeIfDoorOpeningAnim_MobjCycle(cycle);
    if (!raining && cycle->currentAnimToken && cycle->secondaryCommand && *cycle->secondaryCommand == CycleOpcode_SetAuxiliaryAnim)
        ApplyAuxiliaryMotionCommand(cycle, cycle->secondaryCommand);
}

int32_t Weather_ProcessRain() {
    if (Weather_GetCurrentWeatherEffectMode() != 2 || WEXE_GetRainIntensity() < 0.14999999f)
        return 0;
    if (g_rainModelsReady)
        return 1;
    if (!g_rainPackage) {
        if (!PACK_HasValidPack() && !g_rainPackage) {
            const uint32_t bytes = GetHumanResourceBytes(SHEN_NAME4('R', 'A', 'I', 'N'));
            const int32_t index = GetHumanIndex(SHEN_NAME4('R', 'A', 'I', 'N'));
            uint32_t total, largest, fragments;
            KMUINT32 textureTotal, textureLargest;
            HLib_GetHeapStats(&total, &largest, &fragments);
            kmGetFreeTextureMem(&textureTotal, &textureLargest);
            if (bytes < largest && bytes < textureLargest) {
                const uint32_t member = ((uint32_t)(index)) * 2;
                g_rainPackage = PACK_LoadHumanByIndex(HUMANS_AFS_Ptr, member, ((int16_t)(member)) + 1);
            }
        }
    } else if (PACK_IsValidSlot(g_rainPackage)) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (CHID_Find(control->scenarioTask, SHEN_NAME4('R', 'A', 'I', 'N'))) {
            const shen_name names[] = {
                SHEN_NAME4('R', 'A', 'I', 'N'), SHEN_NAME4('R', 'A', 'I', '2'), SHEN_NAME4('R', 'A', 'I', '1'), SHEN_NAME4('R', 'A', 'I', '3')};
            int32_t index = 0;
            for (; index < 4; ++index) {
                Character *const character = CHID_Find(control->scenarioTask, SHEN_NAME_VALUE(names[index]));
                if (!character)
                    break;
                g_rainStateModels[index] = character->model;
                if (!character->model)
                    break;
            }
            g_rainModelsReady = index == 4;
        }
    }
    return 0;
}

MobjEntry *SortCycleQueue(MobjEntry *head, int32_t simulated) {
    uint16_t yaw;
    float x;
    float y;
    float z;
    MobjEntry *entry;
    int32_t pass;
    MobjEntry *current;
    if (!head || !head->nextDormantProgram || (simulated && head == head->nextDormantProgram))
        return head;
    yaw = ((uint16_t)(g_cameState.yaw));
    x = SHEN_FMA(3.0f, sin_fixed16(((int16_t)(yaw))), g_cycleEyePosition.x);
    y = g_cycleEyePosition.y;
    z = g_cycleEyePosition.z - 3.0f * cos_fixed16(yaw);
    for (entry = head; entry; entry = entry->nextDormantProgram) {
        int32_t kind;
        float dx;
        float dy;
        float dz;
        float distance;
        MobjCycle *const cycle = entry->ctx;
        kind = ((int32_t)(cycle->moveConfig->cycleClassCode));
        dx = cycle->pos.x - x, dy = cycle->pos.y - y, dz = cycle->pos.z - z;
        distance = SHEN_FMA(dz, dz, SHEN_FMA(dx, dx, dy * dy));
        if (kind == 6)
            cycle->cameraSortDistanceSq = 0.5f;
        else if (kind == 4 || kind == 5 || kind == 7)
            cycle->cameraSortDistanceSq = cycle->currentOpcode != CycleOpcode_DriveVehiclePath2D && distance < 225.0f ? 1.0f : distance;
        else
            cycle->cameraSortDistanceSq = distance;
    }
    pass = 0;
    for (current = head; current;) {
        const MobjCycle *best = current->ctx;
        MobjEntry *const before = current->prev_or_backlink;
        for (entry = current->nextDormantProgram; entry; entry = entry->nextDormantProgram) {
            MobjEntry *previous;
            MobjEntry *old;
            MobjEntry *next;
            if (!(best->cameraSortDistanceSq > entry->ctx->cameraSortDistanceSq))
                continue;
            previous = entry->prev_or_backlink;
            old = current;
            next = current->nextDormantProgram;
            current = entry;
            if (old == previous)
                old->prev_or_backlink = entry;
            else {
                old->prev_or_backlink = previous;
                previous->nextDormantProgram = old;
            }
            old->nextDormantProgram = entry->nextDormantProgram;
            if (old->nextDormantProgram)
                old->nextDormantProgram->prev_or_backlink = old;
            entry->prev_or_backlink = before;
            if (simulated && before)
                before->nextDormantProgram = entry;
            if (entry == next)
                entry->nextDormantProgram = old;
            else {
                entry->nextDormantProgram = next;
                next->prev_or_backlink = entry;
            }
            best = entry->ctx;
            entry = old;
            if (!pass)
                head = current;
        }
        if (!simulated)
            break;
        ++pass;
        current = current->nextDormantProgram;
    }
    return head;
}

static bool IsCycleInSimSet(const MobjCycle *cycle) {
    MobjEntry *entry;
    if (!cycle)
        return true;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram)
        if (cycle == entry->ctx)
            return true;
    return false;
}

void UpdateDobuitaContainment() {
    Vector3 quad[4];
    Vector3 position;
    const float *table;
    int32_t inside;
    if (g_areaIdCopy != SHEN_NAME4('D', '0', '0', '0')) {
        g_cycleOutsideDobuita = 0;
        return;
    }
    CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &position);
    table = ((const float *)(FindFileSection(nullptr, SHEN_NAME4('C', 'P', 'D', 'A'))));
    inside = 0;
    if (table) {
        for (;;) {
            quad[0].x = *table++;
            quad[0].y = 0.0f;
            quad[0].z = *table++;
            quad[1].x = *table++;
            quad[1].y = 0.0f;
            quad[1].z = *table++;
            if (SHEN_FABS(quad[0].x) < 1.1920929e-07f && SHEN_FABS(quad[0].z) < 1.1920929e-07f && SHEN_FABS(quad[1].x) < 1.1920929e-07f &&
                SHEN_FABS(quad[1].z) < 1.1920929e-07f)
                break;
            quad[2].x = *table++;
            quad[2].y = 0.0f;
            quad[2].z = *table++;
            quad[3].x = *table++;
            quad[3].y = 0.0f;
            quad[3].z = *table++;
            inside |= IsPointInsideQuadrilateral(&position, quad);
        }
    }
    if (inside)
        g_cycleOutsideDobuita = 0;
    else
        g_cycleOutsideDobuita = 1;
}

void UpdateCharaCycles() {
    Character *ryo;
    Vector3 *player;
    Vector3 playerBone;
    int32_t time;
    int32_t rowTime;
    int32_t visibleCount;
    int32_t activeCount;
    MobjEntry *entry;
    MobjEntry *next;
    MobjEntry *previous;
    CycleTimetableRow *row;
    MobjCycle *cycle;
    uint32_t busy;
    int32_t maximum;
    int32_t index;
    int32_t raining;
    float radiusSquared;
    player = &g_cyclePlayerPosition;
    radiusSquared = CAME_GetTertiaryLodDistance();
    radiusSquared = radiusSquared * radiusSquared;
    g_lastProximityGroup = -1;
    maximum = DRWP_SetMaximumCharacters(g_cycleScriptPopulationLimit);
    DRWP_SetMaximumCharacters(maximum);
    if (maximum > g_cycleScriptPopulationLimit)
        maximum = g_cycleScriptPopulationLimit;
    if (((int32_t)(g_prevCycleSeconds)) > 68400 || ((int32_t)(g_prevCycleSeconds)) < 21600)
        maximum = IsDBYO;
    CAME_GetEyePosition(&g_cycleEyePosition);
    busy = SCNF_GetConversationBusyFlags();
    ryo = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    BeginTaggedPayloadFrame();
    ResetPublishedSceneState();
    ResetDynamicTurnVolumes();
    AppendParkedVehicleSteeringVolumes();
    ClearShopExitTransform();
    UpdateShopShutters();
    CollectCollisionObjects();
    UpdateDobuitaContainment();
    LoadCycleCollisionFunction();
    activeCount = numCharactersSimulated + g_promoteListCycleCount + g_midQueueCycleCount + g_farQueueCycleCount + g_perFrameNpcWorkCnt;
    g_cycleDormantCount = 0;
    g_nearQueueCycleCount = 0;
    numCharactersSimulated = 0;
    g_promoteListCycleCount = 0;
    g_midQueueCycleCount = 0;
    g_farQueueCycleCount = 0;
    g_cycleScriptCount = 0;
    raining = Weather_ProcessRain();
    if (g_cyclTalkCycleActive) {
        g_cyclTalkCycleActive = TALK(ryo);
        if (!busy || !g_cyclTalkCycleActive || ShouldRun()) {
            convSetComputeBetweenTwoEntities(0);
            g_cyclTalkCycleActive = 0;
        }
    } else if (busy && !g_bGlobalFlag && g_areaIdCopy == SHEN_NAME4('M', 'F', 'S', 'Y')) {
        g_cyclTalkCycleActive = BeginRyoTalkWalk(ryo);
        if (g_cyclTalkCycleActive)
            convSetComputeBetweenTwoEntities(1);
    }
    {
        float dx;
        float dz;
        dx = player->x;
        dz = player->z;
        CHAR_GetPosition(ryo, player);
        CHAR_GetPosition(ryo, &g_cycleLastPlayerPosition);
        g_cycleLastPlayerYaw = charaGetWorldYaw(ryo);
        mtwkGetCharaBonePosition(ryo, 6, &playerBone);
        dx = dx - player->x;
        dz = dz - player->z;
        if (dx * dx + dz * dz < 0.00043402772f)
            g_cyclePlayerMoved = 0;
        else
            g_cyclePlayerMoved = 1;
    }
    time = GetCurrentTimeAndRefresh();
    g_prevCycleSeconds = time;
    entry = g_DormantPrograms;
    while (entry) {
        row = entry->currentScheduleEntry;
        next = entry->nextDormantProgram;
        if (row && (rowTime = row->timeOrEndMarker) < time && rowTime != -1) {
            entry->currentScheduleEntry = row + 1;
            cycle = entry->ctx;
            cycle->cycleCommandPtr = ((char *)(row->commandStreamOffset));
            cycle->branchResumeCommandPtr = nullptr;
            cycle->pos.x = 10000.0f;
            cycle->pos.y = 0.0f;
            cycle->pos.z = 10000.0f;
            if (ParseCycleCommands(entry, time, 0, 0))
                MoveQueueEntry(entry, &next, &g_DormantPrograms, &g_NearQueue);
        }
        ++g_cycleDormantCount;
        entry = next;
    }
    {
        float separation;
        float taskDistance;
        switch (GetPlayerAnimationState()) {
        case 2:
            separation = 2.25f;
            break;
        case 6:
            separation = 9.0f;
            break;
        default:
            separation = 0.57759994f;
            break;
        }
        switch (g_perFrameNpcWorkCnt) {
        case 0:
        case 1:
            taskDistance = 225.0f;
            break;
        case 2:
        case 3:
            taskDistance = 100.0f;
            break;
        default:
            taskDistance = 25.0f;
            break;
        }
        g_PromoteList = nullptr;
        entry = g_FarQueue;
        while (entry) {
            cycle = entry->ctx;
            next = entry->nextDormantProgram;
            if (ParseCycleCommands(entry, time, 0, 0)) {
                Vector3 *pos;
                int32_t blocked;
                pos = &cycle->pos;
                CHAR_SetLocalPosition(cycle->obj, pos);
                if (cycle->modeValue != 1)
                    ((CycleFlagBits *)(&cycle->flags))->steerMapFacing = 0;
                blocked = UpdateNpcSteeringFromMOTN(cycle, 0);
                if (MT5_TestPrimaryClipSphere(pos, cycle->range) && COLS_TestWorldOcclusionSphere(pos, cycle->range) && !IsShownCycleWithinRadius(pos, separation) &&
                    !ArePointsWithinSquareRange(pos, player, separation) && !blocked) {
                    if (cycle->currentOpcode != CycleOpcode_BeginTalkMoveToTaggedPosition || IsCycleInSimSet(cycle->u.trackedMobj)) {
                        switch (cycle->moveConfig->cycleClassCode) {
                        case 4:
                        case 5:
                        case 7:
                            if (IsShownCycleWithinRadius(pos, 9.0f))
                                break;
                        default:
                            MoveQueueEntry(entry, &next, &g_FarQueue, &g_PromoteList);
                            break;
                        }
                    }
                } else if (ArePointsWithinSquareRange(pos, &g_cycleEyePosition, taskDistance) == 0) {
                    if (!MT5_TestPrimaryClipSphere(pos, cycle->dist) || !COLS_TestWorldOcclusionSphere(pos, cycle->range)) {
                        MoveQueueEntry(entry, &next, &g_FarQueue, &g_NearQueue);
                        ReleaseCycleModel(cycle);
                    }
                } else if (blocked) {
                    switch (cycle->moveConfig->cycleClassCode) {
                    case 4:
                    case 5:
                    case 7:
                        MoveQueueEntry(entry, &next, &g_FarQueue, &g_MidQueue);
                        break;
                    }
                }
            } else {
                MoveQueueEntry(entry, &next, &g_FarQueue, &g_DormantPrograms);
                ReleaseCycleModel(cycle);
            }
            entry = next;
            ++g_farQueueCycleCount;
        }
    }
    entry = g_LoadQueue;
    g_perFrameNpcWorkCnt = 0;
    if (entry) {
        cycle = entry->ctx;
        next = entry->nextDormantProgram;
        if (ParseCycleCommands(entry, time, 0, 0)) {
            Vector3 *pos;
            pos = &cycle->pos;
            if (MT5_TestPrimaryClipSphere(pos, cycle->dist) && COLS_TestWorldOcclusionSphere(pos, cycle->range)) {
                if (g_bHasLoadedHuman && g_pszTempLoadedHumanSched) {
                    if (PACK_IsValidSlot(g_pszTempLoadedHumanSched)) {
                        if (cycle->loadQueueDisposition) {
                            switch (cycle->loadQueueDisposition) {
                            case 1:
                                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_RunningPrograms);
                                break;
                            case 2:
                            default:
                                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_NearQueue);
                                break;
                            }
                            cycle->loadQueueDisposition = 0;
                            PACK_LoadFile(g_pszTempLoadedHumanSched);
                            g_pszTempLoadedHumanSched = nullptr;
                        } else {
                            cycle->filename = g_pszTempLoadedHumanSched;
                            g_pszTempLoadedHumanSched = nullptr;
                            cycle->obj = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
                            if (!cycle->obj)
                                RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
                            switch (cycle->moveConfig->cycleClassCode) {
                            case 4:
                            case 5:
                            case 7:
                                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_FarQueue);
                                if (cycle->currentOpcode != CycleOpcode_DriveVehiclePath2D || (time > 25200 && time < 63000))
                                    HideVehicleNode(cycle->obj, 196);
                                HideVehicleNode(cycle->obj, 195);
                                break;
                            case 6:
                                if (cycle->currentOpcode != CycleOpcode_DriveVehiclePath2D || (time > 25200 && time < 63000))
                                    HideVehicleNode(cycle->obj, 196);
                            default:
                                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_FarQueue);
                                break;
                            }
                            if (cycle->environmentSoundBanks[0] == -1)
                                cycle->environmentSoundBanks[0] = GetBikeSoundsForArea(cycle);
                            cycle->mot = MOTN_getMOTM(cycle->obj);
                            if (cycle->mot)
                                ApplyCycleCharacterModel(cycle);
                            cycle->loadedBinHandle = LoadFileIntoHeapMem(cycle->filename, MakePackName(SHEN_NAME_VALUE(cycle->moveConfig->obj_id)), SHEN_NAME4('B', 'I', 'N', ' '));
                            InitializeCycleFace(cycle);
                            if (cycle->face) {
                                SuspendCycleFace(cycle);
                                cycle->faceNearActive = 0;
                            }
                            CHAR_SetAttachedControlFlags(cycle->obj, 8, 1);
                            ccowDisableCharaFlags(cycle->obj, 7);
                            CHAR_SetWorldPosition(cycle->obj, pos);
                            CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
                            AttachEntityAndInitCycle(cycle->obj, 1);
                        }
                        g_bHasLoadedHuman = 0;
                    }
                } else if (cycle->loadQueueDisposition) {
                    switch (cycle->loadQueueDisposition) {
                    case 1:
                        cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                        MoveQueueEntry(entry, &next, &g_LoadQueue, &g_RunningPrograms);
                        break;
                    case 2:
                    default:
                        MoveQueueEntry(entry, &next, &g_LoadQueue, &g_NearQueue);
                        break;
                    }
                    cycle->loadQueueDisposition = 0;
                } else if (!PACK_HasValidPack()) {
                    uint32_t total;
                    uint32_t largest;
                    uint32_t fragments;
                    KMUINT32 textureTotal;
                    KMUINT32 textureLargest;
                    uint32_t bytes;
                    bytes = GetHumanResourceBytes(cycle->humansIdx);
                    HLib_GetHeapStats(&total, &largest, &fragments);
                    kmGetFreeTextureMem(&textureTotal, &textureLargest);
                    if (bytes < largest && bytes < textureLargest &&
                        (g_pszTempLoadedHumanSched = PACK_LoadHumanByIndex(HUMANS_AFS_Ptr, cycle->humansIdx << 1, ((int16_t)(cycle->humansIdx)) * 2 + 1)) != nullptr)
                        g_bHasLoadedHuman = 1;
                }
            } else if (g_bHasLoadedHuman && g_pszTempLoadedHumanSched) {
                if (PACK_IsValidSlot(g_pszTempLoadedHumanSched)) {
                    PACK_LoadFile(g_pszTempLoadedHumanSched);
                    g_pszTempLoadedHumanSched = nullptr;
                    if (cycle->loadQueueDisposition == 1) {
                        cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                        MoveQueueEntry(entry, &next, &g_LoadQueue, &g_RunningPrograms);
                    } else {
                        MoveQueueEntry(entry, &next, &g_LoadQueue, &g_NearQueue);
                    }
                    cycle->loadQueueDisposition = 0;
                    g_bHasLoadedHuman = 0;
                }
            } else {
                if (cycle->loadQueueDisposition == 1) {
                    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                    MoveQueueEntry(entry, &next, &g_LoadQueue, &g_RunningPrograms);
                } else {
                    MoveQueueEntry(entry, &next, &g_LoadQueue, &g_NearQueue);
                }
                cycle->loadQueueDisposition = 0;
            }
        } else if (g_bHasLoadedHuman && g_pszTempLoadedHumanSched) {
            if (PACK_IsValidSlot(g_pszTempLoadedHumanSched)) {
                PACK_LoadFile(g_pszTempLoadedHumanSched);
                g_pszTempLoadedHumanSched = nullptr;
                if (cycle->loadQueueDisposition == 1) {
                    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                    MoveQueueEntry(entry, &next, &g_LoadQueue, &g_RunningPrograms);
                } else {
                    MoveQueueEntry(entry, &next, &g_LoadQueue, &g_DormantPrograms);
                }
                cycle->loadQueueDisposition = 0;
                g_bHasLoadedHuman = 0;
            }
        } else {
            if (cycle->loadQueueDisposition == 1) {
                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_RunningPrograms);
            } else {
                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_DormantPrograms);
            }
            cycle->loadQueueDisposition = 0;
        }
        ++g_perFrameNpcWorkCnt;
        entry = next;
        if (next) {
            if (g_LoadQueue == next) {
                entry = SortCycleQueue(next, 0);
                g_LoadQueue = entry;
            } else {
                entry = SortCycleQueue(next, 0);
                g_LoadQueue->nextDormantProgram = entry;
            }
            while (entry) {
                cycle = entry->ctx;
                next = entry->nextDormantProgram;
                if (ParseCycleCommands(entry, time, 0, 0)) {
                    Vector3 *pos;
                    pos = &cycle->pos;
                    if (!MT5_TestPrimaryClipSphere(pos, cycle->dist) || !COLS_TestWorldOcclusionSphere(pos, cycle->range))
                        MoveQueueEntry(entry, &next, &g_LoadQueue, &g_NearQueue);
                } else {
                    MoveQueueEntry(entry, &next, &g_LoadQueue, &g_DormantPrograms);
                }
                ++g_perFrameNpcWorkCnt;
                entry = next;
            }
        }
    }
    if (!g_scntReferencedCycleHeld) {
        entry = g_NearQueue;
        if (g_cm_unk_flag) {
            while (entry) {
                cycle = entry->ctx;
                next = entry->nextDormantProgram;
                if (ParseCycleCommands(entry, time, 0, 0)) {
                    float radius;
                    Vector3 *pos;
                    MobjEntry *tail;
                    radius = ((int32_t)(cycle->moveConfig->cycleClassCode)) > 3 ? 6400.0f : radiusSquared;
                    pos = &cycle->pos;
                    if (cycle->areaID == g_areaIdCopy && ArePointsWithinSquareRange(pos, &g_cycleEyePosition, radius) && MT5_TestPrimaryClipSphere(pos, cycle->dist) &&
                        COLS_TestWorldOcclusionSphere(pos, cycle->range) && activeCount < 12) {
                        cycle->obj = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
                        if (cycle->obj) {
                            cycle->mot = MOTN_getMOTM(cycle->obj);
                            MoveQueueEntry(entry, &next, &g_NearQueue, &g_FarQueue);
                            cycle->filename = nullptr;
                        } else {
                            previous = entry->prev_or_backlink;
                            if (!previous) {
                                g_NearQueue = next;
                            } else {
                                previous->nextDormantProgram = next;
                                entry->prev_or_backlink = nullptr;
                            }
                            if (next)
                                next->prev_or_backlink = previous;
                            if (!g_LoadQueue) {
                                g_LoadQueue = entry;
                            } else {
                                for (tail = g_LoadQueue; tail->nextDormantProgram; tail = tail->nextDormantProgram)
                                    ;
                                tail->nextDormantProgram = entry;
                                entry->prev_or_backlink = tail;
                            }
                            entry->nextDormantProgram = nullptr;
                            ++activeCount;
                        }
                    }
                } else {
                    MoveQueueEntry(entry, &next, &g_NearQueue, &g_DormantPrograms);
                }
                entry = next;
                ++g_nearQueueCycleCount;
            }
        } else {
            while (entry) {
                cycle = entry->ctx;
                next = entry->nextDormantProgram;
                if (!ParseCycleCommands(entry, time, 0, 0))
                    MoveQueueEntry(entry, &next, &g_NearQueue, &g_DormantPrograms);
                entry = next;
                ++g_nearQueueCycleCount;
            }
        }
    }
    g_scntReferencedCycleHeld = 0;
    visibleCount = 0;
    entry = g_SimSetHead;
    while (entry) {
        int32_t held;
        next = entry->nextDormantProgram;
        cycle = entry->ctx;
        held = 0;
        if (busy) {
            if (SCEN_GetCharacterReferenceList(SHEN_NAME_VALUE(cycle->moveConfig->obj_id))) {
                held = 1;
                if (!cycle->xmResumeState)
                    cycle->xmResumeState = 1;
                g_scntReferencedCycleHeld = 1;
            }
        } else {
            g_bGlobalFlag = 0;
            g_cycleConversationHoldActive = 0;
        }
        if (!held && cycle->xmResumeState) {
            if (!busy)
                cycle->xmResumeState = 0;
            held = 1;
        }
        if (ParseCycleCommands(entry, time, ((int8_t)(cycle->modelState)), held)) {
            Vector3 *pos;
            float radius;
            float dy;
            radius = ((int32_t)(cycle->moveConfig->cycleClassCode)) > 3 ? 3600.0f : radiusSquared;
            pos = &cycle->pos;
            if ((cycle->areaID == g_areaIdCopy && MT5_TestPrimaryClipSphere(pos, cycle->range) && COLS_TestWorldOcclusionSphere(pos, cycle->range) &&
                    (ArePointsWithinSquareRange(pos, &g_cycleEyePosition, radius) || cycle->obj->renderOpacity > 0.0f)) ||
                held || ArePointsWithinSquareRange(pos, player, 16.0f)) {
                if (cycle->previousModelState) {
                    dy = cycle->pos.y - cycle->steeringTarget.y;
                    if (dy > 2.0f || dy < -2.0f) {
                        cycle->modelState = 0;
                        MoveQueueEntry(entry, &next, &g_SimSetHead, &g_NearQueue);
                        ReleaseCycleModel(cycle);
                    } else {
                        ++visibleCount;
                    }
                } else {
                    ++visibleCount;
                }
            } else if (cycle->currentOpcode != CycleOpcode_RequestNearestDoorTransition && cycle->currentOpcode != CycleOpcode_DoorUse) {
                if (cycle->loadQueueDisposition) {
                    switch (cycle->loadQueueDisposition) {
                    case 1:
                        cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                        MoveQueueEntry(entry, &next, &g_SimSetHead, &g_RunningPrograms);
                        break;
                    case 2:
                    default:
                        MoveQueueEntry(entry, &next, &g_SimSetHead, &g_NearQueue);
                        break;
                    }
                    cycle->loadQueueDisposition = 0;
                    ReleaseCycleModel(cycle);
                } else if (cycle->areaID != g_areaIdCopy) {
                    MoveQueueEntry(entry, &next, &g_SimSetHead, &g_NearQueue);
                    ReleaseCycleModel(cycle);
                } else {
                    MoveQueueEntry(entry, &next, &g_SimSetHead, &g_FarQueue);
                    AttachEntityAndInitCycle(cycle->obj, 1);
                }
            }
            ++numCharactersSimulated;
        } else if (cycle->currentOpcode != CycleOpcode_DoorUse) {
            if (cycle->loadQueueDisposition == 1) {
                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                MoveQueueEntry(entry, &next, &g_SimSetHead, &g_RunningPrograms);
            } else {
                MoveQueueEntry(entry, &next, &g_SimSetHead, &g_DormantPrograms);
            }
            cycle->loadQueueDisposition = 0;
            ReleaseCycleModel(cycle);
        }
        entry = next;
    }
    entry = g_SimSetHead = SortCycleQueue(g_SimSetHead, 1);
    numCharactersSimulated = 0;
    while (entry) {
        next = entry->nextDormantProgram;
        cycle = entry->ctx;
        if (cycle->modelState || cycle->xmResumeState)
            ++numCharactersSimulated;
        entry = next;
    }
    entry = g_SimSetHead;
    index = 0;
    while (entry) {
        next = entry->nextDormantProgram;
        cycle = entry->ctx;
        if (cycle->modelState || cycle->xmResumeState) {
            if ((index >= maximum || cycle->u10.unknownSteeringState || IsVehicleCycleBlocked(cycle)) && !cycle->xmResumeState) {
                float opacity;
                opacity = cycle->obj->renderOpacity;
                if ((opacity -= 0.099999994f) < 0.0f && !cycle->xmResumeState) {
                    cycle->modelState = 0;
                    AttachEntityAndInitCycle(cycle->obj, 1);
                    cycle->obj->renderOpacity = 0.0f;
                }
                cycle->obj->renderOpacity = opacity;
            } else if (cycle->xmResumeState && !cycle->modelState) {
                int32_t blocked;
                uint32_t steerMapFacing;
                steerMapFacing = ((CycleFlagBits *)(&cycle->flags))->steerMapFacing;
                ((CycleFlagBits *)(&cycle->flags))->steerMapFacing = 0;
                blocked = UpdateNpcSteeringFromMOTN(cycle, 0);
                ((CycleFlagBits *)(&cycle->flags))->steerMapFacing = steerMapFacing;
                if (!blocked && !IsShownCycleWithinRadius(&cycle->pos, 0.57759994f)) {
                    cycle->obj->renderOpacity = 1.0f;
                    MaterializeCycle(cycle, raining);
                }
            }
            if (!cycle->modelState)
                goto store;
            if (cycle->moveObjRuntime)
                PublishVisibleMoveObject(cycle);
        } else if (numCharactersSimulated < maximum && !cycle->u10.unknownSteeringState) {
            int32_t blocked;
            uint32_t steerMapFacing;
            if (cycle->modeValue != 1) {
                steerMapFacing = ((CycleFlagBits *)(&cycle->flags))->steerMapFacing;
                ((CycleFlagBits *)(&cycle->flags))->steerMapFacing = 0;
                blocked = UpdateNpcSteeringFromMOTN(cycle, 0);
                ((CycleFlagBits *)(&cycle->flags))->steerMapFacing = steerMapFacing;
            } else {
                blocked = UpdateNpcSteeringFromMOTN(cycle, 0);
            }
            if (!blocked && !IsShownCycleWithinRadius(&cycle->pos, 0.57759994f)) {
                ++numCharactersSimulated;
                MaterializeCycle(cycle, raining);
            }
        }
        if (cycle->modelState && cycle->face) {
            if (ArePointsWithinSquareRange(&cycle->pos, &g_cycleEyePosition, 25.0f)) {
                if (!cycle->faceNearActive) {
                    ResumeCycleFace(cycle);
                    cycle->faceNearActive = 1;
                }
            } else if (cycle->faceNearActive) {
                SuspendCycleFace(cycle);
                cycle->faceNearActive = 0;
            }
        }
    store:
        cycle->previousModelState = cycle->modelState;
        entry = next;
        ++index;
    }
    entry = g_PromoteList;
    while (entry) {
        next = entry->nextDormantProgram;
        cycle = entry->ctx;
        MoveQueueEntry(entry, &next, &g_PromoteList, &g_SimSetHead);
        CHAR_SetWorldPosition(cycle->obj, &cycle->pos);
        CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
        cycle->obj->renderOpacity = 0.0f;
        cycle->modelState = 0;
        cycle->previousModelState = cycle->modelState;
        RecomputeSteeringExtents(cycle);
        ++g_promoteListCycleCount;
        entry = next;
    }
    entry = g_MidQueue;
    while (entry) {
        next = entry->nextDormantProgram;
        cycle = entry->ctx;
        if (ParseCycleCommands(entry, time, 0, 0)) {
            Vector3 *pos;
            pos = &cycle->pos;
            if (!MT5_TestPrimaryClipSphere(pos, cycle->range) || !COLS_TestWorldOcclusionSphere(pos, cycle->range)) {
                MoveQueueEntry(entry, &next, &g_MidQueue, &g_FarQueue);
                AttachEntityAndInitCycle(cycle->obj, 1);
            }
        } else {
            MoveQueueEntry(entry, &next, &g_MidQueue, &g_DormantPrograms);
            ReleaseCycleModel(cycle);
        }
        entry = next;
        ++g_midQueueCycleCount;
    }
    entry = g_PromoteList;
    if (entry) {
        next = g_MidQueue;
        if (!next) {
            g_MidQueue = entry;
        } else {
            for (; next->nextDormantProgram; next = next->nextDormantProgram)
                ;
            next->nextDormantProgram = entry;
            entry->prev_or_backlink = next;
        }
    }
    entry = g_RunningPrograms;
    while (entry) {
        cycle = entry->ctx;
        if (cycle->obj)
            CHAR_GetPosition(cycle->obj, &cycle->pos);
        if (busy) {
            if (SCEN_GetCharacterReferenceList(SHEN_NAME_VALUE(cycle->moveConfig->obj_id)))
                g_cycleConversationHoldActive = 1;
        } else {
            g_bGlobalFlag = 0;
            g_cycleConversationHoldActive = 0;
        }
        entry = entry->nextDormantProgram;
        ++g_cycleScriptCount;
    }
    PublishVisibleParkedMoveObjects();
    UpdateClass6DoorNodes();
    UpdateVehicleWheelNodes(g_SimSetHead);
    SHEN_DEBUG_NOP();
}
#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/cycle_man_dc.h"


bool GetCycleFlagForSpecificChara(uint32_t token) {
    const MobjCycle *const cycle = FindCycleByIdentifier(token);
    return cycle && cycle->motnSteeringActive != 0;
}

MobjCycle *FindCycleByIdentifier(uint32_t identifier) {
#if SHENMUE_IS_S1
    MobjCycle *cycle = g_MOBJ_Cycles;
    if (cycle) {
        int32_t remaining = g_MOBJ_num_entries;
        if (remaining) {
            do {
                if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier)
                    return cycle;
                ++cycle;
            } while (--remaining);
        }
    }
#else
    { int32_t index = 0;
for (; index < g_cycleArrayCount; ++index) {
        MobjCycle *const cycle = &g_cycleArray[index];
        if (cycle->moveConfig->identifier == identifier)
            return cycle;
    }
}
#endif
    return nullptr;
}

#if !defined(SHENMUE_TARGET_WHATS_DC)
uint32_t IsDoorOrDefaultMode(uint32_t identifier) {
    const MobjCycle *cycle;
    if (identifier == SHEN_NAME_VALUE(CYCLE_DOOR))
        return 1;
    cycle = FindCycleByIdentifier(identifier);
    return cycle && cycle->modeValue == 2 ? 1U : 0U;
}
#endif

#endif
