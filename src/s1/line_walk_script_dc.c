#include "shenmue_dc.h"
#define ENUM_VALUE(type, name) name
#include "s1/line_walk_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/ctrl_dc.h"

void LNWK_PromoteCharacter(Character *character) {
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
}

LineWalkPathNode *LNWK_GetPathNode(LineWalkControl *work, int32_t index) {
    return &work->paths[index % work->segmentCount];
}

#define lineWalkComponent SHEN_NAME_VALUE(COMPONENT_LNWK)
#if SHENMUE_IS_S1
typedef MotionInformationWork LineWalkMotion;
#else
typedef MotionInformationPrefix LineWalkMotion;
#endif
static LineWalkMotion *FindMotion(Character *character) {
    return MOTM_HasComponent(character) ? MOTN_getMOTM(character) : nullptr;
}

static void Pause(Character *character, LineWalkControl *work) {
    LineWalkMotion *motion;
    if (!(work->flags & 4U)) {
        volatile uint32_t promoted;
        promoted = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    }
    motion = FindMotion(character);
    if (motion) {
        work->savedAnimationId = ((int16_t)(MOTI_GetCurrentAnimationId(motion)));
        work->savedAnimationRate = MOTI_GetCameraPresetMetric(motion);
    }
    CHAR_SetComponentActive(character, lineWalkComponent, 0);
}

static void Resume(Character *character, LineWalkControl *work) {
    LineWalkMotion *motion;
    if (!(work->flags & 4U)) {
        volatile uint32_t promoted;
        promoted = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    }
    motion = FindMotion(character);
    if (motion) {
        MOTI_SetPendingAnimation(motion, ((uint16_t)(work->savedAnimationId)));
#if SHENMUE_IS_S1
        motion->frameTimer = work->savedAnimationRate;
#else
        motion->frameAccumulator = work->savedAnimationRate;
#endif
    }
    CHAR_SetComponentActive(character, lineWalkComponent, 1);
}

static void SetInitialState(Character *character, LineWalkControl *work) {
    const uint16_t type = ((uint16_t)(work->paths[work->segmentIndex].type));
    if (type == 0) {
        work->state = 1;
    } else if (type == 5) {
        work->state = 3;
    } else {
        if (type != 3) {
            volatile uint32_t promoted;
            promoted = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        }
        work->state = 5;
        work->command = -1;
    }
}

static bool IsEnd(const LineWalkControl *work, int16_t index) {
    const uint16_t type = ((uint16_t)(work->paths[index].type));
#if SHENMUE_IS_S1
    return type != 0 && type != 5;
#else
    return type != 0 && type != 3 && type != 5;
#endif
}

static void LineWalkBegin(ScenarioContext *context, const uint32_t *words) {
    int16_t count;
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    LineWalkControl *work;
    LineWalkMotion *motion;
    const LineWalkPathNode *target;
    if (!character)
        return;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    work = ((LineWalkControl *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LNWK))));
    if (!work)
        return;
    work->command = 0;
    if (words[3] & 0x10U) {
        Pause(character, work);
        return;
    }
    if (words[3] & 0x20U) {
        Resume(character, work);
        return;
    }
#if SHENMUE_IS_S1
    if (MOTM_HasComponent(character)) {
        motion = MOTN_getMOTM(character);
        work->animationState = motion->pendingAnimId;
        if (!work->animationState)
            work->animationState = MOTI_GetCurrentAnimationId(motion);
    } else {
        work->animationState = 0;
    }
#else
    motion = FindMotion(character);
    work->animationState = motion ? (motion->pendingAnimationId ? motion->pendingAnimationId : MOTI_GetCurrentAnimationId(motion)) : 0;
#endif
    work->flags = words[3];
    work->paths = ((LineWalkPathNode *)(words[1]));
    if (!work->paths) {
        volatile uint32_t promoted;
        promoted = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        work->state = 0;
        return;
    }
    work->yawBase = 0;
    if (work->flags & 0x40U) {
        work->turnAnimationTable = nullptr;
        work->yawLimit = ((int32_t)(words[2]));
    } else {
        work->turnAnimationTable = ((const uint16_t *)(words[2]));
        work->yawLimit = 0xffff;
    }
    if (work->flags & 2U)
        work->turnAnimationTable = nullptr;
    work->motionMode = 3;
    count = 0;
    while (!IsEnd(work, count))
        count = ((int16_t)(count + 1));
    work->segmentCount = count;
    if (!(work->flags & 1U)) {
        Vector3 position = SHEN_ZERO;
        work->segmentIndex = 0;
        CHAR_GetLocalPosition(character, &position);
        work->constraint.start.x = position.x;
        work->constraint.start.y = position.z;
    } else {
        Vector3 position = SHEN_ZERO;
        const LineWalkPathNode *first;
        work->segmentIndex = 1;
        first = LNWK_GetPathNode(work, 0);
        work->constraint.start.x = first->x;
        work->constraint.start.y = first->z;
        position.x = work->constraint.start.x;
        position.z = work->constraint.start.y;
        CHAR_SetLocalPosition(character, &position);
#if SHENMUE_IS_S1
        CHAR_SetLocalHeight(character, MapProbe_UpdateIntersectionStateAtPoint(&position));
#else
        character->localPosition.y = MapProbe_UpdateIntersectionStateAtPoint(&position);
#endif
    }
    SetInitialState(character, work);
    target = LNWK_GetPathNode(work, work->segmentIndex);
    work->constraint.end.x = target->x;
    work->constraint.end.y = target->z;
    CHAR_SetComponentActive(character, lineWalkComponent, 0);
}

static void LineWalkAdvance(ScenarioContext *context, const uint32_t *words) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    LineWalkControl *work;
    if (!character) {
        volatile uint32_t missingCharacter = words[0];
        return;
    }
    work = ((LineWalkControl *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LNWK))));
    if (!work) {
        volatile uint32_t missingWork = words[0];
        return;
    }
    if (!work->state) {
        volatile uint32_t idle = words[0];
        return;
    }
    CHAR_SetComponentActive(character, lineWalkComponent, 1);
    work->motion.x = (*(const float *)&(words[1]));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(work->command)));
}

static void LineWalkStatus(ScenarioContext *context, const uint32_t *words) {
    bool enabled;
    uint32_t result;
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    LineWalkControl *const work = ((LineWalkControl *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LNWK))));
    if (!work) {
        SCEN_WriteAccumulatorWord(context, 6);
        return;
    }
    enabled = (work->flags & 4U) && CHAR_IsComponentActive(character, SHEN_NAME_VALUE(COMPONENT_LNWK));

    switch (work->state) {
    case 0:
        result = 0;
        break;
    case 1:
    case 2:
        result = enabled ? 1 : 2;
        break;
    case 3:
    case 4:
        result = enabled ? 3 : 4;
        break;
    case 5:
        result = 5;
        break;
    default: {
        volatile uint32_t promoted;
        promoted = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    }
        work->state = 5;
        result = 6;
        break;
    }
    SCEN_WriteAccumulatorWord(context, result);
}

static void LineWalkPatch(ScenarioContext *context, const uint32_t *words) {
    LineWalkPathNode *const point = ((LineWalkPathNode *)(words[0])) + words[1];
    (void)context;
    if (words[2] != 0xffff4c57U)
        point->x = (*(const float *)&(words[2]));
    if (words[3] != 0xffff4c57U)
        point->z = (*(const float *)&(words[3]));
    if (words[4] != 0xffff4c57U)
        point->radius = (*(const float *)&(words[4]));
    if (words[5] != 0xffff4c57U)
        point->type = ((int16_t)(words[5]));
}

static void LineWalkYawBase(ScenarioContext *context, const uint32_t *words) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    LineWalkControl *work;
    if (!character) {
        volatile uint32_t missingCharacter = words[0];
        return;
    }
    work = ((LineWalkControl *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LNWK))));
    if (!work) {
        volatile uint32_t missingWork = words[0];
        return;
    }
    if (work->state == 0) {
        volatile uint32_t idle = words[0];
        return;
    }
    work->yawBase = ((int32_t)(words[1]));
}

void Script_LineWalkUtils(ScenarioContext *context, void *parameters) {
    const uint32_t *const words = ((const uint32_t *)(parameters));
    switch (((LineWalkCommand)(words[0]))) {
    case Begin:
        LineWalkBegin(context, words + 1);
        break;
    case Advance:
        LineWalkAdvance(context, words + 1);
        break;
    case Status:
        LineWalkStatus(context, words + 1);
        break;
    case Patch:
        LineWalkPatch(context, words + 1);
        break;
    case YawBase:
        LineWalkYawBase(context, words + 1);
        break;
    }
}

#endif
