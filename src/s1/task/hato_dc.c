#include "shenmue_dc.h"

#include "s1/task/hato_dc.h"
#include "s1/boot_dc.h"
#include "s1/file_loader_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/initialization_dc.h"
#include "s1/game_display_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/shadow_volume_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/motion_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/drwp_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/sond_dc.h"
#include "common/types_dc.h"

#include <mathf.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

extern int32_t g_actNumber;

HatoTaskData *TempHATO = nullptr;
int32_t g_bHatoEnabled = 0;
int16_t g_hato_ticks = 0;

enum { kUpdatePending = 0x8000U };
enum { kHatoAllocationSize = 0x4d8 };
static constexpr float kStepSize = 0.19999999f;

static SHEN_ARRAY(PackModel *, 4, g_hatoModelOwners) = SHEN_ZERO;

static float DistanceXZ(SHEN_CREF(Vector3) lhs, SHEN_CREF(Vector3) rhs) noexcept {
    const float dx = lhs.x - rhs.x;
    const float dz = lhs.z - rhs.z;
    return SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
}

static int32_t NativeAtanQuotient(float numerator, float denominator) {
    return ((int32_t)(SHEN_ATAN(numerator / denominator) * 65536.0f / 6.2831855f + 0.5f));
}

static uint16_t NativeFixedAtan2(float value, float direction) {
    if (direction < value) {
        if (direction < -value) {
            return direction == 0.0f ? 0x8000U : ((uint16_t)(NativeAtanQuotient(value, direction) + 0x8000));
        }
        return value == 0.0f ? 0x4000U : ((uint16_t)(0x4000 - NativeAtanQuotient(direction, value)));
    }
    if (direction < -value) {
        return value == 0.0f ? 0xc000U : ((uint16_t)(0xc000 - NativeAtanQuotient(direction, value)));
    }
    return direction == 0.0f ? 0U : ((uint16_t)(NativeAtanQuotient(value, direction)));
}

static float CalculatePigeonAngle(SHEN_CREF(Vector3) target, SHEN_CREF(Vector3) pigeon, int32_t angle) noexcept {
    Vector3 delta;
    delta.x = target.x - pigeon.x;
    delta.y = 0.0f;
    delta.z = target.z - pigeon.z;
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(-angle);
    Matrix4x4_TransformPoint(&delta, &delta);
    Matrix4x4_Pop(1);
    return ((float)(Shenmue_Atan2Fixed(-delta.z, delta.x))) / 182.044434f + -90.0f;
}

static bool IsPointNearSegmentXZ(SHEN_CREF(Vector3) start, SHEN_CREF(Vector3) end, SHEN_CREF(Vector3) point, float distance) noexcept {
    float dx;
    float dz;
    float segmentX;
    float segmentZ;
    float projection;
    if (start.x == end.x && start.z == end.z)
        return true;
    dx = point.x - start.x;
    dz = point.z - start.z;
    if (distance > SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz))) {
        dx = point.x - end.x;
        dz = point.z - end.z;
        if (distance > SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz)))
            return true;
    }
    segmentX = end.x - start.x;
    segmentZ = end.z - start.z;
    projection = SHEN_FMA(segmentX, point.x - start.x, segmentZ * (point.z - start.z)) / SHEN_FMA(segmentX, segmentX, segmentZ * segmentZ);
    if (0.0f > projection || projection > 1.0f)
        return false;
    dx = SHEN_FMA(projection, end.x - start.x, start.x) - point.x;
    dz = SHEN_FMA(projection, end.z - start.z, start.z) - point.z;
    if (SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz)) > distance)
        return false;
    return true;
}

static MapControlData *CurrentMapControl() noexcept {
    return g_mapControlTask && g_mapControlTask->task_data_ptr ? ((MapControlData *)(g_mapControlTask->task_data_ptr)) : nullptr;
}

static Character *CurrentRyo() noexcept {
    MapControlData *const control = CurrentMapControl();
    return control ? ((Character *)(control->ryo)) : nullptr;
}

static Vector3 CharacterPosition(Character *character) noexcept {
    Vector3 position;
    CHAR_GetLocalPosition(character, &position);
    return position;
}

static void PlayTakeoffSound(const Vector3 *position) {
    Execute3DSoundCommand(0x705a9U, 4U, position, 4.0f, 40.0f, 0U);
}

static float ApplyCharacterAvoidance(HatoEntity *entity, float *averageAngle) {
    Vector3 target;
    float result;
    const Vector3 *next;
    int32_t angleCount = 0;
    bool first = true;
    float angleSum = 0.0f;
    (*averageAngle) = 0.0f;

    navGetPlayerPosition(&target);

    for (;;) {
        Vector3 position;
        position = entity->position;
        entity->pitch = 0;
        entity->roll = 0;
        result = DistanceXZ(target, position);
        if (2.5f > result) {
            float direction;
            if (entity->state != 4U) {
                if (1.5f > result) {
                    entity->state = 4;
                    if (!(g_hato_ticks > 0)) {
                        PlayTakeoffSound(&position);
                        g_hato_ticks = 15;
                    }
                } else {
                    entity->state = 2;
                }
            }
            direction = CalculatePigeonAngle(target, position, entity->yaw);
            angleSum += direction;
            ++angleCount;
            if (direction > 0.0f && 180.0f > direction) {
                entity->yaw = entity->yaw - (((int32_t)((180.0f - direction) / 5.0f * 8192.0f / 45.0f)) & 0xffffffff);
            } else {
                if (0.0f > direction)
                    direction += 360.0f;
                direction += -180.0f;
                entity->yaw += ((int32_t)(direction / 5.0f * 8192.0f / 45.0f)) & 0xffffffff;
            }
            if (0.0f > ((float)(entity->yaw)))
                entity->yaw = ((int32_t)(((float)(entity->yaw)) + 65535.0f));
            else if (((float)(entity->yaw)) > 65535.0f)
                entity->yaw = ((int32_t)(((float)(entity->yaw)) - 65535.0f));
        } else {
            result = 255.0f;
        }
        if (first) {
            next = ((const Vector3 *)(GetFirstCollisionTransform()));
            first = false;
        } else {
            next = ((const Vector3 *)(GetNextCollisionTransform()));
        }
        if (!next)
            break;
        target = *next;
    }
    (*averageAngle) = angleCount != 0 ? angleSum / ((float)(angleCount)) : 0.0f;
    return result;
}

static void UpdateEntity(HatoEntity *entity, int32_t unused) {
    Vector3 center;
    Vector3 position;
    Vector3 ahead;
    Vector3 ryoPosition;
    float aheadX;
    float randomTurnDegrees;
    float stepX;
    float averageAngle;
    float proportion;
    float lastAvoidanceDistance;
    float ryoDistance;
    float alphaStep;
    float centerDistance;
    float targetAngle;
    float speed;
    float aheadZ;
    float stepZ;
    int32_t randomTurn;
    int32_t randomDelta;
    randomTurn = 0;
    navGetPlayerPosition(&ryoPosition);
    ryoDistance = DistanceXZ(ryoPosition, entity->position);
    alphaStep = 0.049999997f;
    if (ryoDistance > 30.0f && entity->alpha > 0.0f) {
        if ((entity->alpha -= alphaStep) > 0.0f) {
            entity->renderFlag = 0;
        } else {
            entity->alpha = 0.0f;
            entity->renderFlag = 1;
        }
    } else if (28.0f > ryoDistance || entity->alpha > 0.0f) {
        if (1.0f > entity->alpha)
            entity->alpha += alphaStep;
        else
            entity->alpha = 1.0f;
        entity->renderFlag = 1;
    } else {
        entity->renderFlag = 0;
        return;
    }

    if (entity->state == 4U && entity->flightAngle > 180.0f) {
        entity->flightAngle = 0.0f;
        entity->state = 3;
    }
    if (entity->state != 4U) {
        entity->state = 3;
        if (((int8_t)(entity->avoidanceTimer)) > 0)
            --entity->avoidanceTimer;
        else
            lastAvoidanceDistance = ApplyCharacterAvoidance(entity, &averageAngle);
    }

    position = entity->position;
    center = TempHATO->center;
    entity->pitch = 0;
    entity->roll = 0;
    centerDistance = DistanceXZ(center, position);
    if (centerDistance > TempHATO->maxDistance || ((int8_t)(entity->turnTimer)) <= 0) {
        if ((centerDistance - TempHATO->maxDistance) + -1.0f > 2.0f) {
            proportion = 1.0f;
        } else if (centerDistance > TempHATO->maxDistance) {
            if (lastAvoidanceDistance > 255.0f) {
                proportion = 19.0f * RandomFloat() + 1.0f;
                entity->turnTimer = (int32_t)(10.0f * RandomFloat() + 10.0f);
            } else {
                proportion = 5.0f * RandomFloat() + 3.0f;
                entity->avoidanceTimer = 30;
            }
        } else {
            randomTurn = 1;
            randomTurnDegrees = 4.0f * RandomFloat() + 3.0f;
        }
        targetAngle = CalculatePigeonAngle(center, position, entity->yaw);
        randomDelta = ((int32_t)(randomTurnDegrees * 8192.0f / 45.0f)) & 0xffffffff;
        if (targetAngle > 0.0f && 180.0f > targetAngle) {
            if (randomTurn)
                entity->yaw = entity->yaw + randomDelta;
            else
                entity->yaw = entity->yaw + (((int32_t)(targetAngle / proportion * 8192.0f / 45.0f)) & 0xffffffff);
        } else {
            if (0.0f > targetAngle)
                targetAngle += 360.0f;
            if (randomTurn)
                entity->yaw = entity->yaw - randomDelta;
            else
                entity->yaw = entity->yaw - (((int32_t)((360.0f - targetAngle) / proportion * 8192.0f / 45.0f)) & 0xffffffff);
        }
    }
    if (0.0f > ((float)(entity->yaw)))
        entity->yaw = ((int32_t)(((float)(entity->yaw)) + 65535.0f));
    else if (((float)(entity->yaw)) > 65535.0f)
        entity->yaw = ((int32_t)(((float)(entity->yaw)) - 65535.0f));

    if (entity->state == 4U) {
        aheadX = SinFixed(entity->yaw + 0x8000) * 4.0f;
        aheadZ = CosFixed(entity->yaw + 0x8000) * 4.0f;
        ahead.x = entity->position.x + aheadX;
        ahead.z = entity->position.z + aheadZ;
        if (IsPointNearSegmentXZ(entity->position, ahead, ryoPosition, 0.5f)) {
            targetAngle = CalculatePigeonAngle(ryoPosition, entity->position, entity->yaw);
            if (targetAngle > 0.0f && 180.0f > targetAngle)
                entity->yaw = entity->yaw - 1456;
            else
                entity->yaw = entity->yaw + 1456;
            if (0.0f > ((float)(entity->yaw)))
                entity->yaw = ((int32_t)(((float)(entity->yaw)) + 65535.0f));
            else if (((float)(entity->yaw)) > 65535.0f)
                entity->yaw = ((int32_t)(((float)(entity->yaw)) - 65535.0f));
        }
    }

    if (entity->state == 4U)
        speed = kStepSize;
    else if (255.0f > lastAvoidanceDistance || ((int8_t)(entity->avoidanceTimer)) > 0)
        speed = 0.089999996f;
    else
        speed = 0.015f;
    stepX = SinFixed(entity->yaw + 0x8000) * speed;
    stepZ = CosFixed(entity->yaw + 0x8000) * speed;
    entity->position.x += stepX;
    entity->position.z += stepZ;
    if (entity->state == 4U) {
        entity->flightAngle += 3.0f;
        entity->position.y = SinFixed(((int32_t)(entity->flightAngle * 8192.0f / 45.0f)) & 0xffff) + 0.11f;
    } else {
        entity->position.y = 0.11f;
    }
    if (((int8_t)(entity->turnTimer)) > 0)
        --entity->turnTimer;
    else
        entity->turnTimer = (int32_t)(10.0f * RandomFloat() + 10.0f);
}

static void AdvanceEntityAnimation(HatoEntity *entity) {
    if (entity->state & 3U) {
        entity->animationFrame += 0.3f;
        if (entity->animationFrame >= 7.0f)
            entity->animationFrame += -7.0f;
    } else if (entity->state & 2U) {
        entity->animationFrame += 1.0f;
        if (entity->animationFrame >= 7.0f)
            entity->animationFrame += -7.0f;
    } else if (entity->state & 4U) {
        entity->animationFrame += 2.0f;
        if (entity->animationFrame >= 12.0f)
            entity->animationFrame += -12.0f;
    }
}

static void ReleaseModels() {
    {
        uint32_t modelIndex;
        for (modelIndex = 0; modelIndex < sizeof(g_hatoModelOwners) / sizeof((g_hatoModelOwners)[0]); ++modelIndex) {
            PackModel **model = &(g_hatoModelOwners)[modelIndex];
            if ((*model))
                PAKF_ReleaseCharacterModel((*model));
            (*model) = nullptr;
        }
    }
}

static const Vector3 kHatoShadowScale = {0.19999999f, 0.19999999f, 0.19999999f};

int32_t HATO_Init() {
    const char *sceneRoot;
    void *modelFiles[4];
    TempHATO = ((HatoTaskData *)(HLib_AllocHeapMemBlock(kHatoAllocationSize, ((int32_t)(SHEN_NAME4('H', 'A', 'T', 'O'))))));
    if (g_actNumber == 2)
        sceneRoot = "scene/02/MFSY";
    else
        sceneRoot = "scene/03/MFSY";
    modelFiles[0] = ReadFile(sceneRoot, "Z4H02L1P.MT5", ((int32_t)(SHEN_NAME4('H', 'A', 'T', 'G'))));
    modelFiles[1] = ReadFile(sceneRoot, "Z4H02L2P.MT5", ((int32_t)(SHEN_NAME4('H', 'A', 'T', 'B'))));
    modelFiles[2] = ReadFile(sceneRoot, "Z4H02L3P.MT5", ((int32_t)(SHEN_NAME4('H', 'A', 'T', 'M'))));
    modelFiles[3] = ReadFile(sceneRoot, "Z4H02L5P.MT5", ((int32_t)(SHEN_NAME4('H', 'A', 'T', 'W'))));
    TempHATO->models[0] = PAKF_CreateModelFromChunk(((PakChunkHeader *)(modelFiles[0])), nullptr);
    TempHATO->models[1] = PAKF_CreateModelFromChunk(((PakChunkHeader *)(modelFiles[1])), nullptr);
    TempHATO->models[2] = PAKF_CreateModelFromChunk(((PakChunkHeader *)(modelFiles[2])), nullptr);
    TempHATO->models[3] = PAKF_CreateModelFromChunk(((PakChunkHeader *)(modelFiles[3])), nullptr);
    TempHATO->entityCount = 0;
    TempHATO->task = nullptr;
    TempHATO->center.x = 0.0f;
    TempHATO->center.y = 0.0f;
    TempHATO->center.z = 0.0f;
    TempHATO->maxDistance = 5.0f;
    g_hato_ticks = 0;
    return -1;
}

int32_t HATO_Setup(const Vector3 *center, float maxDistance) {
    if (!TempHATO)
        return 0;
    TempHATO->center.x = center->x;
    TempHATO->center.y = center->y;
    TempHATO->center.z = center->z;
    TempHATO->maxDistance = maxDistance;
    g_hato_ticks = 0;
    return -1;
}

int32_t HATO_Enqueue(int32_t radius, int32_t totalNum) {
    int32_t count;
    int32_t index;
    int32_t added;
    if (!TempHATO || totalNum == 0)
        return -1;

    count = 0;
    index = 0;
    for (; count < totalNum; ++count, ++index) {
        HatoEntity *entity;
        if (index >= 20)
            break;
        entity = &(TempHATO->entities[index]);
        entity->position.x = TempHATO->center.x + 1.4f * (RandomFloat() * TempHATO->maxDistance) - TempHATO->maxDistance;
        entity->position.y = 0.11f;
        entity->position.z = TempHATO->center.z + 1.4f * (RandomFloat() * TempHATO->maxDistance) - TempHATO->maxDistance;
        entity->velocity.x = RandomFloat() * 0.015f;
        entity->velocity.y = 0.0f;
        entity->velocity.z = SHEN_SQRT(-(entity->velocity.x * entity->velocity.x) + 0.00022499998f);
        if (RandomInt() & 1)
            entity->velocity.x *= -1.0f;
        if (RandomInt() & 1)
            entity->velocity.z *= -1.0f;
        entity->pitch = 0;
        entity->yaw = ((int32_t)(RandomFloat() * 2949120.0f / 45.0f)) & 0xffff;
        entity->roll = 0;
        entity->modelVariant = ((int32_t)(RandomFloat() * ((float)(radius))));
        entity->animationFrame = 12.0f;
        entity->state = 1;
        entity->turnTimer = 0;
        entity->avoidanceTimer = 0;
        entity->flightAngle = 0.0f;
        entity->renderFlag = 0;
        entity->alpha = 0.0f;
    }

    if (!TempHATO->task)
        TempHATO->task = HLib_EnqueueTaskWithoutParameter(HATO_Callback, 12, 0);
    added = index - ((int8_t)(TempHATO->entityCount));
    TempHATO->entityCount = ((uint8_t)(index));
    g_bHatoEnabled = 1;
    return added;
}

void HATO_Callback(TaskData *unused) {
    int32_t index;
    HatoEntity *entity;
    if (!g_bHatoEnabled || !g_bShouldDraw || !(MAPCTRL_GetRuntimeFlags() & 1U))
        return;

    if (g_hato_ticks > 0)
        --g_hato_ticks;
    entity = TempHATO->entities;
    for (index = 0; index < ((int8_t)(TempHATO->entityCount)); ++index, ++entity) {
        UpdateEntity(entity, 0);
        AdvanceEntityAnimation(entity);
        entity->state |= kUpdatePending;
    }
    SubmitRenderCallback(HATO_FinishUpdate, nullptr);
}

void HATO_FinishUpdate(void *unused) {
    int32_t index;
    int32_t count;
    HatoEntity *entity;
    HatoTaskData *data;
    int32_t rotation[3];
    Vector3 scale;
    if (!g_framePresentationPermission)
        return;

    data = TempHATO;
    count = ((int8_t)(data->entityCount));
    entity = data->entities;
    for (index = 0; index < count; ++index, ++entity) {
        if (entity->renderFlag && MT5_TestPrimaryClipSphere(&entity->position, 2.0f)) {
            int32_t step;
            Mt5Object *node = ((Mt5Object *)(data->models[entity->modelVariant]))->child;
            const int32_t frame = ((int8_t)(((int32_t)(entity->animationFrame))));
            const uint32_t state = entity->state;
            if (state & 0x1cU) {
                for (step = 0; step < frame; ++step)
                    node = node->sibling;
            } else if (state & 3U) {
                for (step = 0; step < 12; ++step)
                    node = node->sibling;
                for (step = 0; step < frame; ++step)
                    node = node->sibling;
            }
            SaveWorkMatrix();
            Matrix4x4_preTranslate(entity->position.x, entity->position.y, entity->position.z);
            Matrix4x4_Scale(1.0f, 1.0f, 1.0f);
            Matrix4x4_RotateAroundY_Wrapper(entity->yaw);
            Matrix4x4_RotateAroundX_Wrapper((int16_t)(entity->pitch));
            if (entity->alpha >= 1.0f) {
                MT5_DrawOrdinaryOpaque(node);
            } else {
                entity->alpha += 0.049999997f;
                MT5_DrawOrdinaryTransparent(node, entity->alpha);
            }
            RestoreWorkMatrix();
            scale = kHatoShadowScale;
            rotation[0] = ((int16_t)(entity->pitch));
            rotation[1] = entity->yaw;
            rotation[2] = ((int16_t)(entity->roll));
            DrawProjectedBuiltInShadow(&entity->position, ((Vector3i *)(rotation)), &scale, GetBuiltInModel(4), nullptr, 0.0f, -1.0f);
        }
        entity->state &= ~kUpdatePending;
    }
}

void HATO_Stop() {
    if (!TempHATO)
        return;
    g_bHatoEnabled = 0;
    TempHATO->entityCount = 0;
}

void HATO_Release() {
    if (TempHATO) {
        TempHATO->entityCount = 0;
        HLib_FreeTaskDataDefault(((TaskData *)(TempHATO)));
        g_bHatoEnabled = 0;
    }
}

void HATO_Cleanup() {
    HatoTaskData *const data = TempHATO;
    if (data && data->task) {
        HLib_DestroyTask(data->task);
        data->task = nullptr;
    }
    g_bHatoEnabled = 0;
    g_hato_ticks = 0;
    ReleaseModels();
    if (data) {
        data->entityCount = 0;
        HLib_FreeTaskDataDefault(((TaskData *)(data)));
    }
    TempHATO = nullptr;
}

HatoTaskData *HATO_GetTaskData() noexcept {
    return TempHATO;
}

bool HATO_IsEnabled() noexcept {
    return g_bHatoEnabled != 0;
}

void Script_HATO_Funcs(ScenarioContext *context, void *rawParams) {
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        SCEN_WriteAccumulatorBoolean(context, HATO_Init());
        break;
    case 1:
        SCEN_WriteAccumulatorBoolean(context, HATO_Setup(*((const Vector3 **)(((const uint32_t *)(rawParams)) + 1)), ((const float *)(rawParams))[2]));
        break;
    case 2:
        SCEN_WriteAccumulatorWord(context, HATO_Enqueue(*(((const int32_t *)(rawParams)) + 1), *(((const int32_t *)(rawParams)) + 2)));
        break;
    case 3:
        HATO_Stop();
        break;
    case 4:
        HATO_Release();
        break;
    }
}

