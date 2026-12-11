#include "shenmue_dc.h"
#define ENUM_VALUE(type, name) name

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#include "s1/task/char_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/collision_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/player_control_dc.h"
#include "s1/motion_dc.h"

ScenInteractionInputState g_scenInteractionInput = SHEN_ZERO;

int32_t SCEN_InteractiveObjects(float *distances, int32_t *states) {
    int32_t index;
    uint8_t bestPriority;
    int32_t selected;
    float bestDistance;
    uint16_t bestAngle;
    uint8_t priorities[9];
    for (index = 0; index < 9; ++index)
        priorities[index] = kScenInteractionPriorities[index];
    bestPriority = 8;
    selected = -1;
    bestDistance = 1000.0f;
    bestAngle = 0xffff;
    for (index = 0; index < g_scenarioFunctionWork->objectCount; ++index) {
        float distance;
        uint16_t angle;
        int32_t state;
        int32_t distanceBand;
        int32_t angleBand;
        uint8_t priority;
        const int16_t offset = ((int16_t)(index * sizeof(ScenRuntimeObject)));
        ScenRuntimeObject *const object = ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->objects)) + offset));

        state = CalculateScenCharacterInRange(object, &distance, &angle);
        distances[index] = distance;
        states[index] = state;
        if (state < 1)
            continue;
        distanceBand = distance > 1.5f ? (distance > 4.5f ? 2 : 1) : 0;
        angleBand = angle > 0x1555U ? (angle > 0x2aaaU ? 2 : 1) : 0;
        priority = priorities[angleBand * 3 + distanceBand];
        if (priority < bestPriority || (priority == bestPriority && (distance < bestDistance || (distance == bestDistance && angle < bestAngle)))) {
            selected = index;
            bestPriority = priority;
            bestDistance = distance;
            bestAngle = angle;
        }
    }
    return selected;
}

int32_t SCEN_PlayerAllowsNormalInteraction();
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/player_control_dc.h"
#include "s1/motion_dc.h"
#include "s1/collision_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "platform/dc/matrix_dc.h"
#include <mathf.h>

int32_t checkCharacterDistanceFromCoords(uint32_t name, float distance);
bool CheckVectorIntersectionWithMaxAngleAndIterate(const Vector3 *start, const Vector3 *end);
#endif

int32_t SCEN_PlayerAllowsNormalInteraction() {
    if (!g_playerMotion)
        return 1;
    if (g_pControlPadController->controlMode == 2 && ShouldRun()) {
        const int32_t state = GetPlayerAnimationState();
        if (state == 4 || state == 8)
            return 0;
        if (state == 10 && (MOTI_GetCurrentAnimationId(g_playerMotion) == 1071 || MOTI_GetCurrentAnimationId(g_playerMotion) == 1076))
            return 0;
    }
    return 1;
}

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
static float ScenInteractionSquareDelta(const Vector3 *point, const Vector3 *player, Vector3 *delta) {
    float squared;
    float vertical;
    delta->x = point->x - player->x;
    delta->y = point->y - player->y;
    delta->z = point->z - player->z;
    squared = delta->y * delta->y;
    squared = SHEN_FMA(delta->x, delta->x, squared);
    squared = SHEN_FMA(delta->z, delta->z, squared);
    vertical = delta->y < 0.0f ? -delta->y : delta->y;
    return g_animatedSequencePlayDistance > vertical ? squared : 99999.0f;
}

int32_t CalculateScenCharacterInRange(ScenRuntimeObject *object, float *distance, uint16_t *angle) {
    const MapControlData *map;
    Character *ryo;
    Character *character;
    Vector3 player;
    Vector3 target;
    Vector3 delta;
    float squaredDistance;
    float range;
    float cone;
    int32_t index;
    int32_t result = 0;
    int16_t offset;
    uint16_t direction;
    uint16_t playerYaw;
    uint16_t reverseDirection;
    uint16_t facingDifference = 0xffffU;
    uint16_t relative;
    uint16_t coneAngle;

    map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    ryo = map->ryo;
    if (!ryo)
        return -1;
    character = CHID_Find(g_scenarioFunctionWork->scenarioTask, object->name);
    if (!character && !object->pointCount)
        return -1;
    if (!SCEN_PlayerAllowsNormalInteraction())
        return 0;

    if (!object->pointCount) {
        CHAR_GetPosition(character, &target);
        CHAR_GetPosition(ryo, &player);
        squaredDistance = ScenInteractionSquareDelta(&target, &player, &delta);
    } else {
        CHAR_GetPosition(ryo, &player);
        squaredDistance = 99999.0f;
        object->nearestPoint = nullptr;
        for (index = 0; index < object->pointCount; ++index) {
            const float candidate = ScenInteractionSquareDelta(object->talkPoints + index, &player, &delta);
            if (squaredDistance > candidate) {
                squaredDistance = candidate;
                object->nearestPoint = object->talkPoints + index;
            }
        }
    }
    offset = ((int16_t)(object->scriptSlot * sizeof(ScntScriptSlot)));
    range = ((const ScntScriptSlot *)(((const SHEN_BYTE *)(&g_scntScriptSlots[0])) + offset))->range;
    if (range > squaredDistance) {
        direction = Shenmue_Atan2Fixed(delta.x, delta.z);
        if (g_scenInteractionInput.playerInputMode) {
            playerYaw = ((uint16_t)(CHAR_GetLocalYaw(ryo)));
        } else {
            map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            playerYaw = ((uint16_t)(SCEN_GetBoneFacingYaw(map->ryo, 3, 6)));
        }
        reverseDirection = ((uint16_t)(direction + 0x8000U));
        facingDifference = direction > playerYaw ? direction - playerYaw : playerYaw - direction;
        if (facingDifference >= 0x8000U)
            facingDifference = ((uint16_t)(-facingDifference));
        if (object->interactionAngleMode == 1) {
            relative = ((uint16_t)(reverseDirection - object->interactionAngleMinimum));
            if (relative > ((uint16_t)(object->interactionAngleMaximum - object->interactionAngleMinimum)))
                goto publish;
        } else if (object->interactionAngleMode == 2 && character) {
            relative = ((uint16_t)(reverseDirection - CHAR_GetLocalYaw(character) - object->interactionAngleMinimum));
            if (relative > ((uint16_t)(object->interactionAngleMaximum - object->interactionAngleMinimum)))
                goto publish;
        }
        if (g_scenInteractionInput.playerInputMode) {
            if (g_scenInteractionInput.playerInputCode <= 15) {
                cone = 110.0f;
            } else if (g_scenInteractionInput.playerInputCode <= 26) {
                cone = 70.0f;
            } else {
                g_scenInteractionInput.focusedObjectActive = 0;
                return 0;
            }
        } else {
            cone = 90.0f;
        }
        coneAngle = ((uint16_t)(((int32_t)((cone * 8192.0f) / 45.0f))));
        if (((uint16_t)(coneAngle + direction - playerYaw)) <= 0x8000U) {
            if (squaredDistance - object->interactionDistance < 0.099999994f) {
                if (!SCEN_IsLineOfSightBlocked(&target, &player)) {
                    result = 1;
                    g_scenInteractionInput.focusedObjectActive = 1;
                }
            } else {
                if (!SCEN_IsLineOfSightBlocked(&target, &player)) {
                    result = 1;
                    g_scenInteractionInput.focusedObjectActive = 1;
                }
            }
        }
    } else {
        if (object->u.runtimeFlagBytes[3] & 0x40U)
            return 1;
        if (object->walkAwayReply) {
            object->savedInstructionPtr = object->instructionPtr;
            object->instructionPtr = object->walkAwayReply;
            object->u.runtimeFlagBytes[3] |= 0x40U;
            SCNT_Core(object);
            object->walkAwayReply = nullptr;
        }
        offset = ((int16_t)(object->scriptSlot * sizeof(ScntScriptSlot)));
        range = ((const ScntScriptSlot *)(((const SHEN_BYTE *)(&g_scntScriptSlots[0])) + offset))->range;
        if (!(range + 5.0f > squaredDistance)) {
            object->u.runtimeFlagBytes[3] &= 0xfbU;
            object->u.runtimeFlagBytes[1] |= 0x20U;
        }
    }
publish:
    *distance = squaredDistance;
    *angle = facingDifference;
    return result;
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t SCEN_IsLineOfSightBlocked(const Vector3 *target, const Vector3 *player);

int32_t SCEN_IsCharacterOnExcludedStairs(uint32_t name);

int32_t ScenCalcCharacterInRange(ScenRuntimeObject *object, float *distance, uint16_t *angle);

int32_t SCEN_IsHelpConversationAvailable() {
    const ScenRuntimeObject *const object = g_scenarioFunctionWork ? g_scenarioFunctionWork->activeObject : nullptr;
    if (!object || object->runtimeState == 3 || SCEN_IsExplicitlyRequested(object->name))
        return 0;
    if (g_scenFocusState) {
        float distance;
        int32_t state;
        return SCEN_IsFocusedInteractionReady(&distance, &state);
    }
    return 1;
}

int32_t SCEN_IsFocusedInteractionReady(float *distance, int32_t *state) {
    if (!SRCH_ExecuteCommand(6) &&
        (!g_scenarioFunctionWork || !g_scenarioFunctionWork->activeObject || g_scenarioFunctionWork->nearestInteractionAngle > 0x2aaa))
        return 0;
    *distance = 0.0f;
    *state = 0;
    return 1;
}

int32_t SCEN_InteractiveObjects_float_int32_t(float *distances, int32_t *states) {
    int32_t selected;
    float bestDistance;
    uint16_t bestAngle;
    int32_t count;
    int32_t index;
    if (g_scenarioFunctionWork->activeObject) {
        const uint32_t focused = SRCH_ExecuteCommand(6);
        if (focused) {
            int32_t index;
            if (focused != g_scenarioFunctionWork->activeObject->name) {
                int32_t index;
                g_scenarioFunctionWork->activeObject->walkAwayReply = nullptr;
                for (index = 0; index < g_scenarioFunctionWork->objectCount; ++index) {
                    if (g_scenarioFunctionWork->objects[((int16_t)(index))].name == focused) {
                        g_scenarioFunctionWork->activeObject = &(g_scenarioFunctionWork->objects[((int16_t)(index))]);
                        g_scenarioFunctionWork->activeObjectName = focused;
                        break;
                    }
                }
            }
            for (index = 0; index < g_scenarioFunctionWork->objectCount; ++index) {
                ScenRuntimeObject *object = &(g_scenarioFunctionWork->objects[((int16_t)(index))]);
                if (&(*object) == g_scenarioFunctionWork->activeObject) {
                    float distance;
                    uint16_t angle;
                    const int32_t state = ScenCalcCharacterInRange(object, &distance, &angle);
                    distances[index] = distance;
                    states[index] = state;
                    if (state > 0)
                        return index;
                }
            }
        }
    }
    selected = -1;
    bestDistance = 1000.0f;

    count = 0;
    for (index = 0; index < g_scenarioFunctionWork->objectCount; ++index) {
        ScenRuntimeObject *object = &(g_scenarioFunctionWork->objects[((int16_t)(index))]);
        float distance;
        uint16_t angle;
        const int32_t state = ScenCalcCharacterInRange(object, &distance, &angle);
        distances[index] = distance;
        states[index] = state;
        if (state > 0) {
            if (count < 8)
                g_scenSearchCharacters[count++] = object->name;
            if (distance < bestDistance) {
                selected = index;
                bestDistance = distance;
                bestAngle = angle;
            }
        }
    }
    g_scenSearchCharacters[count] = 0;
    g_scenarioFunctionWork->nearestInteractionDistance = bestDistance;
    g_scenarioFunctionWork->nearestInteractionAngle = bestAngle;
    return selected;
}

void SCNF_UpdateObjectActivation(ScenRuntimeObject *object, int32_t state, float unused0) {
    const ScenRuntimeObject *const active = g_scenarioFunctionWork->activeObject;
    if (active && active != object) {
        *((uint16_t *)(&object->u.runtimeFlagBytes[2])) &= 0xffdfU;
        return;
    }
    if (state == 2)
        state = 0;
    if (state < 0)
        return;
    if (object->u.bits.bit18)
        state = 1;
    if (object->u.runtimeFlagBytes[3] & 0x40U)
        state = 1;
    if (!state) {
        if (object->walkAwayReply) {
            if (SCEN_PlayerAllowsInteraction() && (navGetMovementAnimationFrames() > 0 || navGetActiveAnimationFrames() > 0)) {
                state = 1;
                g_scenarioFunctionWork->u.flagBytes[1] |= 0x40U;
                object->savedInstructionPtr = object->instructionPtr;
                object->instructionPtr = object->walkAwayReply;
                *((uint16_t *)(&object->u.runtimeFlagBytes[2])) |= 0x4000U;
            }
            object->walkAwayReply = nullptr;
        } else {
            if (object->u.bits.bit10) {
                if (g_scenarioFunctionWork->activeObjectName == object->name) {
                    g_scenarioFunctionWork->activeObjectName = 0;
                    g_scenarioFunctionWork->activeObject = nullptr;
                    g_scenarioFunctionWork->u.flagBytes[1] &= 0xbfU;
                }
                *((uint16_t *)(&object->u.runtimeFlagBytes[0])) &= 0xfbffU;
                SCNF_LogStateChange(object, -7);
                FinalizeScenRuntimeObject_s1(object);
            }
            *((uint16_t *)(&object->u.runtimeFlagBytes[0])) &= 0xf7ffU;
        }
    }
    if (state) {
        if (g_scenarioFunctionWork->activeObject && g_scenarioFunctionWork->activeObjectName != object->name &&
            g_scenarioFunctionWork->activeObject->u.bits.bit11)
            state = 0;
        if (state) {
            if (!(object->u.bits.bit10)) {
                SCNF_LogStateChange(object, -6);
                *((uint16_t *)(&object->u.runtimeFlagBytes[0])) |= 0x400U;
            }
            *((uint16_t *)(&object->u.runtimeFlagBytes[0])) |= 0x800U;
            g_scenarioFunctionWork->u.flagBytes[3] |= 4U;
            g_scenarioFunctionWork->activeObjectName = object->name;
            g_scenarioFunctionWork->activeObject = object;
        }
    }
}

void SCNF_LogStateChange(const ScenRuntimeObject *object, int32_t eventCode) {
    uint32_t event[2];
    event[0] = object->name;
    event[1] = ((uint32_t)(eventCode));
    EnqueueScenarioRelationData(g_scenarioFunctionWork->scnaRelationHandle, event, sizeof(event));
}

int32_t SCEN_PlayerAllowsInteraction() {
    return ShouldRun() && ((uint8_t)(UI_GetInputMode())) == 7 && !((uint8_t)(GetNotebookHelpOverrideActive())) && !((int8_t)(g_tmexValHigh)) &&
        (!CAME_IsAnalogPressureActive() || CAME_GetAuthorGameState() || SRCH_ExecuteCommand(6)) && SRCH_ExecuteCommand(3) < 0;
}
#endif

int32_t SCEN_IsLineOfSightBlocked(const Vector3 *target, const Vector3 *player) {
    uint8_t filtered[32];
    uint8_t mask[32];
    Vector3 localPlayer;
    Vector3 localTarget;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(ryo));

    CopyAndClearCollisionMaskBit(filtered, MAPCTRL_GetCollisionMask(), 9);
    CopyAndClearCollisionMaskBit(mask, filtered, 7);

    CHAR_WorldToLocalPoint(ryo, player, &localPlayer);
    CHAR_WorldToLocalPoint(ryo, target, &localTarget);
    {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
CollisionLineQuery query = {0};
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
        CollisionLineQuery query;
#endif
    query.mode = 1;
    query.end.x = localPlayer.x;
    query.end.y = localPlayer.z;
    query.start.x = localTarget.x;
    query.start.y = localTarget.z;
    return ((int8_t)(ExecuteMathFnWrapper(&query, mask)));

}
}

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void SCNF_LogStateChange(const ScenRuntimeObject *object, int32_t eventCode) {
    uint32_t event[2] = {0};
    event[0] = object->name;
    event[1] = ((uint32_t)(eventCode));
    EnqueueScenarioRelationData(g_scenarioFunctionWork->scnaRelationHandle, event, sizeof(event));
}

void SCNF_UpdateObjectActivation(ScenRuntimeObject *object, int32_t state, float distance) {
    ScenRuntimeObject *const active = g_scenarioFunctionWork->activeObject;
    if (active && active != object) {
        object->u.runtimeFlagBytes[2] &= 0xefU;
        return;
    }
    if (state == 2)
        state = 0;
    if (state < 0)
        return;
    if (object->u.runtimeFlagBytes[2] & 2U)
        state = 1;
    if (!state) {
        if (object->u.runtimeFlagBytes[1] & 2U) {
            if (g_scenarioFunctionWork->activeObjectName == object->name) {
                g_scenarioFunctionWork->activeObjectName = 0;
                g_scenarioFunctionWork->activeObject = nullptr;
                g_scenFocusedObjectActive = 0;
                g_scenFocusedObjectName = 0;
            }
            object->u.runtimeFlagBytes[1] &= 0xfdU;
            SCNF_LogStateChange(object, -7);
            FinalizeScenRuntimeObject(object);
        }
        if (object->u.runtimeFlagBytes[0] & 4U)
            g_scenarioFunctionWork->u.flagBytes[2] |= 4U;
        object->u.runtimeFlagBytes[1] &= 0xfbU;
    }
    if (state) {
        if (g_scenarioFunctionWork->activeObject && g_scenarioFunctionWork->activeObjectName != object->name &&
            (g_scenarioFunctionWork->activeObject->u.runtimeFlagBytes[1] & 4U))
            state = 0;
        if (state) {
            if (!(object->u.runtimeFlagBytes[1] & 2U)) {
                SCNF_LogStateChange(object, -6);
                object->u.runtimeFlagBytes[1] |= 2U;
            }
            object->u.runtimeFlagBytes[1] |= 4U;
            g_scenarioFunctionWork->u.flagBytes[3] |= 4U;
            g_scenarioFunctionWork->activeObjectName = object->name;
            g_scenFocusedObjectActive = 1;
            g_scenFocusedObjectName = object->name;
            g_scenarioFunctionWork->activeObject = object;
        }
    }
    object->interactionDistance = distance;
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t SCEN_IsCharacterOnScreen(const ScenRuntimeObject *object) {
    Vector3 position;
    Vector2 screen;
    Character *const character = CHID_Find(g_scenarioFunctionWork->scenarioTask, object->name);
    if (!character)
        return 0;

    CHAR_GetPosition(character, &position);
    UpdateWorldToScreenMatrix();

    ProjectWorldPointToScreen(&position, &screen);
    return screen.x > -40.0f && screen.x < 680.0f;
}

int32_t SCEN_IsCharacterOnExcludedStairs(uint32_t name) {
    const shen_name area = g_areaIdCopy;
    if (area == SHEN_NAME4('D', '0', '0', '0') || area == SHEN_NAME4('J', 'U', '0', '0') || area == SHEN_NAME4('J', 'D', '0', '0') ||
        area == SHEN_NAME4('J', 'H', 'D', '0') || area == SHEN_NAME4('D', 'Y', 'K', 'Z') || area == SHEN_NAME4('D', 'M', 'A', 'J')) {
        KaidanOccupancyEntry *entry;
        for (entry = KDAN_BeginOccupancy(); entry; entry = KDAN_NextOccupancy()) {
            if (SHEN_NAME_VALUE(entry->charaId) == name)
                return 1;
        }
    }
    return 0;
}

int32_t ScenCalcCharacterInRange(ScenRuntimeObject *object, float *distance, uint16_t *angle) {
    int32_t result;
    int32_t index;
    Character *ryo;
    Character *character;
    Vector3 target;
    Vector3 player;
    float squaredDistance;
    float candidate;
    float dx;
    float dy;
    float dz;
    float vertical;
    uint16_t facingDifference;
    int32_t direction;
    int32_t playerYaw;
    int32_t relative;
    int16_t offset;
    facingDifference = 0xffffU;
    result = 0;
    if (!object)
        return -1;
    ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!ryo)
        return -1;
    character = CHID_Find(g_scenarioFunctionWork->scenarioTask, object->name);
    if (!character && !object->pointCount)
        return -1;
    if (!SCEN_PlayerAllowsNormalInteraction())
        return 0;

    if (!object->pointCount) {
        CHAR_GetPosition(character, &target);
        CHAR_GetPosition(ryo, &player);
        dx = target.x - player.x;
        dy = target.y - player.y;
        dz = target.z - player.z;
        if (1.1920929e-07f > SHEN_FABS(dx))
            dx = 0.0f;
        if (1.1920929e-07f > SHEN_FABS(dy))
            dy = 0.0f;
        if (1.1920929e-07f > SHEN_FABS(dz))
            dz = 0.0f;
        squaredDistance = SHEN_FMA(dz, dz, SHEN_FMA(dx, dx, dy * dy));
        vertical = dy < 0.0f ? -dy : dy;
        if (vertical > g_animatedSequencePlayDistance)
            squaredDistance = 99999.0f;
    } else {
        CHAR_GetPosition(ryo, &player);
        squaredDistance = 99999.0f;
        object->nearestPoint = nullptr;
        for (index = 0; index < object->pointCount; ++index) {
            dx = object->talkPoints[index].x - player.x;
            dy = object->talkPoints[index].y - player.y;
            dz = object->talkPoints[index].z - player.z;
            if (1.1920929e-07f > SHEN_FABS(dx))
                dx = 0.0f;
            if (1.1920929e-07f > SHEN_FABS(dy))
                dy = 0.0f;
            if (1.1920929e-07f > SHEN_FABS(dz))
                dz = 0.0f;
            candidate = SHEN_FMA(dz, dz, SHEN_FMA(dx, dx, dy * dy));
            vertical = dy < 0.0f ? -dy : dy;
            if (vertical > g_animatedSequencePlayDistance)
                candidate = 99999.0f;
            if (squaredDistance > candidate) {
                squaredDistance = candidate;
                object->nearestPoint = object->talkPoints + index;
            }
        }
    }
    if (object->runtimeState != 3 && !SRCH_ExecuteCommand(6) && !SCNF_GetConversationBusyFlags() && !SCEN_IsCharacterOnScreen(object))
        squaredDistance = 99999.0f;
    offset = ((int16_t)(object->scriptSlot * sizeof(ScntScriptSlot)));
    if (((const ScntScriptSlot *)(((const SHEN_BYTE *)(&g_scntScriptSlots[0])) + offset))->range > squaredDistance) {
        direction = Shenmue_Atan2NegatedFixed(dx, dz);
        playerYaw = CHAR_GetLocalYaw(ryo);
        relative = direction + 0x8000;
        facingDifference = ((uint16_t)(direction)) > ((uint16_t)(playerYaw)) ? ((uint16_t)(direction)) - ((uint16_t)(playerYaw))
                                                                            : ((uint16_t)(playerYaw)) - ((uint16_t)(direction));
        if (facingDifference >= 0x8000U)
            facingDifference = ((uint16_t)(-facingDifference));
        if (object->runtimeState != 3) {
            if (object->interactionAngleMode == 1) {
                if (((uint16_t)(relative - object->interactionAngleMinimum)) > ((uint16_t)(object->interactionAngleMaximum - object->interactionAngleMinimum)))
                    goto publish;
            } else if (object->interactionAngleMode == 2 && character) {
                relative -= CHAR_GetLocalYaw(character);
                if (((uint16_t)(relative - object->interactionAngleMinimum)) > ((uint16_t)(object->interactionAngleMaximum - object->interactionAngleMinimum)))
                    goto publish;
            }
        }
        if (((uint16_t)(direction - playerYaw + 0x4000)) <= 0x8000U && !SCEN_IsLineOfSightBlocked(&target, &player) &&
            !CheckVectorIntersectionWithMaxAngleAndIterate(&target, &player) && checkCharacterDistanceFromCoords(object->name, 0.29999999f) &&
            !SCEN_IsCharacterOnExcludedStairs(object->name))
            result = 1;
    } else if (!(((const ScntScriptSlot *)(((const SHEN_BYTE *)(&g_scntScriptSlots[0])) + offset))->range + 5.0f > squaredDistance)) {
        *((uint16_t *)(&object->u.runtimeFlagBytes[2])) &= 0xfbffU;
        *((uint16_t *)(&object->u.runtimeFlagBytes[2])) |= 1U;
    }
publish:
    *distance = squaredDistance;
    *angle = facingDifference;
    return result;
}
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include "platform/dc/sdk_dc.h"

int32_t SCEN_GetBoneFacingYaw(Character *character, int32_t firstBone, int32_t secondBone) {
    float dz;
    float dx;
    Vector3 first;
    Vector3 second;
#if SHENMUE_IS_S1
    MOTM_GetWorldNodePosition(character, firstBone, &first);
    MOTM_GetWorldNodePosition(character, secondBone, &second);
#else
    mtwkGetCharaBonePosition(character, firstBone, &first);
    mtwkGetCharaBonePosition(character, secondBone, &second);
#endif
    if (first.x == second.x && first.z == second.z)
        return charaGetWorldYaw(character);
    dz = first.z - second.z;
    dx = first.x - second.x;
#if SHENMUE_IS_S1
    return ((int16_t)(Shenmue_Atan2Fixed(dx, dz)));
#else
    return ((int16_t)(ArcTan2Fixed(dx, dz)));
#endif
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint8_t kScenInteractionPriorities[9] = {1, 2, 4, 2, 3, 6, 4, 5, 7};
#endif
