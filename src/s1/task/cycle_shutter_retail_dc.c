#include "shenmue_dc.h"
#include "s1/task/cycle_shutter_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/cycle_man_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/cycle_file_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/collision_dc.h"
#include <mathf.h>

ShutterFile *g_shutterFile;
ShutterState *g_shutterStates;
shen_name g_shutterArea;
int32_t g_shutterCount;
Vector3 g_shopExitPosition;
int32_t g_shopExitYaw;
int32_t g_shopExitPublished;

int32_t LoadSHUT() {
    int32_t index;
    const ShutterDefinition *source;
    g_shutterFile = ((ShutterFile *)(FindFileSection(nullptr, CYCLE_SHUT)));
    if (!g_shutterFile) {
        g_shutterStates = nullptr;
        g_shutterCount = 0;
        return 1;
    }
    g_shutterCount = g_shutterFile->count;
    if (!g_shutterCount) {
        g_shutterStates = nullptr;
        return 1;
    }
    source = g_shutterFile->definitions;
    g_shutterArea = g_shutterFile->area;
    g_shutterStates = ((ShutterState *)(HLib_AllocHeapMemBlock(g_shutterCount * sizeof(ShutterState), SHEN_NAME_VALUE(CYCLE_SHUT))));
    if (g_shutterStates)
        HLib_KeepMemBlockOnReset(g_shutterStates);
    for (index = 0; index < g_shutterCount; ++index) {
        g_shutterStates[index].name = source[index].name;
        g_shutterStates[index].model = source[index].model;
        g_shutterStates[index].position = source[index].position;
        g_shutterStates[index].target = source[index].target;
        g_shutterStates[index].angle1 = ((uint32_t)(((int32_t)((source[index].angle1Degrees * 8192.0f) / 45.0f)))) & 0xffffU;
        g_shutterStates[index].angle2 = ((uint32_t)(((int32_t)((source[index].angle2Degrees * 8192.0f) / 45.0f)))) & 0xffffU;
        g_shutterStates[index].height = source[index].position.y;
        g_shutterStates[index].step = 0.0f;
        g_shutterStates[index].startHeight = source[index].position.y;
        g_shutterStates[index].targetHeight = source[index].heightOffset + source[index].position.y;
        g_shutterStates[index].exitEnabled = source[index].exitEnabled;
        g_shutterStates[index].exitPosition = source[index].exitPosition;
        g_shutterStates[index].angle3 = ((uint32_t)(((int32_t)((source[index].angle3Degrees * 8192.0f) / 45.0f)))) & 0xffffU;
        g_shutterStates[index].lastDispatchTime = 0;
        g_shutterStates[index].cycleIndex = ((uint32_t)(index + 1));
        g_shutterStates[index].state = 0;
    }
    return 1;
}

void CCOW_GetExtents(Character *character, Vector3 *extents);
static void PublishShutterCollision(const Vector3 *position, uint32_t yaw, float halfWidth, float halfDepth, uint32_t sides);

int32_t ControlShopShutter(shen_name name, int32_t mode, int32_t priority) {
    int32_t selected;
    int32_t index;
    int32_t skip;
    int32_t odd;
    uint32_t focusedId;
    Character *character;
    Vector3 position;
    uint32_t shapeValues[4];
    CollisionPointQueryOutputs outputs;
    CollisionPointQueryOutputs *query;
    uint32_t *shapes;
    skip = 0;
    selected = -1;
    if (!g_shutterCount)
        return 0;
    query = &outputs;
    shapes = shapeValues;
    for (index = 0; index < 4; ++index)
        (&query->value4)[index] = &shapes[index];
    if (!SHEN_NAME_VALUE(name))
        return 0;
    for (index = 0; index < g_shutterCount; ++index)
        if (g_shutterStates[index].name == name) {
            selected = index;
            index = g_shutterCount;
        }
    if (selected == -1)
        return 0;
    if (mode <= 3) {
        focusedId = SCEN_GetInteractionCharacterId();
        odd = mode & 1;
        if (focusedId) {
            character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, focusedId);
            if (character)
                CHAR_GetPosition(character, &position);
            else
                focusedId = 0;
        }
        if (odd == 1 && focusedId && CheckIsPointIntersectWith(&position, query, SHEN_NAME4('I', 'N', 'S', 'H')) &&
            shapes[0] == g_shutterStates[selected].cycleIndex)
            return 1;
        character = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
        if (character)
            CHAR_GetPosition(character, &position);
        else
            skip = 1;
        if (!skip && g_shutterStates[selected].exitEnabled && odd == 1 && CheckIsPointIntersectWith(&position, query, SHEN_NAME4('I', 'N', 'S', 'H')) &&
            shapes[0] == g_shutterStates[selected].cycleIndex) {
            g_shopExitPosition = g_shutterStates[selected].exitPosition;
            g_shopExitYaw = ((int32_t)(g_shutterStates[selected].angle3));
            g_shopExitPublished = 1;
            return 1;
        }
    }
    if (mode >= 4) {
        if (g_shutterStates[selected].lastDispatchTime > priority)
            return 0;
        g_shutterStates[selected].lastDispatchTime = priority;
    }
    switch (mode) {
    case 0:
    case 2:
        g_shutterStates[selected].step = 0.01f;
        if (((int8_t)(g_shutterStates[selected].state)) == 2)
            return 0;
        return 1;
    case 1:
    case 3:
        g_shutterStates[selected].step = -0.01f;
        if (!g_shutterStates[selected].state)
            return 0;
        return 1;
    case 4:
    case 6:
        g_shutterStates[selected].position.y = g_shutterStates[selected].targetHeight;
        g_shutterStates[selected].state = 2;
        return 0;
    case 5:
    case 7:
        g_shutterStates[selected].position.y = g_shutterStates[selected].startHeight;
        g_shutterStates[selected].state = 0;
        return 0;
    default:
        return 1;
    }
}

void DispatchCycleShutterCommand(MobjCycle *cycle, const uint32_t *command, int32_t time) {
#if defined(SHENMUE_S1_SHC)
    const struct ShutterCommand *args = (const struct ShutterCommand *)command;
    cycle->morsRequest = (int32_t)args->name;
    cycle->morsCommandStatus = args->mode;
    ControlShopShutter(args->name, (int32_t)(args->mode + 4U), time);
#else
    cycle->morsRequest = ((int32_t)(command[1]));
    cycle->morsCommandStatus = command[2];
    ControlShopShutter(((shen_name)(command[1])), ((int32_t)(command[2] + 4U)), time);
#endif
}

int32_t GetShopExitTransform(Vector3 *position, int32_t *yaw) {
#if defined(SHENMUE_S1_SHC)
    *position = g_shopExitPosition;
#else
    position->x = g_shopExitPosition.x;
    position->y = g_shopExitPosition.y;
    position->z = g_shopExitPosition.z;
#endif
    *yaw = g_shopExitYaw;
    return g_shopExitPublished;
}

void ClearShopExitTransform() {
    g_shopExitPublished = 0;
}

void UpdateShopShutters() {
    int32_t index;
    Character *primary;
    Character *secondary;
    Vector3 dimensions;
    if (!g_shutterCount)
        return;
    for (index = 0; index < g_shutterCount; ++index) {
        g_shutterStates[index].position.y += g_shutterStates[index].step;
        g_shutterStates[index].step = 0.0f;
        if (g_shutterStates[index].position.y <= g_shutterStates[index].startHeight) {
            g_shutterStates[index].state = 0;
            g_shutterStates[index].position.y = g_shutterStates[index].startHeight;
        } else if (g_shutterStates[index].position.y >= g_shutterStates[index].targetHeight) {
            g_shutterStates[index].state = 2;
            g_shutterStates[index].position.y = g_shutterStates[index].targetHeight;
        } else {
            g_shutterStates[index].state = 1;
        }
    }
    if (g_areaIdCopy != g_shutterArea)
        return;
    for (index = 0; index < g_shutterCount; ++index) {
        primary = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME_VALUE(g_shutterStates[index].name));
        if (SHEN_NAME_VALUE(g_shutterStates[index].model))
            secondary = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME_VALUE(g_shutterStates[index].model));
        else
            secondary = nullptr;
        if (primary) {
            if ((int8_t)g_shutterStates[index].state != 2) {
                CHAR_SetMotionFlags(primary, 0, 1);
                CHAR_SetWorldPosition(primary, &g_shutterStates[index].position);
                CHAR_SetWorldYaw(primary, g_shutterStates[index].angle1);
                CCOW_GetExtents(primary, &dimensions);
                PublishShutterCollision(&g_shutterStates[index].position, g_shutterStates[index].angle1, dimensions.z, dimensions.x, g_shutterStates[index].exitEnabled);
            } else {
                CHAR_SetMotionFlags(primary, 0, 0);
            }
        }
        if (secondary) {
            if (SHEN_NAME_VALUE(g_shutterStates[index].model) && g_shutterStates[index].state) {
                CHAR_SetMotionFlags(secondary, 0, 1);
                CHAR_SetWorldPosition(secondary, &g_shutterStates[index].target);
                CHAR_SetWorldYaw(secondary, g_shutterStates[index].angle2);
            } else {
                CHAR_SetMotionFlags(secondary, 0, 0);
            }
        }
    }
}

uint32_t GetShutterNameByIndex(int32_t index) {
    if (!g_shutterCount)
        return 0;
#if defined(SHENMUE_S1_SHC)
    if (g_areaIdCopy != g_shutterArea)
#else
    if (g_areaId != g_shutterArea)
#endif
        return 0;
    if ((index >= g_shutterCount) | (index < 0))
        return 0;
    return SHEN_NAME_VALUE(g_shutterStates[index].name);
}

static void PublishShutterCollision(const Vector3 *position, uint32_t yaw, float halfWidth, float halfDepth, uint32_t sides) {
    float sine;
    float cosine;
    uint32_t edge;
    SHEN_CONSTEXPR float thickness = 0.01f;
    if (sides == 0 || sides == 15) {
        AddIntersectionVolume(position->x, position->y, position->z, yaw, halfWidth, halfDepth, 0.0f);
        return;
    }
    sine = sin_fixed16(((int16_t)(yaw)));
    cosine = cos_fixed16(((uint16_t)(yaw)));
    for (edge = 0; edge < 4; ++edge) {
        uint16_t phase;
        float x;
        float z;
        Vector3 centre;
        if (!(sides & (1U << edge)))
            continue;
        phase = ((uint16_t)(edge * 0x4000U));
        x = sin_fixed16(((int16_t)(phase))) * halfDepth;
        z = cos_fixed16(phase) * halfWidth;
        centre = *position;
        centre.x += cosine * x - sine * z;
        centre.z += SHEN_FMA(cosine, z, sine * x);
        AddIntersectionVolume(centre.x, centre.y, centre.z, yaw, edge & 1 ? halfWidth : thickness, edge & 1 ? thickness : halfDepth, 0.0f);
    }
}

int32_t ResolveShopExitForArea(shen_name area, Vector3 *position, int32_t *yaw) {
    uint32_t shapeValues[4];
    CollisionPointQueryOutputs outputs;
    CollisionPointQueryOutputs *query;
    uint32_t *shapes;
    int32_t index;
    int32_t shutter;
    int32_t result;
    Character *character;
    result = -1;
    if (area != g_shutterArea)
        return -1;
    character = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!character)
        return -1;
    CHAR_GetPosition(character, position);
    *yaw = charaGetWorldYaw(character);
    query = &outputs;
    shapes = shapeValues;
    for (index = 0; index < 4; ++index)
        (&query->value4)[index] = &shapes[index];
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    if (CheckIsPointIntersectWith(position, query, SHEN_NAME4('I', 'N', 'S', 'H'))) {
        shutter = ((int32_t)(shapes[0])) - 1;
        if (shutter >= 0) {
            if (g_shutterStates[shutter].exitEnabled) {
                *position = g_shutterStates[shutter].exitPosition;
                *yaw = ((int32_t)(g_shutterStates[shutter].angle3));
                if (((int8_t)(g_shutterStates[shutter].state)) != 2)
                    result = 1;
                else
                    result = 0;
            }
        }
    }
    return result;
}

#endif
