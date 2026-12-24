#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_DSWK_HPP)
#define SHENMUE_S1_TASK_DSWK_HPP
#include "shenmue_dc.h"
#include "s1/task/char_dc.h"
#include "s1/hlib_dc.h"
#include "common/math_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

enum DSWKDoorRequestState SHEN_ENUM_BASE(int32_t) {
    DSWK_REQ_FREE = -3,
    DSWK_REQ_NOT_READY = -2,
    DSWK_REQ_FAILED = -1,
    DSWK_REQ_COMPLETE = 0,
    DSWK_REQ_ACTIVE = 1,
    DSWK_REQ_PENDING = 2
};

enum DSWKTaskState SHEN_ENUM_BASE(int32_t) { DSWK_TASK_IDLE = 0, DSWK_TASK_PRIME_CANDIDATES = 1, DSWK_TASK_ACTIVE_UPDATE = 2 };

enum DoorCommand SHEN_ENUM_BASE(int32_t) {
    DOOR_CMD_NOP = 0,
    DOOR_CMD_PRIME = 1,
    DOOR_CMD_SET_AND_UPDATE = 2,
    DOOR_CMD_FIND_MAP_ENTRY = 3,
    DOOR_CMD_FIND_BEST_DOOR_CAND = 4,
    DOOR_CMD_FIND_CLOSEST_POINT = 5,
    DOOR_CMD_ALLOC_ENTRY_SLOT = 6,
    DOOR_CMD_FIND_CLOSEST_ELEMENT = 7,
    DOOR_CMD_FIND_CLOSEST_ELEMENT_ANGLE = 8,
    DOOR_CMD_TEST_LINE_INTERSECTION = 9,
    DOOR_CMD_TIMER_START = 10,
    DOOR_CMD_TIMER_GET_DELTA_SCALED = 11,
    DOOR_CMD_SET_IDLE = 12,
    DOOR_CMD_POLL_REQUESTS = 13,
    DOOR_CMD_CALC_VECTOR_FROM_ANGLE = 14
};

enum DoorBehaviorId SHEN_ENUM_BASE(int32_t) {
    DSWK_DOOR_BEHAVIOR_NONE = 0,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_A_HANDLE_RIGHT = 1,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_A_HANDLE_LEFT = 2,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_B_HANDLE_RIGHT = 3,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_B_HANDLE_LEFT = 4,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_C_HANDLE_RIGHT = 5,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_C_HANDLE_LEFT = 6,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_D_RIGHT = 7,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_D_LEFT = 8,
    DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_A_LEAF_A_ONLY = 9,
    DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_A_LEAF_B_ONLY = 10,
    DSWK_DOOR_BEHAVIOR_SINGLE_AUTOMATIC = 11,
    DSWK_DOOR_BEHAVIOR_SINGLE_AUTOMATIC_ALT = 12,
    DSWK_DOOR_BEHAVIOR_SWING_PAIR_SELECTABLE_SINGLE_LEAF = 13,
    DSWK_DOOR_BEHAVIOR_SWING_PAIR_SINGLE_LEAF_ALT = 14,
    DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_A_SELECTABLE = 15,
    DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_A_SPECIAL = 16,
    DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_AUTOMATIC = 17,
    DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_B_LEAF_A_ONLY = 18,
    DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_B_LEAF_B_ONLY = 19,
    DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_B_SELECTABLE = 20,
    DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_C_LEAF_A_ONLY = 21,
    DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_C_LEAF_B_ONLY = 22,
    DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_C_SELECTABLE_SINGLE_LEAF = 23,
    DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_A_DIR_4000 = 24,
    DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_A_DIR_C000 = 25,
    DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_B_DIR_4000 = 26,
    DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_B_DIR_C000 = 27,
    DSWK_DOOR_BEHAVIOR_SWING_PAIR_BOTH_LEAVES_SIMULTANEOUS = 28,
    DSWK_DOOR_BEHAVIOR_SPECIAL_SUBTYPE_1D = 29,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_A_ALT_RIGHT = 30,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_A_ALT_LEFT = 31,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_B_ALT_RIGHT = 32,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_B_ALT_LEFT = 33,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_C_ALT_RIGHT = 34,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_C_ALT_LEFT = 35,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_AP_RIGHT = 36,
    DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_AP_LEFT = 37
};

enum DoorEntryFlags SHEN_ENUM_BASE(uint32_t) { DSWK_4 = 0x4, DSWK_8 = 0x8, DSWK_FRONT = 0x10, DSWK_20 = 0x20, DSWK_100 = 0x100 };

#pragma pack(push, 1)
struct DoorResourceDescriptor {
    int32_t modelNameOff SHEN_DEFAULT(0);
    DoorBehaviorId behaviorId SHEN_DEFAULT(DSWK_DOOR_BEHAVIOR_NONE);
    int32_t openSfxId SHEN_DEFAULT(0);
    int32_t closeSfxId SHEN_DEFAULT(0);
};

struct MapObjectRecord {
    int32_t kind SHEN_DEFAULT(0);
    int32_t resourceIndex SHEN_DEFAULT(0);
    Vector3 scale SHEN_DEFAULT({});
    Vector3 pos SHEN_DEFAULT({});
    int32_t yawFixed16 SHEN_DEFAULT(0);
};

struct DoorSlotState {
    int32_t mode SHEN_DEFAULT(0);
    int32_t id SHEN_DEFAULT(0);
    int32_t entry_idx SHEN_DEFAULT(0);
};

struct DoorMotionSelectorBlock {
    char motion_desc_index[10][4] SHEN_DEFAULT({});
};

struct ScnDoorMotionDescriptor {
    int32_t motion_id SHEN_DEFAULT(0);
    float frame_open_sfx_begin SHEN_DEFAULT(0.0f);
    float frame_phase1_end SHEN_DEFAULT(0.0f);
    float frame_close_sfx_begin SHEN_DEFAULT(0.0f);
    float frame_motion_end SHEN_DEFAULT(0.0f);
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
    float approach_off_x SHEN_DEFAULT(0.0f);
    float approach_off_z SHEN_DEFAULT(0.0f);
    float npc_tail_end_frame SHEN_DEFAULT(0.0f);
    float npc_tail_delta_per_frame SHEN_DEFAULT(0.0f);
#endif
};

struct DoorSupportCommandParams {
    DoorCommand command SHEN_DEFAULT(DOOR_CMD_NOP);
    int32_t int4 SHEN_DEFAULT(0);
    int32_t int8 SHEN_DEFAULT(0);
    int32_t intC SHEN_DEFAULT(0);
};
struct DoorActorOpacityParams {
    uint32_t actorKey SHEN_DEFAULT(0);
    float opacity SHEN_DEFAULT(0.0f);
};

struct DoorEntryConfigParams {
    int32_t doorEntryIndex SHEN_DEFAULT(0);
    uint32_t group SHEN_DEFAULT(0);
    uint32_t global1 SHEN_DEFAULT(0);
    uint32_t global2 SHEN_DEFAULT(0);
    uint32_t global3 SHEN_DEFAULT(0);
    uint32_t sndCommandId SHEN_DEFAULT(0);
    uint32_t global5 SHEN_DEFAULT(0);
    uint32_t global6 SHEN_DEFAULT(0);
};

struct DoorSystemInitParams {
    int32_t doorEntriesOff SHEN_DEFAULT(0);
    int32_t doorIdLookupChainsOff SHEN_DEFAULT(0);
    int32_t resourceNameTableOff SHEN_DEFAULT(0);
    int32_t mapObjectRecordsOff SHEN_DEFAULT(0);
    int32_t systemStateOff SHEN_DEFAULT(0);
    int32_t slotStatesOff SHEN_DEFAULT(0);
    int32_t candidateDoorEntryIndicesOff SHEN_DEFAULT(0);
    int32_t ownerActorArrayOff SHEN_DEFAULT(0);
#if !SHENMUE_IS_DEMO
    int32_t progressArrayOff SHEN_DEFAULT(0);
#endif
    int32_t actorLookupKey SHEN_DEFAULT(0);
    int32_t maxCandidates SHEN_DEFAULT(0);
    int32_t auxTable0Off SHEN_DEFAULT(0);
    int32_t auxTable1Off SHEN_DEFAULT(0);
#if !SHENMUE_IS_DEMO
    int32_t doorActorHandlesOff SHEN_DEFAULT(0);
#endif
};

struct DSWKDoorEntry {
    int32_t slot SHEN_DEFAULT(0);
    DoorEntryFlags flags SHEN_DEFAULT({});
    uint32_t ctrl_mask_pair SHEN_DEFAULT(0);
    float coarse_metric SHEN_DEFAULT(0.0f);
    float selection_metric SHEN_DEFAULT(0.0f);
    uint32_t view_ang_delta SHEN_DEFAULT(0);
#if !SHENMUE_IS_DEMO
    uint32_t group SHEN_DEFAULT(0);
    uint32_t global1 SHEN_DEFAULT(0);
    uint32_t global2 SHEN_DEFAULT(0);
    uint32_t global3 SHEN_DEFAULT(0);
    uint32_t sndCommandId SHEN_DEFAULT(0);
    uint32_t global5 SHEN_DEFAULT(0);
    uint32_t global6 SHEN_DEFAULT(0);
#endif
};

struct DSWKCandidateSlot {
    int32_t doorEntryIndex SHEN_DEFAULT(-1);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    int32_t updatedAt SHEN_DEFAULT(-1);
#endif
    int32_t retainedThisFrame SHEN_DEFAULT(0);
    float coarseMetric SHEN_DEFAULT(9999999.0f);
    float selectionMetric SHEN_DEFAULT(9999999.0f);
    int32_t viewAngleDelta SHEN_DEFAULT(0);
};

struct DSWKRequestSlot {
    int32_t requestedDoorEntryIndex SHEN_DEFAULT(0);
    int32_t requesterActorId SHEN_DEFAULT(0);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    Vector3 position SHEN_DEFAULT({});
#endif
    int32_t candidateSlotIndex SHEN_DEFAULT(-1);
    DSWKDoorRequestState state SHEN_DEFAULT(DSWK_REQ_FREE);
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
    int32_t requestedMotionVariantRow SHEN_DEFAULT(0);
    int32_t releaseDelayFrames SHEN_DEFAULT(0);
#endif
};

struct DSWK_t {
    DSWKDoorEntry *doorEntries SHEN_DEFAULT(nullptr);
    int32_t *door_id_lut SHEN_DEFAULT(nullptr);
    DoorResourceDescriptor *res_name_tbl SHEN_DEFAULT(nullptr);
    MapObjectRecord *map_object_records SHEN_DEFAULT(nullptr);
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
    shen_name *door_actors_by_slot SHEN_DEFAULT(nullptr);
#endif
    DoorSlotState *interactionState SHEN_DEFAULT(nullptr);
    int32_t *doorTaskStateBySlot SHEN_DEFAULT(nullptr);
    int32_t *candDoorEntryIndices SHEN_DEFAULT(nullptr);
    shen_name *owner_actor_by_slot SHEN_DEFAULT(nullptr);
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
    int32_t *motion_variant_row_by_slot SHEN_DEFAULT(nullptr);
#endif
    DoorMotionSelectorBlock *mot_selectors SHEN_DEFAULT(nullptr);
    ScnDoorMotionDescriptor *mot_descs SHEN_DEFAULT(nullptr);
    Character *actor SHEN_DEFAULT(nullptr);
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
    int32_t lookup_key SHEN_DEFAULT(0);
#endif
    DSWKTaskState state SHEN_DEFAULT(DSWK_TASK_IDLE);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    int32_t tick SHEN_DEFAULT(0);
    int32_t retained34 SHEN_DEFAULT(0);
    int32_t retained38 SHEN_DEFAULT(0);
#endif
    int32_t metric_cur SHEN_DEFAULT(0);
    int32_t maxCandidates SHEN_DEFAULT(10);
    int32_t numEntries SHEN_DEFAULT(0);
    int32_t candidateCount SHEN_DEFAULT(0);
    DSWKCandidateSlot slots[10] SHEN_DEFAULT({});
    DSWKRequestSlot requestSlots[16] SHEN_DEFAULT({});
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    int32_t requestWrite SHEN_DEFAULT(0);
    int32_t requestRead SHEN_DEFAULT(0);
#endif
};
#pragma pack(pop)








extern int32_t g_dswk_tickTime;
extern Task *g_doorSystemTask;

void InitDoorSystemTask();
void DoorSystemTask_Main(TaskData *taskData);
SHEN_BYTE *DSWK_CurrentTaskDataAt(int32_t offset, size_t minSize);
void DSWK_BindTables(DSWK_t *doorSupport, SHEN_CREF(DoorSystemInitParams) params, Task *scenarioTask);
int32_t DSWK_FindMapObjectRecord(SHEN_CREF(DSWK_t) doorSupport, int32_t doorEntryIndex, int32_t kind);
void DSWK_Process(DSWK_t *doorSupport);
int32_t DSWK_ExecuteCommand(DSWK_t *doorSupport, SHEN_CREF(DoorSupportCommandParams) params);
int32_t DSWK_FindNearestDoorEntry(const DSWK_t *doorSupport, const Vector3 *position);
int32_t DSWK_ComputeApproachPose(SHEN_CREF(DSWK_t) doorSupport, int32_t doorEntryIndex, Vector3 *position, int32_t *yaw);
bool DSWK_DoorRequestTablesReady(SHEN_CREF(DSWK_t) doorSupport);
bool DSWK_TryComputeNearestDoorApproachPose(SHEN_CREF(DSWK_t) doorSupport, Vector3 *position, int32_t *yaw);
int32_t DSWK_AllocateDoorRequest(DSWK_t *doorSupport, uint32_t actorId, SHEN_CREF(Vector3) position, int32_t motionId);
DSWKDoorRequestState DSWK_PollDoorRequest(DSWK_t *doorSupport, int32_t requestSlot);
bool DSWK_TestDoorLineIntersection(SHEN_CREF(Vector3) start, SHEN_CREF(Vector3) end, float radius);
bool DSWK_PublishDoorActor(Character *character, SHEN_CREF(DoorResourceDescriptor) resource);

void DSWK_BindTablesAndInitState(ScenarioContext *context, void *params);
void DSWK_DoorUtils(ScenarioContext *context, void *params);
void DSWK_RebindDoorSystemTables(ScenarioContext *context, void *params);
void DSWK_AllocDoorMapcRenderState(ScenarioContext *context, void *params);
void DSWK_SetActorOpacityAndDrawCallback(ScenarioContext *context, void *params);
void DSWK_AssignDoorEntryConfig(ScenarioContext *context, void *params);
void DSWK_GetSettingsFlags(ScenarioContext *context, void *params);

#endif
