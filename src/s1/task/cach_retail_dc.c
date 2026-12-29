#include "shenmue_dc.h"
#include "s1/task/cach_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/collision_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/input_dc.h"
#include "s1/matrix_stack_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/cach_pose_dc.h"
#include "s1/task/cach_target_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/updb_dc.h"
#include "s1/ui_dc.h"
#include <mathf.h>
#include <stdio.h>
#include <string.h>
#if SHENMUE_IS_S1
#include "s1/boot_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/ui_state_retail_dc.h"
#endif
#if SHENMUE_IS_DEMO
#include "s1/render_callbacks_dc.h"
#endif

#define CACH_CONTROL_MATRIX(name) Matrix4x4_##name
#define CACH_HAND_MATRIX(name) Matrix4x4_##name
#define CACH_MATRIX(name) Matrix4x4_##name
#define CACH_HAND(p) (p)
#if defined(SHENMUE_S1_SHC)
#define CACH_HAND_LEFT(context) ((context)->hands.side.left)
#define CACH_HAND_RIGHT(context) ((context)->hands.side.right)
#define CACH_HAND_AT(index) (((CachContextState *)g_camera)->hands.byIndex[index])
#else
#define CACH_HAND_LEFT(context) ((context)->hand[0])
#define CACH_HAND_RIGHT(context) ((context)->hand[1])
#define CACH_HAND_AT(index) (((CachContextState *)g_camera)->hand[index])
#endif
#define CACH_LEFT_HAND CACH_HAND_LEFT((CachContextState *)g_camera)
#define CACH_RIGHT_HAND CACH_HAND_RIGHT((CachContextState *)g_camera)
#if defined(SHENMUE_S1_SHC)
#define CACH_GET_EXAMINATION_ROTATION CHAR_GetWorldRotation
#else
#define CACH_GET_EXAMINATION_ROTATION CHAR_GetLocalRotation
#endif
#define SHENMUE_CACH_TARGET_OFFSET(value, delta) ((float)(((Real)(value)) + ((Real)(delta))))
#if SHENMUE_IS_S1
#define SHENMUE_CACH_TARGET_MODE(retail, demo) retail
#endif
#if SHENMUE_IS_DEMO
#define SHENMUE_CACH_TARGET_MODE(retail, demo) demo
#endif

#if SHENMUE_IS_S1
static const int8_t kExamineReachPoseType40[57] = {0, 5, -10, 0, 5, -10, 0, 2, -5, 0, 0, -60, 0, 0, -35, 0, 0, -35, 0, 0, 15, 0, 0, -50, 0, 0, -40, 0,
    0, -40, 0, 0, 20, 0, 0, -55, 0, 0, -55, 0, 0, -55, 0, 0, 20, 0, -5, -65, 0, -5, -70, 0, -5, -40, 0, 0, 10};
static const int8_t kExamineGraspPose[57] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -80, 0, 0, -70, 0, 0, -60, 0, 0, 0, 0, 0, -80, 0, 0, -70, 0, 0, -55, 0,
    0, 0, 0, 0, -80, 0, 0, -50, 0, 0, -45, 0, 0, 0, 0, -10, -60, 0, -15, -45, 0, 0, -5, 0, 0, 0};
static const int8_t kExamineGraspPoseType40[57] = {-15, 0, -20, -15, 0, -20, -7, 0, -10, 0, 0, -60, 0, 0, -45, 0, 0, -45, 0, 0, 20, 0, 0, -50, 0, 0,
    -50, 0, 0, -50, 0, 0, 25, 0, 0, -55, 0, 0, -55, 0, 0, -55, 0, 0, 20, 0, -5, -65, 0, -5, -70, 0, -5, -40, 0, 0, 10};
static const int8_t kTargetPoseDefault[57] = {0, 0, 0, -10, 30, 0, -10, 20, -5, 0, 0, -5, 0, 0, -10, 0, 0, 10, 0, 0, 10, 0, 0, -5, 0, 0, -10, 0, 0, 10,
    0, 0, 10, 0, 0, -5, 0, 0, -10, 0, 0, 10, 0, 0, 10, 0, 0, -5, 0, 0, -10, 0, 0, 10, 0, 0, 10};
static const int8_t kExamineReachPoseType1[57] = {-10, 0, 0, -10, 0, -10, -20, 20, -20, 0, 0, -60, 0, 0, -60, 0, 0, 10, 0, 0, 0, 0, 0, -60, 0, 0, -60,
    0, 0, 10, 0, 0, 0, 0, 0, -50, 0, 0, -20, 0, 0, 5, 0, 0, 0, 0, 0, -10, 0, 0, -10, 0, 0, -10, 0, 0, 0};
static const int8_t kExamineGraspPoseType0[57] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -8, 0, 0, -30, 0, 0, -20, 0, 0, 0, 0, 0, 5, 0, 0, -33, 0, 0, -20, 0,
    0, 0, 0, 0, -25, 0, 0, -20, 0, 0, -15, 0, 0, 0, 0, -5, -50, 0, -10, -30, 0, -10, -15, 0, 0, 0};
static const int8_t kTargetPoseMode8[57] = {0, 0, -10, 0, -10, 0, 30, -10, 5, 0, 0, -10, 0, 0, -10, 0, 0, 5, 0, 0, 0, 0, 0, -10, 0, 0, -10, 0, 0, 5, 0,
    0, 0, 0, 0, -10, 0, 0, -10, 0, 0, 5, 0, 0, 0, 0, 0, -10, 0, 0, -10, 0, 0, 5, 0, 0, 0};
static const int8_t kTargetGripPoseDefault[57] = {0, -15, -20, -10, 10, -10, -10, 0, -5, 0, 0, -55, 0, 5, -55, 5, 5, -40, 0, 0, 15, 0, 0, -55, 0, 0,
    -55, 0, 0, -40, 0, 0, 18, 0, 0, -50, 0, 0, -50, 0, 0, -30, 0, 0, 15, 0, 0, -35, 0, -5, -35, -10, 0, -35, 0, 0, 10};
static const int8_t kTargetGripPoseMode8[57] = {0, 0, -25, 0, -5, -15, 30, 15, 0, 0, 0, -60, 0, 5, -50, 0, 0, -40, 0, 0, 0, 0, 0, -60, 0, 0, -50, 0, 0,
    -40, 0, 0, 0, 0, 0, -60, -5, 0, -50, 0, 0, -40, 0, 0, 0, 0, 0, -60, 0, 0, -50, -10, -15, -40, 0, 0, 0};
static const int8_t kExamineGraspPoseType1[57] = {-10, 0, 0, -10, 0, -10, -20, 0, -20, 0, 0, -60, 0, 0, -60, 0, 0, -10, 0, 0, 0, 0, 0, -60, 0, 0, -60,
    0, 0, -10, 0, 0, 0, 0, 0, -50, 0, 0, -20, 0, 0, 0, 0, 0, 0, 0, 0, -10, 0, 0, -10, 0, 0, -10, 0, 0, 0};

void SetupESOP(TaskData *taskData);
int32_t SubmitRenderCallback(void (*callback)(void *), void *parameter);
#endif

void *g_cameraControl;
void *g_camera;
void *g_cacheData;
void *g_cacheTemporaryCharacter;
void *g_shenmueCamera0;
void *g_cameraTargetEntity;
void *g_cameraAnchorB;
void *g_cameraAnchorA;
void *g_specialAssetType;
uint32_t g_soundCommand;
uint32_t g_globalSoundCommand;
int16_t g_cameraGlobalState;
Task *g_cachTask;
Vector3i g_cachSwayPhases;
Vector3 g_cachSwayEye;
Vector3 g_cachSwayTarget;
int16_t g_cachModeFlags;
float g_quadraticCurveRemaining;
float g_quadraticCurveProgress;
CachQuadraticCurve g_cachCurveStart;
CachQuadraticCurve g_cachCurveEnd;
CachQuadraticCurve g_cachCurveAnchorA;
CachQuadraticCurve g_cachCurveAnchorB;
Vector3i g_cachArmRotationA;
Vector3i g_cachArmRotationB;
Vector3i g_cachHandRotationA;
Vector3i g_cachHandRotationB;
Matrix4x4 g_cachTargetView;
float g_cachTargetNearestDistance;

#if SHENMUE_IS_S1
static void CACH_SetSwayPositions(const Vector3 *eye, const Vector3 *target) {
    g_cachSwayEye = *eye;
    g_cachSwayTarget = *target;
}
#endif

#if SHENMUE_IS_DEMO
uint8_t g_faceCacheUpdateState = 0;
uint8_t g_faceCacheStartupState = 0;
#endif

#if SHENMUE_IS_S1
const int8_t kExamineReachPose[57] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -20, 0, 0, -20, 0, 0, 0, 0, 0, 0, 0, 0, -20, 0, 0, -20, 0, 0, 0,
    0, 0, 0, 0, 0, -20, 0, 0, -15, 0, 0, 0, 0, -5, -40, 0, -10, -20, 0, -10, -10, 0, 0, 0};

const int8_t kExamineReachPoseType0[57] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -20, 0, 0, -20, 0, 0, 0, 0, 0, 0, 0, 0, -20, 0, 0, -20, 0,
    0, 0, 0, 0, 0, 0, 0, -20, 0, 0, -15, 0, 0, 0, 0, -5, -40, 0, -10, -20, 0, -10, -10, 0, 0, 0};

void CACH_Enqueue() {
    g_cameraControl = HLib_AllocHeapMemBlock(sizeof(CameraControlState), SHEN_NAME_VALUE(TASK_CACH));
    g_camera = HLib_AllocHeapMemBlock(sizeof(CachContextState), SHEN_NAME_VALUE(TASK_CACH));
    g_cacheData = HLib_AllocHeapMemBlock(sizeof(CachContextState), SHEN_NAME_VALUE(TASK_CACH));
    g_cacheTemporaryCharacter = nullptr;
    g_shenmueCamera0 = nullptr;
    g_cameraTargetEntity = nullptr;
    g_cameraAnchorB = nullptr;
    g_cameraAnchorA = nullptr;
    g_specialAssetType = nullptr;
    g_globalSoundCommand = 0;
    g_soundCommand = 0;
    g_cameraGlobalState = -1;
    g_cachTask = HLib_EnqueueTaskWithoutParameter(CACH_Callback, 8, 0);
}
#endif

#if SHENMUE_IS_DEMO
void CACH_Enqueue() {
    g_cameraControl = HLib_AllocHeapMemBlock(0x228, TASK_CACH);
    g_camera = HLib_AllocHeapMemBlock(0x28c, TASK_CACH);
    g_cacheData = HLib_AllocHeapMemBlock(0x28c, TASK_CACH);
    g_cacheTemporaryCharacter = nullptr;
    g_cameraTargetEntity = nullptr;
    g_shenmueCamera0 = nullptr;
    g_cameraAnchorB = nullptr;
    g_cameraAnchorA = nullptr;
    g_specialAssetType = nullptr;
    g_globalSoundCommand = 0;
    g_soundCommand = 0;
    g_cameraGlobalState = -1;
}
#endif

#if defined(SHENMUE_S1_SHC)
Character *CACH_GetTargetCharacter(void) {
    return (Character *)g_cameraTargetEntity;
}

Character *CACH_GetCameraCharacter(void) {
    return (Character *)g_shenmueCamera0;
}
#endif

#if SHENMUE_IS_S1
int32_t camCtrlGetState() {
    int32_t state;
    if (g_cameraAnchorA) {
        state = 0;
        if (((const CameraControlState *)(g_cameraControl))->mode)
            state = 1;
        if (((const CachContextState *)(g_camera))->state)
            state |= 2;
        if (((const CachContextState *)(g_cacheData))->state)
            state |= 4;
    } else {
        state = -1;
    }
    return state;
}
#endif

#if SHENMUE_IS_S1
int32_t shenResetCamInteractStates(Character *entity, Character *cameraEntity) {
#if defined(SHENMUE_S1_SHC)
    int32_t result;
    register int32_t index;
#else
    register int32_t result;
    register int8_t index;
#endif
    void **const player = &g_cacheTemporaryCharacter;
    void **const target = &g_cameraTargetEntity;
    void **const camera = &g_shenmueCamera0;
    void **const anchorA = &g_cameraAnchorA;
    void **const anchorB = &g_cameraAnchorB;
    result = -1;
    g_cameraGlobalState = -1;
    *player = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (g_cameraControl && g_camera && g_cacheData && entity && cameraEntity && *player) {
#if defined(SHENMUE_S1_SHC)
        *anchorA = HND_GetLeftWork(*target = entity);
        *anchorB = HND_GetRightWork(*camera = cameraEntity);
#else
        *target = entity;
        *anchorA = HND_GetLeftWork(entity);
        *camera = cameraEntity;
        *anchorB = HND_GetRightWork(cameraEntity);
#endif
        if (*anchorA && *anchorB && ((uint8_t)(HND_LoadModels(*target))) > 0 && ((uint8_t)(HND_LoadModels(g_shenmueCamera0))) > 0) {
            if (CCOW_HasComponent(*target))
                ccowDisableCharaFlags(*target, 7);
            if (CCOW_HasComponent(*camera))
                ccowDisableCharaFlags(*camera, 7);
            UpdateHandMotData();
            result = 0;
        }
    }
    if (result < 0) {
        *player = nullptr;
        *camera = nullptr;
        *target = nullptr;
        *anchorB = nullptr;
        *anchorA = nullptr;
        return result;
    }
    ((CachContextState *)(g_camera))->state = 0;
    ((CameraControlState *)(g_cameraControl))->mode = 0;
    ((CachContextState *)(g_camera))->chara = nullptr;
    ((CameraControlState *)(g_cameraControl))->chara = nullptr;
    ((CachContextState *)(g_camera))->observeMode = 0;
    ((CameraControlState *)(g_cameraControl))->investigateMode = 0;
    for (index = 0; index < 2; ++index)
        ((CachContextState *)(g_camera))->attachments[index].modelOwner = nullptr;
    *((CachContextState *)(g_cacheData)) = *((CachContextState *)(g_camera));
    return result;
}
#else
int32_t shenResetCamInteractStates(Character *entity, Character *cameraEntity) {
    const MapControlData *map;
    int32_t result;
    g_cameraGlobalState = -1;
    map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    g_cacheTemporaryCharacter = map->ryo;
    result = -1;
    if (g_cameraControl && g_camera && g_cacheData && entity && cameraEntity && g_cacheTemporaryCharacter) {
        g_cameraTargetEntity = entity;
        g_cameraAnchorA = HND_GetLeftWork(entity);
        g_shenmueCamera0 = cameraEntity;
        g_cameraAnchorB = HND_GetRightWork(cameraEntity);
        if (g_cameraAnchorA && g_cameraAnchorB && ((uint8_t)(HND_LoadModels(entity))) > 0 && ((uint8_t)(HND_LoadModels(cameraEntity))) > 0) {
            if (GetHeapMemoryForMODL(entity, SHEN_NAME_VALUE(COMPONENT_CCOW)))
                ccowDisableCharaFlags(entity, 7);
            if (GetHeapMemoryForMODL(cameraEntity, SHEN_NAME_VALUE(COMPONENT_CCOW)))
                ccowDisableCharaFlags(cameraEntity, 7);
            UpdateHandMotData();
            g_cachTask = HLib_EnqueueTaskWithoutParameter(CACH_Callback, 8, 0);
            if (g_cachTask)
                result = 0;
        }
    }
    if (result < 0) {
        g_cacheTemporaryCharacter = nullptr;
        g_shenmueCamera0 = nullptr;
        g_cameraTargetEntity = nullptr;
        g_cameraAnchorB = nullptr;
        g_cameraAnchorA = nullptr;
        return result;
    }
    ((CachContextState *)(g_camera))->state = 0;
    ((CameraControlState *)(g_cameraControl))->mode = 0;
    ((CachContextState *)(g_camera))->chara = nullptr;
    ((CameraControlState *)(g_cameraControl))->chara = nullptr;
    ((CachContextState *)(g_camera))->observeMode = 0;
    ((CameraControlState *)(g_cameraControl))->investigateMode = 0;
    ((CachContextState *)(g_camera))->attachments[0].modelOwner = nullptr;
    ((CachContextState *)(g_camera))->attachments[1].modelOwner = nullptr;
    *((CachContextState *)(g_cacheData)) = *((CachContextState *)(g_camera));
    return result;
}
#endif

#if !defined(SHENMUE_S1_SHC)
int32_t CACH_RequestTargetTransition(int16_t mode) {
    CameraControlState *const control = ((CameraControlState *)(g_cameraControl));
    if (!g_cameraAnchorA || control->mode != 1 || g_cameraGlobalState >= 0)
        return -1;
    control->mode = mode;
    g_cameraGlobalState = 0;
    return 0;
}
#endif
#if SHENMUE_IS_S1

#if defined(SHENMUE_S1_SHC)
#define CACH_CAMERA ((CachContextState *)g_camera)
#define CACH_CACHED ((CachContextState *)g_cacheData)
#define CACH_CONTROL ((CameraControlState *)g_cameraControl)
#else
#define CACH_CAMERA camera
#define CACH_CACHED cached
#define CACH_CONTROL control
#endif

#define CACH_APPLY_INTERACTION(context, angles) \
    switch ((context)->interactionType) { \
    case 0: \
    case 1: \
    case 2: \
    case 3: \
        CHAR_SetWorldPosition((context)->chara, &(context)->appliedPosition); \
        break; \
    case 10: \
    case 11: \
        if ((context)->primaryTransform) \
            ((Mt5Object *)(context)->primaryTransform)->position.x = (context)->appliedPosition.x; \
        if ((context)->secondaryTransform) \
            ((Mt5Object *)(context)->secondaryTransform)->position.x = (context)->secondaryTranslationScalar; \
        break; \
    case 20: \
    case 21: \
        if ((context)->primaryTransform) \
            ((Mt5Object *)(context)->primaryTransform)->rotation.y = (context)->target.y; \
        if ((context)->secondaryTransform) \
            ((Mt5Object *)(context)->secondaryTransform)->rotation.y = (context)->target.z; \
        break; \
    case 30: \
        ((Mt5Object *)(context)->primaryTransform)->position.x = (context)->appliedPosition.x; \
        ((Mt5Object *)(context)->primaryTransform)->position.y = (context)->appliedPosition.y; \
        ((Mt5Object *)(context)->primaryTransform)->position.z = (context)->appliedPosition.z; \
        break; \
    case 40: \
        CHAR_SetWorldPosition((context)->chara, &(context)->appliedPosition); \
        break; \
    case 50: \
        CHAR_SetWorldPosition((context)->chara, &(context)->appliedPosition); \
        CHAR_GetWorldRotation((context)->chara, (angles)); \
        (angles)->x = (context)->target.y; \
        CHAR_SetWorldRotation((context)->chara, (angles)); \
        break; \
    default: \
        break; \
    }

int32_t shenApplyTransformsForInteractStates() {
    Vector3i rotation;
    int32_t index;
    Vector3i *angles;
#if !defined(SHENMUE_S1_SHC)
    CameraControlState *control;
    CachContextState *camera;
    CachContextState *cached;
#endif
    if (!g_cameraAnchorA)
        return -1;
#if !defined(SHENMUE_S1_SHC)
    control = (CameraControlState *)g_cameraControl;
    camera = (CachContextState *)g_camera;
    cached = (CachContextState *)g_cacheData;
#endif
    if (CACH_CONTROL->mode != 0 && (CACH_CONTROL->mode != 1 || g_cameraGlobalState >= 0))
        return -1;
    if (CACH_CAMERA->state != 0 && (CACH_CAMERA->state != 4 || g_cameraGlobalState >= 0))
        return -1;
    if (CACH_CACHED->state != 0 && (CACH_CACHED->state != 4 || g_cameraGlobalState >= 0))
        return -1;
    if (CACH_CONTROL->mode == 1) {
        ApplyPosAndEulerAnglesForNodes();
    }
    angles = &rotation;
    if (CACH_CAMERA->state == 4) {
        CACH_APPLY_INTERACTION(CACH_CAMERA, angles);
    }
    if (CACH_CACHED->state == 4) {
        CACH_APPLY_INTERACTION(CACH_CACHED, angles);
    }
    for (index = 0; index < 2; ++index) {
        if (((uintptr_t)CACH_CAMERA->attachments[index].modelOwner & ~(uintptr_t)0xf) != 0)
            PAKF_ReleaseCharacterModel(CACH_CAMERA->attachments[index].modelOwner);
        CACH_CAMERA->attachments[index].modelOwner = nullptr;
        if (((uintptr_t)CACH_CACHED->attachments[index].modelOwner & ~(uintptr_t)0xf) != 0)
            PAKF_ReleaseCharacterModel(CACH_CACHED->attachments[index].modelOwner);
        CACH_CACHED->attachments[index].modelOwner = nullptr;
    }
    g_cameraGlobalState = -1;
    CACH_CONTROL->mode = CACH_CAMERA->state = CACH_CACHED->state = 0;
    CACH_CONTROL->chara = CACH_CAMERA->chara = CACH_CACHED->chara = nullptr;
    CACH_CONTROL->investigateMode = CACH_CAMERA->observeMode = CACH_CACHED->observeMode = 0;
    UpdateHandMotData();
    return 0;
}

#undef CACH_APPLY_INTERACTION
#undef CACH_CONTROL
#undef CACH_CACHED
#undef CACH_CAMERA

#endif

int32_t CACH_SelectAutomaticTargetCallback(Character *character, int32_t parameter) {
#if SHENMUE_IS_S1
    if (!MOTM_HasComponent(character)) {
        float distance;
        Vector3 position;
        Vector2 screen;
        CHAR_GetPosition(character, &position);
        UpdateWorldToScreenMatrix(640.0f, 480.0f);
        ProjectWorldPointToScreen(&position, &screen);
        screen.x -= 320.0f;
        screen.y -= 240.0f;
        if (screen.x > -40.0f && screen.x < 40.0f && screen.y > -30.0f && screen.y < 30.0f)
            distance = SHEN_FMA(screen.x, screen.x, screen.y * screen.y);
        else
            distance = g_cachTargetNearestDistance + 1.0f;
        if (g_cachTargetNearestDistance > distance) {
            *((Character **)(parameter)) = character;
            g_cachTargetNearestDistance = distance;
        }
    }
    return 1;
#else
    if (!MOTM_HasComponent(character)) {
        Vector2 screen;
        float x;
        float y;
        float distance;
        Vector3 position;
        CHAR_GetPosition(character, &position);
        UpdateWorldToScreenMatrix();

        ProjectWorldPointToScreen(&position, &screen);
        x = screen.x - 320.0f;
        y = screen.y - 240.0f;

        if (x > -40.0f && 40.0f > x && y > -30.0f && 30.0f > y)
            distance = SHEN_FMA(x, x, y * y);
        else
            distance = g_cachTargetNearestDistance + 1.0f;
        if (g_cachTargetNearestDistance > distance) {
            *((Character **)(parameter)) = character;
            g_cachTargetNearestDistance = distance;
        }
    }
    return 1;
#endif
}

#if SHENMUE_IS_S1
int32_t CACH_BeginTargetMode(Character *target, uint16_t requestedMode) {
#else
int32_t CACH_BeginTargetMode(Character *target) {
#endif
#if SHENMUE_IS_S1
    int32_t result;
#else
    CameraControlState *control;
#endif
    if (!g_cameraAnchorA)
        return -1;
    if (!target) {
        Matrix4x4_Push(nullptr);
        CAME_CopyViewMatrix(&g_cachTargetView);
        g_cachTargetNearestDistance = 9999999.0f;
        ForEachCewpEntityApplyCallback(((int32_t)(&target)), CACH_SelectAutomaticTargetCallback, 0);
        Matrix4x4_Pop(1);
    }
#if SHENMUE_IS_S1
    *(int16_t *)&g_cachModeFlags &= ~0x1000;
    if (!((CameraControlState *)(g_cameraControl))->mode) {
#if defined(SHENMUE_S1_SHC)
        Character *const subject = target;
        result = 1;
        ((CameraControlState *)(g_cameraControl))->chara = subject;
        if (subject) {
#else
        ((CameraControlState *)(g_cameraControl))->chara = target;
        result = 1;
        if (target) {
#endif
            InitializeTargetMode(requestedMode);
            if (((CameraControlState *)(g_cameraControl))->inputMode >= 0) {
                ((CameraControlState *)(g_cameraControl))->mode = 1;
                g_cameraGlobalState = 0;
                result = 0;
            }
        }
    } else {
        result = -1;
    }
    return result;
#else
    g_cachModeFlags &= 0xefffU;
    control = ((CameraControlState *)(g_cameraControl));
    if (control->mode)
        return -1;
    control->chara = target;
    if (target) {
        InitializeTargetMode();
        if (control->inputMode >= 0) {
            control->mode = 1;
            g_cameraGlobalState = 0;
            return 0;
        }
    }
    return 1;
#endif
}

#if defined(SHENMUE_S1_SHC)
int32_t CACH_RequestTargetRelease(void) {
    if (g_cameraAnchorA) {
        CameraControlState *const control = ((CameraControlState *)(g_cameraControl));
        if (control->mode == 1 && g_cameraGlobalState < 0) {
            control->mode = 2;
            g_cameraGlobalState = 0;
            return 0;
        }
    }
    return -1;
}

int32_t CACH_RequestTargetReturn(void) {
    if (g_cameraAnchorA) {
        CameraControlState *const control = ((CameraControlState *)(g_cameraControl));
        if (control->mode == 1 && g_cameraGlobalState < 0) {
            control->mode = 3;
            g_cameraGlobalState = 0;
            return 0;
        }
    }
    return -1;
}
#endif

static void PlayTargetSound(uint32_t *command) {
    if ((*command)) {
#if SHENMUE_IS_S1
        SOND_ExecuteAICACommand((*command), 0, 0);
#else
        sondExecuteAICACommand((*command), 0, 0);
#endif
        (*command) = 0;
    }
}

int32_t CACH_UpdateTargetModeStateMachine() {
    Vector3 position;
    int32_t result;
#if SHENMUE_IS_S1
    float turnSpeed;
#endif
    if (!g_cameraAnchorA)
        return -1;
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
    if (!shenGetPlayerGameState() || (uint8_t)GetNotebookHelpOverrideActive())
#else
    if (!((uint8_t)(UI_GetInputMode())) || ((uint8_t)(GetNotebookHelpOverrideActive())))
#endif
        return 0;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (!g_framePresentationPermission)
        return 0;
#endif
    turnSpeed = 50.0f;
#endif
    result = 0;
    switch (((CameraControlState *)(g_cameraControl))->mode) {
    case 1:
        switch (g_cameraGlobalState) {
        case 0:
            UpdateHandMotData();
            shenStartInvestigateMode();
            InitializeTargetModeHands();
            ++g_cameraGlobalState;
            break;
        case 1:
            CalculateQuadraticCurves();
            if (((CameraControlState *)(g_cameraControl))->inputMode == (SHENMUE_IS_DEMO ? 7 : 8))
                camCtrlSetAnchorNodeTo(kTargetPoseMode8, g_quadraticCurveRemaining, nullptr);
            else
                camCtrlSetAnchorNodeTo(kTargetPoseDefault, g_quadraticCurveRemaining, nullptr);
            ++g_cameraGlobalState;
            break;
        case 2:
            if (AdvanceTargetReach()) {
                CaptureTargetGrip();
                if (((CameraControlState *)(g_cameraControl))->inputMode == (SHENMUE_IS_DEMO ? 7 : 8))
                    camCtrlSetAnchorNodeTo(kTargetGripPoseMode8, 20.0f, ((CameraControlState *)(g_cameraControl))->chara);
                else
                    camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 20.0f, ((CameraControlState *)(g_cameraControl))->chara);
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (UpdateAccelerationCurve()) {
                if (g_globalSoundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_globalSoundCommand, 0, 0);
#endif
                    g_globalSoundCommand = 0;
                }
#if SHENMUE_IS_S1
                CACH_AttachHandsToTarget(((CameraControlState *)(g_cameraControl))->chara);
#else
                UpdateEntityPositionRotation();
#endif
                ResetCurve();
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            if (UpdateCurveAndApply()) {
                if (g_soundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_soundCommand, 0, 0);
#endif
                    g_soundCommand = 0;
                }
                ++g_cameraGlobalState;
            }
            break;
        default:
            g_cameraGlobalState = -1;
            result = 1;
            break;
        }
        break;
    case 2:
        switch (g_cameraGlobalState) {
        case 0:
#if SHENMUE_IS_S1
            if (SettleTargetModeInput()) {
#else
            {
#endif
                Vector3_RotateVectorWithinLimits(&((CameraControlState *)(g_cameraControl))->referenceRotation, &((CameraControlState *)(g_cameraControl))->gripRotation);
#if SHENMUE_IS_S1
                switch (((CameraControlState *)(g_cameraControl))->inputMode) {
                case 2:
                case 3:
                    ((CameraControlState *)(g_cameraControl))->speedCurrent = 20.0f;
                    break;
                case 5:
                case 8:
                case 9:
                    ((CameraControlState *)(g_cameraControl))->speedCurrent = turnSpeed;
                    break;
                case 6:
                case 7:
                    ((CameraControlState *)(g_cameraControl))->speedCurrent = 60.0f;
                    break;
                case 4:
                    ((CameraControlState *)(g_cameraControl))->speedCurrent = 70.0f;
                    break;
                default:
                    ((CameraControlState *)(g_cameraControl))->speedCurrent = 40.0f;
                    break;
                }
#else
                ((CameraControlState *)(g_cameraControl))->speedCurrent = ((CameraControlState *)(g_cameraControl))->inputMode == 2 || ((CameraControlState *)(g_cameraControl))->inputMode == 3 ? 15.0f : 40.0f;
#endif
                ((CameraControlState *)(g_cameraControl))->speedVelocity = 0.0f;
                BuildTargetTransitionCurveA();
                if (g_globalSoundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_globalSoundCommand, 0, 0);
#endif
                    g_globalSoundCommand = 0;
                }
                ++g_cameraGlobalState;
            }
            break;
        case 1:
            if (AdjustCameraPositionAndOrientationBasedOnDistance()) {
                if (g_soundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_soundCommand, 0, 0);
#endif
                    g_soundCommand = 0;
                }
#if SHENMUE_IS_S1
                CACH_AttachHandsToTarget(nullptr);
#else
                CACH_DetachHandsFromTarget();
#endif
                g_quadraticCurveRemaining = 20.0f;
                if (((CameraControlState *)(g_cameraControl))->inputMode == (SHENMUE_IS_DEMO ? 7 : 8))
                    camCtrlSetAnchorNodeTo(kTargetPoseMode8, g_quadraticCurveRemaining, nullptr);
                else
                    camCtrlSetAnchorNodeTo(kTargetPoseDefault, g_quadraticCurveRemaining, nullptr);
                g_quadraticCurveRemaining *= 0.25f;
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if ((g_quadraticCurveRemaining -= 2.0f) < 2.0f)
                ++g_cameraGlobalState;
            break;
        case 3:
            BuildTargetReleaseCurves();
            ++g_cameraGlobalState;
            break;
        case 4:
            if (UpdateCameraAlongCurve()) {
                ApplyPosAndEulerAnglesForNodes();
                ++g_cameraGlobalState;
            }
            break;
        default:
            ((CameraControlState *)(g_cameraControl))->mode = 6;
            g_cameraGlobalState = 0;
            break;
        }
        break;
    case 3:
        switch (g_cameraGlobalState) {
        case 0:
#if SHENMUE_IS_S1
            if (SettleTargetModeInput()) {
#else
            {
#endif
#if SHENMUE_IS_S1
                switch (((CameraControlState *)(g_cameraControl))->inputMode) {
                case 2:
                case 3:
                    ((CameraControlState *)(g_cameraControl))->speedCurrent = 20.0f;
                    break;
                case 5:
                case 8:
                case 9:
                    ((CameraControlState *)(g_cameraControl))->speedCurrent = turnSpeed;
                    break;
                case 6:
                case 7:
                    ((CameraControlState *)(g_cameraControl))->speedCurrent = 60.0f;
                    break;
                case 4:
                    ((CameraControlState *)(g_cameraControl))->speedCurrent = 70.0f;
                    break;
                default:
                    ((CameraControlState *)(g_cameraControl))->speedCurrent = 40.0f;
                    break;
                }
#else
                ((CameraControlState *)(g_cameraControl))->speedCurrent = ((CameraControlState *)(g_cameraControl))->inputMode == 2 || ((CameraControlState *)(g_cameraControl))->inputMode == 3 ? 15.0f : 40.0f;
#endif
                ((CameraControlState *)(g_cameraControl))->speedVelocity = 0.0f;
                BuildTargetTransitionCurveB();
                if (g_globalSoundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_globalSoundCommand, 0, 0);
#endif
                    g_globalSoundCommand = 0;
                }
                ++g_cameraGlobalState;
            }
            break;
        case 1:
            if (AdvanceCameraRailCurveForFieldOfView()) {
                if (g_soundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_soundCommand, 0, 0);
#endif
                    g_soundCommand = 0;
                }
#if SHENMUE_IS_S1
                CACH_AttachHandsToTarget(nullptr);
#else
                CACH_DetachHandsFromTarget();
#endif
                ApplyPosAndEulerAnglesForNodes();
                CHAR_SetMotionFlags(((CameraControlState *)(g_cameraControl))->chara, 3, 0);
                position.x = position.y = position.z = kCachHiddenPosition;
                CHAR_SetWorldPosition(((CameraControlState *)(g_cameraControl))->chara, &position);
                ++g_cameraGlobalState;
            }
            break;
        default:
            ((CameraControlState *)(g_cameraControl))->mode = 6;
            g_cameraGlobalState = 0;
            break;
        }
        break;
    case 6:
        switch (g_cameraGlobalState) {
        case 0:
            UpdateHandMotData();
            SetHelpTokenID();
            ++g_cameraGlobalState;
            break;
        default:
            ((CameraControlState *)(g_cameraControl))->mode = 0;
            g_cameraGlobalState = -1;
            result = 1;
            break;
        }
        break;
    default:
        result = 1;
        ((CameraControlState *)(g_cameraControl))->mode = 0;
        break;
    }
    return result;
}

#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
int32_t CameraSpeedPercentage(void) {
    const CameraControlState *control = ((const CameraControlState *)(g_cameraControl));
#else
int32_t CameraSpeedPercentage(const CameraControlState *control) {
#endif
    const int32_t current = ((int32_t)(control->speedCurrent));
    const int32_t minimum = ((int32_t)(control->speedMinimum));
    const int32_t maximum = ((int32_t)(control->speedMaximum));
    return 100 * (current - minimum) / (maximum - minimum);
}

int32_t CACH_UpdateInterpolatedTargetSpeed() {
    const InputSlot *input;
    CameraControlState *control;
    int16_t direction;
    float response;
    Vector3 target;
    if (!g_cameraAnchorA)
        goto unavailable;
#if defined(SHENMUE_S1_SHC)
    if (!shenGetPlayerGameState() || (uint8_t)GetNotebookHelpOverrideActive())
        goto done;
#if defined(SHENMUE_TARGET_S1_DC_EU)
    if (!g_framePresentationPermission)
        return CameraSpeedPercentage();
#endif
#else
    if (!((uint8_t)(UI_GetInputMode())) || ((uint8_t)(GetNotebookHelpOverrideActive())))
        return CameraSpeedPercentage((const CameraControlState *)(g_cameraControl));
#endif
    if (((const CameraControlState *)(g_cameraControl))->mode != 1 || g_cameraGlobalState >= 0)
        goto unavailable;
    input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    direction = 0;
    if ((input->held & 0x9000) && !(input->held & 0x6000))
        direction = 1;
    if ((input->held & 0x6000) && !(input->held & 0x9000))
        direction = 2;
    control = ((CameraControlState *)(g_cameraControl));
    switch (direction) {
    case 1:
        if (control->speedVelocity > -0.39999998f) {
            control->speedVelocity -= 0.79999996f;
        } else {
#if defined(SHENMUE_S1_SHC)
            float timeToLimit;
            float stoppingTime;
            timeToLimit = (control->speedMinimum - control->speedCurrent) * 2.0f / control->speedVelocity;
            stoppingTime = control->speedVelocity / -0.59999997f;
            if (timeToLimit > stoppingTime) {
#else
            if ((control->speedMinimum - control->speedCurrent) * 2.0f / control->speedVelocity > control->speedVelocity / -0.59999997f) {
#endif
                if (-6.0f > (control->speedVelocity -= 0.39999998f))
                    ((CameraControlState *)(g_cameraControl))->speedVelocity = -6.0f;
            } else {
                if ((control->speedVelocity += 0.59999997f) > -0.39999998f)
                    ((CameraControlState *)(g_cameraControl))->speedVelocity = -0.39999998f;
            }
        }
        break;
    case 2:
        if (0.39999998f > control->speedVelocity) {
            control->speedVelocity += 0.79999996f;
        } else {
#if defined(SHENMUE_S1_SHC)
#if defined(SHENMUE_TARGET_S1_DC_EU)
            float velocity = control->speedVelocity;
            float timeToLimit;
            float stoppingTime;
            stoppingTime = velocity / 0.59999997f;
            timeToLimit = (control->speedMaximum - control->speedCurrent) * 2.0f / velocity;
#else
            float timeToLimit;
            float stoppingTime;
            timeToLimit = (control->speedMaximum - control->speedCurrent) * 2.0f / control->speedVelocity;
            stoppingTime = control->speedVelocity / 0.59999997f;
#endif
            if (timeToLimit > stoppingTime) {
#else
            if (control->speedVelocity / 0.59999997f < (control->speedMaximum - control->speedCurrent) * 2.0f / control->speedVelocity) {
#endif
                if ((control->speedVelocity += 0.39999998f) > 6.0f)
                    ((CameraControlState *)(g_cameraControl))->speedVelocity = 6.0f;
            } else {
                if (0.39999998f > (control->speedVelocity -= 0.59999997f))
                    ((CameraControlState *)(g_cameraControl))->speedVelocity = 0.39999998f;
            }
        }
        break;
    default:
        if (control->speedVelocity > 0.0f) {
            if (0.0f > (control->speedVelocity -= 0.59999997f))
                ((CameraControlState *)(g_cameraControl))->speedVelocity = 0.0f;
        } else {
            if ((control->speedVelocity += 0.59999997f) > 0.0f)
                ((CameraControlState *)(g_cameraControl))->speedVelocity = 0.0f;
        }
        break;
    }
#if defined(SHENMUE_S1_SHC)
    if ((((CameraControlState *)(g_cameraControl))->speedCurrent += ((CameraControlState *)(g_cameraControl))->speedVelocity) < ((CameraControlState *)(g_cameraControl))->speedMinimum)
#else
    control = ((CameraControlState *)(g_cameraControl));
    control->speedCurrent += control->speedVelocity;
    if (control->speedMinimum > control->speedCurrent)
#endif
        ((CameraControlState *)(g_cameraControl))->speedCurrent = ((CameraControlState *)(g_cameraControl))->speedMinimum;
    control = ((CameraControlState *)(g_cameraControl));
    if (control->speedCurrent > control->speedMaximum)
        control->speedCurrent = control->speedMaximum;
    ConvertTargetSpeedToEuler(&((CameraControlState *)(g_cameraControl))->gripRotation);
    ((CameraControlState *)(g_cameraControl))->gripMotionOffset.x = ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y = ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z = 0.0f;
    ((CameraControlState *)(g_cameraControl))->gripSwayOffset.x = ((CameraControlState *)(g_cameraControl))->gripSwayOffset.y = ((CameraControlState *)(g_cameraControl))->gripSwayOffset.z = 0.0f;
    CalculateMatrixEulerAngles();
    CHAR_GetPosition(((Character *)(g_shenmueCamera0)), &((CameraControlState *)(g_cameraControl))->gripMotionOffset);
    response = SHEN_FMA(0.19999999f, ((CameraControlState *)(g_cameraControl))->speedCurrent / 100.0f, 0.59999997f);
    ((CameraControlState *)(g_cameraControl))->gripMotionOffset.x = (((CameraControlState *)(g_cameraControl))->camera0Position.x - ((CameraControlState *)(g_cameraControl))->gripMotionOffset.x) * response;
    ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y = (((CameraControlState *)(g_cameraControl))->camera0Position.y - ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y) * response;
    ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z = (((CameraControlState *)(g_cameraControl))->camera0Position.z - ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z) * response;
    ((CameraControlState *)(g_cameraControl))->swayPhase[0] += 364;
    ((CameraControlState *)(g_cameraControl))->swayPhase[1] += 546;
    ((CameraControlState *)(g_cameraControl))->swayPhase[2] += 728;
    ((CameraControlState *)(g_cameraControl))->gripSwayOffset.x = njSin(((CameraControlState *)(g_cameraControl))->swayPhase[0] &= 0xffff) * 0.005f;
    ((CameraControlState *)(g_cameraControl))->gripSwayOffset.y = njSin(((CameraControlState *)(g_cameraControl))->swayPhase[1] &= 0xffff) * 0.005f;
    ((CameraControlState *)(g_cameraControl))->gripSwayOffset.z = njSin(((CameraControlState *)(g_cameraControl))->swayPhase[2] &= 0xffff) * 0.005f;
    CalculateMatrixEulerAngles();
    TransformMatrixCoordinatesAndCalculateEulerAngles();
    ((CameraControlState *)(g_cameraControl))->analogDelta.x += CACH_GetInputDelta(((CameraControlState *)(g_cameraControl))->analogDelta.x, input->leftStickX - 128);
    ((CameraControlState *)(g_cameraControl))->analogDelta.y +=
        CACH_GetInputDelta(((CameraControlState *)(g_cameraControl))->analogDelta.y, (input->leftStickY - 128) * CAME_GetVerticalInputSign());
#if defined(SHENMUE_S1_SHC)
    ((CameraControlState *)(g_cameraControl))->analogDelta.z +=
        CACH_GetInputDelta(((CameraControlState *)(g_cameraControl))->analogDelta.z,
            (((const uint8_t *)&input->triggers)[1] - ((const uint8_t *)&input->triggers)[0] - 256) / 8);
    target = ((CameraControlState *)(g_cameraControl))->gripPosition;
    target.x += 0.7f * ((CameraControlState *)(g_cameraControl))->gripMotionOffset.x;
    target.y += 0.7f * ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y;
    target.z += 0.7f * ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z;
#else
    ((CameraControlState *)(g_cameraControl))->analogDelta.z +=
        CACH_GetInputDelta(((CameraControlState *)(g_cameraControl))->analogDelta.z, (input->triggers[1] - input->triggers[0] - 256) / 8);
    target.x = ((CameraControlState *)(g_cameraControl))->gripPosition.x;
    target.y = ((CameraControlState *)(g_cameraControl))->gripPosition.y;
    target.z = ((CameraControlState *)(g_cameraControl))->gripPosition.z;
    target.x = SHEN_FMA(0.7f, ((CameraControlState *)(g_cameraControl))->gripMotionOffset.x, target.x);
    target.y = SHEN_FMA(0.7f, ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y, target.y);
    target.z = SHEN_FMA(0.7f, ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z, target.z);
#endif
    ConfigureTargetModeCamera(&((CameraControlState *)(g_cameraControl))->eye, &target, ((CameraControlState *)(g_cameraControl))->targetFov);
#if defined(SHENMUE_S1_SHC)
done:
#if defined(SHENMUE_TARGET_S1_DC_EU)
    {
        const int32_t speed = CameraSpeedPercentage();
        return speed;
    }
#else
    return CameraSpeedPercentage();
#endif
#else
    return CameraSpeedPercentage((const CameraControlState *)(g_cameraControl));
#endif
unavailable:
    return -1;
}
#endif

#if SHENMUE_IS_DEMO
int32_t CACH_UpdateInterpolatedTargetSpeed() {
    const InputSlot *input;
    CameraControlState *control;
    float acceleration;
    float response;
#if MATCHING
    volatile int32_t axis;
#else
    int32_t axis;
#endif
    int16_t x;
    int32_t rawY;
    int16_t y;
    float deltaX;
    float deltaY;
    Vector3 target;
    if (!g_cameraAnchorA)
        return -1;
    if (((const CameraControlState *)(g_cameraControl))->mode != 1 || g_cameraGlobalState >= 0)
        return -1;
    input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    control = ((CameraControlState *)(g_cameraControl));
    {
int16_t changed = 0;
    acceleration = 0.39999998f;
    if ((input->held & 0xc0U) != 0xc0U) {
        if ((input->held & 0x40U) && (control->speedCurrent > control->speedMinimum + 25.0f || control->speedVelocity > -0.99999994f)) {
            if (control->speedVelocity > 0.0f)
                control->speedVelocity = 0.0f;
            control = ((CameraControlState *)(g_cameraControl));
            control->speedVelocity -= acceleration;
            if (-6.0f > control->speedVelocity)
                ((CameraControlState *)(g_cameraControl))->speedVelocity = -6.0f;
            ++changed;
        }
        if (input->held & 0x80U) {
            control = ((CameraControlState *)(g_cameraControl));
            if (control->speedCurrent < control->speedMaximum - 25.0f || control->speedVelocity < 0.99999994f) {
                if (control->speedVelocity < 0.0f)
                    ((CameraControlState *)(g_cameraControl))->speedVelocity = 0.0f;
                control = ((CameraControlState *)(g_cameraControl));
                control->speedVelocity += acceleration;
                if (control->speedVelocity > 6.0f)
                    ((CameraControlState *)(g_cameraControl))->speedVelocity = 6.0f;
                ++changed;
            }
        }
    }
    control = ((CameraControlState *)(g_cameraControl));
    if (!changed) {
        const float decay = 0.59999996f;
        if (control->speedVelocity > 0.0f) {
            control->speedVelocity -= decay;
            if (control->speedVelocity < 0.0f)
                ((CameraControlState *)(g_cameraControl))->speedVelocity = 0.0f;
        } else {
            control->speedVelocity += decay;
            if (control->speedVelocity > 0.0f)
                ((CameraControlState *)(g_cameraControl))->speedVelocity = 0.0f;
        }
    }
    control = ((CameraControlState *)(g_cameraControl));
    control->speedCurrent += control->speedVelocity;
    if (control->speedCurrent < control->speedMinimum)
        ((CameraControlState *)(g_cameraControl))->speedCurrent = control->speedMinimum;
    control = ((CameraControlState *)(g_cameraControl));
    if (control->speedCurrent > control->speedMaximum)
        control->speedCurrent = control->speedMaximum;
    ConvertTargetSpeedToEuler(&control->gripRotation);
    control = ((CameraControlState *)(g_cameraControl));
    control->gripOffset[1].x = 0.0f;
    control->gripOffset[1].y = 0.0f;
    control->gripOffset[1].z = 0.0f;
    control->gripOffset[2].x = 0.0f;
    control->gripOffset[2].y = 0.0f;
    control->gripOffset[2].z = 0.0f;
    CalculateMatrixEulerAngles();
    TransformMatrixCoordinatesAndCalculateEulerAngles();
    control = ((CameraControlState *)(g_cameraControl));
    CHAR_GetPosition(((Character *)(g_shenmueCamera0)), &control->gripOffset[1]);
    response = SHEN_FMA(0.19999999f, control->speedCurrent / 100.0f, 0.59999996f);
    control->gripOffset[1].x = (control->camera0Position.x - control->gripOffset[1].x) * response;
    control->gripOffset[1].y = (control->camera0Position.y - control->gripOffset[1].y) * response;
    control->gripOffset[1].z = (control->camera0Position.z - control->gripOffset[1].z) * response;
    control->swayPhase[0] += 364;
    control->swayPhase[1] += 546;
    control->swayPhase[2] += 728;
    for (axis = 0; axis < 3; ++axis) {
        float sine;
        control = ((CameraControlState *)(g_cameraControl));
        control->swayPhase[axis] = ((uint16_t)(control->swayPhase[axis]));
        sine = njSin(control->swayPhase[axis]);
        (&control->gripOffset[2].x)[axis] = sine * 0.005f;
    }
    CalculateMatrixEulerAngles();
    TransformMatrixCoordinatesAndCalculateEulerAngles();
    x = ((int16_t)(((int32_t)(input->leftStickX)) - 128));
    rawY = ((int32_t)(input->leftStickY)) - 128;
    y = ((int16_t)(rawY * ((int16_t)(CAME_GetVerticalInputSign()))));
    control = ((CameraControlState *)(g_cameraControl));
    deltaX = CACH_GetInputDelta(control->analogDelta.x, x);
    deltaY = CACH_GetInputDelta(control->analogDelta.y, y);
    control->analogDelta.x += deltaX;
    ((CameraControlState *)(g_cameraControl))->analogDelta.y += deltaY;
    control = ((CameraControlState *)(g_cameraControl));
    target = control->gripOffset[0];
    target.y = SHEN_FMA(0.5f, control->gripOffset[1].y, target.y);
    ConfigureTargetModeCamera(&control->eye, &target);
    return ((int32_t)(((const CameraControlState *)(g_cameraControl))->speedCurrent));

}
}
#endif

int32_t CACH_BeginInteractionMode(void *targetOrPosition, int32_t type) {
#if SHENMUE_IS_S1
    int32_t result;
    const float *opacity;
#endif
    if (!g_cameraAnchorA)
        return -1;
    CACH_SaveActiveInteraction();
#if SHENMUE_IS_S1
    ((CachContextState *)(g_camera))->analogDelta.x = ((CachContextState *)(g_camera))->analogDelta.y = ((CachContextState *)(g_camera))->analogDelta.z = 0.0f;
    opacity = &((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    ((CachContextState *)(g_camera))->savedPlayerOpacity = *opacity;
    ((CachContextState *)(g_camera))->savedFov = CAME_GetFieldOfView();
    ((CachContextState *)(g_camera))->examineFov = kCachDefaultExamineFov;
#endif
    g_cachModeFlags &= ~0x2000;
#if SHENMUE_IS_S1
    if (!((CachContextState *)(g_camera))->state && !((const CameraControlState *)(g_cameraControl))->mode) {
    switch (((CachContextState *)(g_camera))->interactionType = (int16_t)type) {
#else
    if (((CachContextState *)(g_camera))->state || ((const CameraControlState *)(g_cameraControl))->mode)
        return -1;
    ((CachContextState *)(g_camera))->interactionType = ((int16_t)(type));
    switch ((int16_t)(type)) {
#endif
    case 0:
    case 1:
    case 2:
    case 3:
        BeginHeldExamination(((Character *)(targetOrPosition)));
        break;
    case 10:
    case 11:
#if SHENMUE_IS_S1
        BeginSlidingExamination(((Character *)(targetOrPosition)));
        break;
    case 20:
    case 21:
        BeginHingedExamination(((Character *)(targetOrPosition)));
#else
    case 20:
    case 21:
        BeginSlidingOrHingedExamination(((Character *)(targetOrPosition)));
#endif
        break;
    case 30:
        BeginLiftedExamination(((Character *)(targetOrPosition)));
        break;
    case 40:
        BeginTakenExamination(((Character *)(targetOrPosition)));
        break;
    case 50:
        BeginFramedExamination(((Character *)(targetOrPosition)));
        break;
    case 60:
        BeginPositionExamination(((const Vector3 *)(targetOrPosition)));
        break;
    default:
        ((CachContextState *)(g_camera))->interactionType = -1;
        break;
    }
#if SHENMUE_IS_S1
    if (((CachContextState *)(g_camera))->interactionType < 0) {
        result = 1;
    } else {
        ((CachContextState *)(g_camera))->state = 4;
        g_cameraGlobalState = 0;
        result = 0;
    }
    } else {
        result = -1;
    }
    return result;
#else
    if (((CachContextState *)(g_camera))->interactionType < 0)
        return 1;
    ((CachContextState *)(g_camera))->state = 4;
    g_cameraGlobalState = 0;
    return 0;
#endif
}

int32_t CACH_RequestInteractionExit() {
#if SHENMUE_IS_S1
    if (g_cameraAnchorA) {
        CachContextState *context = ((CachContextState *)(g_camera));
        if (context->state == 4 && !((CameraControlState *)(g_cameraControl))->mode && g_cameraGlobalState < 0) {
            context->state = 5;
            g_cameraGlobalState = 0;
            return 0;
        }
    }
    return -1;
#else
    if (!g_cameraAnchorA || ((CachContextState *)(g_camera))->state != 4 || ((CameraControlState *)(g_cameraControl))->mode || g_cameraGlobalState >= 0)
        return -1;
    ((CachContextState *)(g_camera))->state = 5;
    g_cameraGlobalState = 0;
    return 0;
#endif
}

#if SHENMUE_IS_S1
static void CACH_GetSwayPositions(Vector3 *eye, Vector3 *target);
#endif

int32_t CACH_PollInteractionMode() {
    int32_t result;
    if (!g_cameraAnchorA)
        return -1;
#if SHENMUE_IS_S1
    if (!((uint8_t)(shenGetPlayerGameState())) || ((uint8_t)(GetNotebookHelpOverrideActive())))
        return 0;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (!g_framePresentationPermission)
        return 0;
#endif
#endif
    {

    switch (((const CachContextState *)(g_camera))->interactionType) {
    case 0:
    case 1:
    case 2:
    case 3:
        result = PollHeldExamination();
        break;
    case 10:
    case 11:
#if SHENMUE_IS_S1
        result = PollSlidingExamination();
        break;
    case 20:
    case 21:
        result = PollHingedExamination();
#else
    case 20:
    case 21:
        result = PollSlidingOrHingedExamination();
#endif
        break;
    case 30:
        result = PollLiftedExamination();
        break;
    case 40:
        result = PollTakenExamination();
        break;
    case 50:
        result = PollFramedExamination();
        break;
    case 60:
        result = PollPositionExamination();
        break;
    default:
        return -1;
    }
    {
#if SHENMUE_IS_S1
    if (((CachContextState *)(g_camera))->state == 4 && g_cameraGlobalState < 0)
        CACH_GetSwayPositions(&((CachContextState *)(g_camera))->lastCurvePosition, &((CachContextState *)(g_camera))->lastAcceleratedTarget);
    if (!((CachContextState *)(g_camera))->state) {
        {
        int32_t index = 0;
        do {
            if (((uintptr_t)(((CachContextState *)(g_camera))->attachments[index].modelOwner)) & ~((uintptr_t)(0xf)))
                PAKF_ReleaseCharacterModel(((CachContextState *)(g_camera))->attachments[index].modelOwner);
            ((CachContextState *)(g_camera))->attachments[index].modelOwner = nullptr;
        } while (++index < 2);
        }
        {
        if (((CachContextState *)(g_cacheData))->state) {
            {
            int32_t slot;
            *((CachContextState *)(g_camera)) = *((CachContextState *)(g_cacheData));
            ((CachContextState *)(g_cacheData))->state = 0;
            ((CachContextState *)(g_cacheData))->chara = nullptr;
            ((CachContextState *)(g_cacheData))->observeMode = 0;
            for (slot = 0; slot < 2; slot++)
                ((CachContextState *)(g_cacheData))->attachments[slot].modelOwner = nullptr;
        }
        }
#else
    CachContextState *const context = ((CachContextState *)(g_camera));
    if (context->state == 4 && g_cameraGlobalState < 0) {
        context->lastCurvePosition = g_cachSwayEye;
        context->lastAcceleratedTarget = g_cachSwayTarget;
    }
    if (!context->state) {
        {
    CachContextState * cached;

        { int32_t index = 0;
for (; index < 2; ++index) {
            CachAttachmentRecord *attachment = &(context->attachments[index]);
            if (attachment->modelOwner) {
                PAKF_ReleaseCharacterModel(attachment->modelOwner);
                attachment->modelOwner = nullptr;
            }
        }
}
        cached = ((CachContextState *)(g_cacheData));
        if (cached->state) {
            *context = *cached;
            cached->state = 0;
        }
#endif
    }
    }
    return result;
}
}
}

int32_t PollHeldExamination() {
    int32_t result = 0;
    switch (((CachContextState *)(g_camera))->state) {
    case 4:
        switch (g_cameraGlobalState) {
        case 0:
            UpdateHandMotData();
            shenStartObserveMode();
            camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 0.0f, nullptr);
            PlaceHeldExaminationHands();
            ++g_cameraGlobalState;
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                ApplySceneSplineAndRotationSetup();
                switch (((CachContextState *)(g_camera))->interactionType) {
                case 0:
                    camCtrlSetAnchorNodeTo(kExamineReachPoseType0, g_quadraticCurveRemaining * kCachExaminationReachDurationScale, nullptr);
                    break;
                case 1:
                    camCtrlSetAnchorNodeTo(kExamineReachPoseType1, g_quadraticCurveRemaining * kCachExaminationReachDurationScale, nullptr);
                    break;
                default:
                    camCtrlSetAnchorNodeTo(kExamineReachPose, g_quadraticCurveRemaining * kCachExaminationReachDurationScale, nullptr);
                    break;
                }
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (AdjustCameraViewAndFoV()) {
                g_quadraticCurveRemaining = 10.0f;
                switch (((CachContextState *)(g_camera))->interactionType) {
                case 0:
                    camCtrlSetAnchorNodeTo(kExamineGraspPoseType0, g_quadraticCurveRemaining, nullptr);
                    break;
                case 1:
                    camCtrlSetAnchorNodeTo(kExamineGraspPoseType1, g_quadraticCurveRemaining, ((CachContextState *)(g_camera))->chara);
                    break;
                default:
                    camCtrlSetAnchorNodeTo(kExamineGraspPose, g_quadraticCurveRemaining, nullptr);
                    break;
                }
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (StepHeldExaminationHands()) {
                if (g_globalSoundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_globalSoundCommand, 0, 0);
#endif
                    g_globalSoundCommand = 0;
                }
                SyncCurrentPositionAndRotationFromCamera();
                FitHeldExaminationViewCurves();
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            if (Camera_UpdateRailProgress()) {
                if (g_soundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_soundCommand, 0, 0);
#endif
                    g_soundCommand = 0;
                }
#if SHENMUE_IS_S1
                CACH_AttachHandsToTarget(nullptr);
#else
                CACH_DetachHandsFromTarget();
#endif
                if (((CachContextState *)(g_camera))->interactionType == 2) {
#if SHENMUE_IS_S1
                    Mt5Object *const lid = ((Mt5Object *)(((CachContextState *)(g_camera))->chara->model))->child;
#else
                    Mt5Object *const lid = ((Mt5Object *)(((CachContextState *)(g_camera))->chara->attachmentControl))->child;
#endif
                    if (lid)
                        lid->rotation.x = 0;
                }
                UpdateHandMotData();
                ++g_cameraGlobalState;
            }
            break;
        default:
            g_cameraGlobalState = -1;
            result = 1;
            break;
        }
        break;
    case 5:
        switch (g_cameraGlobalState) {
        case 0:
            if (camCtrlUpdateAccelTerm()) {
                camCtrlSetAnchorNodeTo(kTargetPoseMode8, 0.0f, nullptr);
                PlaceHandsForHeldRelease();
                ++g_cameraGlobalState;
            }
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                ApplyRelativePositionToEntity(
                    ((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &CACH_LEFT_HAND.position);
                ApplyRelativePositionToEntity(
                    ((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &CACH_RIGHT_HAND.position);
                if (g_globalSoundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_globalSoundCommand, 0, 0);
#endif
                    g_globalSoundCommand = 0;
                }
#if SHENMUE_IS_S1
                g_quadraticCurveRemaining = 30.0f;
                camCtrlSetAnchorNodeTo(kTargetGripPoseMode8, 15.0f, ((CachContextState *)(g_camera))->chara);
#else
                g_quadraticCurveRemaining = 40.0f;
                camCtrlSetAnchorNodeTo(kTargetGripPoseMode8, 20.0f, ((CachContextState *)(g_camera))->chara);
#endif
                SyncCurrentPositionAndRotationFromCamera();
                FitHeldExaminationReturnCurves();
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (AdvanceHeldExaminationReturn()) {
                if (g_soundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_soundCommand, 0, 0);
#endif
                    g_soundCommand = 0;
                }
#if SHENMUE_IS_S1
                CACH_AttachHandsToTarget(nullptr);
#else
                CACH_DetachHandsFromTarget();
#endif
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            UpdateWithCurve();
            ++g_cameraGlobalState;
            break;
        case 4:
            if (CalculateAndAdjustVectorsForCameraFieldOfView()) {
                UpdateHandMotData();
                shenEndObserveMode();
                ++g_cameraGlobalState;
            }
            break;
        default:
            ((CachContextState *)(g_camera))->state = 0;
            g_cameraGlobalState = -1;
            result = 1;
            break;
        }
        break;
    default:
        ((CachContextState *)(g_camera))->state = 0;
        result = 1;
    }
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootPosition);
#if SHENMUE_IS_S1
    CACH_GET_EXAMINATION_ROTATION(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootRotation);
#else
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootRotation);
#endif
    return result;
}

#if SHENMUE_IS_S1
int32_t PollSlidingExamination() {
    CachQuadraticCurve *anchorA = &g_cachCurveAnchorA;
    CachQuadraticCurve *anchorB = &g_cachCurveAnchorB;
    Vector3 sampleTimes;
    HandModelWork *hand;
    Vector3 *times = &sampleTimes;
    CachContextState *const context = ((CachContextState *)(g_camera));
    int32_t result = 0;
    switch (context->state) {
    case 4:
        switch (g_cameraGlobalState) {
        case 0:
            UpdateHandMotData();
            shenStartObserveMode();
            camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 0.0f, nullptr);
            PlaceSlidingExaminationHands();
            ++g_cameraGlobalState;
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                ApplySceneSplineAndRotationSetup();
                camCtrlSetAnchorNodeTo(kTargetPoseMode8, g_quadraticCurveRemaining * 0.85f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (AdjustCameraViewAndFoV()) {
                g_quadraticCurveRemaining = 10.0f;
                camCtrlSetAnchorNodeTo(kExamineReachPoseType0, 10.0f, ((CachContextState *)(g_camera))->chara);
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (camCtrlResetForLooped()) {
                if (g_globalSoundCommand) {
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
                    g_globalSoundCommand = 0;
                }
                CaptureSlidingGrip();
                g_quadraticCurveRemaining = 30.0f;
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            if (SlideExaminationPart()) {
                if (g_soundCommand) {
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
                    g_soundCommand = 0;
                }
                ManipulateTransformationMatrix(0.0f, 0.0f, 0.0f);
                g_quadraticCurveRemaining = 30.0f;
                times->x = 0.0f;
                times->y = g_quadraticCurveRemaining * 0.5f;
                times->z = g_quadraticCurveRemaining;
                anchorA->acceleration = ((CachContextState *)(g_camera))->handTargetLeft;
                hand = ((HandModelWork *)(g_cameraAnchorA));
                HND_GetJointPosition(hand, 7, &anchorA->position);
                SetCachCurveMiddlePoint(0.6f, anchorA);
                FitCachQuadraticCurve(times, anchorA);
                anchorB->acceleration = ((CachContextState *)(g_camera))->handTargetRight;
                hand = ((HandModelWork *)(g_cameraAnchorB));
                HND_GetJointPosition(hand, 7, &anchorB->position);
                SetCachCurveMiddlePoint(0.6f, anchorB);
                FitCachQuadraticCurve(times, anchorB);
                camCtrlSetAnchorNodeTo(kTargetGripPoseMode8, g_quadraticCurveRemaining * 0.5f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 5:
            if (ApplyRelativeSmoothedCameraPos()) {
                UpdateHandMotData();
                ++g_cameraGlobalState;
            }
            break;
        default:
            g_cameraGlobalState = -1;
            return 1;
        }
        break;
    case 5:
        switch (g_cameraGlobalState) {
        case 0:
            if (camCtrlUpdateAccelTerm()) {
                g_quadraticCurveRemaining = 30.0f;
                camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 0.0f, nullptr);
                PlaceHandsForSlidingRelease();
                ++g_cameraGlobalState;
            }
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                camCtrlSetAnchorNodeTo(kTargetPoseMode8, g_quadraticCurveRemaining * 0.85f, nullptr);
                times->x = 0.0f;
                times->y = g_quadraticCurveRemaining * 0.5f;
                times->z = g_quadraticCurveRemaining;
                anchorA->acceleration = CACH_LEFT_HAND.position;
                hand = ((HandModelWork *)(g_cameraAnchorA));
                HND_GetJointPosition(hand, 7, &anchorA->position);
                SetCachCurveMiddlePoint(0.299999983f, anchorA);
                FitCachQuadraticCurve(times, anchorA);
                anchorB->acceleration = CACH_RIGHT_HAND.position;
                hand = ((HandModelWork *)(g_cameraAnchorB));
                HND_GetJointPosition(hand, 7, &anchorB->position);
                SetCachCurveMiddlePoint(0.299999983f, anchorB);
                FitCachQuadraticCurve(times, anchorB);
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (ApplyRelativeSmoothedCameraPos()) {
                if (g_globalSoundCommand) {
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
                    g_globalSoundCommand = 0;
                }
                g_quadraticCurveRemaining = 30.0f;
                camCtrlSetAnchorNodeTo(kExamineReachPoseType0, 15.0f, ((CachContextState *)(g_camera))->chara);
                CaptureSlidingGrip();
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (SlideExaminationPartBack()) {
                if (g_soundCommand) {
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
                    g_soundCommand = 0;
                }
                g_quadraticCurveRemaining = 30.0f;
                camCtrlSetAnchorNodeTo(kTargetGripPoseMode8, 15.0f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            UpdateWithCurve();
            ++g_cameraGlobalState;
            break;
        case 5:
            if (CalculateAndAdjustVectorsForCameraFieldOfView()) {
                UpdateHandMotData();
                shenEndObserveMode();
                ++g_cameraGlobalState;
            }
            break;
        default:
            context->state = 0;
            g_cameraGlobalState = -1;
            result = 1;
        }
        break;
    default:
        context->state = 0;
        result = 1;
    }
    return result;
}

int32_t PollHingedExamination() {
    CachQuadraticCurve *curve;
    Vector3 sampleTimes;
    Vector3 *times;
    int32_t result = 0;
    CachContextState *const context = ((CachContextState *)(g_camera));
    switch (context->state) {
    case 4:
        switch (g_cameraGlobalState) {
        case 0:
            UpdateHandMotData();
            shenStartObserveMode();
            camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 0.0f, nullptr);
            PlaceHingedExaminationHands();
            ++g_cameraGlobalState;
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                ApplySceneSplineAndRotationSetup();
                camCtrlSetAnchorNodeTo(kExamineReachPose, g_quadraticCurveRemaining * 0.85f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (AdjustCameraViewAndFoV()) {
                g_quadraticCurveRemaining = 10.0f;
                camCtrlSetAnchorNodeTo(kExamineGraspPose, 10.0f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (camCtrlResetForLooped()) {
                if (g_globalSoundCommand) {
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
                    g_globalSoundCommand = 0;
                }
                CaptureSlidingGrip();
                g_quadraticCurveRemaining = 30.0f;
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            if (SwingExaminationPart()) {
                if (g_soundCommand) {
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
                    g_soundCommand = 0;
                }
                ManipulateTransformationMatrix(0.05f, 0.03f, 0.01f);
                UpdateHandMotData();
                ++g_cameraGlobalState;
            }
            break;
        default:
            g_cameraGlobalState = -1;
            return 1;
        }
        break;
    case 5:
        switch (g_cameraGlobalState) {
        case 0:
            if (camCtrlUpdateAccelTerm()) {
                g_quadraticCurveRemaining = 2.9999998f;
                camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 0.0f, nullptr);
                PlaceHandsForHingedRelease();
                ++g_cameraGlobalState;
            }
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                camCtrlSetAnchorNodeTo(kTargetPoseMode8, 0.0f, nullptr);
                times = &sampleTimes;
                times->x = 0.0f;
                times->y = g_quadraticCurveRemaining * 0.5f;
                times->z = g_quadraticCurveRemaining;
                curve = &g_cachCurveAnchorA;
                curve->acceleration = CACH_LEFT_HAND.position;
                HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorA)), 7, &curve->position);
                SetCachCurveMiddlePoint(0.299999983f, curve);
                FitCachQuadraticCurve(times, curve);
                curve = &g_cachCurveAnchorB;
                curve->acceleration = CACH_RIGHT_HAND.position;
                HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorB)), 7, &curve->position);
                SetCachCurveMiddlePoint(0.299999983f, curve);
                FitCachQuadraticCurve(times, curve);
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (ApplyRelativeSmoothedCameraPos()) {
                if (g_globalSoundCommand) {
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
                    g_globalSoundCommand = 0;
                }
                g_quadraticCurveRemaining = 30.0f;
                camCtrlSetAnchorNodeTo(kTargetPoseMode8, 15.0f, ((CachContextState *)(g_camera))->chara);
                CaptureSlidingGrip();
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (SwingExaminationPartBack()) {
                if (g_soundCommand) {
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
                    g_soundCommand = 0;
                }
                g_quadraticCurveRemaining = 30.0f;
                camCtrlSetAnchorNodeTo(kTargetGripPoseMode8, 15.0f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            UpdateWithCurve();
            ++g_cameraGlobalState;
            break;
        case 5:
            if (CalculateAndAdjustVectorsForCameraFieldOfView()) {
                UpdateHandMotData();
                shenEndObserveMode();
                ++g_cameraGlobalState;
            }
            break;
        default:
            context->state = 0;
            g_cameraGlobalState = -1;
            result = 1;
        }
        break;
    default:
        context->state = 0;
        result = 1;
    }
    return result;
}
#endif

int32_t PollLiftedExamination() {
    int32_t result = 0;
    CachContextState *const context = ((CachContextState *)(g_camera));
    switch (context->state) {
    case 4:
        switch (g_cameraGlobalState) {
        case 0:
            UpdateHandMotData();
            shenStartObserveMode();
            camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 0.0f, nullptr);
            PlaceLiftedExaminationHands();
            ++g_cameraGlobalState;
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                ApplySceneSplineAndRotationSetup();
                if (g_cachModeFlags & 0x100U)
                    camCtrlSetAnchorNodeTo(kTargetPoseDefault, g_quadraticCurveRemaining * 0.7f, nullptr);
                else
                    camCtrlSetAnchorNodeTo(kTargetPoseMode8, g_quadraticCurveRemaining * 0.7f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (AdjustCameraViewAndFoV()) {
                if (g_cachModeFlags & 0x100U)
                    camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 20.0f, ((CachContextState *)(g_camera))->chara);
                else
                    camCtrlSetAnchorNodeTo(kTargetGripPoseMode8, 20.0f, ((CachContextState *)(g_camera))->chara);
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                if (g_globalSoundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_globalSoundCommand, 0, 0);
#endif
                    g_globalSoundCommand = 0;
                }
                CaptureLiftedExaminationGrip();
                FitLiftedExaminationViewCurves();
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            if (AdvanceLiftedExaminationEnter()) {
                if (g_soundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_soundCommand, 0, 0);
#endif
                    g_soundCommand = 0;
                }
#if SHENMUE_IS_S1
                FinishLiftedExaminationEnter();
#endif
                UpdateHandMotData();
                ++g_cameraGlobalState;
            }
            break;
        default:
            g_cameraGlobalState = -1;
            result = 1;
        }
        break;
    case 5:
        switch (g_cameraGlobalState) {
        case 0:
            if (camCtrlUpdateAccelTerm()) {
                if (g_cachModeFlags & 0x100U)
                    camCtrlSetAnchorNodeTo(kTargetPoseDefault, 0.0f, nullptr);
                else
                    camCtrlSetAnchorNodeTo(kTargetPoseMode8, 0.0f, nullptr);
                PlaceHandsForLiftedRelease();
                ++g_cameraGlobalState;
            }
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                if (g_cachModeFlags & 0x100U)
                    camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 20.0f, ((CachContextState *)(g_camera))->chara);
                else
                    camCtrlSetAnchorNodeTo(kTargetGripPoseMode8, 20.0f, ((CachContextState *)(g_camera))->chara);
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                if (g_globalSoundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_globalSoundCommand, 0, 0);
#endif
                    g_globalSoundCommand = 0;
                }
                CaptureLiftedExaminationGrip();
                FitLiftedExaminationReturnCurves();
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (AdvanceLiftedExaminationReturn()) {
                if (g_soundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_soundCommand, 0, 0);
#endif
                    g_soundCommand = 0;
                }
                if (g_cachModeFlags & 0x100U)
                    camCtrlSetAnchorNodeTo(kTargetPoseDefault, 10.0f, nullptr);
                else
                    camCtrlSetAnchorNodeTo(kTargetPoseMode8, 10.0f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            UpdateWithCurve();
            ++g_cameraGlobalState;
            break;
        case 5:
            if (CalculateAndAdjustVectorsForCameraFieldOfView()) {
                UpdateHandMotData();
                shenEndObserveMode();
                ++g_cameraGlobalState;
            }
            break;
        default:
            context->state = 0;
            g_cameraGlobalState = -1;
            result = 1;
        }
        break;
    default:
        context->state = 0;
        result = 1;
    }
    return result;
}

#if SHENMUE_IS_S1
int32_t PollTakenExamination() {
    int32_t result = 0;
    HandModelWork *const anchor = ((HandModelWork *)(g_cameraAnchorA));
    switch (((CachContextState *)(g_camera))->state) {
    case 4:
        switch (g_cameraGlobalState) {
        case 0:
            UpdateHandMotData();
            shenStartObserveMode();
            camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 0.0f, nullptr);
            PlaceTakenExaminationHands();
            ++g_cameraGlobalState;
            break;
        case 1:
            if (HND_IsPlaybackComplete(anchor)) {
                ApplySceneSplineAndRotationSetup();
                camCtrlSetAnchorNodeTo(kExamineReachPoseType40, g_quadraticCurveRemaining * kCachExaminationReachDurationScale, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (AdjustCameraViewAndFoV()) {
                camCtrlSetAnchorNodeTo(kExamineGraspPoseType40, 20.0f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (HND_IsPlaybackComplete(anchor)) {
                if (g_globalSoundCommand) {
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
                    g_globalSoundCommand = 0;
                }
                SyncCurrentPositionAndRotationFromCamera();
                FitTakenExaminationViewCurves();
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            if (AdvanceTakenExaminationEnter()) {
                if (g_soundCommand) {
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
                    g_soundCommand = 0;
                }
                FinishLiftedExaminationEnter();
                CACH_AttachHandsToTarget(nullptr);
                UpdateHandMotData();
                CHAR_SetMotionFlags(((CachContextState *)(g_camera))->chara, 3, 0);
                ++g_cameraGlobalState;
            }
            break;
        default:
            g_cameraGlobalState = -1;
            result = 1;
        }
        break;
    case 5:
        switch (g_cameraGlobalState) {
        case 0:
            if (camCtrlUpdateAccelTerm()) {
                CHAR_SetMotionFlags(((CachContextState *)(g_camera))->chara, 3, 1);
                camCtrlSetAnchorNodeTo(kExamineReachPoseType40, 0.0f, nullptr);
                PlaceHandsForTakenRelease();
                ++g_cameraGlobalState;
            }
            break;
        case 1:
            if (HND_IsPlaybackComplete(anchor)) {
                camCtrlSetAnchorNodeTo(kExamineGraspPoseType40, 20.0f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (HND_IsPlaybackComplete(anchor)) {
                if (g_globalSoundCommand) {
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
                    g_globalSoundCommand = 0;
                }
                SyncCurrentPositionAndRotationFromCamera();
                FitTakenExaminationReturnCurves();
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (AdvanceTakenExaminationReturn()) {
                if (g_soundCommand) {
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
                    g_soundCommand = 0;
                }
                CACH_AttachHandsToTarget(nullptr);
                camCtrlSetAnchorNodeTo(kExamineReachPoseType40, 10.0f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            UpdateWithCurve();
            ++g_cameraGlobalState;
            break;
        case 5:
            if (CalculateAndAdjustVectorsForCameraFieldOfView()) {
                UpdateHandMotData();
                shenEndObserveMode();
                ++g_cameraGlobalState;
            }
            break;
        default:
            ((CachContextState *)(g_camera))->state = 0;
            g_cameraGlobalState = -1;
            result = 1;
        }
        break;
    default:
        result = 1;
        ((CachContextState *)(g_camera))->state = 0;
    }
    return result;
}
#endif

#if SHENMUE_IS_DEMO
int32_t PollTakenExamination() {
    CachContextState *const context = ((CachContextState *)(g_camera));
    if (context->state == 4) {
        switch (g_cameraGlobalState) {
        case 0:
            UpdateHandMotData();
            shenStartObserveMode();
            camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 0.0f, nullptr);
            PlaceTakenExaminationHands();
            ++g_cameraGlobalState;
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                ApplySceneSplineAndRotationSetup();
                camCtrlSetAnchorNodeTo(kExamineReachPoseType40, g_quadraticCurveRemaining * kCachExaminationReachDurationScale, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (AdjustCameraViewAndFoV()) {
                camCtrlSetAnchorNodeTo(kExamineGraspPoseType40, 20.0f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                if (g_globalSoundCommand) {
                    sondExecuteAICACommand(g_globalSoundCommand, 0, 0);
                    g_globalSoundCommand = 0;
                }
                SyncCurrentPositionAndRotationFromCamera();
                FitTakenExaminationViewCurves();
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            if (AdvanceTakenExaminationEnter()) {
                if (g_soundCommand) {
                    sondExecuteAICACommand(g_soundCommand, 0, 0);
                    g_soundCommand = 0;
                }
                CACH_DetachHandsFromTarget();
                UpdateHandMotData();
                CHAR_SetMotionFlags(((CachContextState *)(g_camera))->chara, 3, 0);
                ++g_cameraGlobalState;
            }
            break;
        default:
            g_cameraGlobalState = -1;
            return 1;
        }
    } else if (context->state == 5) {
        switch (g_cameraGlobalState) {
        case 0:
            if (camCtrlUpdateAccelTerm()) {
                CHAR_SetMotionFlags(((CachContextState *)(g_camera))->chara, 3, 1);
                camCtrlSetAnchorNodeTo(kExamineReachPoseType40, 0.0f, nullptr);
                PlaceHandsForTakenRelease();
                ++g_cameraGlobalState;
            }
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                camCtrlSetAnchorNodeTo(kExamineGraspPoseType40, 20.0f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                if (g_globalSoundCommand) {
                    sondExecuteAICACommand(g_globalSoundCommand, 0, 0);
                    g_globalSoundCommand = 0;
                }
                SyncCurrentPositionAndRotationFromCamera();
                FitTakenExaminationReturnCurves();
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (AdvanceTakenExaminationReturn()) {
                if (g_soundCommand) {
                    sondExecuteAICACommand(g_soundCommand, 0, 0);
                    g_soundCommand = 0;
                }
                CACH_DetachHandsFromTarget();
                camCtrlSetAnchorNodeTo(kExamineReachPoseType40, 10.0f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            UpdateWithCurve();
            ++g_cameraGlobalState;
            break;
        case 5:
            if (CalculateAndAdjustVectorsForCameraFieldOfView()) {
                UpdateHandMotData();
                shenEndObserveMode();
                ++g_cameraGlobalState;
            }
            break;
        default:
            context->state = 0;
            g_cameraGlobalState = -1;
            return 1;
        }
    } else {
        context->state = 0;
        return 1;
    }
    return 0;
}
#endif

#if SHENMUE_IS_DEMO
int32_t AdvanceTakenExaminationEnter() {
    const int32_t finished = Camera_UpdateRailProgress();
    if (finished) {
        CachContextState *context = ((CachContextState *)(g_camera));
        context->armEndRotationLeft = context->armJointRotationLeft;
        context->armJointRotationLeft = g_cachArmRotationA;
        context->armEndRotationRight = context->armJointRotationRight;
        context->armJointRotationRight = g_cachArmRotationB;
        CHAR_GetPosition(((Character *)(g_cameraTargetEntity)), &CACH_HAND_LEFT(context).position);
        context = ((CachContextState *)(g_camera));
        CHAR_GetPosition(((Character *)(g_shenmueCamera0)), &CACH_HAND_RIGHT(context).position);
        context = ((CachContextState *)(g_camera));
        CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), &context->handBaseRotationLeft);
        context = ((CachContextState *)(g_camera));
        CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), &context->handBaseRotationRight);
        CACH_NormalizeEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
        CACH_NormalizeEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationRight);
    }
    return finished;
}

int32_t AdvanceTakenExaminationReturn() {
    return Camera_UpdateRailProgress();
}
#endif

int32_t PollFramedExamination() {
    int32_t result = 0;
    CachContextState *const context = ((CachContextState *)(g_camera));
    switch (context->state) {
    case 4:
        switch (g_cameraGlobalState) {
        case 0:
            UpdateHandMotData();
            shenStartObserveMode();
            camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 0.0f, nullptr);
            PlaceFramedExaminationHands();
            ++g_cameraGlobalState;
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                ApplySceneSplineAndRotationSetup();
                camCtrlSetAnchorNodeTo(kTargetPoseDefault, g_quadraticCurveRemaining * kCachExaminationReachDurationScale, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (AdjustCameraViewAndFoV()) {
                camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 20.0f, ((CachContextState *)(g_camera))->chara);
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                if (g_globalSoundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_globalSoundCommand, 0, 0);
#endif
                    g_globalSoundCommand = 0;
                }
                SyncCurrentPositionAndRotationFromCamera();
                FitFramedTakeCurves();
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            if (AdvanceFramedExaminationEnter()) {
                if (g_soundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_soundCommand, 0, 0);
#endif
                    g_soundCommand = 0;
                }
#if SHENMUE_IS_S1
                FinishLiftedExaminationEnter();
                CACH_AttachHandsToTarget(nullptr);
#else
                CACH_DetachHandsFromTarget();
#endif
                UpdateHandMotData();
                CHAR_SetMotionFlags(((CachContextState *)(g_camera))->chara, 3, 0);
                ++g_cameraGlobalState;
            }
            break;
        default:
            g_cameraGlobalState = -1;
            result = 1;
        }
        break;
    case 5:
        switch (g_cameraGlobalState) {
        case 0:
            if (camCtrlUpdateAccelTerm()) {
                CHAR_SetMotionFlags(((CachContextState *)(g_camera))->chara, 3, 1);
                camCtrlSetAnchorNodeTo(kTargetPoseDefault, 0.0f, nullptr);
                PlaceHandsForFramedRelease();
                ++g_cameraGlobalState;
            }
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 20.0f, ((CachContextState *)(g_camera))->chara);
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                if (g_globalSoundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_globalSoundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_globalSoundCommand, 0, 0);
#endif
                    g_globalSoundCommand = 0;
                }
                SyncCurrentPositionAndRotationFromCamera();
                FitFramedReturnCurves();
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (AdvanceFramedExaminationReturn()) {
                if (g_soundCommand) {
#if SHENMUE_IS_S1
                    SOND_ExecuteAICACommand(g_soundCommand, 0, 0);
#else
                    sondExecuteAICACommand(g_soundCommand, 0, 0);
#endif
                    g_soundCommand = 0;
                }
#if SHENMUE_IS_S1
                CACH_AttachHandsToTarget(nullptr);
                camCtrlSetAnchorNodeTo(kTargetPoseMode8, 10.0f, nullptr);
#else
                CACH_DetachHandsFromTarget();
                camCtrlSetAnchorNodeTo(kTargetPoseDefault, 10.0f, nullptr);
#endif
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            UpdateWithCurve();
            ++g_cameraGlobalState;
            break;
        case 5:
            if (CalculateAndAdjustVectorsForCameraFieldOfView()) {
                UpdateHandMotData();
                shenEndObserveMode();
                ++g_cameraGlobalState;
            }
            break;
        default:
            context->state = 0;
            g_cameraGlobalState = -1;
            result = 1;
        }
        break;
    default:
        context->state = 0;
        result = 1;
    }
    return result;
}

#if SHENMUE_IS_S1
int32_t PollPositionExamination() {
    int32_t result = 0;
    CachContextState *const context = ((CachContextState *)(g_camera));
    switch (context->state) {
    case 4:
        switch (g_cameraGlobalState) {
        case 0:
            if (context->primaryTransform) {
                shenStartObserveMode();
                FitPositionExaminationCurves();
                ++g_cameraGlobalState;
            } else {
                CAME_GetEyePosition(&context->previousEye);
                CAME_GetTargetPosition(&((CachContextState *)(g_camera))->previousTarget);
                CACH_SetSwayPositions(&((CachContextState *)(g_camera))->previousEye, &((CachContextState *)(g_camera))->previousTarget);
                g_cameraGlobalState += 2;
            }
            break;
        case 1:
            if (AdjustFieldOfView())
                ++g_cameraGlobalState;
            break;
        default:
            g_cameraGlobalState = -1;
            result = 1;
            break;
        }
        break;
    case 5:
        switch (g_cameraGlobalState) {
        case 0:
            if (context->primaryTransform) {
                if (camCtrlUpdateAccelTerm()) {
                    ++g_cameraGlobalState;
                    EndPositionExaminationObserve();
                }
            } else {
                g_cameraGlobalState += 2;
            }
            break;
        case 1:
            if (camCtrlRecalcPerspectiveFov()) {
                UI_SetDefaultHelp(((int8_t)(((CachContextState *)(g_camera))->previousHelpTokenId)), ((int8_t)(((CachContextState *)(g_camera))->previousButtonId)));
                SRCH_ExecuteCommand(2);
                ++g_cameraGlobalState;
            }
            break;
        default:
            context->state = 0;
            g_cameraGlobalState = -1;
            result = 1;
            break;
        }
        break;
    default:
        result = 1;
        context->state = 0;
        break;
    }
    return result;
}
#else
int32_t PollPositionExamination() {
    CachContextState *const context = ((CachContextState *)(g_camera));
    if (context->state == 4) {
        if (!g_cameraGlobalState) {
            if (!context->primaryTransform) {
                CAME_GetEyePosition(&context->previousEye);
                CAME_GetTargetPosition(&context->previousTarget);
                g_cachSwayEye = context->previousEye;
                g_cachSwayTarget = context->previousTarget;
                g_cameraGlobalState += 2;
            } else {
                shenStartObserveMode();
                FitPositionExaminationCurves();
                ++g_cameraGlobalState;
            }
        } else if (g_cameraGlobalState == 1) {
            if (AdjustFieldOfView())
                ++g_cameraGlobalState;
        } else {
            g_cameraGlobalState = -1;
            return 1;
        }
    } else if (context->state == 5) {
        if (!g_cameraGlobalState) {
            if (!context->primaryTransform) {
                g_cameraGlobalState = 2;
            } else if (camCtrlUpdateAccelTerm()) {
                ++g_cameraGlobalState;
                EndPositionExaminationObserve();
            }
        } else if (g_cameraGlobalState == 1) {
            if (camCtrlRecalcPerspectiveFov()) {
                UI_SetDefaultHelp(((int8_t)(context->previousHelpTokenId)), ((uint8_t)(context->previousButtonId)));
                SRCH_ExecuteCommand(2);
                ++g_cameraGlobalState;
            }
        } else {
            context->state = 0;
            g_cameraGlobalState = -1;
            return 1;
        }
    } else {
        context->state = 0;
        return 1;
    }
    return 0;
}
#endif

#if SHENMUE_IS_S1
int32_t CACH_LoadSpecialAssets(const SpecialAssetScriptRecord records[2]) {
    register int32_t index;
    int32_t count;
    const SpecialAssetScriptRecord *list;
    if (g_cameraAnchorA) {
        CACH_SaveActiveInteraction();
        list = records;
        for (index = count = 0; index < 2; ++index) {
            if (((const CachContextState *)(g_camera))->attachments[(int8_t)index].modelOwner)
                ++count;
        }
        if (!count && g_specialAssetType && !((const CachContextState *)(g_camera))->state && !((const CameraControlState *)(g_cameraControl))->mode) {
            index = 0;
            do {
                char directory[64];
                uint32_t area;
                register int32_t prefix;
                void *data;
                const char *asset = nullptr;
                int32_t wanted = list[index].stringIndex;
                const char *cursor = ((const char *)(g_specialAssetType));
                if (wanted >= 0) {
                    while (!asset && *cursor) {
                        if (--wanted < 0)
                            asset = cursor;
                        while (*cursor)
                            ++cursor;
                        ++cursor;
                    }
                }
                if (!asset)
                    continue;
                prefix = 1;
                switch (*asset) {
                case '#':
                    sprintf(directory, "scene/%02d/model/item", g_sceneId);
                    break;
                case '$':
                    {
                        const char *const bytes = ((const char *)(&area));
                        area = g_areaId;
                        sprintf(directory, "scene/%02d/%c%c%c%c", g_sceneId, bytes[0], bytes[1], bytes[2], bytes[3]);
                    }
                    break;
                case '%':
                    sprintf(directory, "model/item");
                    break;
                case '@':
                    sprintf(directory, "scene/%02d/model/chara", g_sceneId);
                    break;
                default:
                    prefix = 0;
                    sprintf(directory, "model/chara");
                    break;
                }
                data = ReadFile(directory, asset + prefix, SHEN_NAME_VALUE(TASK_CACH));
                if (!data)
                    ((CachContextState *)(g_camera))->attachments[(int8_t)index].modelOwner = ((PackModel *)(1));
                else
                    ((CachContextState *)(g_camera))->attachments[(int8_t)index].modelOwner = PAKF_ReadStandalone(((PakChunkHeader *)(data)));
                ((CachContextState *)(g_camera))->attachments[(int8_t)index].position = list[index].position;
                memcpy(&((CachContextState *)(g_camera))->attachments[(int8_t)index].rotation, &list[index].rotation, sizeof(Vector3i));
            } while (++index < 2);
            ((CachContextState *)(g_camera))->attachmentOpacity = 0.0f;
            return 0;
        }
    }
    return -1;
}
#else
int32_t CACH_LoadSpecialAssets(const SpecialAssetScriptRecord records[2]) {
    int32_t index;
    if (!g_cameraAnchorA)
        return -1;
    CACH_SaveActiveInteraction();
    {
    if (((CachContextState *)(g_camera))->attachments[0].modelOwner || ((CachContextState *)(g_camera))->attachments[1].modelOwner || !g_specialAssetType || ((CachContextState *)(g_camera))->state || ((const CameraControlState *)(g_cameraControl))->mode)
        return -1;
    for (index = 0; index < 2; ++index) {
        char directory[64];
        int32_t prefix;
        CachAttachmentRecord *attachment;
        const SpecialAssetScriptRecord *record = &(records[index]);
        const char *asset = nullptr;
        if (record->stringIndex >= 0) {
            const char *cursor = ((const char *)(g_specialAssetType));
            int32_t wanted = record->stringIndex;
            while (*cursor) {
                --wanted;
                if (wanted < 0)
                    asset = cursor;
                while (*cursor)
                    ++cursor;
                ++cursor;
                if (asset)
                    break;
            }
        }
        if (!asset)
            continue;

        prefix = 0;
        if (*asset == '$') {
            sprintf(
                directory, "scene/%02ld/%c%c%c%c", g_sceneId, ((char)(g_areaId)), ((char)(g_areaId >> 8)), ((char)(g_areaId >> 16)), ((char)(g_areaId >> 24)));
            prefix = 1;
        } else if (*asset == '@') {
            sprintf(directory, "scene/%02ld/model", g_sceneId);
            prefix = 1;
        } else {
            sprintf(directory, "/model/chara");
        }
        {
        void *const data = ReadFile(directory, asset + prefix, SHEN_NAME_VALUE(TASK_CACH));
        attachment = &(((CachContextState *)(g_camera))->attachments[index]);
        attachment->modelOwner = PAKF_ReadStandalone(((PakChunkHeader *)(data)));
        attachment->position = record->position;
        attachment->rotation = record->rotation;
    }
    }
    ((CachContextState *)(g_camera))->attachmentOpacity = 0.0f;
    return 0;
}
}
#endif

#if SHENMUE_IS_S1
uint8_t shenGetPlayerGameState();

int32_t CACH_UpdateSpecialAssetInput() {
    const InputSlot *input;
    const uint8_t *triggers;
    CachContextState *context;
    int32_t rawX;
    int32_t rawY;
    if (g_cameraAnchorA) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        if (shenGetPlayerGameState() && !(uint8_t)GetNotebookHelpOverrideActive() && g_framePresentationPermission) {
#else
        if (shenGetPlayerGameState() && !(uint8_t)GetNotebookHelpOverrideActive()) {
#endif
            if (((CachContextState *)g_camera)->state != 4 || ((CameraControlState *)g_cameraControl)->mode || g_cameraGlobalState >= 0)
                return -1;
            input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
            rawX = input->leftStickX;
            rawY = input->leftStickY;
            if (input->held & 0x4000)
                rawX = 0;
            if (input->held & 0x8000U)
                rawX = 255;
            if (input->held & 0x1000)
                rawY = 0;
            if (input->held & 0x2000)
                rawY = 255;
            rawX -= 128;
            rawY = (rawY - 128) * CAME_GetVerticalInputSign();
            ((CachContextState *)(g_camera))->analogDelta.x += CACH_GetInputDelta(((CachContextState *)(g_camera))->analogDelta.x, rawX);
            ((CachContextState *)(g_camera))->analogDelta.y += CACH_GetInputDelta(((CachContextState *)(g_camera))->analogDelta.y, rawY);
            context = ((CachContextState *)(g_camera));
            triggers = input->triggers;
            context->analogDelta.z += CACH_GetInputDelta(context->analogDelta.z, (triggers[1] - triggers[0] - 256) / 8);
            camCtrlUpdateAcceleration();
        }
        return 0;
    }
    return -1;
}
#else
int32_t CACH_UpdateSpecialAssetInput() {
    const CameraControlState *control;
    CachContextState *context;
    const InputSlot *input;
    int32_t rawX;
    int32_t rawY;
    int16_t x;
    int16_t y;
    if (!g_cameraAnchorA)
        return -1;
    context = ((CachContextState *)(g_camera));
    control = ((const CameraControlState *)(g_cameraControl));
    if (context->state != 4 || control->mode || g_cameraGlobalState >= 0)
        return -1;
    input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    rawX = input->leftStickX;
    rawY = input->leftStickY;
    x = ((int16_t)(rawX - 128));
    y = ((int16_t)((rawY - 128) * ((int16_t)(CAME_GetVerticalInputSign()))));
    context->analogDelta.x += CACH_GetInputDelta(context->analogDelta.x, x);
    context->analogDelta.y += CACH_GetInputDelta(context->analogDelta.y, y);
    camCtrlUpdateAcceleration();
    return 0;
}
#endif

int32_t CACH_SetSpecialAssetList(void *list) {
    if (!g_cameraAnchorA)
        return -1;
    g_specialAssetType = list;
    return 0;
}

void CACH_QueueSoundCommands(uint32_t globalCommand, uint32_t soundCommand) {
    g_globalSoundCommand = globalCommand;
    g_soundCommand = soundCommand;
}

#if SHENMUE_IS_S1
void CACH_Related(CachContextState *context) {
    int32_t index;
    const Vector3i *angles;

    if (!g_framePresentationPermission)
        return;
    for (index = 0; index < 2; ++index) {
        if (((uintptr_t)(context->attachments[index].modelOwner)) & ~((uintptr_t)(0xf))) {
            Matrix4x4_Push(nullptr);
            PushGraphicsWorkspace();
            Matrix4x4_preTranslate(context->attachmentRootPosition.x, context->attachmentRootPosition.y, context->attachmentRootPosition.z);
            angles = &context->attachmentRootRotation;
            Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
            Matrix4x4_preTranslate(context->attachments[index].position.x, context->attachments[index].position.y, context->attachments[index].position.z);
            angles = &context->attachments[index].rotation;
            Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
            MT5_DrawOrdinaryTransparent(((Mt5Object *)(context->attachments[index].modelOwner->model)), context->attachmentOpacity);
            Matrix4x4_Pop(1);
            PopGraphicsWorkspace();
        }
    }
}
#endif

#if SHENMUE_IS_DEMO
void CACH_Related(void *data) {
    int32_t index;
    CachContextState *const context = ((CachContextState *)(data));
    for (index = 0; index < 2; ++index) {
        const CachAttachmentRecord *attachment = &(context->attachments[index]);
        if (!attachment->modelOwner)
            continue;
        PushUnitMatrix();
        PushGraphicsWorkspace();
        njTranslate(nullptr, context->attachmentRootPosition.x, context->attachmentRootPosition.y, context->attachmentRootPosition.z);
        CACH_CONTROL_MATRIX(SetViewMatrixFromEuler)(context->attachmentRootRotation.x, context->attachmentRootRotation.y, context->attachmentRootRotation.z);
        njTranslate(nullptr, attachment->position.x, attachment->position.y, attachment->position.z);
        CACH_CONTROL_MATRIX(SetViewMatrixFromEuler)((*(int32_t (*)[3])&attachment->rotation)[0], (*(int32_t (*)[3])&attachment->rotation)[1], (*(int32_t (*)[3])&attachment->rotation)[2]);
        MT5_DrawOrdinaryTransparent(((Mt5Object *)(attachment->modelOwner->model)), context->attachmentOpacity);
        CACH_CONTROL_MATRIX(Pop)(1);
        PopGraphicsWorkspace();
    }
}
#endif

#if SHENMUE_IS_S1
void CACH_Callback(TaskData *taskData) {
    float swayAmplitude;
    Vector3 eye;
    if (!g_cameraAnchorA)
        return;
    if (((CachContextState *)(g_camera))->state)
        SubmitRenderCallback(((void (*)(void *))(CACH_Related)), ((CachContextState *)(g_camera)));
    if (((CachContextState *)(g_cacheData))->state)
        SubmitRenderCallback(((void (*)(void *))(CACH_Related)), ((CachContextState *)(g_cacheData)));
    if (!((uint8_t)(shenGetPlayerGameState())) || ((uint8_t)(GetNotebookHelpOverrideActive())))
        return;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (!g_framePresentationPermission)
        return;
#endif
    if (((CameraControlState *)(g_cameraControl))->investigateMode || ((CachContextState *)(g_camera))->observeMode) {
        int32_t *phaseX = &g_cachSwayPhases.x;
        int32_t *phaseY = &g_cachSwayPhases.y;
        int32_t *phaseZ = &g_cachSwayPhases.z;
        *phaseX += 0x2d8;
        *phaseY += 0x222;
        *phaseZ += 0x16c;
        swayAmplitude = 0.005f;
        eye.x = SHEN_FMA(swayAmplitude, njSin(*phaseX = (uint16_t)*phaseX), g_cachSwayEye.x);
        eye.y = SHEN_FMA(swayAmplitude, njSin(*phaseY = (uint16_t)*phaseY), g_cachSwayEye.y);
        eye.z = SHEN_FMA(swayAmplitude, njSin(*phaseZ = (uint16_t)*phaseZ), g_cachSwayEye.z);
        CAME_SetEyePosition(&eye);
        CAME_SetTargetPosition(&g_cachSwayTarget);
        if (((CameraControlState *)(g_cameraControl))->investigateMode < 0)
            ((CameraControlState *)(g_cameraControl))->investigateMode = 0;
        if (((CachContextState *)(g_camera))->observeMode < 0)
            ((CachContextState *)(g_camera))->observeMode = 0;
    } else {
        g_cachSwayPhases.x = g_cachSwayPhases.y = g_cachSwayPhases.z = 0;
    }
}
#endif

#if SHENMUE_IS_DEMO
void CACH_Callback(TaskData * unused) {
    Vector3 eye;
    if (!g_cameraAnchorA)
        return;
    {
CachContextState *const context = ((CachContextState *)(g_camera));
    CachContextState *const cached = ((CachContextState *)(g_cacheData));
    CameraControlState *const control = ((CameraControlState *)(g_cameraControl));
    if (context->state)
        SubmitRenderCallback(CACH_Related, context);
    if (cached->state)
        SubmitRenderCallback(CACH_Related, cached);
    if (!control->investigateMode && !context->observeMode) {
        {
    struct Vector3i initialValue0 = {0};
    g_cachSwayPhases = initialValue0;
}
        return;
    }
    g_cachSwayPhases.x = (g_cachSwayPhases.x + 0x2d8) & 0xffff;
    g_cachSwayPhases.y = (g_cachSwayPhases.y + 0x222) & 0xffff;
    g_cachSwayPhases.z = (g_cachSwayPhases.z + 0x16c) & 0xffff;

    eye.x = SHEN_FMA(kCachSwayAmplitude, njSin(g_cachSwayPhases.x), g_cachSwayEye.x);
    eye.y = SHEN_FMA(kCachSwayAmplitude, njSin(g_cachSwayPhases.y), g_cachSwayEye.y);
    eye.z = SHEN_FMA(kCachSwayAmplitude, njSin(g_cachSwayPhases.z), g_cachSwayEye.z);
    CAME_SetEyePosition(&eye);
    CAME_SetTargetPosition(&g_cachSwayTarget);
    if (control->investigateMode < 0)
        control->investigateMode = 0;
    if (context->observeMode < 0)
        context->observeMode = 0;

}
}
#endif

void TransformMatrixWithStruct(Mt5Object *node) {
#if SHENMUE_IS_DEMO
    CameraControlState *control = ((CameraControlState *)(g_cameraControl));
    while (true) {
        if (node->sibling)
            Matrix4x4_Push(nullptr);
        Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
        Matrix4x4_SetViewMatrixFromEuler(node->rotation.x, node->rotation.y, node->rotation.z);
        if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f)
            Matrix4x4_Scale(node->scale.x, node->scale.y, node->scale.z);
        if (node->kind == 254)
        {
            g_cachModeFlags |= 1U;
            GetTranslation(&control->anchorPosition);
            CACH_ExtractEulerAngles(&control->anchorRotation);
        }
        if (node->child)
            TransformMatrixWithStruct(node->child);
        if (!node->sibling)
            return;
        Matrix4x4_Pop(1);
        node = node->sibling;
    }
#else
    const Vector3 *vector;
    const Vector3i *angles;
next:
    if (node->sibling)
        Matrix4x4_Push(nullptr);
    vector = &node->position;
    Matrix4x4_preTranslate(vector->x, vector->y, vector->z);
    angles = &node->rotation;
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
    vector = &node->scale;
    Matrix4x4_Scale(vector->x, vector->y, vector->z);
    if (node->kind == 254) {
        g_cachModeFlags |= 1U;
        GetTranslation(&((CameraControlState *)(g_cameraControl))->anchorPosition);
        CACH_ExtractEulerAngles(&((CameraControlState *)(g_cameraControl))->anchorRotation);
    }
    if (node->child)
        TransformMatrixWithStruct(node->child);
    if (node->sibling) {
        Matrix4x4_Pop(1);
        node = node->sibling;
        goto next;
    }
#endif
}

static bool nearLevel(int32_t angle) {
    return ((uint32_t)(angle - 0xe38)) > 0xe38fU || ((uint32_t)(angle - 0x71c8)) <= 0x1c6fU;
}

static bool nearUpright(int32_t angle) {
    return ((uint32_t)(angle - 0x31c8)) <= 0x1c6fU || ((uint32_t)(angle - 0xb1c8)) <= 0x1c6fU;
}

#if SHENMUE_IS_DEMO
void InitializeTargetMode() {
    typedef float Real;
    Mt5Object *const model = ((Mt5Object *)(((CameraControlState *)(g_cameraControl))->chara->attachmentControl));
    uint16_t *modeFlags = (uint16_t *)&(g_cachModeFlags);
    const float boundsLimit = 9999.999f;
    CachContextState *examination;
    Vector3i rotation;
    Vector3i euler;
    Vector3 position;
    Vector3 size;
    CachModelBounds bounds;
    Vector3 maximum;
    Vector3 minimum;
    Vector3 playerPosition;
    float ryoY;
    float eyeHeight;
    Vector3 initialEye;
    uint16_t flags;
    uint16_t facing;
    int32_t axis;
    float along;
    float across;
    float difference;
    Vector3i *anchor;
    Real sizeX;
    Real sizeY;
    Real sizeZ;
    uint16_t stateFlags;
    Vector3 center;
    Vector3 boxMinimum;
    Vector3 boxMaximum;
    float halfY;
    float halfZ;
    float centerX;
    float centerZ;
    float dx;
    float dz;
    float distance;
    float radius;
    int32_t viewYaw;
    int32_t viewTurn;
    Vector3i zeroRotation = SHEN_ZERO;
    if (!model) {
        ((CameraControlState *)(g_cameraControl))->inputMode = -1;
        return;
    }
    examination = ((CachContextState *)(g_cacheData));
    if (examination->state == 0)
        examination = ((CachContextState *)(g_camera));
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    minimum.x = boundsLimit;
    minimum.y = boundsLimit;
    minimum.z = boundsLimit;
    maximum.x = -boundsLimit;
    maximum.y = -boundsLimit;
    maximum.z = -boundsLimit;
    bounds.minimum = minimum;
    bounds.maximum = maximum;
    ExpandExaminationBounds(model, &bounds);
    memcpy(&(minimum), &(bounds.minimum), sizeof(minimum));
    maximum = bounds.maximum;
    size.x = maximum.x - minimum.x;
    size.y = maximum.y - minimum.y;
    size.z = maximum.z - minimum.z;
    CHAR_GetPosition(((CameraControlState *)(g_cameraControl))->chara, &position);
    CHAR_GetWorldRotation(((CameraControlState *)(g_cameraControl))->chara, &euler);
    CACH_NormalizeEulerAngles(&euler);
    rotation.x = ((int16_t)(euler.x));
    rotation.y = ((int16_t)(euler.y));
    rotation.z = ((int16_t)(euler.z));
    UnitCurrentMatrix();
    Matrix4x4_preTranslate(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
    Matrix4x4_preTranslate(((float)(((Real)(maximum.x + minimum.x)) * ((Real)(0.5)))),
        ((float)(((Real)(maximum.y + minimum.y)) * ((Real)(0.5)))),
        ((float)(((Real)(maximum.z + minimum.z)) * ((Real)(0.5)))));
    GetTranslation(&((CameraControlState *)(g_cameraControl))->boundsCenter);
    CHAR_GetPosition(((Character *)(g_cacheTemporaryCharacter)), &playerPosition);
    ryoY = playerPosition.y;
    eyeHeight = ((float)(((Real)(ryoY)) + ((Real)(1.65))));
    CAME_GetEyePosition(&initialEye);
    initialEye.y = eyeHeight;
    if (examination->state != 0) {
        int32_t type;
        CAME_GetEyePosition(&((CameraControlState *)(g_cameraControl))->eye);
        type = examination->interactionType;
        if (((uint32_t)(type)) <= 3U || type == 30) {
            flags = ((uint16_t)(((*modeFlags) & 0xffefU) | 2U));
        } else {
            Real dx;
            Real dz;
            Real y;
            flags = ((uint16_t)(((*modeFlags) & 0xfffdU) | 0x10U));
            dx = ((CameraControlState *)(g_cameraControl))->eye.x - ((CameraControlState *)(g_cameraControl))->boundsCenter.x;
            ((CameraControlState *)(g_cameraControl))->eye.x = SHEN_FMA(2.0f, dx, ((CameraControlState *)(g_cameraControl))->boundsCenter.x);
            dz = ((CameraControlState *)(g_cameraControl))->eye.z - ((CameraControlState *)(g_cameraControl))->boundsCenter.z;
            ((CameraControlState *)(g_cameraControl))->eye.z = SHEN_FMA(2.0f, dz, ((CameraControlState *)(g_cameraControl))->boundsCenter.z);
            y = ((CameraControlState *)(g_cameraControl))->eye.y;
            if (((Real)(eyeHeight)) > y + ((Real)(0.25)))
                ((CameraControlState *)(g_cameraControl))->eye.y = ((float)(y + ((Real)(0.25))));
            else if (y - ((Real)(0.25)) > ((Real)(eyeHeight)))
                ((CameraControlState *)(g_cameraControl))->eye.y = ((float)(y - ((Real)(0.25))));
            else
                ((CameraControlState *)(g_cameraControl))->eye.y = eyeHeight;
        }
    } else {
        float dx;
        float dz;
        float lengthSquared;
        float length;
        float pull;
        Vector3 eye;
        eye = initialEye;
        dx = eye.x - ((CameraControlState *)(g_cameraControl))->boundsCenter.x;
        dz = eye.z - ((CameraControlState *)(g_cameraControl))->boundsCenter.z;
        lengthSquared = SHEN_FMA(dx, dx, dz * dz);
        if (((Real)(0.0025)) > ((Real)(lengthSquared))) {
            dx = 0.05f;
            lengthSquared = 0.0025f;
            dz = 0.05f;
        }
        length = SHEN_SQRT(lengthSquared);
        flags = ((uint16_t)((*modeFlags) & 0xffedU));
        ((CameraControlState *)(g_cameraControl))->eye.y = eyeHeight;
        pull = ((float)(kCachTargetPullDistance / ((Real)(length))));
        ((CameraControlState *)(g_cameraControl))->eye.z = SHEN_FMA(pull, dz, ((CameraControlState *)(g_cameraControl))->boundsCenter.z);
        ((CameraControlState *)(g_cameraControl))->eye.x = SHEN_FMA(pull, dx, ((CameraControlState *)(g_cameraControl))->boundsCenter.x);
    }

    facing = Shenmue_Atan2Fixed(((CameraControlState *)(g_cameraControl))->boundsCenter.x - ((CameraControlState *)(g_cameraControl))->eye.x, ((CameraControlState *)(g_cameraControl))->boundsCenter.z - ((CameraControlState *)(g_cameraControl))->eye.z);
    ((CameraControlState *)(g_cameraControl))->yaw = facing;
    axis = -1;
    along = size.x;
    across = size.z;
    if (nearLevel(rotation.z)) {
        if (nearLevel(rotation.x)) {
            axis = 1;
        } else if (nearUpright(rotation.x)) {
            axis = 1;
            across = size.y;
        }
    } else if (nearUpright(rotation.z)) {
        if (nearLevel(rotation.y)) {
            axis = 0;
            along = size.y;
        } else if (nearUpright(rotation.y)) {
            if (nearLevel(rotation.x)) {
                axis = 0;
                along = size.y;
                across = size.x;
            } else if (nearUpright(rotation.x)) {
                axis = 2;
                along = size.z;
                across = size.x;
            }
        }
    }
    difference = along - across;
    if (0.0f > difference)
        difference = -difference;
    if (axis >= 0 && !(((Real)(0.02)) > ((Real)(difference)))) {
        int32_t angles[3];
        uint16_t delta;
        angles[0] = rotation.x;
        angles[1] = rotation.y;
        angles[2] = rotation.z;
        delta = ((uint16_t)(angles[axis] - facing));
        if (delta >= 0x2000) {
            if (delta < 0x6000)
                delta -= 0x4000;
            else if (delta < 0xa000)
                delta -= 0x8000;
            else if (delta < 0xe000)
                delta -= 0xc000;
        }
        ((CameraControlState *)(g_cameraControl))->yaw = ((uint16_t)(delta + facing));
    }
    ((CameraControlState *)(g_cameraControl))->yawSine = njSin(-((CameraControlState *)(g_cameraControl))->yaw);
    ((CameraControlState *)(g_cameraControl))->yawCosine = njCos(-((CameraControlState *)(g_cameraControl))->yaw);

    UnitCurrentMatrix();
    (*modeFlags) = flags & 0xfffeU;
    Matrix4x4_preTranslate(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
    TransformMatrixWithStruct(model);
    anchor = &(((CameraControlState *)(g_cameraControl))->anchorRotation);
    CACH_NormalizeEulerAngles(&(*anchor));
    if (((uint32_t)(anchor->z + 0x2000)) > 0x4000U) {
        anchor->x = anchor->x - 0x8000;
        anchor->y = 0x8000 - anchor->y;
        anchor->z = anchor->z - 0x8000;
        CACH_NormalizeEulerAngles(&(*anchor));
    }

    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(-((CameraControlState *)(g_cameraControl))->yaw);
    Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
    minimum.x = boundsLimit;
    minimum.y = boundsLimit;
    minimum.z = boundsLimit;
    maximum.x = -boundsLimit;
    maximum.y = -boundsLimit;
    maximum.z = -boundsLimit;
    bounds.minimum = minimum;
    bounds.maximum = maximum;
    ExpandExaminationBounds(model, &bounds);
    minimum = bounds.minimum;
    maximum = bounds.maximum;
    ((CameraControlState *)(g_cameraControl))->halfExtents.x = maximum.x - minimum.x;
    ((CameraControlState *)(g_cameraControl))->halfExtents.y = maximum.y - minimum.y;
    ((CameraControlState *)(g_cameraControl))->halfExtents.z = maximum.z - minimum.z;
    sizeX = ((CameraControlState *)(g_cameraControl))->halfExtents.x;
    sizeY = ((CameraControlState *)(g_cameraControl))->halfExtents.y;
    sizeZ = ((CameraControlState *)(g_cameraControl))->halfExtents.z;
    if ((((Real)(0.01)) > sizeX && ((Real)(0.01)) > sizeY && ((Real)(0.01)) > sizeZ) ||
        (sizeX > kCachTargetMaximumDimension && sizeY > kCachTargetMaximumDimension && sizeZ > kCachTargetMaximumDimension))
        ((CameraControlState *)(g_cameraControl))->inputMode = -1;
    else if (sizeY >= kCachTargetMinimumHeight && sizeZ >= ((Real)(0.13)))
        ((CameraControlState *)(g_cameraControl))->inputMode = sizeX >= ((Real)(0.13)) ? SHENMUE_CACH_TARGET_MODE(8, 7) : sizeZ > sizeY * ((Real)(1.8)) ? 3 : 1;
    else if (sizeY >= kCachTargetMinimumHeight && !(sizeX + ((Real)(0.02)) <= sizeZ))
        ((CameraControlState *)(g_cameraControl))->inputMode = sizeX <= sizeY * ((Real)(1.8)) ? 0 : 2;
    else if (sizeY >= kCachTargetMinimumHeight)
        ((CameraControlState *)(g_cameraControl))->inputMode = sizeZ > sizeY * ((Real)(1.8)) ? 3 : 1;
    else if (sizeZ >= ((Real)(0.13)))
        ((CameraControlState *)(g_cameraControl))->inputMode = sizeX < ((Real)(0.13))                        ? 3 :
            sizeX >= kCachTargetFlatDimension || sizeZ >= kCachTargetFlatDimension ? SHENMUE_CACH_TARGET_MODE(9, 8) :
                                                                                     SHENMUE_CACH_TARGET_MODE(5, 4);
    else
        ((CameraControlState *)(g_cameraControl))->inputMode = sizeX + ((Real)(0.02)) > sizeZ ? 2 : 3;
    stateFlags = ((uint16_t)((*modeFlags)));
    if ((stateFlags & 1U) != 0) {
        Vector3 anchorTip;
        Real up;
        UnitCurrentMatrix();
        Matrix4x4_SetViewMatrixFromEuler(((int32_t *)anchor)[0], ((int32_t *)anchor)[1], ((int32_t *)anchor)[2]);
        Matrix4x4_preTranslate(0.0f, 0.0f, 1.0f);
        GetTranslation(&anchorTip);
        up = anchorTip.y;
        ((CameraControlState *)(g_cameraControl))->inputMode = up > ((Real)(0.7)) || -((Real)(0.7)) > up ? SHENMUE_CACH_TARGET_MODE(6, 5) : SHENMUE_CACH_TARGET_MODE(7, 6);
    }
    ((CameraControlState *)(g_cameraControl))->halfExtents.x = ((float)(sizeX * ((Real)(0.5))));
    ((CameraControlState *)(g_cameraControl))->halfExtents.y = ((float)(sizeY * ((Real)(0.5))));
    ((CameraControlState *)(g_cameraControl))->halfExtents.z = ((float)(sizeZ * ((Real)(0.5))));
    center.x = ((float)(((Real)(maximum.x + minimum.x)) * ((Real)(0.5))));
    center.y = ((float)(((Real)(maximum.y + minimum.y)) * ((Real)(0.5))));
    center.z = ((float)(((Real)(maximum.z + minimum.z)) * ((Real)(0.5))));
    boxMinimum.x = -boundsLimit;
    boxMinimum.y = -boundsLimit;
    boxMinimum.z = -boundsLimit;
    boxMaximum.x = boundsLimit;
    boxMaximum.y = boundsLimit;
    boxMaximum.z = boundsLimit;
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 0:
        boxMinimum.x = SHENMUE_CACH_TARGET_OFFSET(maximum.x, -((Real)(0.12)));
        boxMinimum.y = SHENMUE_CACH_TARGET_OFFSET(center.y, -((Real)(0.08)));
        boxMinimum.z = -boundsLimit;
        boxMaximum.x = SHENMUE_CACH_TARGET_OFFSET(maximum.x, ((Real)(0.04)));
        boxMaximum.y = SHENMUE_CACH_TARGET_OFFSET(center.y, ((Real)(0.08)));
        boxMaximum.z = boundsLimit;
        break;
    case 1:
        boxMinimum.x = -boundsLimit;
        boxMinimum.y = SHENMUE_CACH_TARGET_OFFSET(center.y, -((Real)(0.08)));
        boxMinimum.z = SHENMUE_CACH_TARGET_OFFSET(maximum.z, -((Real)(0.12)));
        boxMaximum.x = boundsLimit;
        boxMaximum.y = SHENMUE_CACH_TARGET_OFFSET(center.y, ((Real)(0.08)));
        boxMaximum.z = SHENMUE_CACH_TARGET_OFFSET(maximum.z, ((Real)(0.04)));
        break;
    case SHENMUE_CACH_TARGET_MODE(8, 7):
        boxMinimum.x = -boundsLimit;
        boxMinimum.y = SHENMUE_CACH_TARGET_OFFSET(center.y, -((Real)(0.08)));
        boxMinimum.z = SHENMUE_CACH_TARGET_OFFSET(center.z, -((Real)(0.08)));
        boxMaximum.x = boundsLimit;
        boxMaximum.y = SHENMUE_CACH_TARGET_OFFSET(center.y, ((Real)(0.08)));
        boxMaximum.z = SHENMUE_CACH_TARGET_OFFSET(center.z, ((Real)(0.08)));
        break;
    default:
        break;
    }
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(-((CameraControlState *)(g_cameraControl))->yaw);
    Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
    minimum.x = boundsLimit;
    minimum.y = boundsLimit;
    minimum.z = boundsLimit;
    maximum.x = -boundsLimit;
    maximum.y = -boundsLimit;
    maximum.z = -boundsLimit;
    {
    struct CachModelBounds initialValue0 = {0};
    initialValue0.minimum = minimum;
    initialValue0.maximum = maximum;
    bounds = initialValue0;
}
    {
CachModelBounds box;
    box.minimum = boxMinimum;
    box.maximum = boxMaximum;
    ExpandExaminationBoundsWithin(model, &bounds, &box);
    minimum = bounds.minimum;
    maximum = bounds.maximum;
    ((CameraControlState *)(g_cameraControl))->gripExtents.x = ((float)(((Real)(maximum.x - minimum.x)) * ((Real)(0.5))));
    ((CameraControlState *)(g_cameraControl))->gripExtents.y = ((float)(((Real)(maximum.y - minimum.y)) * ((Real)(0.5))));
    ((CameraControlState *)(g_cameraControl))->gripExtents.z = ((float)(((Real)(maximum.z - minimum.z)) * ((Real)(0.5))));
    if (0.0f > ((CameraControlState *)(g_cameraControl))->gripExtents.x || 0.0f > ((CameraControlState *)(g_cameraControl))->gripExtents.y || 0.0f > ((CameraControlState *)(g_cameraControl))->gripExtents.z)
        ((CameraControlState *)(g_cameraControl))->gripExtents = ((CameraControlState *)(g_cameraControl))->halfExtents;

    halfY = ((CameraControlState *)(g_cameraControl))->halfExtents.y;
    halfZ = ((CameraControlState *)(g_cameraControl))->halfExtents.z;
    if ((stateFlags & 2U) != 0)
        ((CameraControlState *)(g_cameraControl))->reach = halfZ + examination->halfExtents.z + halfY;
    else
        ((CameraControlState *)(g_cameraControl))->reach = SHEN_FMA(halfZ, 4.0f, halfY);
    centerX = ((CameraControlState *)(g_cameraControl))->boundsCenter.x;
    centerZ = ((CameraControlState *)(g_cameraControl))->boundsCenter.z;
    dx = ((CameraControlState *)(g_cameraControl))->eye.x - centerX;
    dz = centerZ - ((CameraControlState *)(g_cameraControl))->eye.z;
    distance = SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
    radius = ((((CameraControlState *)(g_cameraControl))->halfExtents.x + halfY) + halfZ) * 1.5f;
    if (0.3f > radius)
        radius = 0.3f;
    if (radius > 0.6f)
        radius = 0.6f;
    radius = radius < distance ? radius : distance;
    viewYaw = ((CameraControlState *)(g_cameraControl))->yaw;
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 0:
    case 2:
    case 4:
        viewYaw += (stateFlags & 0x1000U) != 0 ? 910 : -910;
        break;
    case 1:
    case 3:
        viewYaw += (stateFlags & 0x1000U) != 0 ? 2730 : -2730;
        break;
    default:
        break;
    }
    viewTurn = -((int32_t)(((uint16_t)(viewYaw))));
    ((CameraControlState *)(g_cameraControl))->eye.x = centerX - njSin(viewTurn) * radius;
    ((CameraControlState *)(g_cameraControl))->eye.z = SHEN_FMA(njCos(viewTurn), radius, centerZ);
    ((CameraControlState *)(g_cameraControl))->viewEye = ((CameraControlState *)(g_cameraControl))->eye;
    if ((stateFlags & 2U) == 0)
        ((CameraControlState *)(g_cameraControl))->viewEye.y = SHEN_FMA(((CameraControlState *)(g_cameraControl))->eye.y - ((CameraControlState *)(g_cameraControl))->boundsCenter.y, kCachTargetViewHeightScale, ((CameraControlState *)(g_cameraControl))->boundsCenter.y);
    if (((CameraControlState *)(g_cameraControl))->inputMode == SHENMUE_CACH_TARGET_MODE(5, 4) || ((CameraControlState *)(g_cameraControl))->inputMode == SHENMUE_CACH_TARGET_MODE(9, 8))
        ((CameraControlState *)(g_cameraControl))->viewEye.y = ((float)(((Real)(((CameraControlState *)(g_cameraControl))->boundsCenter.y)) + kCachTargetPullDistance));
    ((CameraControlState *)(g_cameraControl))->eye.x = ((CameraControlState *)(g_cameraControl))->eye.x - ((CameraControlState *)(g_cameraControl))->reach * ((CameraControlState *)(g_cameraControl))->yawSine;
    ((CameraControlState *)(g_cameraControl))->handBase = ((CameraControlState *)(g_cameraControl))->boundsCenter;
    ((CameraControlState *)(g_cameraControl))->eye.z = SHEN_FMA(((CameraControlState *)(g_cameraControl))->reach, ((CameraControlState *)(g_cameraControl))->yawCosine, ((CameraControlState *)(g_cameraControl))->eye.z);

    UnitCurrentMatrix();
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 1:
        Matrix4x4_RotateAroundY_Wrapper((stateFlags & 0x1000U) != 0 ? 0xc000 : 0x4000);
        break;
    case 2:
        Matrix4x4_SetViewMatrixFromEuler(0x71c7, -0x78e3, 0xe38);
        break;
    case 3:
        Matrix4x4_SetViewMatrixFromEuler(9102, 20024, -20024);
        break;
    default:
        break;
    }
    Matrix4x4_Invert(nullptr);
    CACH_ExtractEulerAngles(&((CameraControlState *)(g_cameraControl))->referenceRotation);
    Vector3_RotateVectorWithinLimits(&zeroRotation, &((CameraControlState *)(g_cameraControl))->referenceRotation);
    ((CameraControlState *)(g_cameraControl))->gripOffset[0] = ((CameraControlState *)(g_cameraControl))->handBase;
    memset(&((CameraControlState *)(g_cameraControl))->gripOffset[1], 0, sizeof(((CameraControlState *)(g_cameraControl))->gripOffset[1]));
    memset(&((CameraControlState *)(g_cameraControl))->gripOffset[2], 0, sizeof(((CameraControlState *)(g_cameraControl))->gripOffset[2]));
    ((CameraControlState *)(g_cameraControl))->swayPhase[0] = 0;
    ((CameraControlState *)(g_cameraControl))->swayPhase[1] = 0;
    ((CameraControlState *)(g_cameraControl))->swayPhase[2] = 0;
    ((CameraControlState *)(g_cameraControl))->gripRotation = ((CameraControlState *)(g_cameraControl))->referenceRotation;
    ((CameraControlState *)(g_cameraControl))->savedPlayerOpacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    Matrix4x4_Pop(1);
    memset(&((CameraControlState *)(g_cameraControl))->analogDelta, 0, sizeof(((CameraControlState *)(g_cameraControl))->analogDelta));

}
}
#endif

#if SHENMUE_IS_S1
void InitializeTargetMode(uint16_t requestedMode) {
    Mt5Object *const model = ((Mt5Object *)(((CameraControlState *)(g_cameraControl))->chara->model));
    CachContextState *examination;
    Vector3i *anchor;
    Vector3 size;
    Vector3 *sizePtr;
    Vector3 position;
    Vector3 eye;
    Vector3 scale;
    Vector3 *scalePtr;
    CachModelBounds bounds;
    CachModelBounds box;
    Vector3i rotation;
    CachModelBounds *extent;
    float *minX;
    float *minY;
    float *minZ;
    float *maxX;
    float *maxY;
    float *maxZ;
    int32_t *rx;
    int32_t *ry;
    int32_t *rz;
    float eyeHeight;
    float along;
    float across;
    float difference;
    float radius;
    float distance;
    int32_t axis;
    uint32_t viewYaw;
    if (!model) {
        ((CameraControlState *)(g_cameraControl))->inputMode = -1;
        return;
    }
    if (((CachContextState *)(g_cacheData))->state == 0)
        examination = ((CachContextState *)(g_camera));
    else
        examination = ((CachContextState *)(g_cacheData));
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    scalePtr = &scale;
    CHAR_GetScale(((CameraControlState *)(g_cameraControl))->chara, scalePtr);
    Matrix4x4_Scale(scalePtr->x, scalePtr->y, scalePtr->z);
    extent = &bounds;
    minX = &extent->minimum.x;
    minY = &extent->minimum.y;
    minZ = &extent->minimum.z;
    *minX = *minY = *minZ = 9999.9990234375f;
    maxX = &extent->maximum.x;
    maxY = &extent->maximum.y;
    maxZ = &extent->maximum.z;
    *maxX = *maxY = *maxZ = -9999.9990234375f;
    ExpandExaminationBounds(model, extent);
    sizePtr = &size;
    sizePtr->x = *maxX - *minX;
    sizePtr->y = *maxY - *minY;
    sizePtr->z = *maxZ - *minZ;
    CHAR_GetPosition(((CameraControlState *)(g_cameraControl))->chara, &position);
    CHAR_GetWorldRotation(((CameraControlState *)(g_cameraControl))->chara, &rotation);
    CACH_NormalizeEulerAngles(&rotation);
    UnitCurrentMatrix();
    Matrix4x4_preTranslate(position.x, position.y, position.z);
    rx = &rotation.x;
    ry = &rotation.y;
    rz = &rotation.z;
    Matrix4x4_SetViewMatrixFromEuler(*rx, *ry, *rz);
    Matrix4x4_preTranslate((*maxX + *minX) * 0.5f, (*maxY + *minY) * 0.5f, (*maxZ + *minZ) * 0.5f);
    GetTranslation(&((CameraControlState *)(g_cameraControl))->boundsCenter);
    CHAR_GetPosition(((Character *)(g_cacheTemporaryCharacter)), &eye);
    eyeHeight = eye.y + 1.65f;
    CAME_GetEyePosition(&eye);
    eye.y = eyeHeight;
    if (examination->state == 0) {
        float dx = eye.x - ((CameraControlState *)(g_cameraControl))->boundsCenter.x;
        float dz = eye.z - ((CameraControlState *)(g_cameraControl))->boundsCenter.z;
        float lengthSquared = SHEN_FMA(dx, dx, dz * dz);
        float pull;
        if (0.0025f > lengthSquared) {
            lengthSquared = 0.0025f;
            dz = 0.049999998f;
            dx = dz;
        }
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        pull = 0.39999998f / SHEN_SQRT(lengthSquared);
#else
        pull = kCachTargetPullDistance / SHEN_SQRT(lengthSquared);
#endif
        ((CameraControlState *)(g_cameraControl))->eye.x = SHEN_FMA(pull, dx, ((CameraControlState *)(g_cameraControl))->boundsCenter.x);
        ((CameraControlState *)(g_cameraControl))->eye.y = eye.y;
        ((CameraControlState *)(g_cameraControl))->eye.z = SHEN_FMA(pull, dz, ((CameraControlState *)(g_cameraControl))->boundsCenter.z);
        g_cachModeFlags &= ~2;
        g_cachModeFlags &= ~0x10;
    } else {
        CAME_GetEyePosition(&((CameraControlState *)(g_cameraControl))->eye);
        switch (examination->interactionType) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 30:
            g_cachModeFlags |= 2U;
            g_cachModeFlags &= ~0x10;
            break;
        default:
            g_cachModeFlags &= ~2;
            g_cachModeFlags |= 0x10U;
            {
                float dx = ((CameraControlState *)(g_cameraControl))->eye.x - ((CameraControlState *)(g_cameraControl))->boundsCenter.x;
                float dz = ((CameraControlState *)(g_cameraControl))->eye.z - ((CameraControlState *)(g_cameraControl))->boundsCenter.z;
                ((CameraControlState *)(g_cameraControl))->eye.x = SHEN_FMA(2.0f, dx, ((CameraControlState *)(g_cameraControl))->boundsCenter.x);
                ((CameraControlState *)(g_cameraControl))->eye.z = SHEN_FMA(2.0f, dz, ((CameraControlState *)(g_cameraControl))->boundsCenter.z);
            }
            if (eye.y > ((CameraControlState *)(g_cameraControl))->eye.y + 0.25f)
                ((CameraControlState *)(g_cameraControl))->eye.y += 0.25f;
            else if (((CameraControlState *)(g_cameraControl))->eye.y + -0.25f > eye.y)
                ((CameraControlState *)(g_cameraControl))->eye.y -= 0.25f;
            else
                ((CameraControlState *)(g_cameraControl))->eye.y = eye.y;
            break;
        }
    }
    ((CameraControlState *)(g_cameraControl))->yaw = ArcTan2Fixed(((CameraControlState *)(g_cameraControl))->eye.x - ((CameraControlState *)(g_cameraControl))->boundsCenter.x,
        ((CameraControlState *)(g_cameraControl))->eye.z - ((CameraControlState *)(g_cameraControl))->boundsCenter.z) & 0xffffU;
    axis = -1;
    along = sizePtr->x;
    across = sizePtr->z;
    if (*rz < 0xe38 || *rz > 0xf1c7 || (*rz > 0x71c7 && *rz < 0x8e38)) {
        if (*rx < 0xe38 || *rx > 0xf1c7 || (*rx > 0x71c7 && *rx < 0x8e38)) {
            along = sizePtr->x;
            across = sizePtr->z;
            axis = 1;
        } else if ((*rx > 0x31c7 && *rx < 0x4e38) || (*rx > 0xb1c7 && *rx < 0xce38)) {
            across = sizePtr->y;
            along = sizePtr->x;
            axis = 1;
        }
    } else if ((*rz > 0x31c7 && *rz < 0x4e38) || (*rz > 0xb1c7 && *rz < 0xce38)) {
        if (*ry < 0xe38 || *ry > 0xf1c7 || (*ry > 0x71c7 && *ry < 0x8e38)) {
            along = sizePtr->y;
            across = sizePtr->z;
            axis = 0;
        } else if ((*ry > 0x31c7 && *ry < 0x4e38) || (*ry > 0xb1c7 && *ry < 0xce38)) {
            if (*rx < 0xe38 || *rx > 0xf1c7 || (*rx > 0x71c7 && *rx < 0x8e38)) {
                across = sizePtr->x;
                along = sizePtr->y;
                axis = 0;
            } else if ((*rx > 0x31c7 && *rx < 0x4e38) || (*rx > 0xb1c7 && *rx < 0xce38)) {
                across = sizePtr->x;
                along = sizePtr->z;
                axis = 2;
            }
        }
    }
    difference = along - across;
    if (0.0f > difference)
        difference = -difference;
    if (axis >= 0 && 0.02f > difference)
        axis = -1;
    if (axis >= 0) {
        int32_t delta = (((int32_t *)&rotation)[axis] - ((int16_t)(((CameraControlState *)(g_cameraControl))->yaw))) & 0xffffU;
        if (delta >= 0x2000) {
            if (delta < 0x6000)
                delta -= 0x4000;
            else if (delta < 0xa000)
                delta -= 0x8000;
            else if (delta < 0xe000)
                delta -= 0xc000;
        }
        ((CameraControlState *)(g_cameraControl))->yaw = (delta + ((int16_t)(((CameraControlState *)(g_cameraControl))->yaw))) & 0xffffU;
    }
    ((CameraControlState *)(g_cameraControl))->yawSine = SinFixed(-((CameraControlState *)(g_cameraControl))->yaw);
    ((CameraControlState *)(g_cameraControl))->yawCosine = CosFixed(-((CameraControlState *)(g_cameraControl))->yaw);
    g_cachModeFlags &= ~1;
    UnitCurrentMatrix();
    Matrix4x4_preTranslate(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(*rx, *ry, *rz);
    TransformMatrixWithStruct(model);
    CACH_NormalizeEulerAngles(&((CameraControlState *)(g_cameraControl))->anchorRotation);
    if (((CameraControlState *)(g_cameraControl))->anchorRotation.z > 0x2000 || ((CameraControlState *)(g_cameraControl))->anchorRotation.z < -0x2000) {
        ((CameraControlState *)(g_cameraControl))->anchorRotation.x -= 0x8000;
        ((CameraControlState *)(g_cameraControl))->anchorRotation.y = 0x8000 - ((CameraControlState *)(g_cameraControl))->anchorRotation.y;
        ((CameraControlState *)(g_cameraControl))->anchorRotation.z -= 0x8000;
        CACH_NormalizeEulerAngles(&((CameraControlState *)(g_cameraControl))->anchorRotation);
    }
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(-((CameraControlState *)(g_cameraControl))->yaw);
    Matrix4x4_SetViewMatrixFromEuler(*rx, *ry, *rz);
    Matrix4x4_Scale(scalePtr->x, scalePtr->y, scalePtr->z);
    *minX = *minY = *minZ = 9999.9990234375f;
    *maxX = *maxY = *maxZ = -9999.9990234375f;
    ExpandExaminationBounds(model, extent);
    ((CameraControlState *)(g_cameraControl))->halfExtents.x = *maxX - *minX;
    ((CameraControlState *)(g_cameraControl))->halfExtents.y = *maxY - *minY;
    ((CameraControlState *)(g_cameraControl))->halfExtents.z = *maxZ - *minZ;
    if ((0.01f > ((CameraControlState *)(g_cameraControl))->halfExtents.x && 0.01f > ((CameraControlState *)(g_cameraControl))->halfExtents.y &&
            0.01f > ((CameraControlState *)(g_cameraControl))->halfExtents.z) ||
        (((CameraControlState *)(g_cameraControl))->halfExtents.x > 0.84999997f && ((CameraControlState *)(g_cameraControl))->halfExtents.y > 0.84999997f &&
            ((CameraControlState *)(g_cameraControl))->halfExtents.z > 0.84999997f)) {
        ((CameraControlState *)(g_cameraControl))->inputMode = -1;
    } else if (0.089999997f > ((CameraControlState *)(g_cameraControl))->halfExtents.y) {
        if (0.13f > ((CameraControlState *)(g_cameraControl))->halfExtents.z) {
            if (((CameraControlState *)(g_cameraControl))->halfExtents.x + 0.02f > ((CameraControlState *)(g_cameraControl))->halfExtents.z)
                ((CameraControlState *)(g_cameraControl))->inputMode = 2;
            else
                ((CameraControlState *)(g_cameraControl))->inputMode = 3;
        } else if (0.13f > ((CameraControlState *)(g_cameraControl))->halfExtents.x) {
            ((CameraControlState *)(g_cameraControl))->inputMode = 3;
        } else if (0.359999985f > ((CameraControlState *)(g_cameraControl))->halfExtents.x && 0.359999985f > ((CameraControlState *)(g_cameraControl))->halfExtents.z) {
            ((CameraControlState *)(g_cameraControl))->inputMode = 5;
        } else {
            ((CameraControlState *)(g_cameraControl))->inputMode = 9;
        }
    } else if (0.13f > ((CameraControlState *)(g_cameraControl))->halfExtents.z) {
        if (((CameraControlState *)(g_cameraControl))->halfExtents.x + 0.02f > ((CameraControlState *)(g_cameraControl))->halfExtents.z) {
            if (((CameraControlState *)(g_cameraControl))->halfExtents.x > ((CameraControlState *)(g_cameraControl))->halfExtents.y * 1.8f)
                ((CameraControlState *)(g_cameraControl))->inputMode = 2;
            else
                ((CameraControlState *)(g_cameraControl))->inputMode = 0;
        } else if (((CameraControlState *)(g_cameraControl))->halfExtents.z > ((CameraControlState *)(g_cameraControl))->halfExtents.y * 1.8f) {
            ((CameraControlState *)(g_cameraControl))->inputMode = 3;
        } else {
            ((CameraControlState *)(g_cameraControl))->inputMode = 1;
        }
    } else if (0.13f > ((CameraControlState *)(g_cameraControl))->halfExtents.x) {
        if (((CameraControlState *)(g_cameraControl))->halfExtents.z > ((CameraControlState *)(g_cameraControl))->halfExtents.y * 1.8f)
            ((CameraControlState *)(g_cameraControl))->inputMode = 3;
        else
            ((CameraControlState *)(g_cameraControl))->inputMode = 1;
    } else {
        ((CameraControlState *)(g_cameraControl))->inputMode = 8;
    }
    if (((int16_t)(requestedMode)) >= 0 && ((int16_t)(requestedMode)) <= 9)
        ((CameraControlState *)(g_cameraControl))->inputMode = ((int16_t)(requestedMode));
    if (((int16_t)g_cachModeFlags & 1) != 0) {
        UnitCurrentMatrix();
        anchor = &((CameraControlState *)(g_cameraControl))->anchorRotation;
        Matrix4x4_SetViewMatrixFromEuler(((int32_t *)anchor)[0], ((int32_t *)anchor)[1], ((int32_t *)anchor)[2]);
        Matrix4x4_preTranslate(0.0f, 0.0f, 1.0f);
        GetTranslation(&position);
        if (position.y > 0.7f || -0.7f > position.y)
            ((CameraControlState *)(g_cameraControl))->inputMode = 6;
        else
            ((CameraControlState *)(g_cameraControl))->inputMode = 7;
    }
    ((CameraControlState *)(g_cameraControl))->halfExtents.x *= 0.5f;
    ((CameraControlState *)(g_cameraControl))->halfExtents.y *= 0.5f;
    ((CameraControlState *)(g_cameraControl))->halfExtents.z *= 0.5f;
    box.maximum.x = box.minimum.x = (*maxX + *minX) * 0.5f;
    box.maximum.y = box.minimum.y = (*maxY + *minY) * 0.5f;
    box.maximum.z = box.minimum.z = (*maxZ + *minZ) * 0.5f;
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 0:
        box.minimum.x = *maxX + -0.12f;
        box.minimum.y -= 0.08f;
        box.minimum.z = -9999.9990234375f;
        box.maximum.x = *maxX + 0.04f;
        box.maximum.y += 0.08f;
        box.maximum.z = 9999.9990234375f;
        break;
    case 1:
        box.minimum.x = -9999.9990234375f;
        box.minimum.y -= 0.08f;
        box.minimum.z = *maxZ + -0.12f;
        box.maximum.x = 9999.9990234375f;
        box.maximum.y += 0.08f;
        box.maximum.z = *maxZ + 0.04f;
        break;
    case 2:
        box.minimum.x -= 0.08f;
        box.minimum.y = *maxY + -0.12f;
        box.minimum.z = -9999.9990234375f;
        box.maximum.x += 0.08f;
        box.maximum.y = *maxY + 0.04f;
        box.maximum.z = 9999.9990234375f;
        break;
    case 3:
        box.minimum.x = -9999.9990234375f;
        box.minimum.y = *maxY + -0.12f;
        box.minimum.z = *maxZ + -0.12f;
        box.maximum.x = 9999.9990234375f;
        box.maximum.y = *maxY + 0.04f;
        box.maximum.z = *maxZ + 0.04f;
        break;
    case 4:
        box.minimum.x = *maxX + -0.12f;
        box.minimum.y = *maxY + -0.12f;
        box.minimum.z = -9999.9990234375f;
        box.maximum.x = *maxX + 0.04f;
        box.maximum.y = *maxY + 0.04f;
        box.maximum.z = 9999.9990234375f;
        break;
    case 8:
        box.minimum.x = -9999.9990234375f;
        box.minimum.y -= 0.08f;
        box.minimum.z -= 0.08f;
        box.maximum.x = 9999.9990234375f;
        box.maximum.y += 0.08f;
        box.maximum.z += 0.08f;
        break;
    default:
        box.minimum.x = box.minimum.y = box.minimum.z = -9999.9990234375f;
        box.maximum.x = box.maximum.y = box.maximum.z = 9999.9990234375f;
        break;
    }
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(-((CameraControlState *)(g_cameraControl))->yaw);
    Matrix4x4_SetViewMatrixFromEuler(*rx, *ry, *rz);
    Matrix4x4_Scale(scalePtr->x, scalePtr->y, scalePtr->z);
    *minX = *minY = *minZ = 9999.9990234375f;
    *maxX = *maxY = *maxZ = -9999.9990234375f;
    ExpandExaminationBoundsWithin(model, extent, &box);
    ((CameraControlState *)(g_cameraControl))->gripExtents.x = (*maxX - *minX) * 0.5f;
    ((CameraControlState *)(g_cameraControl))->gripExtents.y = (*maxY - *minY) * 0.5f;
    ((CameraControlState *)(g_cameraControl))->gripExtents.z = (*maxZ - *minZ) * 0.5f;
    if (0.0f > ((CameraControlState *)(g_cameraControl))->gripExtents.x || 0.0f > ((CameraControlState *)(g_cameraControl))->gripExtents.y ||
        0.0f > ((CameraControlState *)(g_cameraControl))->gripExtents.z)
        ((CameraControlState *)(g_cameraControl))->gripExtents = ((CameraControlState *)(g_cameraControl))->halfExtents;
    if (((int16_t)g_cachModeFlags & 2) != 0)
        ((CameraControlState *)(g_cameraControl))->reach = examination->halfExtents.z + ((CameraControlState *)(g_cameraControl))->halfExtents.z + ((CameraControlState *)(g_cameraControl))->halfExtents.y;
    else
        ((CameraControlState *)(g_cameraControl))->reach = SHEN_FMA(4.0f, ((CameraControlState *)(g_cameraControl))->halfExtents.z, ((CameraControlState *)(g_cameraControl))->halfExtents.y);
    {
        float dx = ((CameraControlState *)(g_cameraControl))->eye.x - ((CameraControlState *)(g_cameraControl))->boundsCenter.x;
        float dz = ((CameraControlState *)(g_cameraControl))->eye.z - ((CameraControlState *)(g_cameraControl))->boundsCenter.z;
        distance = SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
    }
    radius = SHEN_FMA(1.5f, ((CameraControlState *)(g_cameraControl))->halfExtents.x + ((CameraControlState *)(g_cameraControl))->halfExtents.y + ((CameraControlState *)(g_cameraControl))->halfExtents.z,
        0.099999995f);
    if (0.35f > radius)
        radius = 0.35f;
    if (radius > 0.7f)
        radius = 0.7f;
    if (distance > radius)
        distance = radius;
    if (0.299999983f > distance)
        distance = 0.299999983f;
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 0:
    case 2:
    case 4:
    case 5:
        viewYaw = ((CameraControlState *)(g_cameraControl))->yaw + (((int16_t)g_cachModeFlags & 0x1000) != 0 ? 0x38e : -0x38e);
        break;
    case 1:
    case 3:
        viewYaw = ((CameraControlState *)(g_cameraControl))->yaw + (((int16_t)g_cachModeFlags & 0x1000) != 0 ? 0xaaa : -0xaaa);
        break;
    default:
        viewYaw = ((CameraControlState *)(g_cameraControl))->yaw;
        break;
    }
    viewYaw = (uint16_t)viewYaw;
    ((CameraControlState *)(g_cameraControl))->eye.x = ((CameraControlState *)(g_cameraControl))->boundsCenter.x - distance * SinFixed(-viewYaw);
    ((CameraControlState *)(g_cameraControl))->eye.z = SHEN_FMA(CosFixed(-viewYaw), distance, ((CameraControlState *)(g_cameraControl))->boundsCenter.z);
    ((CameraControlState *)(g_cameraControl))->viewEye = ((CameraControlState *)(g_cameraControl))->eye;
    if (((int16_t)g_cachModeFlags & 2) == 0)
        ((CameraControlState *)(g_cameraControl))->viewEye.y = SHEN_FMA(0.19999999f, ((CameraControlState *)(g_cameraControl))->eye.y - ((CameraControlState *)(g_cameraControl))->boundsCenter.y, ((CameraControlState *)(g_cameraControl))->boundsCenter.y);
    if (((CameraControlState *)(g_cameraControl))->inputMode == 5 || ((CameraControlState *)(g_cameraControl))->inputMode == 9)
        ((CameraControlState *)(g_cameraControl))->viewEye.y = ((CameraControlState *)(g_cameraControl))->boundsCenter.y + 0.39999998f;
    ((CameraControlState *)(g_cameraControl))->eye.x = ((CameraControlState *)(g_cameraControl))->eye.x - ((CameraControlState *)(g_cameraControl))->reach * ((CameraControlState *)(g_cameraControl))->yawSine;
    ((CameraControlState *)(g_cameraControl))->eye.z = SHEN_FMA(((CameraControlState *)(g_cameraControl))->yawCosine, ((CameraControlState *)(g_cameraControl))->reach, ((CameraControlState *)(g_cameraControl))->eye.z);
    ((CameraControlState *)(g_cameraControl))->handBase = ((CameraControlState *)(g_cameraControl))->boundsCenter;
    UnitCurrentMatrix();
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 1:
        Matrix4x4_RotateAroundY_Wrapper(((int16_t)g_cachModeFlags & 0x1000) != 0 ? 0xc000 : 0x4000);
        break;
    case 2:
        Matrix4x4_SetViewMatrixFromEuler(0x71c7, -0x78e3, 0xe38);
        break;
    case 3:
        Matrix4x4_SetViewMatrixFromEuler(0x238e, 0x4e38, -0x4e38);
        break;
    default:
        break;
    }
    Matrix4x4_Invert(nullptr);
    CACH_ExtractEulerAngles(&((CameraControlState *)(g_cameraControl))->referenceRotation);
    *rx = *ry = *rz = 0;
    Vector3_RotateVectorWithinLimits(&rotation, &((CameraControlState *)(g_cameraControl))->referenceRotation);
    ((CameraControlState *)(g_cameraControl))->gripPosition = ((CameraControlState *)(g_cameraControl))->handBase;
    ((CameraControlState *)(g_cameraControl))->gripMotionOffset.x = ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y = ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z = 0.0f;
    ((CameraControlState *)(g_cameraControl))->gripSwayOffset.x = ((CameraControlState *)(g_cameraControl))->gripSwayOffset.y = ((CameraControlState *)(g_cameraControl))->gripSwayOffset.z = 0.0f;
    ((CameraControlState *)(g_cameraControl))->swayPhase[2] = 0;
    ((CameraControlState *)(g_cameraControl))->swayPhase[1] = 0;
    ((CameraControlState *)(g_cameraControl))->swayPhase[0] = 0;
    memcpy(&((CameraControlState *)(g_cameraControl))->gripRotation, &((CameraControlState *)(g_cameraControl))->referenceRotation, sizeof(((CameraControlState *)(g_cameraControl))->gripRotation));
    Matrix4x4_Pop(1);
    ((CameraControlState *)(g_cameraControl))->savedPlayerOpacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    ((CameraControlState *)(g_cameraControl))->analogDelta.x = ((CameraControlState *)(g_cameraControl))->analogDelta.y = ((CameraControlState *)(g_cameraControl))->analogDelta.z = 0.0f;
}
#endif

#if SHENMUE_IS_S1
void shenStartInvestigateMode() {
    if (!(((CameraControlState *)(g_cameraControl))->gameState = CAME_GetPendingGameState()))
        ((CameraControlState *)(g_cameraControl))->newShenState = CAME_GetAuthorGameState();
    else
        ((CameraControlState *)(g_cameraControl))->newShenState = 0;
    CAME_GetEyePosition(&((CameraControlState *)(g_cameraControl))->savedEye);
    CAME_GetTargetPosition(&((CameraControlState *)(g_cameraControl))->savedTarget);
    ApplyPendingGameState(0);
    SetNewAuthorGameState(9);
    ((CameraControlState *)(g_cameraControl))->investigateMode = 1;
    CACH_SetSwayPositions(&((CameraControlState *)(g_cameraControl))->savedEye, &((CameraControlState *)(g_cameraControl))->savedTarget);
    ((CameraControlState *)(g_cameraControl))->helpToken = ((uint8_t)(UI_GetDefaultHelp(1)));
    ((CameraControlState *)(g_cameraControl))->helpButton = ((uint8_t)(UI_GetDefaultHelp(0)));
    UI_SetDefaultHelp(2, 0);
}
#endif

#if SHENMUE_IS_DEMO
void InitializeTargetModeHands() {
    int16_t bothHandsMode;
    int16_t anchorMode;
    float height;
    float tilt;
    float pitch;
    int32_t lean;
    int32_t side;
    int32_t left;
    int32_t right;
    float lowest;
    float drop;
    float spread;
    float forward;
    float sine;
    float cosine;
    Vector3 *eye;
    int16_t mode;
    Vector3i *baseA;
    Vector3i *baseB;
    CachContextState *examination = ((CachContextState *)(g_cacheData));
    if (!examination->state)
        examination = ((CachContextState *)(g_camera));
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->transformLink = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->transformLink = nullptr;
    bothHandsMode = SHENMUE_IS_DEMO ? 7 : 8;
    anchorMode = SHENMUE_IS_DEMO ? 5 : 6;
    if (((CameraControlState *)(g_cameraControl))->inputMode >= bothHandsMode) {
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    } else {
        CHAR_SetMotionFlags((g_cachModeFlags & 0x1000U) ? ((Character *)(g_cameraTargetEntity)) : ((Character *)(g_shenmueCamera0)), 3, 1);
    }
    Matrix4x4_Push(nullptr);
    height = ((g_cachModeFlags & 1U) ? ((CameraControlState *)(g_cameraControl))->anchorPosition.y : ((CameraControlState *)(g_cameraControl))->boundsCenter.y) - ((CameraControlState *)(g_cameraControl))->viewEye.y;
    tilt = height > 0.5f ? 0.5f : height;
    if (-0.5f > tilt)
        tilt = -0.5f;
    pitch = (g_cachModeFlags & 2U) ? -40.0f : tilt * 50.0f;
    lean = ((uint16_t)(((int32_t)(((pitch + 90.0f) * 8192.0f) / 45.0f))));
    side = ((CameraControlState *)(g_cameraControl))->yaw + 0x4000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[0] = 0;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[1] = side;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[2] = lean;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[0] = 0;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[1] = side;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[2] = lean;
    if (((CameraControlState *)(g_cameraControl))->inputMode == 1 || ((CameraControlState *)(g_cameraControl))->inputMode == 3) {
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[1] -= 9102;
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[1] += 9102;
    } else if (((CameraControlState *)(g_cameraControl))->inputMode != bothHandsMode) {
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[1] -= 6371;
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[1] += 6371;
    }
    left = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[1];
    right = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[1];
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationLeft)[0] = 0;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationLeft)[1] = left - 1820;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationLeft)[2] = 0x4000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationRight)[0] = 0;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationRight)[1] = right + 1820;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationRight)[2] = 0x4000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armEndRotationLeft)[0] = 0;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armEndRotationLeft)[1] = left - 3640;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armEndRotationLeft)[2] = 0x4000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armEndRotationRight)[0] = 0;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armEndRotationRight)[1] = right + 3640;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armEndRotationRight)[2] = 0x4000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armRotationLeft)[0] = 0;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armRotationLeft)[1] = left - 0x2000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armRotationLeft)[2] = lean - 0x2000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armRotationRight)[0] = 0;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armRotationRight)[1] = right + 0x2000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armRotationRight)[2] = lean - 0x2000;
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armRotationRight);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armJointRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armJointRotationRight);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armMidRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armMidRotationRight);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armEndRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armEndRotationRight);
    Vector3_RotateVectorWithinLimits(&(((CameraControlState *)(g_cameraControl))->armRotationLeft), &(((CameraControlState *)(g_cameraControl))->armJointRotationLeft));
    Vector3_RotateVectorWithinLimits(&(((CameraControlState *)(g_cameraControl))->armRotationRight), &(((CameraControlState *)(g_cameraControl))->armJointRotationRight));
    Vector3_RotateVectorWithinLimits(&(((CameraControlState *)(g_cameraControl))->armJointRotationLeft), &(((CameraControlState *)(g_cameraControl))->armMidRotationLeft));
    Vector3_RotateVectorWithinLimits(&(((CameraControlState *)(g_cameraControl))->armJointRotationRight), &(((CameraControlState *)(g_cameraControl))->armMidRotationRight));
    Vector3_RotateVectorWithinLimits(&(((CameraControlState *)(g_cameraControl))->armMidRotationLeft), &(((CameraControlState *)(g_cameraControl))->armEndRotationLeft));
    Vector3_RotateVectorWithinLimits(&(((CameraControlState *)(g_cameraControl))->armMidRotationRight), &(((CameraControlState *)(g_cameraControl))->armEndRotationRight));
    lowest = ((CameraControlState *)(g_cameraControl))->savedEye.y;
    if (((CameraControlState *)(g_cameraControl))->eye.y < lowest)
        lowest = ((CameraControlState *)(g_cameraControl))->eye.y;
    drop = lowest - 0.35f;
    spread = 0.19999999f;
    forward = 0.19999999f;
    if (g_cachModeFlags & 2U) {
        spread = 0.24999999f;
        forward = 0.15f;
        drop += 0.15f;
    }
    sine = ((CameraControlState *)(g_cameraControl))->yawSine;
    cosine = ((CameraControlState *)(g_cameraControl))->yawCosine;
    eye = &(((CameraControlState *)(g_cameraControl))->savedEye);
    (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handTargetLeft)[0] = (eye->x - spread * cosine) - forward * sine;
    (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handTargetLeft)[1] = drop;
    (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handTargetLeft)[2] = SHEN_FMA(forward, cosine, eye->z - spread * sine);
    (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handTargetRight)[0] = SHEN_FMA(spread, cosine, eye->x) - forward * sine;
    (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handTargetRight)[1] = drop;
    (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handTargetRight)[2] = SHEN_FMA(forward, cosine, SHEN_FMA(spread, sine, eye->z));
    mode = ((CameraControlState *)(g_cameraControl))->inputMode;
    if (mode == anchorMode || mode == anchorMode + 1) {
        float x;
        float z;
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(((CameraControlState *)(g_cameraControl))->anchorPosition.x, ((CameraControlState *)(g_cameraControl))->anchorPosition.y, ((CameraControlState *)(g_cameraControl))->anchorPosition.z);
        Matrix4x4_SetViewMatrixFromEuler(((CameraControlState *)(g_cameraControl))->anchorRotation.x, ((CameraControlState *)(g_cameraControl))->anchorRotation.y, ((CameraControlState *)(g_cameraControl))->anchorRotation.z);
        Matrix4x4_RotateAroundZ_Wrapper(0xc000);
        Matrix4x4_RotateAroundX_Wrapper(0xc000);
        x = 0.0f;
        z = 0.0f;
        if (mode == anchorMode) {
            Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(((CameraControlState *)(g_cameraControl))->yaw - ((CameraControlState *)(g_cameraControl))->anchorRotation.z)));
            x = (g_cachModeFlags & 0x1000U) ? -0.03f : 0.03f;
        } else {
            Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(-((CameraControlState *)(g_cameraControl))->anchorRotation.z)));
            z = (g_cachModeFlags & 0x1000U) ? -0.01f : 0.01f;
        }
        Matrix4x4_preTranslate(x, 0.03f, z);
        GetTranslation(&((CameraControlState *)(g_cameraControl))->handPointRight);
        ((CameraControlState *)(g_cameraControl))->handPointLeft = ((CameraControlState *)(g_cameraControl))->handPointRight;
    } else {
        float halfY;
        float rise;
        Vector3 *base;
        float lateral;
        float depth = -0.01f;
        switch (mode) {
        case 1:
            lateral = 0.01f;
            depth = ((CameraControlState *)(g_cameraControl))->halfExtents.z - (SHENMUE_IS_DEMO ? 0.035f : 0.035f);
            if (depth < 0.0f)
                depth = 0.0f;
            break;
        case 2:
            lateral = -0.015f;
            break;
        case 3:
            lateral = 0.01f;
            break;
        case (SHENMUE_IS_DEMO ? 4 : 5):
        case (SHENMUE_IS_DEMO ? 8 : 9):
            lateral = ((CameraControlState *)(g_cameraControl))->gripExtents.x - 0.02f;
            depth = -0.02f;
            break;
        case (SHENMUE_IS_DEMO ? 7 : 8):
            lateral = ((CameraControlState *)(g_cameraControl))->gripExtents.x + 0.02f;
            depth = SHENMUE_IS_DEMO ? -0.035f : -0.035f;
            break;
        default:
            lateral = ((CameraControlState *)(g_cameraControl))->halfExtents.x - (SHENMUE_IS_DEMO ? 0.035f : 0.035f);
            if (lateral < 0.0f)
                lateral = 0.0f;
            break;
        }
        halfY = ((CameraControlState *)(g_cameraControl))->halfExtents.y;

        if (mode == 2 || mode == 3 || (!SHENMUE_IS_DEMO && mode == 4)) {
            float length;
            float span;
            uint16_t angle;
            float floor = halfY - (SHENMUE_IS_DEMO ? 0.045f : 0.035f);
            if (-halfY > floor)
                floor = -halfY;
            length = mode == 3 ? ((CameraControlState *)(g_cameraControl))->halfExtents.x : ((CameraControlState *)(g_cameraControl))->halfExtents.z;
            span = length * 3600.0f;
            if (span > 180.0f)
                span = 180.0f;
            angle = ((uint16_t)(((int32_t)((span * 8192.0f) / 45.0f))));
            rise = SHEN_FMA(SHENMUE_IS_DEMO ? 0.015f : 0.01f, njSin(angle) - 1.0f, floor);
            if (mode == 3)
                rise -= SHENMUE_IS_DEMO ? 0.003f : 0.0029999998f;
        } else if (mode == (SHENMUE_IS_DEMO ? 4 : 5) || mode == (SHENMUE_IS_DEMO ? 8 : 9)) {
            rise = (0.145f - halfY) - (0.08f - halfY);
        } else if (mode == bothHandsMode) {
            rise = (SHENMUE_IS_DEMO ? 0.09f : 0.09f) - halfY;
            if (rise < 0.065f)
                rise = 0.065f;
        } else {
            rise = (SHENMUE_IS_DEMO ? 0.09f : 0.09f) - halfY;
            if (rise < 0.06f)
                rise = 0.06f;
        }
        base = &(((CameraControlState *)(g_cameraControl))->handBase);
        (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointLeft)[0] = (base->x - lateral * cosine) - depth * sine;
        (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointLeft)[1] = base->y + rise;
        (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointLeft)[2] = SHEN_FMA(depth, cosine, base->z - lateral * sine);
        (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointRight)[0] = SHEN_FMA(lateral, cosine, base->x) - depth * sine;
        (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointRight)[1] = base->y + rise;
        (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointRight)[2] = SHEN_FMA(depth, cosine, SHEN_FMA(lateral, sine, base->z));
    }
    ((CameraControlState *)(g_cameraControl))->destination.x = ((CameraControlState *)(g_cameraControl))->handBase.x - ((CameraControlState *)(g_cameraControl))->reach * sine;
    if (g_cachModeFlags & 2U)
        ((CameraControlState *)(g_cameraControl))->destination.y = ((examination->halfExtents.y + examination->halfExtents.y + examination->modelBoundsCenterWorld.y) + ((CameraControlState *)(g_cameraControl))->halfExtents.y +
                                     ((CameraControlState *)(g_cameraControl))->halfExtents.z) +
            0.1f;
    else
        ((CameraControlState *)(g_cameraControl))->destination.y = ((CameraControlState *)(g_cameraControl))->eye.y - 0.25f;
    ((CameraControlState *)(g_cameraControl))->destination.z = SHEN_FMA(((CameraControlState *)(g_cameraControl))->reach, cosine, ((CameraControlState *)(g_cameraControl))->handBase.z);
    if (((CameraControlState *)(g_cameraControl))->handBase.y > ((CameraControlState *)(g_cameraControl))->destination.y)
        g_cachModeFlags |= 0x10U;
    else if (((CameraControlState *)(g_cameraControl))->handBase.y + 0.05f > ((CameraControlState *)(g_cameraControl))->destination.y)
        ((CameraControlState *)(g_cameraControl))->destination.y = ((CameraControlState *)(g_cameraControl))->handBase.y + 0.05f;
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(((CameraControlState *)(g_cameraControl))->yaw)));
    baseA = &(((CameraControlState *)(g_cameraControl))->handBaseRotationLeft);
    baseB = &(((CameraControlState *)(g_cameraControl))->handBaseRotationRight);
    switch (mode) {
    case 1:
        baseA->x = 0;
        baseA->y = ((CameraControlState *)(g_cameraControl))->yaw - 23665;
        baseA->z = 0;
        (*baseB).x = 0;
        (*baseB).y = ((CameraControlState *)(g_cameraControl))->yaw + 9102;
        (*baseB).z = 0;
        CACH_NormalizeEulerAngles(baseA);
        CACH_NormalizeEulerAngles(&(*baseB));
        break;
    case 2:
        Matrix4x4_Push(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(0x8000);
        Matrix4x4_SetViewMatrixFromEuler(-30037, -9102, -19114);
        CACH_ExtractEulerAngles(baseA);
        Matrix4x4_Pop(1);
        Matrix4x4_SetViewMatrixFromEuler(30037, 9102, -19114);
        CACH_ExtractEulerAngles(&(*baseB));
        break;
    case 3:
        Matrix4x4_Push(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(0x8000);
        Matrix4x4_SetViewMatrixFromEuler(-16384, -30947, 26396);
        CACH_ExtractEulerAngles(baseA);
        Matrix4x4_Pop(1);
        Matrix4x4_SetViewMatrixFromEuler(0x4000, 30947, 26396);
        CACH_ExtractEulerAngles(&(*baseB));
        break;
    case (SHENMUE_IS_DEMO ? 4 : 5):
    case (SHENMUE_IS_DEMO ? 8 : 9):
        Matrix4x4_SetViewMatrixFromEuler(-16384, 0, -21845);
        CACH_ExtractEulerAngles(&(*baseB));
        (*baseA) = (*baseB);
        break;
    case (SHENMUE_IS_DEMO ? 5 : 6):
    case (SHENMUE_IS_DEMO ? 6 : 7):
        UnitCurrentMatrix();
        Matrix4x4_SetViewMatrixFromEuler(((CameraControlState *)(g_cameraControl))->anchorRotation.x, ((CameraControlState *)(g_cameraControl))->anchorRotation.y, ((CameraControlState *)(g_cameraControl))->anchorRotation.z);
        Matrix4x4_RotateAroundZ_Wrapper(0xc000);
        Matrix4x4_RotateAroundX_Wrapper(0xc000);
        Matrix4x4_RotateAroundY_Wrapper(
            ((uint16_t)(mode == anchorMode ? ((CameraControlState *)(g_cameraControl))->yaw - ((CameraControlState *)(g_cameraControl))->anchorRotation.z - 7281 : -3640 - ((CameraControlState *)(g_cameraControl))->anchorRotation.z)));
        CACH_ExtractEulerAngles(&(*baseB));
        (*baseA) = (*baseB);
        break;
    case (SHENMUE_IS_DEMO ? 7 : 8):
        baseA->x = 0;
        baseA->y = ((CameraControlState *)(g_cameraControl))->yaw + 14563;
        baseA->z = -3640;
        (*baseB).x = 0;
        (*baseB).y = ((CameraControlState *)(g_cameraControl))->yaw + 18204;
        (*baseB).z = -3640;
        Matrix4x4_ComposeFromRotation(baseA);
        Matrix4x4_ComposeFromRotation(&(*baseB));
        break;
    default:
        baseA->x = 0;
        baseA->y = ((CameraControlState *)(g_cameraControl))->yaw - 7281;
        baseA->z = 0;
        (*baseB).x = 0;
        (*baseB).y = ((CameraControlState *)(g_cameraControl))->yaw + 25486;
        (*baseB).z = 0;
        CACH_NormalizeEulerAngles(baseA);
        CACH_NormalizeEulerAngles(&(*baseB));
        break;
    }
    g_cachArmRotationA = ((CameraControlState *)(g_cameraControl))->armRotationLeft;
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CameraControlState *)(g_cameraControl))->handTargetLeft);
    Matrix4x4_ApplyViewTransformAndInverse(((Character *)(g_cameraTargetEntity)), &(*((HandModelWork *)(g_cameraAnchorA))), baseA);
    g_cachArmRotationB = ((CameraControlState *)(g_cameraControl))->armRotationRight;
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CameraControlState *)(g_cameraControl))->handTargetRight);
    Matrix4x4_ApplyViewTransformAndInverse(((Character *)(g_shenmueCamera0)), &(*((HandModelWork *)(g_cameraAnchorB))), &(*baseB));
    Matrix4x4_Pop(1);
    if (mode == 2 || mode == 3) {
        ((CameraControlState *)(g_cameraControl))->speedCurrent = 15.0f;
        ((CameraControlState *)(g_cameraControl))->speedMinimum = 15.0f;
        ((CameraControlState *)(g_cameraControl))->speedMaximum = 85.0f;
    } else {
        ((CameraControlState *)(g_cameraControl))->speedCurrent = 40.0f;
        ((CameraControlState *)(g_cameraControl))->speedMinimum = 0.0f;
        ((CameraControlState *)(g_cameraControl))->speedMaximum = 80.0f;
    }
    ((CameraControlState *)(g_cameraControl))->speedVelocity = 0.0f;
    camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 0.0f, nullptr);
}
#endif

#if SHENMUE_IS_S1
void InitializeTargetModeHands() {
    float tilt;
    float lowest;
    float spread;
    float forward;
    float dx;
    float dy;
    float dz;
    float distance;
    float wide;
    float tall;
    int32_t tallFov;
    CachContextState *examination;
    CameraControlState *control;
    if (((CachContextState *)(g_cacheData))->state == 0)
        examination = ((CachContextState *)(g_camera));
    else
        examination = ((CachContextState *)(g_cacheData));
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->child = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->child = nullptr;
    if (((CameraControlState *)(g_cameraControl))->inputMode < 8) {
        if ((int16_t)g_cachModeFlags & 0x1000)
            CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
        else
            CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    } else {
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    }
    Matrix4x4_Push(nullptr);
    control = ((CameraControlState *)(g_cameraControl));
    tilt = ((int16_t)g_cachModeFlags & 1) ? control->anchorPosition.y : control->boundsCenter.y;
    tilt -= control->viewEye.y;
    if (tilt > 0.5f)
        tilt = 0.5f;
    if (-0.5f > tilt)
        tilt = -0.5f;
    tilt = ((int16_t)g_cachModeFlags & 2) ? -40.0f : tilt * 50.0f;
    (*(int32_t (*)[3])&control->armJointRotationLeft)[0] = (*(int32_t (*)[3])&control->armJointRotationRight)[0] = 0;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[1] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[1] = ((CameraControlState *)(g_cameraControl))->yaw + 0x4000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[2] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[2] = (((int32_t)(((tilt + 90.0f) * 8192.0f) / 45.0f)) & 0xffff);
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 1:
    case 3:
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[1] -= 9102;
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[1] += 9102;
        break;
    case 8:
        break;
    default:
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[1] -= 6371;
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[1] += 6371;
        break;
    }
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationLeft)[0] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[0];
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationLeft)[1] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[1] - 1820;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationLeft)[2] = 0x4000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationRight)[0] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[0];
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationRight)[1] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[1] + 1820;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationRight)[2] = 0x4000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armEndRotationLeft)[0] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationLeft)[0];
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armEndRotationLeft)[1] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationLeft)[1] - 1820;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armEndRotationLeft)[2] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationLeft)[2];
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armEndRotationRight)[0] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationRight)[0];
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armEndRotationRight)[1] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationRight)[1] + 1820;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armEndRotationRight)[2] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationRight)[2];
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armRotationLeft)[0] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[0];
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armRotationLeft)[1] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[1] - 0x2000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armRotationLeft)[2] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationLeft)[2] - 0x2000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armRotationRight)[0] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[0];
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armRotationRight)[1] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[1] + 0x2000;
    (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armRotationRight)[2] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[2] - 0x2000;
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armRotationRight);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armJointRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armJointRotationRight);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armMidRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armMidRotationRight);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armEndRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->armEndRotationRight);
    Vector3_RotateVectorWithinLimits(&((CameraControlState *)(g_cameraControl))->armRotationLeft, &((CameraControlState *)(g_cameraControl))->armJointRotationLeft);
    Vector3_RotateVectorWithinLimits(&((CameraControlState *)(g_cameraControl))->armRotationRight, &((CameraControlState *)(g_cameraControl))->armJointRotationRight);
    Vector3_RotateVectorWithinLimits(&((CameraControlState *)(g_cameraControl))->armJointRotationLeft, &((CameraControlState *)(g_cameraControl))->armMidRotationLeft);
    Vector3_RotateVectorWithinLimits(&((CameraControlState *)(g_cameraControl))->armJointRotationRight, &((CameraControlState *)(g_cameraControl))->armMidRotationRight);
    Vector3_RotateVectorWithinLimits(&((CameraControlState *)(g_cameraControl))->armMidRotationLeft, &((CameraControlState *)(g_cameraControl))->armEndRotationLeft);
    Vector3_RotateVectorWithinLimits(&((CameraControlState *)(g_cameraControl))->armMidRotationRight, &((CameraControlState *)(g_cameraControl))->armEndRotationRight);
    control = ((CameraControlState *)(g_cameraControl));
    forward = 0.19999999f;
    lowest = ((CameraControlState *)(g_cameraControl))->savedEye.y;
    if (lowest > ((CameraControlState *)(g_cameraControl))->eye.y)
        lowest = control->eye.y;
    lowest -= control->savedEye.y + 0.35f;
    spread = 0.19999999f;
    if ((int16_t)g_cachModeFlags & 2) {
        spread = 0.24999999f;
        lowest += 0.15f;
        forward = 0.15f;
    }
    CACH_ApplyTargetViewOffset(&control->handTargetLeft, &control->savedEye, -spread, lowest, forward);
    CACH_ApplyTargetViewOffset(&((CameraControlState *)(g_cameraControl))->handTargetRight, &((CameraControlState *)(g_cameraControl))->savedEye, spread, lowest, forward);
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 6:
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(((CameraControlState *)(g_cameraControl))->anchorPosition.x, ((CameraControlState *)(g_cameraControl))->anchorPosition.y, ((CameraControlState *)(g_cameraControl))->anchorPosition.z);
        Matrix4x4_SetViewMatrixFromEuler(
            (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->anchorRotation)[0],
            (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->anchorRotation)[1],
            (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->anchorRotation)[2]);
        Matrix4x4_RotateAroundZ_Wrapper(-0x4000);
        Matrix4x4_RotateAroundX_Wrapper(-0x4000);
        Matrix4x4_RotateAroundY_Wrapper(((CameraControlState *)(g_cameraControl))->yaw - ((CameraControlState *)(g_cameraControl))->anchorRotation.z);
        if ((int16_t)g_cachModeFlags & 0x1000)
            Matrix4x4_preTranslate(-0.03f, 0.03f, 0.0f);
        else
            Matrix4x4_preTranslate(0.03f, 0.03f, 0.0f);
        GetTranslation(&((CameraControlState *)(g_cameraControl))->handPointRight);
        ((CameraControlState *)(g_cameraControl))->handPointLeft = ((CameraControlState *)(g_cameraControl))->handPointRight;
        break;
    case 7:
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(((CameraControlState *)(g_cameraControl))->anchorPosition.x, ((CameraControlState *)(g_cameraControl))->anchorPosition.y, ((CameraControlState *)(g_cameraControl))->anchorPosition.z);
        Matrix4x4_SetViewMatrixFromEuler(
            (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->anchorRotation)[0],
            (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->anchorRotation)[1],
            (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->anchorRotation)[2]);
        Matrix4x4_RotateAroundZ_Wrapper(-0x4000);
        Matrix4x4_RotateAroundX_Wrapper(-0x4000);
        Matrix4x4_RotateAroundY_Wrapper(-((CameraControlState *)(g_cameraControl))->anchorRotation.z);
        if ((int16_t)g_cachModeFlags & 0x1000)
            Matrix4x4_preTranslate(0.0f, 0.03f, -0.01f);
        else
            Matrix4x4_preTranslate(0.0f, 0.03f, 0.01f);
        GetTranslation(&((CameraControlState *)(g_cameraControl))->handPointRight);
        ((CameraControlState *)(g_cameraControl))->handPointLeft = ((CameraControlState *)(g_cameraControl))->handPointRight;
        break;
    default: {
        float lateral;
        float rise;
        float depth;
        switch (((CameraControlState *)(g_cameraControl))->inputMode) {
        case 8:
            lateral = ((CameraControlState *)(g_cameraControl))->gripExtents.x + 0.02f;
            depth = -0.035f;
            break;
        case 5:
        case 9:
            lateral = ((CameraControlState *)(g_cameraControl))->gripExtents.x - 0.02f;
            depth = -0.02f;
            break;
        case 2:
            lateral = -0.015f;
            depth = -0.01f;
            break;
        case 3:
            lateral = 0.01f;
            depth = -0.01f;
            break;
        case 1:
            lateral = 0.01f;
            depth = ((CameraControlState *)(g_cameraControl))->halfExtents.z - 0.035f;
            if (depth < 0.0f)
                depth = 0.0f;
            break;
        case 4:
            lateral = ((CameraControlState *)(g_cameraControl))->halfExtents.x - 0.045f;
            if (lateral < 0.0f)
                lateral = 0.0f;
            depth = -0.01f;
            break;
        default:
            lateral = ((CameraControlState *)(g_cameraControl))->halfExtents.x - 0.035f;
            if (lateral < 0.0f)
                lateral = 0.0f;
            depth = -0.01f;
            break;
        }
        switch (((CameraControlState *)(g_cameraControl))->inputMode) {
        case 2:
        case 3:
        case 4: {
            float span;
            float maxAngle;
            if ((rise = ((CameraControlState *)(g_cameraControl))->halfExtents.y - 0.035f) < -((CameraControlState *)(g_cameraControl))->halfExtents.y)
                rise = -((CameraControlState *)(g_cameraControl))->halfExtents.y;
            if (((CameraControlState *)(g_cameraControl))->inputMode == 3)
                span = ((CameraControlState *)(g_cameraControl))->halfExtents.x;
            else
                span = ((CameraControlState *)(g_cameraControl))->halfExtents.z;
            maxAngle = 180.0f;
            span *= 3600.0f;
            if (span > maxAngle)
                span = maxAngle;
            rise += 0.01f * (njSin(((int32_t)((span * 8192.0f) / 45.0f)) & 0xffff) - 1.0f);
            if (((CameraControlState *)(g_cameraControl))->inputMode == 3)
                rise -= 0.0029999998f;
            break;
        }
        case 5:
        case 9:
            rise = -((CameraControlState *)(g_cameraControl))->halfExtents.y + 0.145f;
            rise -= -((CameraControlState *)(g_cameraControl))->halfExtents.y + 0.08f;
            break;
        case 8:
            rise = -((CameraControlState *)(g_cameraControl))->halfExtents.y + 0.09f;
            if (0.065f > rise)
                rise = 0.065f;
            break;
        default:
            rise = -((CameraControlState *)(g_cameraControl))->halfExtents.y + 0.09f;
            if (0.06f > rise)
                rise = 0.06f;
            break;
        }
        CACH_ApplyTargetViewOffset(&((CameraControlState *)(g_cameraControl))->handPointLeft, &((CameraControlState *)(g_cameraControl))->handBase, -lateral, rise, depth);
        CACH_ApplyTargetViewOffset(&((CameraControlState *)(g_cameraControl))->handPointRight, &((CameraControlState *)(g_cameraControl))->handBase, lateral, rise, depth);
        break;
    }
    }
    ((CameraControlState *)(g_cameraControl))->destination.x = ((CameraControlState *)(g_cameraControl))->handBase.x - ((CameraControlState *)(g_cameraControl))->reach * ((CameraControlState *)(g_cameraControl))->yawSine;
    if ((int16_t)g_cachModeFlags & 2)
        ((CameraControlState *)(g_cameraControl))->destination.y = examination->modelBoundsCenterWorld.y + examination->halfExtents.y * 2.0f + ((CameraControlState *)(g_cameraControl))->halfExtents.y + ((CameraControlState *)(g_cameraControl))->halfExtents.z + 0.099999995f;
    else
        ((CameraControlState *)(g_cameraControl))->destination.y = ((CameraControlState *)(g_cameraControl))->eye.y - 0.25f;
    ((CameraControlState *)(g_cameraControl))->destination.z = SHEN_FMA(((CameraControlState *)(g_cameraControl))->yawCosine, ((CameraControlState *)(g_cameraControl))->reach, ((CameraControlState *)(g_cameraControl))->handBase.z);
    if (((CameraControlState *)(g_cameraControl))->destination.y < ((CameraControlState *)(g_cameraControl))->handBase.y)
        g_cachModeFlags |= 0x10U;
    else if (((CameraControlState *)(g_cameraControl))->handBase.y + 0.049999998f > ((CameraControlState *)(g_cameraControl))->destination.y)
        ((CameraControlState *)(g_cameraControl))->destination.y = ((CameraControlState *)(g_cameraControl))->handBase.y + 0.049999998f;
    dx = ((CameraControlState *)(g_cameraControl))->destination.x - ((CameraControlState *)(g_cameraControl))->eye.x;
    dy = ((CameraControlState *)(g_cameraControl))->destination.y - ((CameraControlState *)(g_cameraControl))->eye.y;
    dz = ((CameraControlState *)(g_cameraControl))->destination.z - ((CameraControlState *)(g_cameraControl))->eye.z;
    ((CameraControlState *)(g_cameraControl))->previousFov = CAME_GetFieldOfView();
    distance = SHEN_SQRT(SHEN_FMA(dx, dx, SHEN_FMA(dy, dy, dz * dz)));
    control = ((CameraControlState *)(g_cameraControl));
    wide = ((CameraControlState *)(g_cameraControl))->halfExtents.x;
    if (((CameraControlState *)(g_cameraControl))->halfExtents.z > wide)
        wide = control->halfExtents.z;
    if (0.024999999f > wide)
        wide = 0.024999999f;
    if (wide > 0.39999998f)
        wide = 0.39999998f;
    tall = control->halfExtents.y;
    if (0.024999999f > tall)
        tall = 0.024999999f;
    if (tall > 0.39999998f)
        tall = 0.39999998f;
    if ((int32_t)(control->targetFov = ArcTan2Fixed(wide * 6.0f, distance) & 0xffff) < (tallFov = ArcTan2Fixed(tall * 8.0f, distance) & 0xffff))
        ((CameraControlState *)(g_cameraControl))->targetFov = tallFov;
    if (((CameraControlState *)(g_cameraControl))->targetFov < 1820)
        ((CameraControlState *)(g_cameraControl))->targetFov = 1820;
    if (((CameraControlState *)(g_cameraControl))->targetFov > 20024)
        ((CameraControlState *)(g_cameraControl))->targetFov = 20024;
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((CameraControlState *)(g_cameraControl))->yaw);
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 8:
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft)[0] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationRight)[0] = 0;
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft)[1] = ((CameraControlState *)(g_cameraControl))->yaw + 14563;
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationRight)[1] = ((CameraControlState *)(g_cameraControl))->yaw + 18204;
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft)[2] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationRight)[2] = -3640;
        Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft);
        Matrix4x4_ComposeFromRotation(&((CameraControlState *)(g_cameraControl))->handBaseRotationRight);
        break;
    case 5:
    case 9:
        Matrix4x4_SetViewMatrixFromEuler(-16384, 0, -21845);
        CACH_ExtractEulerAngles(&((CameraControlState *)(g_cameraControl))->handBaseRotationRight);
        memcpy(&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft, &((CameraControlState *)(g_cameraControl))->handBaseRotationRight, sizeof(Vector3i));
        break;
    case 2:
    case 4:
        Matrix4x4_Push(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(0x8000);
        Matrix4x4_SetViewMatrixFromEuler(-30037, -9102, -19114);
        CACH_ExtractEulerAngles(&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft);
        Matrix4x4_Pop(1);
        Matrix4x4_SetViewMatrixFromEuler(30037, 9102, -19114);
        goto extractRightHand;
    case 3:
        Matrix4x4_Push(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(0x8000);
        Matrix4x4_SetViewMatrixFromEuler(-16384, -30947, 26396);
        CACH_ExtractEulerAngles(&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft);
        Matrix4x4_Pop(1);
        Matrix4x4_SetViewMatrixFromEuler(0x4000, 30947, 26396);
extractRightHand:
        CACH_ExtractEulerAngles(&((CameraControlState *)(g_cameraControl))->handBaseRotationRight);
        break;
    case 1:
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft)[0] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationRight)[0] = 0;
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft)[1] = ((CameraControlState *)(g_cameraControl))->yaw - 23665;
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationRight)[1] = ((CameraControlState *)(g_cameraControl))->yaw + 9102;
        control = ((CameraControlState *)(g_cameraControl));
        ((CameraControlState *)(g_cameraControl))->handBaseRotationRight.z = 0;
        goto normalizeHands;
    case 6:
        UnitCurrentMatrix();
        {
            Vector3i *rotation = &((CameraControlState *)(g_cameraControl))->anchorRotation;
            Matrix4x4_SetViewMatrixFromEuler(((int32_t *)rotation)[0], ((int32_t *)rotation)[1], ((int32_t *)rotation)[2]);
        }
        Matrix4x4_RotateAroundZ_Wrapper(-0x4000);
        Matrix4x4_RotateAroundX_Wrapper(-0x4000);
        Matrix4x4_RotateAroundY_Wrapper(((CameraControlState *)(g_cameraControl))->yaw - ((CameraControlState *)(g_cameraControl))->anchorRotation.z - 7281);
        CACH_ExtractEulerAngles(&((CameraControlState *)(g_cameraControl))->handBaseRotationRight);
        memcpy(&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft, &((CameraControlState *)(g_cameraControl))->handBaseRotationRight, sizeof(Vector3i));
        break;
    case 7:
        UnitCurrentMatrix();
        {
            Vector3i *rotation = &((CameraControlState *)(g_cameraControl))->anchorRotation;
            Matrix4x4_SetViewMatrixFromEuler(((int32_t *)rotation)[0], ((int32_t *)rotation)[1], ((int32_t *)rotation)[2]);
        }
        Matrix4x4_RotateAroundZ_Wrapper(-0x4000);
        Matrix4x4_RotateAroundX_Wrapper(-0x4000);
        Matrix4x4_RotateAroundY_Wrapper(-((CameraControlState *)(g_cameraControl))->anchorRotation.z - 3640);
        CACH_ExtractEulerAngles(&((CameraControlState *)(g_cameraControl))->handBaseRotationRight);
        memcpy(&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft, &((CameraControlState *)(g_cameraControl))->handBaseRotationRight, sizeof(Vector3i));
        break;
    default:
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft)[0] = (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationRight)[0] = 0;
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft)[1] = ((CameraControlState *)(g_cameraControl))->yaw - 7281;
        (*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationRight)[1] = ((CameraControlState *)(g_cameraControl))->yaw + 25486;
        control = ((CameraControlState *)(g_cameraControl));
        ((CameraControlState *)(g_cameraControl))->handBaseRotationRight.z = 0;
normalizeHands:
        control->handBaseRotationLeft.z = 0;
        CACH_NormalizeEulerAngles(&((CameraControlState *)(g_cameraControl))->handBaseRotationLeft);
        CACH_NormalizeEulerAngles(&((CameraControlState *)(g_cameraControl))->handBaseRotationRight);
        break;
    }
    memcpy(&g_cachArmRotationA, &((CameraControlState *)(g_cameraControl))->armRotationLeft, sizeof(Vector3i));
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CameraControlState *)(g_cameraControl))->handTargetLeft);
    Matrix4x4_ApplyViewTransformAndInverse(((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &((CameraControlState *)(g_cameraControl))->handBaseRotationLeft);
    memcpy(&g_cachArmRotationB, &((CameraControlState *)(g_cameraControl))->armRotationRight, sizeof(Vector3i));
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CameraControlState *)(g_cameraControl))->handTargetRight);
    Matrix4x4_ApplyViewTransformAndInverse(((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &((CameraControlState *)(g_cameraControl))->handBaseRotationRight);
    Matrix4x4_Pop(1);
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 2:
    case 3:
        ((CameraControlState *)(g_cameraControl))->speedCurrent = 20.0f;
        ((CameraControlState *)(g_cameraControl))->speedMinimum = 5.0f;
        ((CameraControlState *)(g_cameraControl))->speedMaximum = 85.0f;
        break;
    case 8:
        ((CameraControlState *)(g_cameraControl))->speedCurrent = 50.0f;
        ((CameraControlState *)(g_cameraControl))->speedMinimum = 10.0f;
        ((CameraControlState *)(g_cameraControl))->speedMaximum = 90.0f;
        break;
    case 5:
    case 9:
        ((CameraControlState *)(g_cameraControl))->speedCurrent = 50.0f;
        ((CameraControlState *)(g_cameraControl))->speedMinimum = 0.0f;
        ((CameraControlState *)(g_cameraControl))->speedMaximum = 100.0f;
        break;
    case 6:
    case 7:
        ((CameraControlState *)(g_cameraControl))->speedCurrent = 60.0f;
        ((CameraControlState *)(g_cameraControl))->speedMinimum = 20.0f;
        ((CameraControlState *)(g_cameraControl))->speedMaximum = 100.0f;
        break;
    case 4:
        ((CameraControlState *)(g_cameraControl))->speedCurrent = 70.0f;
        ((CameraControlState *)(g_cameraControl))->speedMinimum = 0.0f;
        ((CameraControlState *)(g_cameraControl))->speedMaximum = 80.0f;
        break;
    default:
        ((CameraControlState *)(g_cameraControl))->speedCurrent = 40.0f;
        ((CameraControlState *)(g_cameraControl))->speedMinimum = 0.0f;
        ((CameraControlState *)(g_cameraControl))->speedMaximum = 80.0f;
        break;
    }
    ((CameraControlState *)(g_cameraControl))->speedVelocity = 0.0f;
    camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 0.0f, nullptr);
}

#endif

static void CACH_GetSwayPositions(Vector3 *eye, Vector3 *target) {
    if (eye)
        *eye = g_cachSwayEye;
    if (target)
        *target = g_cachSwayTarget;
}

#if SHENMUE_IS_S1
void CalculateQuadraticCurves() {
    Vector3 sampleTimes;
    Vector3 *times;
    CachQuadraticCurve *start;
    CachQuadraticCurve *end;
    CachQuadraticCurve *left;
    CachQuadraticCurve *right;
    Vector3 *velocity;
    Vector3 *target;
    float *middle;
    float *last;
    float pull;
    float spread;
    g_quadraticCurveRemaining = 40.0f;
    g_quadraticCurveProgress = 0.0f;
    times = &sampleTimes;
    last = &times->z;
    middle = &times->y;
    times->x = 0.0f;
    *last = g_quadraticCurveRemaining;
    *middle = g_quadraticCurveRemaining * 0.35f;
    CACH_GetSwayPositions(&(start = &g_cachCurveStart)->position, &(end = &g_cachCurveEnd)->position);
    start->acceleration = ((CameraControlState *)(g_cameraControl))->viewEye;
    pull = 0.299999983f;
    SetCachCurveMiddlePoint(pull, start);
    FitCachQuadraticCurve(times, start);
    target = &end->acceleration;
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 6:
    case 7:
        *target = *(Vector3 *)&(*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointRight)[0];
        break;
    default:
        *target = ((CameraControlState *)(g_cameraControl))->boundsCenter;
        break;
    }
    SetCachCurveMiddlePoint(pull, end);
    FitCachQuadraticCurve(times, end);
    left = &g_cachCurveAnchorA;
    left->acceleration = ((CameraControlState *)(g_cameraControl))->handPointLeft;
    HandFingerMidpoint(((HandModelWork *)(g_cameraAnchorA)), &left->position);
    SetCachCurveMiddlePoint(pull, left);
    right = &g_cachCurveAnchorB;
    right->acceleration = *(Vector3 *)&(*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointRight)[0];
    HandFingerMidpoint(((HandModelWork *)(g_cameraAnchorB)), &right->position);
    SetCachCurveMiddlePoint(pull, right);
    velocity = &left->velocity;
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 2:
    case 3:
    case 4:
    case 7:
        velocity->y = (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointLeft)[1] + 0.09f;
        velocity = &right->velocity;
        velocity->y = (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointRight)[1] + 0.09f;
        break;
    default: {
        float forward;
        if (((CameraControlState *)(g_cameraControl))->inputMode == 1)
            spread = 0.0f;
        else if (((CameraControlState *)(g_cameraControl))->inputMode >= 8)
            spread = 0.02f;
        else
            spread = 0.049999998f;
        forward = 0.149999992f;
        CACH_ApplyTargetViewOffset(velocity, &((CameraControlState *)(g_cameraControl))->handPointLeft, -spread, velocity->y - (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointLeft)[1], forward);
        velocity = &right->velocity;
        CACH_ApplyTargetViewOffset(velocity, &((CameraControlState *)(g_cameraControl))->handPointRight, spread, velocity->y - (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointRight)[1], forward);
        if (g_cachModeFlags & 0x10U) {
            left->velocity.y = left->acceleration.y;
            right->velocity.y = right->acceleration.y;
        }
        break;
    }
    }
    if (((CameraControlState *)(g_cameraControl))->inputMode < 8)
        *middle = *last / 2.0f;
    else
        *middle = *last * (RandomFloat() > 0.5f ? 0.42999998f : 0.57f);
    FitCachQuadraticCurve(times, left);
    *middle = *last - *middle;
    FitCachQuadraticCurve(times, right);
}
#endif

#if SHENMUE_IS_DEMO
void CalculateQuadraticCurves() {
    float pull;
    int16_t mode;
    int16_t anchorMode;
    CameraControlState *control = ((CameraControlState *)(g_cameraControl));
    const float duration = SHENMUE_IS_DEMO ? 50.0f : 40.0f;
    Vector3 sampleTimes;
    sampleTimes.x = 0.0f;
    sampleTimes.y = duration * 0.35f;
    sampleTimes.z = duration;
    g_quadraticCurveRemaining = duration;
    g_quadraticCurveProgress = 0.0f;
    g_cachCurveStart.position = g_cachSwayEye;
    g_cachCurveEnd.position = g_cachSwayTarget;
    g_cachCurveStart.acceleration = control->viewEye;
    pull = 0.299999983f;
    SetCachCurveMiddlePoint(pull, &g_cachCurveStart);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveStart);
    mode = control->inputMode;
    anchorMode = SHENMUE_IS_DEMO ? 5 : 6;
    g_cachCurveEnd.acceleration = mode == anchorMode || mode == anchorMode + 1 ? control->handPointRight : control->boundsCenter;
    SetCachCurveMiddlePoint(pull, &g_cachCurveEnd);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveEnd);
    g_cachCurveAnchorA.acceleration = control->handPointLeft;
    HandFingerMidpoint(((HandModelWork *)(g_cameraAnchorA)), &g_cachCurveAnchorA.position);
    SetCachCurveMiddlePoint(pull, &g_cachCurveAnchorA);
    g_cachCurveAnchorB.acceleration = control->handPointRight;
    HandFingerMidpoint(((HandModelWork *)(g_cameraAnchorB)), &g_cachCurveAnchorB.position);
    SetCachCurveMiddlePoint(pull, &g_cachCurveAnchorB);
    if (mode == 2 || mode == 3 || (!SHENMUE_IS_DEMO && mode == 4) || mode == (SHENMUE_IS_DEMO ? 6 : 7)) {
        g_cachCurveAnchorA.velocity.y = (*(float (*)[3])&control->handPointLeft)[1] + 0.09f;
        g_cachCurveAnchorB.velocity.y = (*(float (*)[3])&control->handPointRight)[1] + 0.09f;
    } else {
        const int16_t bothHandsMode = SHENMUE_IS_DEMO ? 7 : 8;
        const float spread = mode == 1 ? 0.0f : mode >= bothHandsMode ? 0.02f : 0.049999998f;
        const float forward = 0.149999992f;
        const float sine = control->yawSine;
        const float cosine = control->yawCosine;
        const Vector3 *first = &(control->handPointLeft);
        const Vector3 *second = &(control->handPointRight);
        g_cachCurveAnchorA.velocity.x = (first->x - spread * cosine) - forward * sine;
        g_cachCurveAnchorA.velocity.z = SHEN_FMA(forward, cosine, first->z - spread * sine);
        g_cachCurveAnchorB.velocity.x = SHEN_FMA(spread, cosine, second->x) - forward * sine;
        g_cachCurveAnchorB.velocity.z = SHEN_FMA(forward, cosine, SHEN_FMA(spread, sine, second->z));
        if (g_cachModeFlags & 0x10U) {
            g_cachCurveAnchorA.velocity.y = g_cachCurveAnchorA.acceleration.y;
            g_cachCurveAnchorB.velocity.y = g_cachCurveAnchorB.acceleration.y;
        }
    }
    sampleTimes.y = mode >= (SHENMUE_IS_DEMO ? 7 : 8) ? duration * (RandomFloat() > 0.5f ? 0.42999998f : 0.57f) : duration * 0.5f;
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorA);
    sampleTimes.y = duration - sampleTimes.y;
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorB);
}
#endif

#if SHENMUE_IS_S1
void CaptureTargetGrip() {
    const Vector3i *angles;
    Matrix4x4_Push(nullptr);
    ((CameraControlState *)(g_cameraControl))->savedLink = CHAR_GetTransformNode(((CameraControlState *)(g_cameraControl))->chara)->child;
    CHAR_GetPosition(((CameraControlState *)(g_cameraControl))->chara, &((CameraControlState *)(g_cameraControl))->savedPosition);
    CHAR_GetWorldRotation(((CameraControlState *)(g_cameraControl))->chara, &((CameraControlState *)(g_cameraControl))->savedRotation);
    CACH_NormalizeEulerAngles(&((CameraControlState *)(g_cameraControl))->savedRotation);
    CHAR_GetTransformNode(((CameraControlState *)(g_cameraControl))->chara)->child = nullptr;
    UnitCurrentMatrix();
    Matrix4x4_preTranslate(((CameraControlState *)(g_cameraControl))->gripMotionOffset.x, ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y,
        ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z);
    Matrix4x4_preTranslate(((CameraControlState *)(g_cameraControl))->gripPosition.x, ((CameraControlState *)(g_cameraControl))->gripPosition.y,
        ((CameraControlState *)(g_cameraControl))->gripPosition.z);
    Matrix4x4_preTranslate(((CameraControlState *)(g_cameraControl))->gripSwayOffset.x, ((CameraControlState *)(g_cameraControl))->gripSwayOffset.y,
        ((CameraControlState *)(g_cameraControl))->gripSwayOffset.z);
    Matrix4x4_RotateAroundY_Wrapper(((CameraControlState *)(g_cameraControl))->yaw);
    angles = &((CameraControlState *)(g_cameraControl))->gripRotation;
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
    Matrix4x4_Invert(nullptr);
    Matrix4x4_preTranslate(((CameraControlState *)(g_cameraControl))->savedPosition.x, ((CameraControlState *)(g_cameraControl))->savedPosition.y,
        ((CameraControlState *)(g_cameraControl))->savedPosition.z);
    angles = &((CameraControlState *)(g_cameraControl))->savedRotation;
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
    GetMatrix(&((CameraControlState *)(g_cameraControl))->gripTransform);
    CHAR_SetWorldPosition(((CameraControlState *)(g_cameraControl))->chara, &((CameraControlState *)(g_cameraControl))->savedPosition);
    CHAR_SetWorldRotation(((CameraControlState *)(g_cameraControl))->chara, &((CameraControlState *)(g_cameraControl))->savedRotation);
    Matrix4x4_Pop(1);
}
#else
void CaptureTargetGrip() {
    Matrix4x4_Push(nullptr);
    ((CameraControlState *)(g_cameraControl))->savedLink = CHAR_GetTransformNode(((CameraControlState *)(g_cameraControl))->chara)->transformLink;
    CHAR_GetPosition(((CameraControlState *)(g_cameraControl))->chara, &((CameraControlState *)(g_cameraControl))->savedPosition);
    CHAR_GetWorldRotation(((CameraControlState *)(g_cameraControl))->chara, &((CameraControlState *)(g_cameraControl))->savedRotation);
    CACH_NormalizeEulerAngles(&((CameraControlState *)(g_cameraControl))->savedRotation);
    CHAR_GetTransformNode(((CameraControlState *)(g_cameraControl))->chara)->transformLink = nullptr;
    UnitCurrentMatrix();
    CACH_MATRIX(preTranslate)(((CameraControlState *)(g_cameraControl))->gripOffset[1].x, ((CameraControlState *)(g_cameraControl))->gripOffset[1].y, ((CameraControlState *)(g_cameraControl))->gripOffset[1].z);
    CACH_MATRIX(preTranslate)(((CameraControlState *)(g_cameraControl))->gripOffset[0].x, ((CameraControlState *)(g_cameraControl))->gripOffset[0].y, ((CameraControlState *)(g_cameraControl))->gripOffset[0].z);
    CACH_MATRIX(preTranslate)(((CameraControlState *)(g_cameraControl))->gripOffset[2].x, ((CameraControlState *)(g_cameraControl))->gripOffset[2].y, ((CameraControlState *)(g_cameraControl))->gripOffset[2].z);
    CACH_MATRIX(RotateAroundY_Wrapper)(((uint16_t)(((CameraControlState *)(g_cameraControl))->yaw)));
    CACH_MATRIX(SetViewMatrixFromEuler)(((CameraControlState *)(g_cameraControl))->gripRotation.x, ((CameraControlState *)(g_cameraControl))->gripRotation.y, ((CameraControlState *)(g_cameraControl))->gripRotation.z);
    Matrix4x4_Invert(nullptr);
    CACH_MATRIX(preTranslate)(((CameraControlState *)(g_cameraControl))->savedPosition.x, ((CameraControlState *)(g_cameraControl))->savedPosition.y, ((CameraControlState *)(g_cameraControl))->savedPosition.z);
    CACH_MATRIX(SetViewMatrixFromEuler)(((CameraControlState *)(g_cameraControl))->savedRotation.x, ((CameraControlState *)(g_cameraControl))->savedRotation.y, ((CameraControlState *)(g_cameraControl))->savedRotation.z);
    GetMatrix(&((CameraControlState *)(g_cameraControl))->gripTransform);
    CHAR_SetWorldPosition(((CameraControlState *)(g_cameraControl))->chara, &((CameraControlState *)(g_cameraControl))->savedPosition);
    CHAR_SetWorldRotation(((CameraControlState *)(g_cameraControl))->chara, &((CameraControlState *)(g_cameraControl))->savedRotation);
    CACH_MATRIX(Pop)(1);
}
#endif

int32_t AdvanceTargetReach() {
#if SHENMUE_IS_S1
    int32_t finished;
    Vector3 handA;
    Vector3 handB;
    Vector3 eye;
    Vector3 target;
    float blend;
    float opacity;
    int32_t fieldOfView;
    finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    EvaluateCachCurve(g_quadraticCurveRemaining, &handA, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &handB, &g_cachCurveAnchorB);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(g_quadraticCurveRemaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    BlendEulerAngles(&(g_cachArmRotationA), &((CameraControlState *)(g_cameraControl))->armJointRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), (Vector3i *)&(*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[0], blend);
    opacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    if (opacity > ((CameraControlState *)(g_cameraControl))->savedPlayerOpacity)
        opacity = ((CameraControlState *)(g_cameraControl))->savedPlayerOpacity;
    opacity += blend * (0.0f - opacity);
    fieldOfView = CAME_GetFieldOfView();
    fieldOfView += (float)CACH_GetSignedAngleDifference(0x2aaa, fieldOfView) * blend;
#else
    float blend;
    float opacity;
    float faded;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    const float remaining = g_quadraticCurveRemaining;
    Vector3 handA;
    Vector3 handB;
    Vector3 eye;
    Vector3 target;
    EvaluateCachCurve(remaining, &handA, &g_cachCurveAnchorA);
    EvaluateCachCurve(remaining, &handB, &g_cachCurveAnchorB);
    EvaluateCachCurve(remaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(remaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (remaining + 1.0f);
    BlendEulerAngles(&(g_cachArmRotationA), &(((CameraControlState *)(g_cameraControl))->armJointRotationLeft), blend);
    BlendEulerAngles(&(g_cachArmRotationB), &(((CameraControlState *)(g_cameraControl))->armJointRotationRight), blend);
    opacity = ((CameraControlState *)(g_cameraControl))->savedPlayerOpacity < ((Character *)(g_cacheTemporaryCharacter))->renderOpacity ? ((CameraControlState *)(g_cameraControl))->savedPlayerOpacity : ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    faded = SHEN_FMA(blend, -opacity, opacity);
#endif

    Matrix4x4_Push(nullptr);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    ApplyFingerPositionToEntity(((Character *)(g_cameraTargetEntity)), CACH_HAND(((HandModelWork *)(g_cameraAnchorA))), &handA);
    Matrix4x4_ApplyViewTransformAndInverse(((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &((CameraControlState *)(g_cameraControl))->handBaseRotationLeft);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    ApplyFingerPositionToEntity(((Character *)(g_shenmueCamera0)), CACH_HAND(((HandModelWork *)(g_cameraAnchorB))), &handB);

#if SHENMUE_IS_S1
    Matrix4x4_ApplyViewTransformAndInverse(((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), (Vector3i *)&(*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationRight)[0]);
    CACH_MATRIX(Pop)(1);
    CACH_SetSwayPositions(&eye, &target);
    ((Character *)(g_cacheTemporaryCharacter))->renderOpacity = opacity;
    CAME_SetFieldOfView(fieldOfView);
#else
    Matrix4x4_ApplyViewTransformAndInverse(((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &((CameraControlState *)(g_cameraControl))->handBaseRotationRight);
    CACH_MATRIX(Pop)(1);
    g_cachSwayEye = eye;
    g_cachSwayTarget = target;
    ((Character *)(g_cacheTemporaryCharacter))->renderOpacity = faded;
#endif

    return finished;
}

int32_t UpdateAccelerationCurve() {
#if SHENMUE_IS_S1
    Vector3 point;
    int32_t result;
    switch (((const CameraControlState *)(g_cameraControl))->inputMode) {
    case 6:
    case 7:
        HandFingerMidpoint(CACH_HAND(((HandModelWork *)(g_cameraAnchorB))), &point);
        CACH_SetSwayPositions(&((const CameraControlState *)(g_cameraControl))->viewEye, &point);
        break;
    }
    if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorB)))) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
#else
    int16_t anchorMode;
    const CameraControlState *const control = ((const CameraControlState *)(g_cameraControl));
    HandModelWork *const hand = ((HandModelWork *)(g_cameraAnchorB));
    anchorMode = SHENMUE_IS_DEMO ? 5 : 6;
    if (control->inputMode == anchorMode || control->inputMode == anchorMode + 1) {
        Vector3 point;
        HandFingerMidpoint(CACH_HAND(hand), &point);
        g_cachSwayEye = control->viewEye;
        g_cachSwayTarget = point;
    }
    return HND_IsPlaybackComplete(hand) != 0;
#endif
}

#if SHENMUE_IS_S1

void InitializeTargetTransitionSpeed(CameraControlState *control) {
    switch (control->inputMode) {
    case 2:
    case 3:
        control->speedCurrent = 20.0f;
        break;
    case 4:
        control->speedCurrent = 70.0f;
        break;
    case 5:
    case 8:
    case 9:
        control->speedCurrent = 50.0f;
        break;
    case 6:
    case 7:
        control->speedCurrent = 60.0f;
        break;
    default:
        control->speedCurrent = 40.0f;
        break;
    }
    control->speedVelocity = 0.0f;
}

void CalculateMatrixEulerAngles() {
    Vector3 position;
    Vector3i euler;
    const Vector3i *angles;
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_preTranslate(((CameraControlState *)(g_cameraControl))->gripMotionOffset.x, ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y,
        ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z);
    Matrix4x4_preTranslate(((CameraControlState *)(g_cameraControl))->gripPosition.x, ((CameraControlState *)(g_cameraControl))->gripPosition.y,
        ((CameraControlState *)(g_cameraControl))->gripPosition.z);
    Matrix4x4_preTranslate(((CameraControlState *)(g_cameraControl))->gripSwayOffset.x, ((CameraControlState *)(g_cameraControl))->gripSwayOffset.y,
        ((CameraControlState *)(g_cameraControl))->gripSwayOffset.z);
    Matrix4x4_RotateAroundY_Wrapper(((CameraControlState *)(g_cameraControl))->yaw);
    angles = &((CameraControlState *)(g_cameraControl))->gripRotation;
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
    Matrix4x4_Multiply(&((CameraControlState *)(g_cameraControl))->gripTransform);
    GetTranslation(&position);
    CACH_ExtractEulerAngles(&euler);
    CHAR_SetWorldPosition(((CameraControlState *)(g_cameraControl))->chara, &position);
    CHAR_SetWorldRotation(((CameraControlState *)(g_cameraControl))->chara, &euler);
    Matrix4x4_Pop(1);
}

void TransformMatrixCoordinatesAndCalculateEulerAngles() {
    const Vector3i *anglesA;
    const Vector3i *anglesB;
    Matrix4x4_Push(nullptr);
    CHAR_SetLocalRotation(((Character *)(g_cameraTargetEntity)), &((CameraControlState *)(g_cameraControl))->armHoldRotation[0]);
    anglesA = &((CameraControlState *)(g_cameraControl))->handHoldRotation[0];
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), anglesA->x, anglesA->y, anglesA->z);
    HND_CaptureRootTransform(((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)));
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    Matrix4x4_ApplyViewTransformAndInverse(((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), nullptr);
    CHAR_SetLocalRotation(((Character *)(g_shenmueCamera0)), &((CameraControlState *)(g_cameraControl))->armHoldRotation[1]);
    anglesB = &((CameraControlState *)(g_cameraControl))->handHoldRotation[1];
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), anglesB->x, anglesB->y, anglesB->z);
    HND_CaptureRootTransform(((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)));
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    Matrix4x4_ApplyViewTransformAndInverse(((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), nullptr);
    Matrix4x4_Pop(1);
}

void ApplyPosAndEulerAnglesForNodes() {
    CHAR_GetTransformNode(((CameraControlState *)(g_cameraControl))->chara)->child = ((CameraControlState *)(g_cameraControl))->savedLink;
    CHAR_SetWorldPosition(((CameraControlState *)(g_cameraControl))->chara, &((CameraControlState *)(g_cameraControl))->savedPosition);
    CHAR_SetWorldRotation(((CameraControlState *)(g_cameraControl))->chara, &((CameraControlState *)(g_cameraControl))->savedRotation);
}
#endif

void ResetCurve() {
#if SHENMUE_IS_S1
    float half;
    float shallow;
    float deep;
    Vector3 sampleTimes;
    Vector3 *times;
    CachQuadraticCurve *anchor;
    CachQuadraticCurve *start;
    Vector3 *velocity;
    Vector3 *startVelocity;
    g_quadraticCurveRemaining = 60.0f;
    g_quadraticCurveProgress = 0.0f;
    times = &sampleTimes;
    times->x = 0.0f;
    times->z = g_quadraticCurveRemaining;
    anchor = &g_cachCurveAnchorA;
    anchor->acceleration = ((CameraControlState *)(g_cameraControl))->destination;
    velocity = &anchor->velocity;
    anchor->position = ((CameraControlState *)(g_cameraControl))->gripPosition;
    start = &g_cachCurveStart;
    start->acceleration = ((CameraControlState *)(g_cameraControl))->eye;
    CACH_GetSwayPositions(&start->position, nullptr);
    startVelocity = &start->velocity;
    half = 0.5f;
    shallow = 0.299999983f;
    deep = 0.7f;
    if (g_cachModeFlags & 0x10U) {
        velocity->x = SHEN_FMA(deep, ((CameraControlState *)(g_cameraControl))->destination.x - ((CameraControlState *)(g_cameraControl))->handBase.x, ((CameraControlState *)(g_cameraControl))->handBase.x);
        velocity->y = ((CameraControlState *)(g_cameraControl))->handBase.y + 0.12f;
        velocity->z = SHEN_FMA(deep, ((CameraControlState *)(g_cameraControl))->destination.z - ((CameraControlState *)(g_cameraControl))->handBase.z, ((CameraControlState *)(g_cameraControl))->handBase.z);
        startVelocity->x = SHEN_FMA(shallow, start->position.x - start->acceleration.x, start->acceleration.x);
        startVelocity->y = SHEN_FMA(deep, start->position.y - start->acceleration.y, start->acceleration.y);
        startVelocity->z = SHEN_FMA(shallow, start->position.z - start->acceleration.z, start->acceleration.z);
        times->y = g_quadraticCurveRemaining * 0.54999996f;
    } else {
        velocity->x = SHEN_FMA(shallow, ((CameraControlState *)(g_cameraControl))->destination.x - ((CameraControlState *)(g_cameraControl))->handBase.x, ((CameraControlState *)(g_cameraControl))->handBase.x);
        velocity->y = SHEN_FMA(half, ((CameraControlState *)(g_cameraControl))->destination.y - ((CameraControlState *)(g_cameraControl))->handBase.y, ((CameraControlState *)(g_cameraControl))->handBase.y);
        velocity->z = SHEN_FMA(shallow, ((CameraControlState *)(g_cameraControl))->destination.z - ((CameraControlState *)(g_cameraControl))->handBase.z, ((CameraControlState *)(g_cameraControl))->handBase.z);
        startVelocity->x = SHEN_FMA(deep, start->position.x - start->acceleration.x, start->acceleration.x);
        startVelocity->y = SHEN_FMA(half, start->position.y - start->acceleration.y, start->acceleration.y);
        startVelocity->z = SHEN_FMA(deep, start->position.z - start->acceleration.z, start->acceleration.z);
        times->y = g_quadraticCurveRemaining * 0.65f;
    }
    FitCachQuadraticCurve(times, &g_cachCurveStart);
    times->y = g_quadraticCurveRemaining * half;
    FitCachQuadraticCurve(times, anchor);
    CHAR_GetLocalRotation(((Character *)(g_cameraTargetEntity)), &((CameraControlState *)(g_cameraControl))->armHoldRotation[0]);
    CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), &((CameraControlState *)(g_cameraControl))->handHoldRotation[0]);
    CHAR_GetLocalRotation(((Character *)(g_shenmueCamera0)), (Vector3i *)&((CameraControlState *)(g_cameraControl))->armHoldRotation[1].x);
    CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), (Vector3i *)&((CameraControlState *)(g_cameraControl))->handHoldRotation[1].x);
#else
    Vector3 sampleTimes;
    g_quadraticCurveRemaining = 80.0f;
    g_quadraticCurveProgress = 0.0f;
    sampleTimes.x = 0.0f;
    sampleTimes.z = g_quadraticCurveRemaining;
    g_cachCurveAnchorA.acceleration = ((CameraControlState *)(g_cameraControl))->destination;
    g_cachCurveAnchorA.position = ((CameraControlState *)(g_cameraControl))->gripOffset[0];
    g_cachCurveStart.acceleration = ((CameraControlState *)(g_cameraControl))->eye;
    CACH_GetSwayPositions(&g_cachCurveStart.position, nullptr);
    if (g_cachModeFlags & 0x10U) {
        g_cachCurveAnchorA.velocity.x = SHEN_FMA(0.7f, ((CameraControlState *)(g_cameraControl))->destination.x - ((CameraControlState *)(g_cameraControl))->handBase.x, ((CameraControlState *)(g_cameraControl))->handBase.x);
        g_cachCurveAnchorA.velocity.y = ((CameraControlState *)(g_cameraControl))->handBase.y + 0.12f;
        g_cachCurveAnchorA.velocity.z = SHEN_FMA(0.7f, ((CameraControlState *)(g_cameraControl))->destination.z - ((CameraControlState *)(g_cameraControl))->handBase.z, ((CameraControlState *)(g_cameraControl))->handBase.z);
        {
        const Vector3 *const acceleration = &g_cachCurveStart.acceleration;
        const Vector3 *const position = &g_cachCurveStart.position;
        Vector3 *const velocity = &g_cachCurveStart.velocity;
        velocity->x = SHEN_FMA(0.299999983f, position->x - acceleration->x, acceleration->x);
        velocity->y = SHEN_FMA(0.7f, position->y - acceleration->y, acceleration->y);
        velocity->z = SHEN_FMA(0.299999983f, position->z - acceleration->z, acceleration->z);
        }
        sampleTimes.y = g_quadraticCurveRemaining * 0.54999996f;
    } else {
        g_cachCurveAnchorA.velocity.x = SHEN_FMA(0.299999983f, ((CameraControlState *)(g_cameraControl))->destination.x - ((CameraControlState *)(g_cameraControl))->handBase.x, ((CameraControlState *)(g_cameraControl))->handBase.x);
        g_cachCurveAnchorA.velocity.y = SHEN_FMA(0.5f, ((CameraControlState *)(g_cameraControl))->destination.y - ((CameraControlState *)(g_cameraControl))->handBase.y, ((CameraControlState *)(g_cameraControl))->handBase.y);
        g_cachCurveAnchorA.velocity.z = SHEN_FMA(0.299999983f, ((CameraControlState *)(g_cameraControl))->destination.z - ((CameraControlState *)(g_cameraControl))->handBase.z, ((CameraControlState *)(g_cameraControl))->handBase.z);
        {
        const Vector3 *const acceleration = &g_cachCurveStart.acceleration;
        const Vector3 *const position = &g_cachCurveStart.position;
        Vector3 *const velocity = &g_cachCurveStart.velocity;
        velocity->x = SHEN_FMA(0.7f, position->x - acceleration->x, acceleration->x);
        velocity->y = SHEN_FMA(0.5f, position->y - acceleration->y, acceleration->y);
        velocity->z = SHEN_FMA(0.7f, position->z - acceleration->z, acceleration->z);
        }
        sampleTimes.y = g_quadraticCurveRemaining * 0.65f;
    }
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveStart);
    sampleTimes.y = g_quadraticCurveRemaining * 0.5f;
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorA);
#endif

    CalculateMatrixEulerAngles();
    TransformMatrixCoordinatesAndCalculateEulerAngles();
}

int32_t UpdateCurveAndApply() {
#if SHENMUE_IS_S1
    int32_t finished;
    Vector3 eye;
    Vector3 point;
    Vector3i gripTarget;
    Vector3i armTargetA;
    Vector3i armTargetB;
    float frames;
    float blend;
    float amount;
    float ease;
    int32_t fieldOfView;
    Vector3i *grip;
    Vector3i *armA;
    Vector3i *armB;
    finished = AdvanceQuadraticCurve(3.0f, 0.19999999f);
    EvaluateCachCurve(g_quadraticCurveRemaining, &((CameraControlState *)(g_cameraControl))->gripPosition, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    armA = &armTargetA;
    armB = &armTargetB;
    grip = &gripTarget;
    if (g_quadraticCurveRemaining > 30.0f && (g_cachModeFlags & 0x10U) != 0) {
        memcpy(grip, &((CameraControlState *)(g_cameraControl))->gripRotation, sizeof(Vector3i));
        memcpy(armA, &g_cachArmRotationA, sizeof(Vector3i));
        memcpy(armB, &g_cachArmRotationB, sizeof(Vector3i));
        frames = 0.0f;
    } else {
        ConvertTargetSpeedToEuler(grip);
        memcpy(armA, &((CameraControlState *)(g_cameraControl))->armMidRotationLeft, sizeof(Vector3i));
        memcpy(armB, &(*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armMidRotationRight)[0], sizeof(Vector3i));
        frames = g_quadraticCurveRemaining;
    }
    blend = 1.0f / (frames + 1.0f);
    BlendEulerAngles(&(((CameraControlState *)(g_cameraControl))->gripRotation), grip, blend);
    BlendEulerAngles(&(g_cachArmRotationA), armA, blend);
    BlendEulerAngles(&(g_cachArmRotationB), armB, blend);
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 6:
    case 7:
        HandFingerMidpoint(CACH_HAND(((HandModelWork *)(g_cameraAnchorB))), &point);
        point.x -= ((CameraControlState *)(g_cameraControl))->gripPosition.x;
        point.y -= ((CameraControlState *)(g_cameraControl))->gripPosition.y;
        point.z -= ((CameraControlState *)(g_cameraControl))->gripPosition.z;
        if (2.0f > g_quadraticCurveRemaining) {
            amount = 0.0f;
        } else {
            amount = g_quadraticCurveRemaining / 60.0f;
            if (amount > 1.0f) {
                amount = 1.0f;
            }
        }
        point.x = amount * point.x + ((CameraControlState *)(g_cameraControl))->gripPosition.x;
        point.y = amount * point.y + ((CameraControlState *)(g_cameraControl))->gripPosition.y;
        point.z = amount * point.z + ((CameraControlState *)(g_cameraControl))->gripPosition.z;
        break;
    default:
        point = ((CameraControlState *)(g_cameraControl))->gripPosition;
        break;
    }
    ease = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    fieldOfView = CAME_GetFieldOfView();
    fieldOfView += (float)CACH_GetSignedAngleDifference(((CameraControlState *)(g_cameraControl))->targetFov, fieldOfView) * ease;
    CalculateMatrixEulerAngles();
    TransformMatrixCoordinatesAndCalculateEulerAngles();
    ConfigureTargetModeCamera(&eye, &point, fieldOfView);
    CHAR_GetPosition(((Character *)(g_shenmueCamera0)), &((CameraControlState *)(g_cameraControl))->camera0Position);
    return finished;
#else
    const int32_t finished = AdvanceQuadraticCurve(3.0f, 0.19999999f);
    const float remaining = g_quadraticCurveRemaining;
    CameraControlState *control = ((CameraControlState *)(g_cameraControl));
    Vector3 eye;
    Vector3i gripTarget = SHEN_ZERO;
    Vector3i armTargetA = SHEN_ZERO;
    Vector3i armTargetB = SHEN_ZERO;
    float frames = 0.0f;
    float blend;
    Vector3 target;
    EvaluateCachCurve(remaining, &control->gripOffset[0], &g_cachCurveAnchorA);
    EvaluateCachCurve(remaining, &eye, &g_cachCurveStart);
    if (remaining <= (SHENMUE_IS_DEMO ? 40.0f : 30.0f) || (g_cachModeFlags & 0x10U) == 0) {
        ConvertTargetSpeedToEuler(&gripTarget);
        armTargetA = control->armMidRotationLeft;
        armTargetB = control->armMidRotationRight;
        frames = remaining;
    } else {
        gripTarget = control->gripRotation;
        armTargetA = g_cachArmRotationA;
        armTargetB = g_cachArmRotationB;
    }
    blend = 1.0f / (frames + 1.0f);
    BlendEulerAngles(&(control->gripRotation), &gripTarget, blend);
    BlendEulerAngles(&(g_cachArmRotationA), &armTargetA, blend);
    BlendEulerAngles(&(g_cachArmRotationB), &armTargetB, blend);
    target = control->gripOffset[0];
    if (control->inputMode == 5 || control->inputMode == 6) {
        Vector3 fingers;
        const Vector3 *hold = &(control->gripOffset[0]);
        float amount = 0.0f;
        HandFingerMidpoint(CACH_HAND((HandModelWork *)(g_cameraAnchorB)), &fingers);
        if (!(2.0f > remaining)) {
            const float fraction = remaining / (SHENMUE_IS_DEMO ? 80.0f : 60.0f);
            amount = 1.0f < fraction ? 1.0f : fraction;
        }
        target.x = SHEN_FMA(amount, fingers.x - hold->x, hold->x);
        target.y = SHEN_FMA(amount, fingers.y - hold->y, hold->y);
        target.z = SHEN_FMA(amount, fingers.z - hold->z, hold->z);
    }
    CalculateMatrixEulerAngles();
    TransformMatrixCoordinatesAndCalculateEulerAngles();
    ConfigureTargetModeCamera(&eye, &target);
    CHAR_GetPosition(((Character *)(g_shenmueCamera0)), &control->camera0Position);
    return finished;
#endif
}

void BuildTargetTransitionCurveA() {
    float shallow;
    float deep;
    Vector3 sampleTimes;
    Vector3 *times;
    CachQuadraticCurve *anchor;
    CachQuadraticCurve *start;
    Vector3 *velocity;
#if SHENMUE_IS_S1
    g_quadraticCurveRemaining = 60.0f;
#else
    Vector3 *eye;
    g_quadraticCurveRemaining = 80.0f;
#endif
    g_quadraticCurveProgress = 0.0f;
    times = &sampleTimes;
    times->x = 0.0f;
    times->z = g_quadraticCurveRemaining;
#if !SHENMUE_IS_S1
    ((CameraControlState *)(g_cameraControl))->gripOffset[1].y *= 0.5f;
    ((CameraControlState *)(g_cameraControl))->gripOffset[0].y += ((CameraControlState *)(g_cameraControl))->gripOffset[1].y;
#endif
    anchor = &g_cachCurveAnchorA;
    anchor->acceleration = ((CameraControlState *)(g_cameraControl))->handBase;
#if SHENMUE_IS_S1
    velocity = &anchor->velocity;
    anchor->position = ((CameraControlState *)(g_cameraControl))->gripPosition;
#else
    anchor->position = ((CameraControlState *)(g_cameraControl))->gripOffset[0];
#endif
    start = &g_cachCurveStart;
    start->acceleration = ((CameraControlState *)(g_cameraControl))->viewEye;
#if SHENMUE_IS_S1
    CACH_GetSwayPositions(&start->position, nullptr);
#else
    eye = &start->position;
    if (eye)
        *eye = g_cachSwayEye;
    velocity = &anchor->velocity;
#endif
    shallow = 0.299999983f;
    deep = 0.7f;
    if (g_cachModeFlags & 0x10U) {
        velocity->x = SHEN_FMA(deep, ((CameraControlState *)(g_cameraControl))->destination.x - ((CameraControlState *)(g_cameraControl))->handBase.x, ((CameraControlState *)(g_cameraControl))->handBase.x);
        velocity->y = ((CameraControlState *)(g_cameraControl))->handBase.y + 0.12f;
        velocity->z = SHEN_FMA(deep, ((CameraControlState *)(g_cameraControl))->destination.z - ((CameraControlState *)(g_cameraControl))->handBase.z, ((CameraControlState *)(g_cameraControl))->handBase.z);
        {
            const Vector3 *source = &start->acceleration;
            velocity = &start->velocity;
            velocity->x = SHEN_FMA(deep, start->position.x - source->x, source->x);
            velocity->y = SHEN_FMA(shallow, start->position.y - source->y, source->y);
            velocity->z = SHEN_FMA(deep, start->position.z - source->z, source->z);
        }
        times->y = g_quadraticCurveRemaining * 0.45f;
    } else {
        velocity->x = SHEN_FMA(shallow, ((CameraControlState *)(g_cameraControl))->destination.x - ((CameraControlState *)(g_cameraControl))->handBase.x, ((CameraControlState *)(g_cameraControl))->handBase.x);
        velocity->y = SHEN_FMA(deep, ((CameraControlState *)(g_cameraControl))->destination.y - ((CameraControlState *)(g_cameraControl))->handBase.y, ((CameraControlState *)(g_cameraControl))->handBase.y);
        velocity->z = SHEN_FMA(shallow, ((CameraControlState *)(g_cameraControl))->destination.z - ((CameraControlState *)(g_cameraControl))->handBase.z, ((CameraControlState *)(g_cameraControl))->handBase.z);
        {
            const Vector3 *source = &start->acceleration;
            velocity = &start->velocity;
            velocity->x = SHEN_FMA(shallow, start->position.x - source->x, source->x);
            velocity->y = SHEN_FMA(deep, start->position.y - source->y, source->y);
            velocity->z = SHEN_FMA(shallow, start->position.z - source->z, source->z);
        }
        times->y = g_quadraticCurveRemaining * 0.35f;
    }
    FitCachQuadraticCurve(times, start);
    times->y = g_quadraticCurveRemaining * 0.5f;
    FitCachQuadraticCurve(times, anchor);
}

#if SHENMUE_IS_S1
int32_t AdjustCameraPositionAndOrientationBasedOnDistance() {
    int32_t finished;
    Vector3 eye;
    Vector3 point;
    Vector3i gripTarget;
    Vector3i armTargetA;
    Vector3i armTargetB;
    float frames;
    float blend;
    float amount;
    float weight;
    float ease;
    int32_t fieldOfView;
    finished = AdvanceQuadraticCurve(3.0f, 0.149999992f);
    EvaluateCachCurve(g_quadraticCurveRemaining, &((CameraControlState *)(g_cameraControl))->gripPosition, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    memcpy(&gripTarget, &((CameraControlState *)(g_cameraControl))->referenceRotation, sizeof(Vector3i));
    memcpy(&armTargetA, &((CameraControlState *)(g_cameraControl))->armJointRotationLeft, sizeof(Vector3i));
    memcpy(&armTargetB, &(*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armJointRotationRight)[0], sizeof(Vector3i));
    if (g_quadraticCurveRemaining > 30.0f && (g_cachModeFlags & 0x10U) != 0) {
        frames = g_quadraticCurveRemaining - 30.0f;
    } else {
        frames = g_quadraticCurveRemaining;
    }
    blend = 1.0f / (frames + 1.0f);
    BlendEulerAngles(&(((CameraControlState *)(g_cameraControl))->gripRotation), &gripTarget, blend);
    BlendEulerAngles(&(g_cachArmRotationA), &armTargetA, blend);
    BlendEulerAngles(&(g_cachArmRotationB), &armTargetB, blend);
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 6:
    case 7:
        HandFingerMidpoint(CACH_HAND(((HandModelWork *)(g_cameraAnchorB))), &point);
        point.x -= ((CameraControlState *)(g_cameraControl))->gripPosition.x;
        point.y -= ((CameraControlState *)(g_cameraControl))->gripPosition.y;
        point.z -= ((CameraControlState *)(g_cameraControl))->gripPosition.z;
        if (2.0f > g_quadraticCurveRemaining) {
            amount = 0.0f;
        } else {
            amount = g_quadraticCurveRemaining / 60.0f;
            if (amount > 1.0f) {
                amount = 1.0f;
            }
        }
        weight = 1.0f - amount;
        point.x = weight * point.x + ((CameraControlState *)(g_cameraControl))->gripPosition.x;
        point.y = weight * point.y + ((CameraControlState *)(g_cameraControl))->gripPosition.y;
        point.z = weight * point.z + ((CameraControlState *)(g_cameraControl))->gripPosition.z;
        break;
    default:
        point = ((CameraControlState *)(g_cameraControl))->gripPosition;
        break;
    }
    ease = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    ((CameraControlState *)(g_cameraControl))->gripMotionOffset.x -= ((CameraControlState *)(g_cameraControl))->gripMotionOffset.x * ease;
    ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y -= ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y * ease;
    ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z -= ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z * ease;
    ((CameraControlState *)(g_cameraControl))->gripSwayOffset.x -= ((CameraControlState *)(g_cameraControl))->gripSwayOffset.x * ease;
    ((CameraControlState *)(g_cameraControl))->gripSwayOffset.y -= ((CameraControlState *)(g_cameraControl))->gripSwayOffset.y * ease;
    ((CameraControlState *)(g_cameraControl))->gripSwayOffset.z -= ((CameraControlState *)(g_cameraControl))->gripSwayOffset.z * ease;
    fieldOfView = CAME_GetFieldOfView();
    fieldOfView += (float)CACH_GetSignedAngleDifference(0x2aaa, fieldOfView) * ease;
    point.x += 0.7f * ((CameraControlState *)(g_cameraControl))->gripMotionOffset.x;
    point.y += 0.7f * ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y;
    point.z += 0.7f * ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z;
    CalculateMatrixEulerAngles();
    TransformMatrixCoordinatesAndCalculateEulerAngles();
    ConfigureTargetModeCamera(&eye, &point, fieldOfView);
    return finished;
}
#else
int32_t AdjustCameraPositionAndOrientationBasedOnDistance() {
    Vector3 eye;
    Vector3 target;
    Vector3i reference;
    Vector3i firstArm;
    float frames;
    float blend;
    int16_t mode;
    Vector3i secondArm;
    float ease;
    int32_t offset;
    const int32_t finished = AdvanceQuadraticCurve(3.0f, 0.14999999f);
    EvaluateCachCurve(g_quadraticCurveRemaining, &((CameraControlState *)(g_cameraControl))->gripOffset[0], &g_cachCurveAnchorA);

    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    memcpy(&(reference), &(((CameraControlState *)(g_cameraControl))->referenceRotation), sizeof(reference));
    memcpy(&(firstArm), &(((CameraControlState *)(g_cameraControl))->armJointRotationLeft), sizeof(firstArm));
    memcpy(&(secondArm), &(((CameraControlState *)(g_cameraControl))->armJointRotationRight), sizeof(secondArm));
    frames = g_quadraticCurveRemaining > 40.0f && (g_cachModeFlags & 0x10U) ? g_quadraticCurveRemaining + -40.0f : g_quadraticCurveRemaining;
    blend = 1.0f / (frames + 1.0f);
    BlendEulerAngles(&(((CameraControlState *)(g_cameraControl))->gripRotation), &reference, blend);
    BlendEulerAngles(&(g_cachArmRotationA), &firstArm, blend);
    BlendEulerAngles(&(g_cachArmRotationB), &secondArm, blend);
    mode = ((CameraControlState *)(g_cameraControl))->inputMode;

    if (mode == 5 || mode == 6) {
        float amount;
        float weight;
        GetTargetFingerMidpoint(((HandModelWork *)(g_cameraAnchorB)), &target);
        target.x -= ((CameraControlState *)(g_cameraControl))->gripOffset[0].x;
        target.y -= ((CameraControlState *)(g_cameraControl))->gripOffset[0].y;
        target.z -= ((CameraControlState *)(g_cameraControl))->gripOffset[0].z;
        amount = 0.0f;
        if (!(2.0f > g_quadraticCurveRemaining)) {
            amount = g_quadraticCurveRemaining / 80.0f;
            if (amount > 1.0f)
                amount = 1.0f;
        }
        weight = 1.0f - amount;
        target.x = SHEN_FMA(weight, target.x, ((CameraControlState *)(g_cameraControl))->gripOffset[0].x);
        target.y = SHEN_FMA(weight, target.y, ((CameraControlState *)(g_cameraControl))->gripOffset[0].y);
        target.z = SHEN_FMA(weight, target.z, ((CameraControlState *)(g_cameraControl))->gripOffset[0].z);
    } else {
        target = ((CameraControlState *)(g_cameraControl))->gripOffset[0];
    }
    ease = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    for (offset = 1; offset < 3; ++offset) {
        int32_t axis;
        for (axis = 0; axis < 3; ++axis) {
            float *value = &((&((CameraControlState *)(g_cameraControl))->gripOffset[offset].x)[axis]);
            (*value) = SHEN_FMA(ease, -(*value) + 0.0f, (*value));
        }
    }
    { int32_t axis = 0;
for (; axis < 2; ++axis) {
        float *value = &((&((CameraControlState *)(g_cameraControl))->analogDelta.x)[axis]);
        (*value) = SHEN_FMA(ease, -(*value) + 0.0f, (*value));
    }
}
    CalculateMatrixEulerAngles();
    TransformMatrixCoordinatesAndCalculateEulerAngles();
    ConfigureTargetModeCamera(&eye, &target);
    return finished;
}
#endif

void BuildTargetTransitionCurveB() {
#if !(SHENMUE_IS_S1)
    float duration;
    float side;
#endif

    float lateral;
    float pull;
    float depth;
    float minimum;
    float height;
    Vector3 sampleTimes;

#if SHENMUE_IS_S1
    Vector3 *times;
    Vector3 *position;
    float *middle;
    CachQuadraticCurve *start;
    CachQuadraticCurve *anchor;
    CachQuadraticCurve *end;
    int32_t flags;
    g_quadraticCurveRemaining = 40.0f;
    times = &sampleTimes;
    times->x = 0.0f;
    times->z = g_quadraticCurveRemaining;
    start = &g_cachCurveStart;
    end = &g_cachCurveEnd;
    position = &start->position;
    CACH_GetSwayPositions(position, &end->position);
    if (!((CachContextState *)(g_camera))->state) {
        CACH_UpdateSavedSearchView(&((CameraControlState *)(g_cameraControl))->savedEye, &((CameraControlState *)(g_cameraControl))->savedTarget);
    } else {
        ((CameraControlState *)(g_cameraControl))->savedEye = ((CachContextState *)(g_camera))->lastCurvePosition;
        ((CameraControlState *)(g_cameraControl))->savedTarget = ((CachContextState *)(g_camera))->lastAcceleratedTarget;
        ((CameraControlState *)(g_cameraControl))->previousFov = ((CachContextState *)(g_camera))->examineFov;
        ((CachContextState *)(g_camera))->analogDelta.x = ((CachContextState *)(g_camera))->analogDelta.y = ((CachContextState *)(g_camera))->analogDelta.z = 0.0f;
    }
    flags = g_cachModeFlags;
    if (flags & 0x1000) {
        lateral = -0.049999998f;
    } else {
        lateral = 0.049999998f;
    }
    minimum = ((CameraControlState *)(g_cameraControl))->savedEye.y;
    if (minimum > position->y) {
        minimum = position->y;
    }
    pull = 0.299999983f;
    height = minimum - pull;
    depth = pull;
    if (flags & 2) {
        height += 0.099999995f;
        depth = 0.19999999f;
    }
    middle = &times->y;
    *middle = g_quadraticCurveRemaining * 0.65f;
    start->acceleration = ((CameraControlState *)(g_cameraControl))->savedEye;
    SetCachCurveMiddlePoint(0.299999983f, start);
    FitCachQuadraticCurve(times, start);
    end->acceleration = ((CameraControlState *)(g_cameraControl))->savedTarget;
    SetCachCurveMiddlePoint(0.299999983f, end);
    FitCachQuadraticCurve(times, end);
    *middle = g_quadraticCurveRemaining * 0.5f;
    anchor = &g_cachCurveAnchorA;
    CACH_ApplyTargetViewOffset(&anchor->acceleration, &((CameraControlState *)(g_cameraControl))->savedEye, lateral, height - ((CameraControlState *)(g_cameraControl))->savedEye.y, depth);
    anchor->position = ((CameraControlState *)(g_cameraControl))->gripPosition;
    SetCachCurveMiddlePoint(0.4f, anchor);
    FitCachQuadraticCurve(times, anchor);
#else
    Vector3 *eye;
    CameraControlState *control = ((CameraControlState *)(g_cameraControl));
    CachContextState *camera = ((CachContextState *)(g_camera));
    control->gripOffset[1].y *= 0.5f;
    control->gripOffset[0].y += control->gripOffset[1].y;
    duration = SHENMUE_IS_DEMO ? 50.0f : 40.0f;
    g_quadraticCurveRemaining = duration;
    g_quadraticCurveProgress = 0.0f;
    g_cachCurveStart.position = g_cachSwayEye;
    g_cachCurveEnd.position = g_cachSwayTarget;
    if (!camera->state) {
        CACH_UpdateSavedSearchView(&control->savedEye, &control->savedTarget);
    } else {
        control->savedEye = camera->lastCurvePosition;
        control->savedTarget = camera->lastAcceleratedTarget;
        memset(&(camera->analogDelta), 0, sizeof(camera->analogDelta));
    }
    side = SHENMUE_IS_DEMO ? 0.099999994f : 0.049999997f;
    lateral = (g_cachModeFlags & 0x1000U) ? -side : side;
    pull = 0.299999983f;
    depth = pull;
    minimum = g_cachCurveStart.position.y < control->savedEye.y ? g_cachCurveStart.position.y : control->savedEye.y;
    height = minimum - pull;
    if (g_cachModeFlags & 2U) {
        depth = 0.19999999f;
        height += 0.099999994f;
    }
    sampleTimes.x = 0.0f;
    sampleTimes.y = duration * 0.65f;
    sampleTimes.z = duration;
    g_cachCurveStart.acceleration = control->savedEye;
    SetCachCurveMiddlePoint(pull, &g_cachCurveStart);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveStart);
    g_cachCurveEnd.acceleration = control->savedTarget;
    SetCachCurveMiddlePoint(pull, &g_cachCurveEnd);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveEnd);
    eye = &(control->savedEye);
    g_cachCurveAnchorA.acceleration.x = SHEN_FMA(lateral, control->yawCosine, eye->x) - depth * control->yawSine;
    g_cachCurveAnchorA.acceleration.y = height;
    g_cachCurveAnchorA.acceleration.z = SHEN_FMA(depth, control->yawCosine, SHEN_FMA(lateral, control->yawSine, eye->z));
    g_cachCurveAnchorA.position = control->gripOffset[0];
    SetCachCurveMiddlePoint(0.4f, &g_cachCurveAnchorA);
    sampleTimes.y = duration * 0.5f;
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorA);
#endif
}

#if SHENMUE_IS_S1
int32_t AdvanceCameraRailCurveForFieldOfView() {
    int32_t finished;
    Vector3i rotation;
    Vector3 eye;
    Vector3 target;
    float blend;
    float opacity;
    int32_t fieldOfView;
    finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    EvaluateCachCurve(g_quadraticCurveRemaining, &((CameraControlState *)(g_cameraControl))->gripPosition, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(g_quadraticCurveRemaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    ConvertTargetSpeedToEuler(&rotation);
    BlendEulerAngles(&(((CameraControlState *)(g_cameraControl))->gripRotation), &rotation, blend);
    BlendEulerAngles(&(g_cachArmRotationA), &((CameraControlState *)(g_cameraControl))->armEndRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), (Vector3i *)&(*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armEndRotationRight)[0], blend);
    ((CameraControlState *)(g_cameraControl))->gripMotionOffset.x -= ((CameraControlState *)(g_cameraControl))->gripMotionOffset.x * blend;
    ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y -= ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y * blend;
    ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z -= ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z * blend;
    ((CameraControlState *)(g_cameraControl))->gripSwayOffset.x -= ((CameraControlState *)(g_cameraControl))->gripSwayOffset.x * blend;
    ((CameraControlState *)(g_cameraControl))->gripSwayOffset.y -= ((CameraControlState *)(g_cameraControl))->gripSwayOffset.y * blend;
    ((CameraControlState *)(g_cameraControl))->gripSwayOffset.z -= ((CameraControlState *)(g_cameraControl))->gripSwayOffset.z * blend;
    opacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    opacity += (((CameraControlState *)(g_cameraControl))->savedPlayerOpacity - opacity) * blend;
    fieldOfView = CAME_GetFieldOfView();
    fieldOfView += (float)CACH_GetSignedAngleDifference(0x2aaa, fieldOfView) * blend;
    CalculateMatrixEulerAngles();
    TransformMatrixCoordinatesAndCalculateEulerAngles();
    CACH_SetSwayPositions(&eye, &target);
    ((Character *)(g_cacheTemporaryCharacter))->renderOpacity = opacity;
    CAME_SetFieldOfView(fieldOfView);
    return finished;
}
#else
int32_t AdvanceCameraRailCurveForFieldOfView() {
    Vector3 eye;
    Vector3 target;
    float blend;
    Vector3i rotation;
    int32_t offset;
    float opacity;
    float updatedOpacity;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    EvaluateCachCurve(g_quadraticCurveRemaining, &((CameraControlState *)(g_cameraControl))->gripOffset[0], &g_cachCurveAnchorA);

    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(g_quadraticCurveRemaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);

    ConvertTargetSpeedToEuler(&rotation);
    BlendEulerAngles(&(((CameraControlState *)(g_cameraControl))->gripRotation), &rotation, blend);
    BlendEulerAngles(&(g_cachArmRotationA), &((CameraControlState *)(g_cameraControl))->armEndRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), &((CameraControlState *)(g_cameraControl))->armEndRotationRight, blend);
    for (offset = 1; offset < 3; ++offset) {
        int32_t axis;
        for (axis = 0; axis < 3; ++axis) {
            float *value = &((&((CameraControlState *)(g_cameraControl))->gripOffset[offset].x)[axis]);
            (*value) = SHEN_FMA(blend, -(*value) + 0.0f, (*value));
        }
    }
    opacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    updatedOpacity = SHEN_FMA(blend, ((CameraControlState *)(g_cameraControl))->savedPlayerOpacity - opacity, opacity);
    CalculateMatrixEulerAngles();
    TransformMatrixCoordinatesAndCalculateEulerAngles();
    g_cachSwayEye = eye;
    g_cachSwayTarget = target;
    ((Character *)(g_cacheTemporaryCharacter))->renderOpacity = updatedOpacity;
    return finished;
}
#endif

void BuildTargetReleaseCurves() {
#if SHENMUE_IS_S1
    float spread;
    float forward;
    float reachScale;
    float drop;
    float reach;
    float side;
    Vector3 sampleTimes;
    Vector3 *times;
    CachQuadraticCurve *start;
    CachQuadraticCurve *end;
    float *middle;
    float *last;
    Vector3 *origin;
    g_quadraticCurveRemaining = 40.0f;
    g_quadraticCurveProgress = 0.0f;
    times = &sampleTimes;
    last = &times->z;
    middle = &times->y;
    times->x = 0.0f;
    *last = g_quadraticCurveRemaining;
    *middle = g_quadraticCurveRemaining * 0.65f;
    start = &g_cachCurveStart;
    end = &g_cachCurveEnd;
    CACH_GetSwayPositions(&start->position, &end->position);
    if (!((CachContextState *)(g_camera))->state) {
        CACH_UpdateSavedSearchView(&((CameraControlState *)(g_cameraControl))->savedEye, &((CameraControlState *)(g_cameraControl))->savedTarget);
    } else {
        ((CameraControlState *)(g_cameraControl))->savedEye = ((CachContextState *)(g_camera))->lastCurvePosition;
        ((CameraControlState *)(g_cameraControl))->savedTarget = ((CachContextState *)(g_camera))->lastAcceleratedTarget;
        ((CameraControlState *)(g_cameraControl))->previousFov = ((CachContextState *)(g_camera))->examineFov;
        ((CachContextState *)(g_camera))->analogDelta.x = ((CachContextState *)(g_camera))->analogDelta.y = ((CachContextState *)(g_camera))->analogDelta.z = 0.0f;
    }
    reachScale = 0.19999999f;
    forward = reachScale;
    drop = ((CameraControlState *)(g_cameraControl))->savedEye.y;
    if (drop > (origin = &start->position)->y) {
        drop = origin->y;
    }
    spread = 0.19999999f;
    drop -= 0.35f;
    if (g_cachModeFlags & 2U) {
        spread = 0.24999999f;
        drop += 0.099999995f;
        forward = -0.050000012f;
    }
    start->acceleration = ((CameraControlState *)(g_cameraControl))->savedEye;
    SetCachCurveMiddlePoint(0.7f, start);
    FitCachQuadraticCurve(times, start);
    end->acceleration = ((CameraControlState *)(g_cameraControl))->savedTarget;
    SetCachCurveMiddlePoint(0.7f, end);
    FitCachQuadraticCurve(times, end);
    CACH_ApplyTargetViewOffset(&g_cachCurveAnchorA.acceleration, &((CameraControlState *)(g_cameraControl))->savedEye, -spread, drop - ((CameraControlState *)(g_cameraControl))->savedEye.y, forward);
    HandFingerMidpoint(CACH_HAND((HandModelWork *)(g_cameraAnchorA)), &g_cachCurveAnchorA.position);
    SetCachCurveMiddlePoint(0.7f, &g_cachCurveAnchorA);
    CACH_ApplyTargetViewOffset(&g_cachCurveAnchorB.acceleration, &((CameraControlState *)(g_cameraControl))->savedEye, spread, drop - ((CameraControlState *)(g_cameraControl))->savedEye.y, forward);
    HandFingerMidpoint(CACH_HAND((HandModelWork *)(g_cameraAnchorB)), &g_cachCurveAnchorB.position);
    SetCachCurveMiddlePoint(0.7f, &g_cachCurveAnchorB);
    switch (((CameraControlState *)(g_cameraControl))->inputMode) {
    case 2:
    case 3:
    case 4:
    case 7:
        g_cachCurveAnchorA.velocity.y = (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointLeft)[1] + 0.09f;
        g_cachCurveAnchorB.velocity.y = (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointRight)[1] + 0.09f;
        break;
    default:
        reach = SHEN_SQRT(SHEN_FMA(g_cachCurveAnchorA.acceleration.x - g_cachCurveAnchorA.position.x, g_cachCurveAnchorA.acceleration.x - g_cachCurveAnchorA.position.x, (g_cachCurveAnchorA.acceleration.z - g_cachCurveAnchorA.position.z) * (g_cachCurveAnchorA.acceleration.z - g_cachCurveAnchorA.position.z)));
        if (((CameraControlState *)(g_cameraControl))->inputMode == 1) {
            side = 0.0f;
            reach *= 0.5f;
        } else if (((CameraControlState *)(g_cameraControl))->inputMode >= 8) {
            side = 0.02f;
            reach *= 0.4f;
        } else {
            side = 0.08f;
            reach *= reachScale;
        }
        CACH_ApplyTargetViewOffset(&g_cachCurveAnchorA.velocity, &((CameraControlState *)(g_cameraControl))->handPointLeft, -side, g_cachCurveAnchorA.velocity.y - (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointLeft)[1], reach);
        CACH_ApplyTargetViewOffset(&g_cachCurveAnchorB.velocity, &((CameraControlState *)(g_cameraControl))->handPointRight, side, g_cachCurveAnchorB.velocity.y - (*(float (*)[3])&((CameraControlState *)(g_cameraControl))->handPointRight)[1], reach);
        if (g_cachModeFlags & 0x10U) {
            g_cachCurveAnchorA.velocity.y = g_cachCurveAnchorA.position.y;
            g_cachCurveAnchorB.velocity.y = g_cachCurveAnchorB.position.y;
        }
        break;
    }
    if (((CameraControlState *)(g_cameraControl))->inputMode >= 8) {
        *middle = *last * (RandomFloat() > 0.5f ? 0.42999998f : 0.57f);
    } else {
        *middle = *last / 2.0f;
    }
    FitCachQuadraticCurve(times, &g_cachCurveAnchorA);
    *middle = *last - *middle;
    FitCachQuadraticCurve(times, &g_cachCurveAnchorB);
#else
    uint32_t flags;
    float spread;
    float forward;
    float lowest;
    float drop;
    float sine;
    float cosine;
    Vector3 *eye;
    float rise;
    int16_t mode;
    float lead;
    CameraControlState *control = ((CameraControlState *)(g_cameraControl));
    CachContextState *camera = ((CachContextState *)(g_camera));
    const float duration = 50.0f;
    Vector3 sampleTimes;
    sampleTimes.x = 0.0f;
    sampleTimes.y = duration * 0.65f;
    sampleTimes.z = duration;
    g_cachCurveStart.position = g_cachSwayEye;
    g_cachCurveEnd.position = g_cachSwayTarget;
    flags = g_cachModeFlags;
    g_quadraticCurveRemaining = duration;
    g_quadraticCurveProgress = 0.0f;
    if (camera->state == 0) {
        CACH_UpdateSavedSearchView(&control->savedEye, &control->savedTarget);
    } else {
        control->savedEye = camera->lastCurvePosition;
        control->savedTarget = camera->lastAcceleratedTarget;
        memset(&camera->analogDelta, 0, sizeof(camera->analogDelta));
    }
    spread = 0.19999999f;
    forward = 0.19999999f;
    lowest = g_cachCurveStart.position.y < control->savedEye.y ? g_cachCurveStart.position.y : control->savedEye.y;
    drop = lowest - 0.35f;
    if ((flags & 2U) != 0) {
        spread = 0.24999999f;
        forward = -0.050000012f;
        drop += 0.099999994f;
    }
#define toward(from, to) SHEN_FMA(0.69999999f, (to) - (from), (from))
    g_cachCurveStart.acceleration = control->savedEye;
    g_cachCurveStart.velocity.x = toward(g_cachCurveStart.acceleration.x, g_cachCurveStart.position.x);
    g_cachCurveStart.velocity.y = toward(g_cachCurveStart.acceleration.y, g_cachCurveStart.position.y);
    g_cachCurveStart.velocity.z = toward(g_cachCurveStart.acceleration.z, g_cachCurveStart.position.z);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveStart);
    g_cachCurveEnd.acceleration = control->savedTarget;
    g_cachCurveEnd.velocity.x = toward(g_cachCurveEnd.acceleration.x, g_cachCurveEnd.position.x);
    g_cachCurveEnd.velocity.y = toward(g_cachCurveEnd.acceleration.y, g_cachCurveEnd.position.y);
    g_cachCurveEnd.velocity.z = toward(g_cachCurveEnd.acceleration.z, g_cachCurveEnd.position.z);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveEnd);
    sine = control->yawSine;
    cosine = control->yawCosine;
    eye = &(control->savedEye);
    rise = drop - eye->y;
    g_cachCurveAnchorA.acceleration.x = (eye->x - spread * cosine) - forward * sine;
    g_cachCurveAnchorA.acceleration.y = rise + eye->y;
    g_cachCurveAnchorA.acceleration.z = SHEN_FMA(forward, cosine, eye->z - spread * sine);
    HandFingerMidpoint(CACH_HAND((HandModelWork *)(g_cameraAnchorA)), &g_cachCurveAnchorA.position);
    g_cachCurveAnchorA.velocity.x = toward(g_cachCurveAnchorA.acceleration.x, g_cachCurveAnchorA.position.x);
    g_cachCurveAnchorA.velocity.y = toward(g_cachCurveAnchorA.acceleration.y, g_cachCurveAnchorA.position.y);
    g_cachCurveAnchorA.velocity.z = toward(g_cachCurveAnchorA.acceleration.z, g_cachCurveAnchorA.position.z);
    g_cachCurveAnchorB.acceleration.x = SHEN_FMA(spread, cosine, eye->x) - forward * sine;
    g_cachCurveAnchorB.acceleration.y = rise + eye->y;
    g_cachCurveAnchorB.acceleration.z = SHEN_FMA(forward, cosine, SHEN_FMA(spread, sine, eye->z));
    HandFingerMidpoint(CACH_HAND((HandModelWork *)(g_cameraAnchorB)), &g_cachCurveAnchorB.position);
    g_cachCurveAnchorB.velocity.x = toward(g_cachCurveAnchorB.acceleration.x, g_cachCurveAnchorB.position.x);
    g_cachCurveAnchorB.velocity.y = toward(g_cachCurveAnchorB.acceleration.y, g_cachCurveAnchorB.position.y);
    g_cachCurveAnchorB.velocity.z = toward(g_cachCurveAnchorB.acceleration.z, g_cachCurveAnchorB.position.z);
    mode = control->inputMode;
    if (mode == 2 || mode == 3 || mode == 6) {
        g_cachCurveAnchorA.velocity.y = (*(float (*)[3])&control->handPointLeft)[1] + 0.09f;
        g_cachCurveAnchorB.velocity.y = (*(float (*)[3])&control->handPointRight)[1] + 0.09f;
    } else {
        float out;
        Vector3 *pointA;
        Vector3 *pointB;
        const float dz = g_cachCurveAnchorA.acceleration.z - g_cachCurveAnchorA.position.z;
        const float dx = g_cachCurveAnchorA.acceleration.x - g_cachCurveAnchorA.position.x;
        const float reach = SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
        float side = 0.0f;
        float bow;
        if (mode == 1) {
            bow = reach * 0.5f;
        } else if (mode >= 7) {
            side = 0.02f;
            bow = reach * 0.4f;
        } else {
            side = 0.08f;
            bow = reach * 0.2f;
        }
        out = ((float)(bow));
        pointA = &(control->handPointLeft);
        pointB = &(control->handPointRight);
        g_cachCurveAnchorA.velocity.x = (pointA->x - side * cosine) - out * sine;
        g_cachCurveAnchorA.velocity.z = SHEN_FMA(out, cosine, pointA->z - side * sine);
        g_cachCurveAnchorB.velocity.x = SHEN_FMA(side, cosine, pointB->x) - out * sine;
        g_cachCurveAnchorB.velocity.z = SHEN_FMA(out, cosine, SHEN_FMA(side, sine, pointB->z));
        if ((flags & 0x10U) != 0) {
            g_cachCurveAnchorA.velocity.y = g_cachCurveAnchorA.position.y;
            g_cachCurveAnchorB.velocity.y = g_cachCurveAnchorB.position.y;
        }
    }
    lead = duration * 0.5f;
    if (control->inputMode >= 7) {
        lead = duration * (RandomFloat() > 0.5f ? 0.42999998f : 0.57f);
    }
    sampleTimes.y = lead;
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorA);
    sampleTimes.y = duration - lead;
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorB);
#endif
}

int32_t UpdateCameraAlongCurve() {
#if SHENMUE_IS_S1
    int32_t finished;
#else
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    const float t = g_quadraticCurveRemaining;
    CameraControlState *control;
    Character *ryo;
    Character *armA;
    HandModelWork *anchorA;
    Character *armB;
    HandModelWork *anchorB;
#endif

    Vector3 handA;
    Vector3 handB;
    Vector3 eye;
    Vector3 target;
    float blend;
    float opacity;

#if SHENMUE_IS_S1
    int32_t fieldOfView;
    int32_t difference;
    finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    EvaluateCachCurve(g_quadraticCurveRemaining, &handA, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &handB, &g_cachCurveAnchorB);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(g_quadraticCurveRemaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    BlendEulerAngles(&(g_cachArmRotationA), &((CameraControlState *)(g_cameraControl))->armRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), (Vector3i *)&(*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->armRotationRight)[0], blend);
    opacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    opacity += blend * (((CameraControlState *)(g_cameraControl))->savedPlayerOpacity - opacity);
    fieldOfView = CAME_GetFieldOfView();
    difference = CACH_GetSignedAngleDifference(((CameraControlState *)(g_cameraControl))->previousFov, fieldOfView);
    fieldOfView += (float)difference * blend;
    Matrix4x4_Push(nullptr);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    ApplyFingerPositionToEntity(((Character *)(g_cameraTargetEntity)), CACH_HAND(((HandModelWork *)(g_cameraAnchorA))), &handA);
    Matrix4x4_ApplyViewTransformAndInverse(((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &((CameraControlState *)(g_cameraControl))->handBaseRotationLeft);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    ApplyFingerPositionToEntity(((Character *)(g_shenmueCamera0)), CACH_HAND(((HandModelWork *)(g_cameraAnchorB))), &handB);
    Matrix4x4_ApplyViewTransformAndInverse(((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), (Vector3i *)&(*(int32_t (*)[3])&((CameraControlState *)(g_cameraControl))->handBaseRotationRight)[0]);
    CACH_MATRIX(Pop)(1);
    CACH_SetSwayPositions(&eye, &target);
    ((Character *)(g_cacheTemporaryCharacter))->renderOpacity = opacity;
    CAME_SetFieldOfView(fieldOfView);
    if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorB))))
        camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, g_quadraticCurveRemaining, nullptr);
#else
    EvaluateCachCurve(t, &handA, &g_cachCurveAnchorA);
    EvaluateCachCurve(t, &handB, &g_cachCurveAnchorB);
    EvaluateCachCurve(t, &eye, &g_cachCurveStart);
    EvaluateCachCurve(t, &target, &g_cachCurveEnd);
    blend = 1.0f / (t + 1.0f);
    control = ((CameraControlState *)(g_cameraControl));
    BlendEulerAngles(&(g_cachArmRotationA), &(control->armRotationLeft), blend);
    BlendEulerAngles(&(g_cachArmRotationB), &(control->armRotationRight), blend);
    ryo = ((Character *)(g_cacheTemporaryCharacter));
    opacity = SHEN_FMA(blend, control->savedPlayerOpacity - ryo->renderOpacity, ryo->renderOpacity);
    Matrix4x4_Push(nullptr);
    armA = ((Character *)(g_cameraTargetEntity));
    CHAR_SetWorldRotation(armA, &g_cachArmRotationA);
    anchorA = ((HandModelWork *)(g_cameraAnchorA));
    ApplyFingerPositionToEntity(armA, CACH_HAND(anchorA), &handA);
    Matrix4x4_ApplyViewTransformAndInverse(armA, &((*anchorA)), &control->handBaseRotationLeft);
    armB = ((Character *)(g_shenmueCamera0));
    CHAR_SetWorldRotation(armB, &g_cachArmRotationB);
    anchorB = ((HandModelWork *)(g_cameraAnchorB));
    ApplyFingerPositionToEntity(armB, CACH_HAND(anchorB), &handB);
    Matrix4x4_ApplyViewTransformAndInverse(armB, &((*anchorB)), &control->handBaseRotationRight);
    CACH_MATRIX(Pop)(1);
    g_cachSwayEye = eye;
    g_cachSwayTarget = target;
    ryo->renderOpacity = opacity;
    if (HND_IsPlaybackComplete(&(*anchorB)))
        camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, t, nullptr);
#endif

    return finished;
}

void SetHelpTokenID() {
#if SHENMUE_IS_S1
    CAME_SetConversationInactive(0);
#else
    CAME_SetOverrideActive(0);
#endif
    ApplyPendingGameState(((CameraControlState *)(g_cameraControl))->gameState);
    SetNewAuthorGameState(((CameraControlState *)(g_cameraControl))->newShenState);
    ((CameraControlState *)(g_cameraControl))->investigateMode = -1;
    UI_SetDefaultHelp(((int8_t)(((CameraControlState *)(g_cameraControl))->helpToken)), ((CameraControlState *)(g_cameraControl))->helpButton);
}

#if SHENMUE_IS_DEMO
void GetTargetFingerMidpoint(HandModelWork *hand, Vector3 *position) {
    Vector3 first;
    Vector3 second;
    HND_GetJointPosition(hand, 0, &first);
    HND_GetJointPosition(hand, 3, &second);
    position->x = (first.x + second.x) * 0.5f;
    position->y = first.y;
    position->z = (first.z + second.z) * 0.5f;
}

#endif

void HandFingerMidpoint(HandModelWork *anchorPtr, Vector3 *midpoint) {
    Vector3 first;
    Vector3 second;
    HND_GetJointPosition(anchorPtr, 0, &first);
    HND_GetJointPosition(anchorPtr, 3, &second);
    midpoint->x = (first.x + second.x) * 0.5f;
    midpoint->y = first.y;
    midpoint->z = (first.z + second.z) * 0.5f;
}

#if SHENMUE_IS_S1
void ApplyFingerPositionToEntity(Character *arm, HandModelWork *anchor, const Vector3 *target) {
    Vector3 delta;
    HandFingerMidpoint(anchor, &delta);
    delta.x = target->x - delta.x;
    delta.y = target->y - delta.y;
    delta.z = target->z - delta.z;
    CACH_OffsetCharacterPosition(arm, &delta);
}
#else
void ApplyFingerPositionToEntity(Character *arm, HandModelWork *anchor, const Vector3 *target) {
    Vector3 fingers;
    float dy;
    float dx;
    float dz;
    Vector3 position;
    CHAR_GetPosition(arm, &position);
    HandFingerMidpoint(anchor, &fingers);
    dy = target->y - fingers.y;
    dx = target->x - fingers.x;
    dz = target->z - fingers.z;
    position.x += dx;
    position.y += dy;
    position.z += dz;
    CHAR_SetWorldPosition(arm, &position);
}
#endif

#if SHENMUE_IS_S1
void ConvertTargetSpeedToEuler(Vector3i *rotation) {
    float amount;
    float pitch;
    int32_t *y;
    int32_t *z;
    const CameraControlState *const control = ((const CameraControlState *)(g_cameraControl));
    y = &rotation->y;
    z = &rotation->z;
    amount = control->speedCurrent * 0.01f;
    pitch = amount * 5461.0f;
    switch (control->inputMode) {
    case 2:
    case 3:
        pitch -= 2730.0f;
        rotation->x = ((int32_t)(pitch));
        *y = 0;
        *z = ((int32_t)(SHEN_FMA(((float)(CACH_GetSignedAngleDifference(0x5c71, -1820))), amount, -1820.0f)));
        break;
    case 4:
        rotation->x = ((int32_t)(SHEN_FMA(((float)(CACH_GetSignedAngleDifference(0x31c7, -12743))), amount, -12743.0f)));
        *y = 0;
        pitch -= 7281.0f;
        *z = ((int32_t)(pitch));
        break;
    case 5:
    case 9:
        rotation->x = ((int32_t)(SHEN_FMA(((float)(CACH_GetSignedAngleDifference(0x638e, 0))), amount, 0.0f)));
        *y = 0;
        *z = 0;
        break;
    case 8:
        rotation->x = ((int32_t)(SHEN_FMA(((float)(CACH_GetSignedAngleDifference(0x31c7, -12743))), amount, -12743.0f)));
        *y = 0;
        *z = 0;
        break;
    default:
        rotation->x = ((int32_t)(SHEN_FMA(((float)(CACH_GetSignedAngleDifference(0x31c7, -12743))), amount, -12743.0f)));
        *y = 0;
        pitch -= 2730.0f;
        *z = ((int32_t)(pitch));
        break;
    }
    CACH_NormalizeEulerAngles(rotation);
}
#endif

#if SHENMUE_IS_DEMO
void ConvertTargetSpeedToEuler(Vector3i *rotation) {
    float amount;
    int32_t pitch;
    const CameraControlState *const control = ((const CameraControlState *)(g_cameraControl));
    amount = control->speedCurrent * 0.01f;
    pitch = ((int32_t)(SHEN_FMA(5461.0f, amount, -2730.0f)));
    if (control->inputMode == 2 || control->inputMode == 3) {
        rotation->x = pitch;
        rotation->y = 0;
        rotation->z = ((int32_t)(SHEN_FMA(((float)(CACH_GetSignedAngleDifference(0x5c71, -1820))), amount, -1820.0f)));
    } else {
        const int32_t roll = ((int32_t)(SHEN_FMA(((float)(CACH_GetSignedAngleDifference(0x31c7, -12743))), amount, -12743.0f)));
        rotation->x = roll;
        rotation->y = 0;
        rotation->z = control->inputMode == 7 || control->inputMode == 8 ? 0 : pitch;
    }
    CACH_NormalizeEulerAngles(rotation);
}

void ConfigureTargetModeCamera(const Vector3 *eye, const Vector3 *target) {
    const CameraControlState *control = ((const CameraControlState *)(g_cameraControl));
    const float horizontal = (control->analogDelta.x * control->halfExtents.x) * 0.0078125f;
    const float vertical = (control->analogDelta.y * control->halfExtents.y) * 0.0078125f;
    const float depth = (control->analogDelta.y * control->halfExtents.z) * 0.0078125f;
    Vector3 adjusted;
    adjusted.x = SHEN_FMA(horizontal, control->yawCosine, target->x) - depth * control->yawSine;
    adjusted.y = target->y + -vertical;
    control = ((const CameraControlState *)(g_cameraControl));
    adjusted.z = SHEN_FMA(control->yawCosine, depth, SHEN_FMA(horizontal, control->yawSine, target->z));
    g_cachSwayEye = *eye;
    g_cachSwayTarget = adjusted;
}
#endif

#if SHENMUE_IS_S1
void ConfigureTargetModeCamera(const Vector3 *eye, const Vector3 *target, int32_t baseFieldOfView) {
    float horizontal;
    float vertical;
    float depth;
    Vector3 adjustedEye;
    Vector3 adjustedTarget;
    int32_t fieldOfView;
    horizontal = (((const CameraControlState *)(g_cameraControl))->analogDelta.x * ((const CameraControlState *)(g_cameraControl))->halfExtents.x) * 0.0052079996f;
    vertical = -((((const CameraControlState *)(g_cameraControl))->analogDelta.y * ((const CameraControlState *)(g_cameraControl))->halfExtents.y) * 0.0052079996f);
    depth = (((const CameraControlState *)(g_cameraControl))->analogDelta.y * ((const CameraControlState *)(g_cameraControl))->halfExtents.z) * 0.0052079996f;

    CACH_ApplyTargetViewOffset(&adjustedTarget, target, horizontal, vertical, depth);
#if defined(SHENMUE_S1_SHC)
    horizontal *= 0.5f;
    vertical *= 0.5f;
    depth *= 0.5f;
    CACH_ApplyTargetViewOffset(&adjustedEye, eye, horizontal, vertical, depth);
#else
    CACH_ApplyTargetViewOffset(&adjustedEye, eye, horizontal * 0.5f, vertical * 0.5f, depth * 0.5f);
#endif
    fieldOfView = ((int32_t)(((float)(baseFieldOfView)) * SHEN_FMA(0.0078125f, ((const CameraControlState *)(g_cameraControl))->analogDelta.z, 1.0f)));
    g_cachSwayEye = adjustedEye;
#if defined(SHENMUE_S1_SHC)
    g_cachSwayTarget = adjustedTarget;
#else
    g_cachSwayTarget.x = adjustedTarget.x;
    g_cachSwayTarget.y = adjustedTarget.y;
    g_cachSwayTarget.z = adjustedTarget.z;
#endif
    CAME_SetFieldOfView(fieldOfView);
}

bool SettleTargetModeInput() {
    Vector3 target;
    bool settled;
    if (0.0001f > ((CameraControlState *)(g_cameraControl))->analogDelta.x && ((CameraControlState *)(g_cameraControl))->analogDelta.x > -0.0001f &&
        0.0001f > ((CameraControlState *)(g_cameraControl))->analogDelta.y && ((CameraControlState *)(g_cameraControl))->analogDelta.y > -0.0001f &&
        0.0001f > ((CameraControlState *)(g_cameraControl))->analogDelta.z && ((CameraControlState *)(g_cameraControl))->analogDelta.z > -0.0001f) {
        ((CameraControlState *)(g_cameraControl))->analogDelta.x = ((CameraControlState *)(g_cameraControl))->analogDelta.y = ((CameraControlState *)(g_cameraControl))->analogDelta.z = 0.0f;
        settled = true;
    } else {
        ((CameraControlState *)(g_cameraControl))->analogDelta.x += CACH_GetReturnInputDelta(((CameraControlState *)(g_cameraControl))->analogDelta.x);
        ((CameraControlState *)(g_cameraControl))->analogDelta.y += CACH_GetReturnInputDelta(((CameraControlState *)(g_cameraControl))->analogDelta.y);
        ((CameraControlState *)(g_cameraControl))->analogDelta.z += CACH_GetReturnInputDelta(((CameraControlState *)(g_cameraControl))->analogDelta.z);
        settled = false;
    }
    target = ((CameraControlState *)(g_cameraControl))->gripPosition;
    target.x += 0.7f * ((CameraControlState *)(g_cameraControl))->gripMotionOffset.x;
    target.y += 0.7f * ((CameraControlState *)(g_cameraControl))->gripMotionOffset.y;
    target.z += 0.7f * ((CameraControlState *)(g_cameraControl))->gripMotionOffset.z;
    ConfigureTargetModeCamera(&((CameraControlState *)(g_cameraControl))->eye, &target, ((CameraControlState *)(g_cameraControl))->targetFov);
    return settled;
}
#endif

#undef toward

#undef blendDouble

void Matrix4x4_ApplyViewTransformAndInverse(Character *arm, HandModelWork *anchor, const Vector3i *rotation) {
    Matrix4x4 target;
    Vector3i euler;
    Vector3i *eulerPointer;
    if (rotation) {
        UnitCurrentMatrix();
#if SHENMUE_IS_S1
        Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
#else
        CACH_MATRIX(SetViewMatrixFromEuler)(rotation->x, rotation->y, rotation->z);
#endif
    }

    GetMatrix(&target);
    CACH_ApplyCompositeHandRotation(anchor, 0, 0, 0);
    HND_CaptureRootTransform(arm, anchor);
    Matrix4x4_Invert(nullptr);
    CACH_MATRIX(Multiply)(&target);
    eulerPointer = &euler;
#if !defined(SHENMUE_S1_SHC)
    eulerPointer->x = 0;
    eulerPointer->y = 0;
    eulerPointer->z = 0;
#endif
    CACH_ExtractEulerAngles(eulerPointer);
    CACH_ApplyCompositeHandRotation(anchor, eulerPointer->x, eulerPointer->y, eulerPointer->z);
}

#if !SHENMUE_IS_S1
void CalculateMatrixEulerAngles() {
    Vector3 position;
    Vector3i euler;
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    CACH_MATRIX(preTranslate)(((CameraControlState *)(g_cameraControl))->gripOffset[1].x, ((CameraControlState *)(g_cameraControl))->gripOffset[1].y, ((CameraControlState *)(g_cameraControl))->gripOffset[1].z);
    CACH_MATRIX(preTranslate)(((CameraControlState *)(g_cameraControl))->gripOffset[0].x, ((CameraControlState *)(g_cameraControl))->gripOffset[0].y, ((CameraControlState *)(g_cameraControl))->gripOffset[0].z);
    CACH_MATRIX(preTranslate)(((CameraControlState *)(g_cameraControl))->gripOffset[2].x, ((CameraControlState *)(g_cameraControl))->gripOffset[2].y, ((CameraControlState *)(g_cameraControl))->gripOffset[2].z);
    CACH_MATRIX(RotateAroundY_Wrapper)(((uint16_t)(((CameraControlState *)(g_cameraControl))->yaw)));
    CACH_MATRIX(SetViewMatrixFromEuler)(((CameraControlState *)(g_cameraControl))->gripRotation.x, ((CameraControlState *)(g_cameraControl))->gripRotation.y, ((CameraControlState *)(g_cameraControl))->gripRotation.z);
    CACH_MATRIX(Multiply)(&((CameraControlState *)(g_cameraControl))->gripTransform);
    euler.x = 0;
    euler.y = 0;
    euler.z = 0;

    GetTranslation(&position);
    CACH_ExtractEulerAngles(&euler);
    CHAR_SetWorldPosition(((CameraControlState *)(g_cameraControl))->chara, &position);
    CHAR_SetWorldRotation(((CameraControlState *)(g_cameraControl))->chara, &euler);
    CACH_MATRIX(Pop)(1);
}

void TransformMatrixCoordinatesAndCalculateEulerAngles() {
    Matrix4x4_Push(nullptr);
    HND_CaptureRootTransform(((Character *)(g_cameraTargetEntity)), &(*((HandModelWork *)(g_cameraAnchorA))));
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    Matrix4x4_ApplyViewTransformAndInverse(((Character *)(g_cameraTargetEntity)), &((*((HandModelWork *)(g_cameraAnchorA)))), nullptr);
    HND_CaptureRootTransform(((Character *)(g_shenmueCamera0)), &(*((HandModelWork *)(g_cameraAnchorB))));
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    Matrix4x4_ApplyViewTransformAndInverse(((Character *)(g_shenmueCamera0)), &((*((HandModelWork *)(g_cameraAnchorB)))), nullptr);
    CACH_MATRIX(Pop)(1);
}
#endif

void BeginHeldExamination(Character *target) {
    float distance;
    float minimum;
    float maximum;
    if (InitializeExaminationTarget(target))
        return;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->appliedPosition);
    ((CachContextState *)(g_camera))->targetPosition = ((CachContextState *)(g_camera))->eye;
#if SHENMUE_IS_S1
    minimum = 0.25f;
    distance = ((CachContextState *)(g_camera))->halfExtents.z * 2.0f;
    if (minimum > distance)
        distance = minimum;
    maximum = 0.65f;
#else
    distance = ((CachContextState *)(g_camera))->halfExtents.z * 2.0f;
    minimum = 0.19999999f;
    maximum = 0.59999996f;
    if (minimum > distance)
        distance = minimum;
#endif
    if (distance > maximum)
        distance = maximum;
    ((CachContextState *)(g_camera))->eyePosition.x = ((CachContextState *)(g_camera))->targetPosition.x - ((CachContextState *)(g_camera))->yawSine * distance;
    ((CachContextState *)(g_camera))->eyePosition.y =
        ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + ((CachContextState *)(g_camera))->halfExtents.y + 0.3f;
    ((CachContextState *)(g_camera))->eyePosition.z =
        SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, distance, ((CachContextState *)(g_camera))->targetPosition.z);
#if SHENMUE_IS_S1
    distance *= 0.75f;
    ((CachContextState *)(g_camera))->cameraAux.x = ((CachContextState *)(g_camera))->targetPosition.x - ((CachContextState *)(g_camera))->yawSine * distance;
    ((CachContextState *)(g_camera))->cameraAux.y = ((CachContextState *)(g_camera))->eyePosition.y;
    ((CachContextState *)(g_camera))->cameraAux.z =
        SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, distance, ((CachContextState *)(g_camera))->targetPosition.z);
#else
    ((CachContextState *)(g_camera))->cameraAux = ((CachContextState *)(g_camera))->eyePosition;
    ((CachContextState *)(g_camera))->savedPlayerOpacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootPosition);
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootRotation);
    ((CachContextState *)(g_camera))->attachmentOpacity = 1.0f;
    ((CachContextState *)(g_camera))->analogDelta.y = 0.0f;
    ((CachContextState *)(g_camera))->analogDelta.x = 0.0f;
#endif
}

void PlaceHeldExaminationHands() {
    float lateral;
    float vertical;
    float depth;
    float stepLateral;
    float stepHeight;
    float stepDepth;
    Vector3 playerPosition;
    float pitch;
    float drop;
    float objectDepth;
#if SHENMUE_IS_S1
    float side;
#endif

#if SHENMUE_IS_S1
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->child = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->child = nullptr;
#else
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->transformLink = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->transformLink = nullptr;
#endif
    if (g_cachModeFlags & 0x2000U)
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
    else
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
#if !(SHENMUE_IS_S1)
    lateral = 0.0f;
    vertical = 0.0f;
    depth = 0.0f;
#endif

    switch (((CachContextState *)(g_camera))->interactionType) {
    case 0:
#if SHENMUE_IS_S1
        lateral = 0.0f;
        vertical = 0.0f;
#endif
        depth = -0.015f;
        break;
    case 1:
        lateral = 0.03f;
        vertical = -0.01f;
        depth = 0.015f;
        break;
    case 2:
#if SHENMUE_IS_S1
        lateral = 0.0f;
        vertical = -0.04f;
        depth = 0.0f;
        break;
    default:
        lateral = 0.0f;
        vertical = -0.03f;
        depth = 0.0f;
#else
        vertical = -0.04f;
        break;
    default:
        vertical = -0.03f;
#endif
        break;
    }
#if SHENMUE_IS_S1
    if (((CachContextState *)(g_camera))->halfExtents.z < kCachHandTargetDepth)
        depth += 0.01f;
    CACH_ApplyExaminationViewOffset(&CACH_LEFT_HAND.position, &((CachContextState *)(g_camera))->eye, -lateral, vertical, depth);
    CACH_ApplyExaminationViewOffset(&CACH_RIGHT_HAND.position, &((CachContextState *)(g_camera))->eye, lateral, vertical, depth);
#else
    CACH_LEFT_HAND.position.x =
        (((CachContextState *)(g_camera))->eye.x - lateral * ((CachContextState *)(g_camera))->yawCosine) - depth * ((CachContextState *)(g_camera))->yawSine;
    CACH_LEFT_HAND.position.y = ((CachContextState *)(g_camera))->eye.y + vertical;
    CACH_LEFT_HAND.position.z = SHEN_FMA(
        depth, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->eye.z - lateral * ((CachContextState *)(g_camera))->yawSine);
    CACH_RIGHT_HAND.position.x =
        SHEN_FMA(lateral, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->eye.x) -
        depth * ((CachContextState *)(g_camera))->yawSine;
    CACH_RIGHT_HAND.position.y = ((CachContextState *)(g_camera))->eye.y + vertical;
    CACH_RIGHT_HAND.position.z = SHEN_FMA(depth, ((CachContextState *)(g_camera))->yawCosine,
        SHEN_FMA(((CachContextState *)(g_camera))->yawSine, lateral, ((CachContextState *)(g_camera))->eye.z));
#endif
#if SHENMUE_IS_S1
    switch (((CachContextState *)(g_camera))->interactionType) {
    case 0:
        stepLateral = 0.0f;
        stepHeight = 0.0f;
        stepDepth = -0.01f;
        break;
    case 1:
        stepLateral = 0.0f;
        stepHeight = 0.0f;
        stepDepth = 0.0f;
        break;
    case 2:
        stepLateral = 0.0f;
        stepHeight = 0.02f;
        stepDepth = -0.04f;
        break;
    default:
        stepLateral = 0.0f;
        stepHeight = 0.02f;
        stepDepth = -0.05f;
        break;
    }
#else
    stepLateral = 0.0f;
    stepHeight = 0.0f;
    stepDepth = 0.0f;
    switch (((CachContextState *)(g_camera))->interactionType) {
    case 0:
        stepDepth = -0.01f;
        break;
    case 1:
        break;
    case 2:
        stepDepth = -0.04f;
        stepHeight = 0.02f;
        break;
    default:
        stepDepth = -0.05f;
        stepHeight = 0.02f;
        break;
    }
#endif
#if SHENMUE_IS_S1
    CACH_LEFT_HAND.step.x =
        (-(stepLateral * ((CachContextState *)(g_camera))->yawCosine) - stepDepth * ((CachContextState *)(g_camera))->yawSine) * 0.19999999f;
    CACH_LEFT_HAND.step.y = stepHeight * 0.19999999f;
    CACH_LEFT_HAND.step.z =
#if defined(SHENMUE_S1_SHC)
        (-(((CachContextState *)(g_camera))->yawSine * stepLateral) + ((CachContextState *)(g_camera))->yawCosine * stepDepth) * 0.19999999f;
#else
        SHEN_FMA(stepDepth, ((CachContextState *)(g_camera))->yawCosine, -(stepLateral * ((CachContextState *)(g_camera))->yawSine)) * 0.19999999f;
#endif
    CACH_RIGHT_HAND.step.x =
        (stepLateral * ((CachContextState *)(g_camera))->yawCosine - stepDepth * ((CachContextState *)(g_camera))->yawSine) * 0.19999999f;
    CACH_RIGHT_HAND.step.y = stepHeight * 0.19999999f;
    CACH_RIGHT_HAND.step.z =
        SHEN_FMA(((CachContextState *)(g_camera))->yawSine, stepLateral, stepDepth * ((CachContextState *)(g_camera))->yawCosine) * 0.19999999f;
#else
    CACH_LEFT_HAND.step.x =
        (-(stepLateral * ((CachContextState *)(g_camera))->yawCosine) - stepDepth * ((CachContextState *)(g_camera))->yawSine) * kCachPartCurveStep;
    CACH_LEFT_HAND.step.y = stepHeight / 5.0f;
    CACH_LEFT_HAND.step.z =
        SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, stepDepth, -(stepLateral * ((CachContextState *)(g_camera))->yawSine)) * kCachPartCurveStep;
    CACH_RIGHT_HAND.step.x =
        (stepLateral * ((CachContextState *)(g_camera))->yawCosine - stepDepth * ((CachContextState *)(g_camera))->yawSine) * kCachPartCurveStep;
    CACH_RIGHT_HAND.step.y = CACH_LEFT_HAND.step.y;
    CACH_RIGHT_HAND.step.z =
        SHEN_FMA(((CachContextState *)(g_camera))->yawSine, stepLateral, stepDepth * ((CachContextState *)(g_camera))->yawCosine) * kCachPartCurveStep;
#endif

    CHAR_GetPosition(((Character *)(g_cacheTemporaryCharacter)), &playerPosition);
#if SHENMUE_IS_S1
    pitch = ((CachContextState *)(g_camera))->targetPosition.y - playerPosition.y + -1.4f;
#else
    pitch = ((CachContextState *)(g_camera))->targetPosition.y - playerPosition.y + kCachHandHeightOffset;
#endif
    if (pitch > 0.5f)
        pitch = 0.5f;
    if (pitch < -0.5f)
        pitch = -0.5f;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[1] = ((CachContextState *)(g_camera))->yaw + 0x31c7;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[1] = ((CachContextState *)(g_camera))->yaw + 0x4e38;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[2] = ((int32_t)((SHEN_FMA(pitch, 50.0f, 90.0f) * 8192.0f) / 45.0f)) & 0xffff;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[1] - 0xe38;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[1] + 0xe38;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[2] = ((int32_t)((SHEN_FMA(pitch, 100.0f, 90.0f) * 8192.0f) / 45.0f)) & 0xffff;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[0] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[1] - 0x1555;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[1] + 0x1555;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[2] = ((int32_t)((SHEN_FMA(pitch, 120.0f, 90.0f) * 8192.0f) / 45.0f)) & 0xffff;
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationRight);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationLeft, &((CachContextState *)(g_camera))->armJointRotationLeft);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationRight, &((CachContextState *)(g_camera))->armJointRotationRight);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationLeft, &((CachContextState *)(g_camera))->armEndRotationLeft);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationRight, &((CachContextState *)(g_camera))->armEndRotationRight);
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armRotationLeft, sizeof(Vector3i));
    memcpy(&g_cachArmRotationB, &((CachContextState *)(g_camera))->armRotationRight, sizeof(Vector3i));
#if SHENMUE_IS_S1
    side = 0.25f;
    depth = 0.3f;
#endif
    {
        const CachContextState *const context = ((CachContextState *)(g_camera));
        drop = context->previousEye.y;
        if (drop > context->eyePosition.y)
            drop = context->eyePosition.y;
    }
#if SHENMUE_IS_S1
    drop -= ((CachContextState *)(g_camera))->previousEye.y + kCachHandTargetDrop;
    CACH_ApplyExaminationViewOffset(&((CachContextState *)(g_camera))->handTargetLeft, &((CachContextState *)(g_camera))->previousEye, -side, drop, depth);
    CACH_ApplyExaminationViewOffset(&((CachContextState *)(g_camera))->handTargetRight, &((CachContextState *)(g_camera))->previousEye, side, drop, depth);
#else
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[0] =
        (((CachContextState *)(g_camera))->previousEye.x - 0.25f * ((CachContextState *)(g_camera))->yawCosine) -
        0.3f * ((CachContextState *)(g_camera))->yawSine;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[1] = drop - kCachHandTargetDrop;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[2] = SHEN_FMA(0.3f, ((CachContextState *)(g_camera))->yawCosine,
        ((CachContextState *)(g_camera))->previousEye.z - 0.25f * ((CachContextState *)(g_camera))->yawSine);
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[0] =
        SHEN_FMA(0.25f, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->previousEye.x) -
        0.3f * ((CachContextState *)(g_camera))->yawSine;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[1] = drop - kCachHandTargetDrop;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[2] = SHEN_FMA(0.3f, ((CachContextState *)(g_camera))->yawCosine,
        SHEN_FMA(0.25f, ((CachContextState *)(g_camera))->yawSine, ((CachContextState *)(g_camera))->previousEye.z));
#endif
#if SHENMUE_IS_S1
    CACH_ApplyExaminationViewOffset(&((CachContextState *)(g_camera))->acceleration3, &((CachContextState *)(g_camera))->appliedPosition, 0.0f, 0.0f,
        ((CachContextState *)(g_camera))->halfExtents.z * 1.5f);
#else
    objectDepth = ((CachContextState *)(g_camera))->halfExtents.z * 1.5f;
    ((CachContextState *)(g_camera))->acceleration3.x =
        ((CachContextState *)(g_camera))->appliedPosition.x - objectDepth * ((CachContextState *)(g_camera))->yawSine;
    ((CachContextState *)(g_camera))->acceleration3.y = ((CachContextState *)(g_camera))->appliedPosition.y;
    ((CachContextState *)(g_camera))->acceleration3.z =
        SHEN_FMA(objectDepth, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->appliedPosition.z);
#endif
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((CachContextState *)(g_camera))->yaw);
    if (((CachContextState *)(g_camera))->interactionType == 1) {
        Matrix4x4_Push(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(0x8000);
        Matrix4x4_SetViewMatrixFromEuler(0, -0x18e3, 0);
        CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
        Matrix4x4_Pop(1);
        Matrix4x4_SetViewMatrixFromEuler(0, 0x18e3, 0);
        CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationRight);
        memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
        memcpy(&g_cachHandRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    } else {
        Matrix4x4_Push(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(0x8000);
        Matrix4x4_Push(nullptr);
        Matrix4x4_SetViewMatrixFromEuler(0, -0x2e38, -0x4000);
        CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
        Matrix4x4_Pop(1);
        Matrix4x4_SetViewMatrixFromEuler(0, -0x2e38, 0x1555);
        CACH_ExtractEulerAngles(&g_cachHandRotationA);
        Matrix4x4_Pop(1);
        Matrix4x4_Push(nullptr);
        Matrix4x4_SetViewMatrixFromEuler(0, 0x2e38, -0x4000);
        CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationRight);
        Matrix4x4_Pop(1);
        Matrix4x4_SetViewMatrixFromEuler(0, 0x2e38, 0x1555);
        CACH_ExtractEulerAngles(&g_cachHandRotationB);
    }
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->armJointRotationLeft);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->handTargetLeft);
    memcpy(&((CachContextState *)(g_camera))->handRotationLeft, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &g_cachHandRotationA, &((CachContextState *)(g_camera))->handRotationLeft);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->armJointRotationRight);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->handTargetRight);
    memcpy(&((CachContextState *)(g_camera))->handRotationRight, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &g_cachHandRotationB, &((CachContextState *)(g_camera))->handRotationRight);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    Matrix4x4_Pop(1);
}

void PlaceHandsForHeldRelease() {
    float lateral;
#if SHENMUE_IS_S1
    float lift;
    float inset;
#endif
    if (g_cachModeFlags & 0x2000U)
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
    else
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
#if SHENMUE_IS_S1
    lateral = 0.06f;
    lift = (((CachContextState *)(g_camera))->modelBoundsCenterWorld.y - ((CachContextState *)(g_camera))->acceleration3.y) + 0.02f;
    inset = 0.0f;
    if (((CachContextState *)(g_camera))->halfExtents.z < 0.19999999f)
        inset = 0.015f;
    CACH_ApplyExaminationViewOffset(&CACH_LEFT_HAND.position, &((CachContextState *)(g_camera))->acceleration3, -lateral, lift, inset);
    CACH_ApplyExaminationViewOffset(&CACH_RIGHT_HAND.position, &((CachContextState *)(g_camera))->acceleration3, lateral, lift, inset);
#else
    lateral = kCachHeldReleaseLateralOffset;
    CACH_LEFT_HAND.position.x =
        (((CachContextState *)(g_camera))->acceleration3.x - lateral * ((CachContextState *)(g_camera))->yawCosine) -
        0.0f * ((CachContextState *)(g_camera))->yawSine;
    CACH_LEFT_HAND.position.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + kCachHeldReleaseHeightOffset;
    CACH_LEFT_HAND.position.z = SHEN_FMA(0.0f, ((CachContextState *)(g_camera))->yawCosine,
        ((CachContextState *)(g_camera))->acceleration3.z - lateral * ((CachContextState *)(g_camera))->yawSine);
    CACH_RIGHT_HAND.position.x =
        SHEN_FMA(lateral, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->acceleration3.x) -
        0.0f * ((CachContextState *)(g_camera))->yawSine;
    CACH_RIGHT_HAND.position.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + kCachHeldReleaseHeightOffset;
    CACH_RIGHT_HAND.position.z = SHEN_FMA(0.0f, ((CachContextState *)(g_camera))->yawCosine,
        SHEN_FMA(lateral, ((CachContextState *)(g_camera))->yawSine, ((CachContextState *)(g_camera))->acceleration3.z));
#endif
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armEndRotationLeft, 12);
    memcpy(&g_cachArmRotationB, &((CachContextState *)(g_camera))->armEndRotationRight, 12);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((CachContextState *)(g_camera))->yaw);
    Matrix4x4_Push(nullptr);
    Matrix4x4_RotateAroundY_Wrapper(0x8000);
    Matrix4x4_Push(nullptr);
    Matrix4x4_SetViewMatrixFromEuler(0, -0x1555, 0x638e);
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
    Matrix4x4_Pop(1);
    Matrix4x4_SetViewMatrixFromEuler(0, -0x31c7, 0);
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handRotationLeft);
    Matrix4x4_Pop(1);
    Matrix4x4_Push(nullptr);
    Matrix4x4_SetViewMatrixFromEuler(0, 0x1555, 0x638e);
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationRight);
    Matrix4x4_Pop(1);
    Matrix4x4_SetViewMatrixFromEuler(0, 0x31c7, 0);
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handRotationRight);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->handTargetLeft);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &g_cachHandRotationA, &((CachContextState *)(g_camera))->handRotationLeft);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->handTargetRight);
    memcpy(&g_cachHandRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &g_cachHandRotationB, &((CachContextState *)(g_camera))->handRotationRight);
    Matrix4x4_Pop(1);
}

#if SHENMUE_IS_S1
int32_t StepHeldExaminationHands() {
    register int32_t finished;
    Mt5Object *const lid =
        ((CachContextState *)(g_camera))->interactionType == 2 ? ((Mt5Object *)(((CachContextState *)(g_camera))->chara->model))->child : nullptr;
    g_quadraticCurveRemaining -= 2.0f;
    if (g_quadraticCurveRemaining < 2.0f) {
        if (lid)
            lid->rotation.x = -0x4000;
        if (g_quadraticCurveRemaining < -2.0f) {
            g_quadraticCurveRemaining = -2.0f;
            finished = 1;
        } else {
            g_quadraticCurveRemaining = -2.0f;
            finished = 0;
        }
    } else {
        register const int32_t steps = ((int16_t)(((int32_t)((g_quadraticCurveRemaining / 2.0f) * 0.5f))));
        if (lid)
            (*(int32_t (*)[3])&lid->rotation)[0] += CACH_GetSignedAngleDifference(-0x4000, (*(int32_t (*)[3])&lid->rotation)[0]) / steps;
        finished = 0;
    }
    if (!finished) {
        CACH_OffsetCharacterPosition(((Character *)(g_cameraTargetEntity)), &CACH_LEFT_HAND.step);
        CACH_OffsetCharacterPosition(((Character *)(g_shenmueCamera0)), &CACH_RIGHT_HAND.step);
    }
    return finished;
}
#else
int32_t StepHeldExaminationHands() {
#if MATCHING
    volatile float remaining;
#else
    float remaining;
#endif
    int32_t finished;
    Mt5Object *const lid =
        ((CachContextState *)(g_camera))->interactionType == 2 ? ((Mt5Object *)(((CachContextState *)(g_camera))->chara->attachmentControl))->child : nullptr;
    remaining = g_quadraticCurveRemaining - 2.0f;
    g_quadraticCurveRemaining = remaining;

    if (remaining < 2.0f) {
        if (lid)
            lid->rotation.x = -0x4000;
        finished = remaining < -2.0f;
        g_quadraticCurveRemaining = -2.0f;
    } else {
        const int16_t steps = ((int16_t)(((int32_t)((remaining / 2.0f) * 0.5f))));
        if (lid) {
            const int32_t difference = ((int16_t)(-0x4000 - lid->rotation.x));
            lid->rotation.x += SignedDivide(difference, steps);
        }
        finished = 0;
    }
    if (!finished) {
        Vector3 position;
    Character * second;

        CHAR_GetPosition(((Character *)(g_cameraTargetEntity)), &position);
        position.x += CACH_LEFT_HAND.step.x;
        position.y += CACH_LEFT_HAND.step.y;
        position.z += CACH_LEFT_HAND.step.z;
        CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &position);
        second = ((Character *)(g_shenmueCamera0));
        CHAR_GetPosition(second, &position);
        position.x += CACH_RIGHT_HAND.step.x;
        position.y += CACH_RIGHT_HAND.step.y;
        position.z += CACH_RIGHT_HAND.step.z;
        CHAR_SetWorldPosition(second, &position);
    }
    return finished;
}
#endif

void camCtrlUpdateMatrixStack() {
    Matrix4x4_Push(nullptr);
    CACH_RebaseHandRotation(((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &g_cachArmRotationA, &g_cachHandRotationA);
    CACH_RebaseHandRotation(((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &g_cachArmRotationB, &g_cachHandRotationB);
    Matrix4x4_Pop(1);
}

void FitHeldExaminationViewCurves() {
    Vector3 sampleTimes;
    Vector3 center;
    CachContextState *context = ((CachContextState *)(g_camera));
    float depth = context->halfExtents.z;
     float offset;
    Vector3 *times;
    CachQuadraticCurve *curve;
    CachQuadraticCurve *end;

#if SHENMUE_IS_S1
    if (depth < 0.19999999f)
        depth += context->halfExtents.z + -0.19999999f;
    depth -= (context->eyePosition.y - context->targetPosition.y) * 0.049999997f;
#endif

#if SHENMUE_IS_S1
    CACH_ApplyExaminationViewOffset(&center, &context->modelBoundsCenterWorld, 0.0f, 0.0f, depth * 1.5f);
#else
    depth *= 1.5f;
    center.x = context->modelBoundsCenterWorld.x - depth * context->yawSine;
    center.y = context->modelBoundsCenterWorld.y;
    center.z = SHEN_FMA(context->yawCosine, depth, context->modelBoundsCenterWorld.z);
#endif
#if SHENMUE_IS_DEMO
    g_quadraticCurveRemaining = 40.0f;
#else
    g_quadraticCurveRemaining = 30.0f;
#endif
    times = &sampleTimes;
    times->x = 0.0f;
    times->y = g_quadraticCurveRemaining * 0.5f;
    times->z = g_quadraticCurveRemaining;
    curve = &g_cachCurveAnchorA;
    curve->acceleration = ((CachContextState *)(g_camera))->acceleration3;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &curve->position);
    SetCachCurveMiddlePoint(0.299999983f, curve);
    FitCachQuadraticCurve(times, curve);
    curve = &g_cachCurveStart;
    end = &g_cachCurveEnd;
#if SHENMUE_IS_S1
    CACH_GetSwayPositions(&curve->position, &end->position);
#else
    curve->position = g_cachSwayEye;
    end->position = g_cachSwayTarget;
#endif
    context = ((CachContextState *)(g_camera));
#if SHENMUE_IS_S1
    CACH_ApplyExaminationViewOffset(&curve->acceleration, &center, 0.0f, (((CachContextState *)(g_camera))->eyePosition.y + ((CachContextState *)(g_camera))->halfExtents.y) - center.y,
        ((CachContextState *)(g_camera))->halfExtents.z * 1.09999991f);
#else
    offset = context->halfExtents.z * kCachHeldViewDepthScale;
    curve->acceleration.x = center.x - offset * context->yawSine;
    curve->acceleration.y = context->eyePosition.y + context->halfExtents.y;
    curve->acceleration.z = SHEN_FMA(context->yawCosine, offset, center.z);
#endif
    SetCachCurveMiddlePoint(0.299999983f, curve);
    FitCachQuadraticCurve(times, curve);
    end->acceleration = center;
    SetCachCurveMiddlePoint(0.299999983f, end);
    FitCachQuadraticCurve(times, end);
}

int32_t Camera_UpdateRailProgress() {
    float blend;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 position;
    Vector3 eye;
    Vector3 target;
    EvaluateCachCurve(g_quadraticCurveRemaining, &position, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(g_quadraticCurveRemaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
#if SHENMUE_IS_S1
    BlendEulerAngles(&(g_cachArmRotationA), &((CachContextState *)(g_camera))->armEndRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), (Vector3i *)&(*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0], blend);
    CHAR_SetWorldPosition(((CachContextState *)(g_camera))->chara, &position);
    camCtrlUpdateMatrixStack();
    CACH_SetSwayPositions(&eye, &target);
#else
    BlendEulerAngles(&(g_cachArmRotationA), &(((CachContextState *)(g_camera))->armEndRotationLeft), blend);
    BlendEulerAngles(&(g_cachArmRotationB), &(((CachContextState *)(g_camera))->armEndRotationRight), blend);
    CHAR_SetWorldPosition(((CachContextState *)(g_camera))->chara, &position);
    camCtrlUpdateMatrixStack();
    g_cachSwayEye = eye;
    g_cachSwayTarget = target;
#endif
    return finished;
}

void FitHeldExaminationReturnCurves() {
    Vector3 sampleTimes;
    Vector3 *times;
    CachQuadraticCurve *curve;
    CachQuadraticCurve *end;
    float middle;
#if SHENMUE_IS_DEMO
    g_quadraticCurveRemaining = 40.0f;
#else
    g_quadraticCurveRemaining = 30.0f;
#endif
    times = &sampleTimes;
    times->x = 0.0f;
    times->y = g_quadraticCurveRemaining * 0.5f;
    times->z = g_quadraticCurveRemaining;
    curve = &g_cachCurveAnchorA;
    curve->acceleration = ((CachContextState *)(g_camera))->appliedPosition;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &curve->position);
    SetCachCurveMiddlePoint(middle = 0.299999983f, curve);
    FitCachQuadraticCurve(times, curve);
    curve = &g_cachCurveStart;
    end = &g_cachCurveEnd;
#if SHENMUE_IS_S1
    CACH_GetSwayPositions(&curve->position, &end->position);
#else
    curve->position = g_cachSwayEye;
    end->position = g_cachSwayTarget;
#endif
    curve->acceleration = ((CachContextState *)(g_camera))->cameraAux;
    SetCachCurveMiddlePoint(middle, curve);
    FitCachQuadraticCurve(times, curve);
    end->acceleration = ((CachContextState *)(g_camera))->targetPosition;
    SetCachCurveMiddlePoint(middle, end);
    FitCachQuadraticCurve(times, end);
}

int32_t AdvanceHeldExaminationReturn() {
    float blend;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 position;
    Vector3 eye;
    Vector3 target;
    EvaluateCachCurve(g_quadraticCurveRemaining, &position, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(g_quadraticCurveRemaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
#if SHENMUE_IS_S1
    BlendEulerAngles(&(g_cachArmRotationA), &((CachContextState *)(g_camera))->armJointRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), (Vector3i *)&(*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0], blend);
    CHAR_SetWorldPosition(((CachContextState *)(g_camera))->chara, &position);
    camCtrlUpdateMatrixStack();
    CACH_SetSwayPositions(&eye, &target);
#else
    BlendEulerAngles(&(g_cachArmRotationA), &(((CachContextState *)(g_camera))->armJointRotationLeft), blend);
    BlendEulerAngles(&(g_cachArmRotationB), &(((CachContextState *)(g_camera))->armJointRotationRight), blend);
    CHAR_SetWorldPosition(((CachContextState *)(g_camera))->chara, &position);
    camCtrlUpdateMatrixStack();
    g_cachSwayEye = eye;
    g_cachSwayTarget = target;
#endif
    return finished;
}

#if SHENMUE_IS_S1
void BeginSlidingExamination(Character *target) {
#else

void BeginSlidingOrHingedExamination(Character *target) {
#endif
    if (InitializeExaminationTarget(target))
        return;
    {
#if SHENMUE_IS_S1
    if (((CachContextState *)(g_camera))->primaryTransform)
        ((CachContextState *)(g_camera))->appliedPosition.x = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position.x;
    if (((CachContextState *)(g_camera))->secondaryTransform)
        ((CachContextState *)(g_camera))->secondaryTranslationScalar = ((Mt5Object *)(((CachContextState *)(g_camera))->secondaryTransform))->position.x;
#else
    if (((CachContextState *)(g_camera))->primaryTransform) {
        ((CachContextState *)(g_camera))->appliedPosition.x = ((CachContextState *)(g_camera))->primaryTransform->position.x;
        ((CachContextState *)(g_camera))->primaryAppliedYaw = ((CachContextState *)(g_camera))->primaryTransform->rotation.y;
    }
    if (((CachContextState *)(g_camera))->secondaryTransform) {
        ((CachContextState *)(g_camera))->secondaryAppliedPosition.x = ((CachContextState *)(g_camera))->secondaryTransform->position.x;
        ((CachContextState *)(g_camera))->secondaryAppliedYaw = ((CachContextState *)(g_camera))->secondaryTransform->rotation.y;
    }
#endif
    ((CachContextState *)(g_camera))->targetPosition = ((CachContextState *)(g_camera))->modelBoundsCenterWorld;
    {
    CHAR_GetPosition(((Character *)(g_cacheTemporaryCharacter)), &((CachContextState *)(g_camera))->eyePosition);
    ((CachContextState *)(g_camera))->eyePosition.y += 1.65f;
    {
    const float top = SHEN_FMA(1.5f, ((CachContextState *)(g_camera))->halfExtents.y, ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y);
    if (((CachContextState *)(g_camera))->eyePosition.y > top)
        ((CachContextState *)(g_camera))->eyePosition.y = top;
#if SHENMUE_IS_S1
    {
    const float bottom = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y - ((CachContextState *)(g_camera))->halfExtents.y;
#else
    {
    const float bottom = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y - ((CachContextState *)(g_camera))->halfExtents.y * 1.5f;
#endif
    if (bottom > ((CachContextState *)(g_camera))->eyePosition.y)
        ((CachContextState *)(g_camera))->eyePosition.y = bottom;
    {
    float distance = ((CachContextState *)(g_camera))->halfExtents.x * 2.0f;
#if SHENMUE_IS_S1
    const float minimum = 0.25f;
    const float maximum = 0.65f;
#else
    const float minimum = 0.19999999f;
    const float maximum = 0.6f;
#endif
    if (distance < minimum)
        distance = minimum;
    if (distance > maximum)
        distance = maximum;
    ((CachContextState *)(g_camera))->eyePosition.x = ((CachContextState *)(g_camera))->targetPosition.x - ((CachContextState *)(g_camera))->yawSine * distance;
    ((CachContextState *)(g_camera))->eyePosition.z = SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, distance, ((CachContextState *)(g_camera))->targetPosition.z);
    ((CachContextState *)(g_camera))->cameraAux = ((CachContextState *)(g_camera))->eyePosition;
#if SHENMUE_IS_DEMO
    ((CachContextState *)(g_camera))->savedPlayerOpacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootPosition);
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootRotation);
    ((CachContextState *)(g_camera))->attachmentOpacity = 1.0f;
    ((CachContextState *)(g_camera))->analogDelta.y = 0.0f;
    ((CachContextState *)(g_camera))->analogDelta.x = 0.0f;
#endif
}
}
}
}
}
}

#if SHENMUE_IS_S1
void PlaceSlidingExaminationHands() {
    CachContextState *context;
    float lowest;
    float distance;
    Vector3 playerPosition;
    float height;
    float lean;
    float maximum;
    float armLeanDegrees;
    int32_t jointLean;
#if !defined(SHENMUE_S1_SHC)
    int32_t armLean;
#endif
    float offsetZ;
    float offsetX;
    float offsetY;
    float stepLateral;
    float stepDepth;
    float stepScale;
    float side;
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->child = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->child = nullptr;
    if (((CachContextState *)(g_camera))->primaryTransform)
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
    if (((CachContextState *)(g_camera))->secondaryTransform)
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    offsetX = offsetY = 0.0f;
    offsetZ = -0.015f;
    CACH_ApplyExaminationViewOffset(&CACH_LEFT_HAND.position, &((CachContextState *)(g_camera))->eye, -offsetX, offsetY, offsetZ);
    CACH_ApplyExaminationViewOffset(&CACH_RIGHT_HAND.position, &((CachContextState *)(g_camera))->acceleration, offsetX, offsetY, offsetZ);

    stepLateral = 0.0f;
    stepDepth = -0.02f;
    stepScale = 0.19999999f;
    CACH_LEFT_HAND.step.x =
        (-(stepLateral * ((CachContextState *)(g_camera))->yawCosine) - stepDepth * ((CachContextState *)(g_camera))->yawSine) * stepScale;
    CACH_LEFT_HAND.step.y = 0.0f;
    CACH_LEFT_HAND.step.z =
#if defined(SHENMUE_S1_SHC)
        (-(stepLateral * ((CachContextState *)(g_camera))->yawSine) + ((CachContextState *)(g_camera))->yawCosine * stepDepth) * stepScale;
#else
        SHEN_FMA(stepDepth, ((CachContextState *)(g_camera))->yawCosine, -(stepLateral * ((CachContextState *)(g_camera))->yawSine)) * stepScale;
#endif
    CACH_RIGHT_HAND.step.x =
        (stepLateral * ((CachContextState *)(g_camera))->yawCosine - stepDepth * ((CachContextState *)(g_camera))->yawSine) * stepScale;
    CACH_RIGHT_HAND.step.y = 0.0f;
    CACH_RIGHT_HAND.step.z =
        SHEN_FMA(((CachContextState *)(g_camera))->yawSine, stepLateral, stepDepth * ((CachContextState *)(g_camera))->yawCosine) * stepScale;

    side = 0.099999997f;
    context = ((CachContextState *)(g_camera));
    lowest = ((CachContextState *)(g_camera))->previousEye.y;
    if (lowest > ((CachContextState *)(g_camera))->eyePosition.y)
        lowest = context->eyePosition.y;
    lowest -= context->previousEye.y + 0.35f;
    CACH_ApplyExaminationViewOffset(&context->handTargetLeft, &context->previousEye, -side, lowest, stepScale);
    CACH_ApplyExaminationViewOffset(
        (Vector3 *)&(*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[0],
        &((CachContextState *)(g_camera))->previousEye, side, lowest, stepScale);

    distance = ((CachContextState *)(g_camera))->halfExtents.x * 1.5f;
    if (((CachContextState *)(g_camera))->primaryTransform && ((CachContextState *)(g_camera))->secondaryTransform)
        distance *= 0.5f;
    if (((CachContextState *)(g_camera))->primaryTransform)
        ((CachContextState *)(g_camera))->acceleration3.x = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position.x + distance;
    if (((CachContextState *)(g_camera))->secondaryTransform)
        ((CachContextState *)(g_camera))->smoothedInput.x = ((Mt5Object *)(((CachContextState *)(g_camera))->secondaryTransform))->position.x - distance;

    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->handTargetLeft);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->handTargetRight);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    MATRIX_CALL(RotateAroundY_Wrapper)(((CachContextState *)(g_camera))->yaw);
    Matrix4x4_Push(nullptr);
    MATRIX_CALL(RotateAroundY_Wrapper)(0x8000);

    CHAR_GetPosition(((Character *)(g_cacheTemporaryCharacter)), &playerPosition);
    maximum = 0.8f;
    height = (((CachContextState *)(g_camera))->targetPosition.y - playerPosition.y) + (-1.4f);
    if (height > maximum)
        height = maximum;
    if (height < -0.5f)
        height = -0.5f;

    if (height < 0.0f) {
        lean = height * 30.0f;
        armLeanDegrees = lean * 3.0f;
    } else {
        lean = height * 50.0f;
        armLeanDegrees = lean;
    }
#if defined(SHENMUE_S1_SHC)
    ((CachContextState *)(g_camera))->armJointRotationLeft.x =
        ((CachContextState *)(g_camera))->armJointRotationRight.x = 0;
    ((CachContextState *)(g_camera))->armJointRotationLeft.y = ((CachContextState *)(g_camera))->yaw + 0x38e3;
    ((CachContextState *)(g_camera))->armJointRotationRight.y = ((CachContextState *)(g_camera))->yaw + 0x471c;
    jointLean = (int32_t)((lean + 90.0f) * 8192.0f / 45.0f) & 0xffff;
    ((CachContextState *)(g_camera))->armJointRotationLeft.z =
        ((CachContextState *)(g_camera))->armJointRotationRight.z = jointLean;
    ((CachContextState *)(g_camera))->armEndRotationLeft.x =
        ((CachContextState *)(g_camera))->armEndRotationRight.x = 0;
    ((CachContextState *)(g_camera))->armEndRotationLeft.y = ((CachContextState *)(g_camera))->yaw + 0x238e;
    ((CachContextState *)(g_camera))->armEndRotationRight.y = ((CachContextState *)(g_camera))->yaw + 0x5c71;
    ((CachContextState *)(g_camera))->armEndRotationLeft.z =
        ((CachContextState *)(g_camera))->armEndRotationRight.z = jointLean;
    ((CachContextState *)(g_camera))->armRotationLeft.x =
        ((CachContextState *)(g_camera))->armRotationRight.x = 0;
    ((CachContextState *)(g_camera))->armRotationLeft.y =
        ((CachContextState *)(g_camera))->armRotationRight.y = ((CachContextState *)(g_camera))->yaw + 0x4000;
    ((CachContextState *)(g_camera))->armRotationLeft.z =
        ((CachContextState *)(g_camera))->armRotationRight.z = (int32_t)((armLeanDegrees + 90.0f) * 8192.0f / 45.0f) & 0xffff;

    MATRIX_CALL(RotateAroundY_Wrapper)(-0x3c71);
#else
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[0] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[1] = ((CachContextState *)(g_camera))->yaw + 0x38e3;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[1] = ((CachContextState *)(g_camera))->yaw + 0x471c;
    jointLean = ((uint16_t)(((int32_t)(((lean + 90.0f) * 8192.0f) / 45.0f))));
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[2] = jointLean;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[2] = jointLean;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[0] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[1] = ((CachContextState *)(g_camera))->yaw + 0x238e;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[1] = ((CachContextState *)(g_camera))->yaw + 0x5c71;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[2] = jointLean;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[2] = jointLean;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[0] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[0] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[1] = ((CachContextState *)(g_camera))->yaw + 0x4000;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[1] = ((CachContextState *)(g_camera))->yaw + 0x4000;
    armLean = ((uint16_t)(((int32_t)(((armLeanDegrees + 90.0f) * 8192.0f) / 45.0f))));
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[2] = armLean;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[2] = armLean;

    MATRIX_CALL(RotateAroundY_Wrapper)(0xc38f);
#endif
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
    MATRIX_CALL(Pop)(1);
    MATRIX_CALL(RotateAroundY_Wrapper)(0x3c71);
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationRight);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationLeft, &(((CachContextState *)(g_camera))->armJointRotationLeft));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationRight, &(((CachContextState *)(g_camera))->armJointRotationRight));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationLeft, &(((CachContextState *)(g_camera))->armEndRotationLeft));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationRight, &(((CachContextState *)(g_camera))->armEndRotationRight));
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armRotationLeft, 12);
    memcpy(&g_cachArmRotationB, &((CachContextState *)(g_camera))->armRotationRight, 12);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->armJointRotationLeft);
    memcpy(&((CachContextState *)(g_camera))->handRotationLeft, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &g_cachHandRotationA, &((CachContextState *)(g_camera))->handRotationLeft);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->armJointRotationRight);
    memcpy(&((CachContextState *)(g_camera))->handRotationRight, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    memcpy(&g_cachHandRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &g_cachHandRotationB, &((CachContextState *)(g_camera))->handRotationRight);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    MATRIX_CALL(Pop)(1);
}

void PlaceHandsForSlidingRelease() {
    Vector3 firstPosition;
    float firstX;
    void *const primary = ((CachContextState *)(g_camera))->primaryTransform;
    ((CachContextState *)(g_camera))->primaryTransform = ((CachContextState *)(g_camera))->secondaryTransform;
    ((CachContextState *)(g_camera))->secondaryTransform = primary;
    firstPosition = CACH_LEFT_HAND.position;
    CACH_LEFT_HAND.position = CACH_RIGHT_HAND.position;
    CACH_RIGHT_HAND.position = firstPosition;
    firstX = ((CachContextState *)(g_camera))->appliedPosition.x;
    ((CachContextState *)(g_camera))->appliedPosition.x = ((CachContextState *)(g_camera))->secondaryTranslationScalar;
    ((CachContextState *)(g_camera))->secondaryTranslationScalar = firstX;
    if (((CachContextState *)(g_camera))->primaryTransform)
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
    if (((CachContextState *)(g_camera))->secondaryTransform)
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->handTargetLeft);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->handTargetRight);
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armJointRotationLeft, 12);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), g_cachHandRotationA.x, g_cachHandRotationA.y, g_cachHandRotationA.z);
    memcpy(&g_cachArmRotationB, &((CachContextState *)(g_camera))->armJointRotationRight, 12);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    memcpy(&g_cachHandRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), g_cachHandRotationB.x, g_cachHandRotationB.y, g_cachHandRotationB.z);
}
#endif

int32_t ApplyRelativeSmoothedCameraPos() {
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 firstPosition;
    Vector3 secondPosition;
    EvaluateCachCurve(g_quadraticCurveRemaining, &firstPosition, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &secondPosition, &g_cachCurveAnchorB);
    ApplyRelativePositionToEntity(((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &firstPosition);
    ApplyRelativePositionToEntity(((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &secondPosition);
    return finished;
}

int32_t camCtrlResetForLooped() {
    int32_t finished;
    if ((g_quadraticCurveRemaining -= 2.0f) < 2.0f) {
        if (g_quadraticCurveRemaining < -2.0f)
            finished = 1;
        else
            finished = 0;
        g_quadraticCurveRemaining = -2.0f;
    } else
        finished = 0;
    if (!finished) {
        CACH_OffsetCharacterPosition(((Character *)(g_cameraTargetEntity)), &CACH_LEFT_HAND.step);
        CACH_OffsetCharacterPosition(((Character *)(g_shenmueCamera0)), &CACH_RIGHT_HAND.step);
    }
    return finished;
}

void Matrix4x4_UpdateTransformMatrices_Recursive(Mt5Object *node, Matrix4x4 *primary, Matrix4x4 *secondary) {
    const Vector3 *vector;
#if SHENMUE_IS_DEMO
    const Vector3 *scale;
#endif
    const Vector3i *angles;

    if (node->sibling)
        Matrix4x4_Push(nullptr);
    vector = &node->position;
    MATRIX_CALL(preTranslate)(vector->x, vector->y, vector->z);
    angles = &node->rotation;
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
#if SHENMUE_IS_DEMO
    scale = &node->scale;
    if (scale->x != 1.0f || scale->y != 1.0f || scale->z != 1.0f)
#endif
    {
        vector = &node->scale;
        Matrix4x4_Scale(vector->x, vector->y, vector->z);
    }
    if (node == ((CachContextState *)(g_camera))->primaryTransform)
        GetMatrix(primary);
    if (node == ((CachContextState *)(g_camera))->secondaryTransform)
        GetMatrix(secondary);
    if (node->child)
        Matrix4x4_UpdateTransformMatrices_Recursive(node->child, primary, secondary);
    if (node->sibling) {
        MATRIX_CALL(Pop)(1);
        Matrix4x4_UpdateTransformMatrices_Recursive(node->sibling, primary, secondary);
    }
}

void CaptureSlidingGrip() {
    Matrix4x4 primary;
    Matrix4x4 secondary;
    Vector3 position;
    Vector3i rotation;
    Vector3i *const angles = &rotation;
    Matrix4x4_Push(nullptr);

    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &position);
    CACH_GET_EXAMINATION_ROTATION(((CachContextState *)(g_camera))->chara, angles);
    CACH_NormalizeEulerAngles(angles);
    UnitCurrentMatrix();

    GetMatrix(&primary);
    GetMatrix(&secondary);
    MATRIX_CALL(preTranslate)(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
#if SHENMUE_IS_DEMO
    {
    Mt5Object *const root = ((Mt5Object *)(((CachContextState *)(g_camera))->chara->attachmentControl));
#else
    {
    Mt5Object *const root = ((Mt5Object *)(((CachContextState *)(g_camera))->chara->model));
#endif
    Matrix4x4_UpdateTransformMatrices_Recursive(root, &primary, &secondary);
    Matrix4x4_Invert(&primary);
    Matrix4x4_Invert(&secondary);
    CHAR_GetPosition(((Character *)(g_cameraTargetEntity)), &position);
    LoadMatrix(&primary);
    MATRIX_CALL(preTranslate)(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(g_cachArmRotationA.x, g_cachArmRotationA.y, g_cachArmRotationA.z);
    GetMatrix(&((CachContextState *)(g_camera))->primaryAuthoredTransform);
    CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), &((CachContextState *)(g_camera))->handBaseRotationLeft);
    CHAR_GetPosition(((Character *)(g_shenmueCamera0)), &position);
    LoadMatrix(&secondary);
    MATRIX_CALL(preTranslate)(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(g_cachArmRotationB.x, g_cachArmRotationB.y, g_cachArmRotationB.z);
    GetMatrix(&((CachContextState *)(g_camera))->secondaryAuthoredTransform);
    CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), &((CachContextState *)(g_camera))->handBaseRotationRight);
    LoadMatrix(&primary);
    MATRIX_CALL(preTranslate)(CACH_LEFT_HAND.position.x + CACH_LEFT_HAND.step.x,
        CACH_LEFT_HAND.position.y + CACH_LEFT_HAND.step.y,
        CACH_LEFT_HAND.position.z + CACH_LEFT_HAND.step.z);
    GetTranslation(&CACH_LEFT_HAND.step);
    LoadMatrix(&primary);
    MATRIX_CALL(preTranslate)(CACH_LEFT_HAND.position.x, CACH_LEFT_HAND.position.y,
        CACH_LEFT_HAND.position.z);
    GetTranslation(&CACH_LEFT_HAND.position);
    LoadMatrix(&secondary);
    MATRIX_CALL(preTranslate)(CACH_RIGHT_HAND.position.x + CACH_RIGHT_HAND.step.x,
        CACH_RIGHT_HAND.position.y + CACH_RIGHT_HAND.step.y,
        CACH_RIGHT_HAND.position.z + CACH_RIGHT_HAND.step.z);
    GetTranslation(&CACH_RIGHT_HAND.step);
    LoadMatrix(&secondary);
    MATRIX_CALL(preTranslate)(CACH_RIGHT_HAND.position.x, CACH_RIGHT_HAND.position.y,
        CACH_RIGHT_HAND.position.z);
    GetTranslation(&CACH_RIGHT_HAND.position);
    MATRIX_CALL(Pop)(1);
}
}

#if SHENMUE_IS_DEMO
int32_t AdvanceSlidingOrHingedExaminationEnter() {
    Vector3 eye;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    const float blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    float primaryX;
    float secondaryX;
    int32_t primaryYaw = 0;
    int32_t secondaryYaw = 0;
    if (((CachContextState *)(g_camera))->primaryTransform) {
        int32_t yaw;
        const float x = ((CachContextState *)(g_camera))->primaryTransform->position.x;
        primaryX = SHEN_FMA(blend, ((CachContextState *)(g_camera))->acceleration3.x - x, x);
        yaw = ((CachContextState *)(g_camera))->primaryTransform->rotation.y;
        primaryYaw = ((int32_t)(((float)(yaw)) + ((float)(CACH_GetSignedAngleDifference(((CachContextState *)(g_camera))->partAngleOffset[0], yaw))) * blend));
    }
    if (((CachContextState *)(g_camera))->secondaryTransform) {
        int32_t yaw;
        const float x = ((CachContextState *)(g_camera))->secondaryTransform->position.x;
        secondaryX = SHEN_FMA(blend, ((CachContextState *)(g_camera))->smoothedInput.x - x, x);
        yaw = ((CachContextState *)(g_camera))->secondaryTransform->rotation.y;
        secondaryYaw = ((int32_t)(((float)(yaw)) + ((float)(CACH_GetSignedAngleDifference(((CachContextState *)(g_camera))->partAngleOffset[1], yaw))) * blend));
    }
    BlendEulerAngles(&(g_cachArmRotationA), &((CachContextState *)(g_camera))->armEndRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), &((CachContextState *)(g_camera))->armEndRotationRight, blend);
    CACH_GetSwayPositions(&eye, nullptr);
    eye.x += (((CachContextState *)(g_camera))->eyePosition.x - eye.x) * blend;
    eye.y += (((CachContextState *)(g_camera))->eyePosition.y - eye.y) * blend;
    eye.z += (((CachContextState *)(g_camera))->eyePosition.z - eye.z) * blend;
    if (((CachContextState *)(g_camera))->primaryTransform) {
        ((CachContextState *)(g_camera))->primaryTransform->position.x = primaryX;
        ((CachContextState *)(g_camera))->primaryTransform->rotation.y = primaryYaw;
    }
    if (((CachContextState *)(g_camera))->secondaryTransform) {
        ((CachContextState *)(g_camera))->secondaryTransform->position.x = secondaryX;
        ((CachContextState *)(g_camera))->secondaryTransform->rotation.y = secondaryYaw;
    }
    UpdateCameraPosAndRot();
    g_cachSwayEye = eye;
    g_cachSwayTarget = ((CachContextState *)(g_camera))->targetPosition;
    if (finished) {
        Vector3 position;
        Vector3i rotation;
        Matrix4x4 primary;
        Matrix4x4 secondary;
        int32_t index;
    Mt5Object * root;

        Matrix4x4_Push(nullptr);

        CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &position);
        CACH_GET_EXAMINATION_ROTATION(((CachContextState *)(g_camera))->chara, &rotation);
        CACH_NormalizeEulerAngles(&rotation);
        UnitCurrentMatrix();

        GetMatrix(&primary);
        GetMatrix(&secondary);
        Matrix4x4_preTranslate(position.x, position.y, position.z);
        Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
        root = ((Mt5Object *)(((CachContextState *)(g_camera))->chara->attachmentControl));
        Matrix4x4_UpdateTransformMatrices_Recursive(root, &primary, &secondary);
        for (index = 0; index < 2; ++index) {
            const Matrix4x4 *const transform = index ? &secondary : &primary;
            LoadMatrix(transform);
            Matrix4x4_preTranslate(CACH_HAND_AT(index).position.x, CACH_HAND_AT(index).position.y, CACH_HAND_AT(index).position.z);
            GetTranslation(&position);
            if (((CachContextState *)(g_camera))->interactionType == 20 || ((CachContextState *)(g_camera))->interactionType == 21)
                Matrix4x4_preTranslate(index ? 0.05f : -0.05f, 0.03f, 0.01f);
            GetTranslation(&CACH_HAND_AT(index).position);
            LoadMatrix(transform);
            Matrix4x4_preTranslate(CACH_HAND_AT(index).step.x, CACH_HAND_AT(index).step.y, CACH_HAND_AT(index).step.z);
            GetTranslation(&CACH_HAND_AT(index).step);
            CACH_HAND_AT(index).step.x -= position.x;
            CACH_HAND_AT(index).step.y -= position.y;
            CACH_HAND_AT(index).step.z -= position.z;
        }
        Matrix4x4_Pop(1);
    }
    return finished;
}

int32_t AdvanceSlidingOrHingedExaminationReturn() {
    Vector3 eye;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    const float blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    float primaryX;
    float secondaryX;
    int32_t primaryYaw = 0;
    int32_t secondaryYaw = 0;
    if (((CachContextState *)(g_camera))->primaryTransform) {
        int32_t yaw;
        const float x = ((CachContextState *)(g_camera))->primaryTransform->position.x;
        primaryX = SHEN_FMA(blend, ((CachContextState *)(g_camera))->appliedPosition.x - x, x);
        yaw = ((CachContextState *)(g_camera))->primaryTransform->rotation.y;
        primaryYaw = ((int32_t)(((float)(yaw)) + ((float)(CACH_GetSignedAngleDifference(((CachContextState *)(g_camera))->primaryAppliedYaw, yaw))) * blend));
    }
    if (((CachContextState *)(g_camera))->secondaryTransform) {
        int32_t yaw;
        const float x = ((CachContextState *)(g_camera))->secondaryTransform->position.x;
        secondaryX = SHEN_FMA(blend, ((CachContextState *)(g_camera))->secondaryAppliedPosition.x - x, x);
        yaw = ((CachContextState *)(g_camera))->secondaryTransform->rotation.y;
        secondaryYaw = ((int32_t)(((float)(yaw)) + ((float)(CACH_GetSignedAngleDifference(((CachContextState *)(g_camera))->secondaryAppliedYaw, yaw))) * blend));
    }
    BlendEulerAngles(&(g_cachArmRotationA), &((CachContextState *)(g_camera))->armEndRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), &((CachContextState *)(g_camera))->armEndRotationRight, blend);
    CACH_GetSwayPositions(&eye, nullptr);
    eye.x += (((CachContextState *)(g_camera))->cameraAux.x - eye.x) * blend;
    eye.y += (((CachContextState *)(g_camera))->cameraAux.y - eye.y) * blend;
    eye.z += (((CachContextState *)(g_camera))->cameraAux.z - eye.z) * blend;
    if (((CachContextState *)(g_camera))->primaryTransform) {
        ((CachContextState *)(g_camera))->primaryTransform->position.x = primaryX;
        ((CachContextState *)(g_camera))->primaryTransform->rotation.y = primaryYaw;
    }
    if (((CachContextState *)(g_camera))->secondaryTransform) {
        ((CachContextState *)(g_camera))->secondaryTransform->position.x = secondaryX;
        ((CachContextState *)(g_camera))->secondaryTransform->rotation.y = secondaryYaw;
    }
    UpdateCameraPosAndRot();
    g_cachSwayEye = eye;
    g_cachSwayTarget = ((CachContextState *)(g_camera))->targetPosition;
    return finished;
}
#endif

void UpdateCameraPosAndRot() {
    Matrix4x4 primary;
    Matrix4x4 secondary;
    Vector3 position;
    Vector3i rotation;
    Vector3i *angles;
    Matrix4x4_Push(nullptr);

    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &position);
    angles = &rotation;
    CACH_GET_EXAMINATION_ROTATION(((CachContextState *)(g_camera))->chara, angles);
    CACH_NormalizeEulerAngles(angles);
    UnitCurrentMatrix();

    GetMatrix(&primary);
    GetMatrix(&secondary);
    MATRIX_CALL(preTranslate)(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
#if SHENMUE_IS_DEMO
    {
    Mt5Object *const root = ((Mt5Object *)(((CachContextState *)(g_camera))->chara->attachmentControl));
#else
    {
    Mt5Object *const root = ((Mt5Object *)(((CachContextState *)(g_camera))->chara->model));
#endif
    Matrix4x4_UpdateTransformMatrices_Recursive(root, &primary, &secondary);
    LoadMatrix(&primary);
    MATRIX_CALL(Multiply)(&((CachContextState *)(g_camera))->primaryAuthoredTransform);
    GetTranslation(&position);
    CACH_ExtractEulerAngles(angles);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &position);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), angles);
    LoadMatrix(&secondary);
    MATRIX_CALL(Multiply)(&((CachContextState *)(g_camera))->secondaryAuthoredTransform);
    GetTranslation(&position);
    CACH_ExtractEulerAngles(angles);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &position);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), angles);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    CACH_RebaseHandRotation(((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &g_cachArmRotationA, &g_cachHandRotationA);
    memcpy(&g_cachHandRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    CACH_RebaseHandRotation(((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &g_cachArmRotationB, &g_cachHandRotationB);
    MATRIX_CALL(Pop)(1);
}
}

#if SHENMUE_IS_S1
int32_t SlideExaminationPart() {
    Vector3 eye;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    const float blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    float primaryX;
    float secondaryX;
    if (((CachContextState *)(g_camera))->primaryTransform) {
        primaryX = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position.x;
        primaryX += (((CachContextState *)(g_camera))->acceleration3.x - primaryX) * blend;
    }
    if (((CachContextState *)(g_camera))->secondaryTransform) {
        secondaryX = ((Mt5Object *)(((CachContextState *)(g_camera))->secondaryTransform))->position.x;
        secondaryX += (((CachContextState *)(g_camera))->smoothedInput.x - secondaryX) * blend;
    }
    BlendEulerAngles(&(g_cachArmRotationA), &(((CachContextState *)(g_camera))->armEndRotationLeft), blend);
    BlendEulerAngles(&(g_cachArmRotationB), &(((CachContextState *)(g_camera))->armEndRotationRight), blend);
    CACH_GetSwayPositions(&eye, nullptr);
    eye.x += (((CachContextState *)(g_camera))->eyePosition.x - eye.x) * blend;
    eye.y += (((CachContextState *)(g_camera))->eyePosition.y - eye.y) * blend;
    eye.z += (((CachContextState *)(g_camera))->eyePosition.z - eye.z) * blend;
    if (((CachContextState *)(g_camera))->primaryTransform)
        ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position.x = primaryX;
    if (((CachContextState *)(g_camera))->secondaryTransform)
        ((Mt5Object *)(((CachContextState *)(g_camera))->secondaryTransform))->position.x = secondaryX;
    UpdateCameraPosAndRot();
    CACH_SetSwayPositions(&eye, &((CachContextState *)(g_camera))->targetPosition);
    return finished;
}

void ManipulateTransformationMatrix(float x, float y, float z) {
    Vector3 position;
    Vector3i rotation;
    Vector3i *angles;
    Matrix4x4 primary;
    Matrix4x4 secondary;
    Mt5Object *model;
    Matrix4x4_Push(nullptr);

    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &position);
    angles = &rotation;
    CACH_GET_EXAMINATION_ROTATION(((CachContextState *)(g_camera))->chara, angles);
    CACH_NormalizeEulerAngles(angles);
    UnitCurrentMatrix();

    GetMatrix(&primary);
    GetMatrix(&secondary);
    MATRIX_CALL(preTranslate)(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
    model = ((CachContextState *)(g_camera))->chara->model;
    Matrix4x4_UpdateTransformMatrices_Recursive(model, &primary, &secondary);
    LoadMatrix(&primary);
    MATRIX_CALL(preTranslate)(CACH_LEFT_HAND.position.x, CACH_LEFT_HAND.position.y, CACH_LEFT_HAND.position.z);
    GetTranslation(&position);
    MATRIX_CALL(preTranslate)(-x, y, z);
    GetTranslation(&CACH_LEFT_HAND.position);
    LoadMatrix(&primary);
    MATRIX_CALL(preTranslate)(CACH_LEFT_HAND.step.x, CACH_LEFT_HAND.step.y, CACH_LEFT_HAND.step.z);
    GetTranslation(&CACH_LEFT_HAND.step);
    CACH_LEFT_HAND.step.x -= position.x;
    CACH_LEFT_HAND.step.y -= position.y;
    CACH_LEFT_HAND.step.z -= position.z;
    LoadMatrix(&secondary);
    MATRIX_CALL(preTranslate)(CACH_RIGHT_HAND.position.x, CACH_RIGHT_HAND.position.y, CACH_RIGHT_HAND.position.z);
    GetTranslation(&position);
    MATRIX_CALL(preTranslate)(x, y, z);
    GetTranslation(&CACH_RIGHT_HAND.position);
    LoadMatrix(&secondary);
    MATRIX_CALL(preTranslate)(CACH_RIGHT_HAND.step.x, CACH_RIGHT_HAND.step.y, CACH_RIGHT_HAND.step.z);
    GetTranslation(&CACH_RIGHT_HAND.step);
    CACH_RIGHT_HAND.step.x -= position.x;
    CACH_RIGHT_HAND.step.y -= position.y;
    CACH_RIGHT_HAND.step.z -= position.z;
    MATRIX_CALL(Pop)(1);
}

int32_t SlideExaminationPartBack() {
    Vector3 eye;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    const float blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    float primaryX;
    float secondaryX;
    if (((CachContextState *)(g_camera))->primaryTransform) {
        primaryX = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position.x;
        primaryX += (((CachContextState *)(g_camera))->appliedPosition.x - primaryX) * blend;
    }
    if (((CachContextState *)(g_camera))->secondaryTransform) {
        secondaryX = ((Mt5Object *)(((CachContextState *)(g_camera))->secondaryTransform))->position.x;
        secondaryX += (((CachContextState *)(g_camera))->secondaryTranslationScalar - secondaryX) * blend;
    }
    BlendEulerAngles(&(g_cachArmRotationA), &(((CachContextState *)(g_camera))->armEndRotationLeft), blend);
    BlendEulerAngles(&(g_cachArmRotationB), &(((CachContextState *)(g_camera))->armEndRotationRight), blend);
    CACH_GetSwayPositions(&eye, nullptr);
    eye.x += (((CachContextState *)(g_camera))->cameraAux.x - eye.x) * blend;
    eye.y += (((CachContextState *)(g_camera))->cameraAux.y - eye.y) * blend;
    eye.z += (((CachContextState *)(g_camera))->cameraAux.z - eye.z) * blend;
    if (((CachContextState *)(g_camera))->primaryTransform)
        ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position.x = primaryX;
    if (((CachContextState *)(g_camera))->secondaryTransform)
        ((Mt5Object *)(((CachContextState *)(g_camera))->secondaryTransform))->position.x = secondaryX;
    UpdateCameraPosAndRot();
    CACH_SetSwayPositions(&eye, &((CachContextState *)(g_camera))->targetPosition);
    return finished;
}

void BeginHingedExamination(Character *target) {
    float top;
    float bottom;
    float distance;
    if (InitializeExaminationTarget(target))
        return;
    if (((CachContextState *)(g_camera))->primaryTransform)
        ((CachContextState *)(g_camera))->target.y = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->rotation.y;
    if (((CachContextState *)(g_camera))->secondaryTransform)
        ((CachContextState *)(g_camera))->target.z = ((Mt5Object *)(((CachContextState *)(g_camera))->secondaryTransform))->rotation.y;
    ((CachContextState *)(g_camera))->targetPosition = ((CachContextState *)(g_camera))->modelBoundsCenterWorld;
    CHAR_GetPosition(((Character *)(g_cacheTemporaryCharacter)), &((CachContextState *)(g_camera))->eyePosition);
    ((CachContextState *)(g_camera))->eyePosition.y += 1.65f;
    top = SHEN_FMA(1.5f, ((CachContextState *)(g_camera))->halfExtents.y, ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y);
    if (((CachContextState *)(g_camera))->eyePosition.y > top)
        ((CachContextState *)(g_camera))->eyePosition.y = top;
    bottom = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y - ((CachContextState *)(g_camera))->halfExtents.y * 1.5f;
    if (bottom > ((CachContextState *)(g_camera))->eyePosition.y)
        ((CachContextState *)(g_camera))->eyePosition.y = bottom;
    distance = ((CachContextState *)(g_camera))->halfExtents.x * 2.0f;
    if (distance < 0.25f)
        distance = 0.25f;
    if (distance > 0.65f)
        distance = 0.65f;
    ((CachContextState *)(g_camera))->eyePosition.x = ((CachContextState *)(g_camera))->targetPosition.x - ((CachContextState *)(g_camera))->yawSine * distance;
    ((CachContextState *)(g_camera))->eyePosition.z = SHEN_FMA(distance, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->targetPosition.z);
    ((CachContextState *)(g_camera))->cameraAux = ((CachContextState *)(g_camera))->eyePosition;
}

void PlaceHingedExaminationHands() {
    float width;
    float lowest;
    Vector3 playerPosition;
    float height;
    float offsetX;
    float vertical;
    float depth;
    float stepLateral;
    float stepDepth;
    float stepScale;
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->child = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->child = nullptr;
    if (((CachContextState *)(g_camera))->primaryTransform)
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
    if (((CachContextState *)(g_camera))->secondaryTransform)
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    offsetX = 0.015f;
    vertical = depth = 0.0f;
    CACH_ApplyExaminationViewOffset(&CACH_LEFT_HAND.position, &((CachContextState *)(g_camera))->eye, -offsetX, vertical, depth);
    CACH_ApplyExaminationViewOffset(&CACH_RIGHT_HAND.position, &((CachContextState *)(g_camera))->acceleration, offsetX, vertical, depth);
    stepLateral = -0.04f;
    stepDepth = -0.04f;

    stepScale = 0.19999999f;
    CACH_LEFT_HAND.step.x =
        (-(stepLateral * ((CachContextState *)(g_camera))->yawCosine) - stepDepth * ((CachContextState *)(g_camera))->yawSine) * stepScale;
    CACH_LEFT_HAND.step.y = 0.0f;
    CACH_LEFT_HAND.step.z =
#if defined(SHENMUE_S1_SHC)
        (-(stepLateral * ((CachContextState *)(g_camera))->yawSine) + ((CachContextState *)(g_camera))->yawCosine * stepDepth) * stepScale;
#else
        SHEN_FMA(stepDepth, ((CachContextState *)(g_camera))->yawCosine, -(stepLateral * ((CachContextState *)(g_camera))->yawSine)) * stepScale;
#endif
    CACH_RIGHT_HAND.step.x =
        (stepLateral * ((CachContextState *)(g_camera))->yawCosine - stepDepth * ((CachContextState *)(g_camera))->yawSine) * stepScale;
    CACH_RIGHT_HAND.step.y = 0.0f;
    CACH_RIGHT_HAND.step.z =
        SHEN_FMA(((CachContextState *)(g_camera))->yawSine, stepLateral, stepDepth * ((CachContextState *)(g_camera))->yawCosine) * stepScale;
    width = ((CachContextState *)(g_camera))->halfExtents.x * 2.0f;
    depth = 0.19999999f;

    lowest = ((CachContextState *)(g_camera))->previousEye.y;
    if (lowest > ((CachContextState *)(g_camera))->eyePosition.y)
        lowest = ((CachContextState *)(g_camera))->eyePosition.y;
    lowest -= ((CachContextState *)(g_camera))->previousEye.y + 0.35f;
    CACH_ApplyExaminationViewOffset(
        &((CachContextState *)(g_camera))->handTargetLeft, &((CachContextState *)(g_camera))->previousEye, -width, lowest, depth);
    CACH_ApplyExaminationViewOffset((Vector3 *)&(*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[0], &((CachContextState *)(g_camera))->previousEye, width, lowest, depth);

    if (((CachContextState *)(g_camera))->primaryTransform)
        ((CachContextState *)(g_camera))->partAngleOffset[0] = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->rotation.y - 0x4e38;
    if (((CachContextState *)(g_camera))->secondaryTransform)
        ((CachContextState *)(g_camera))->partAngleOffset[1] = ((Mt5Object *)(((CachContextState *)(g_camera))->secondaryTransform))->rotation.y + 0x4e38;

    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->handTargetLeft);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->handTargetRight);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    MATRIX_CALL(RotateAroundY_Wrapper)(((CachContextState *)(g_camera))->yaw);
    Matrix4x4_Push(nullptr);
    MATRIX_CALL(RotateAroundY_Wrapper)(0x8000);

    CHAR_GetPosition(((Character *)(g_cacheTemporaryCharacter)), &playerPosition);
    height = (((CachContextState *)(g_camera))->targetPosition.y - playerPosition.y) + (-1.4f);
    if (height > 0.5f)
        height = 0.5f;
    if (height < -0.5f)
        height = -0.5f;

    ((CachContextState *)(g_camera))->armJointRotationLeft.x =
        ((CachContextState *)(g_camera))->armJointRotationRight.x = 0;
    ((CachContextState *)(g_camera))->armJointRotationLeft.y = ((CachContextState *)(g_camera))->yaw + 0x2aaa;
    ((CachContextState *)(g_camera))->armJointRotationRight.y = ((CachContextState *)(g_camera))->yaw + 0x5555;
    ((CachContextState *)(g_camera))->armJointRotationLeft.z =
        ((CachContextState *)(g_camera))->armJointRotationRight.z = (int32_t)((height * 40.0f + 90.0f) * 8192.0f / 45.0f) & 0xffff;
    ((CachContextState *)(g_camera))->armEndRotationLeft.x =
        ((CachContextState *)(g_camera))->armEndRotationRight.x = 0;
    ((CachContextState *)(g_camera))->armEndRotationLeft.y = ((CachContextState *)(g_camera))->yaw + 0x38e3;
    ((CachContextState *)(g_camera))->armEndRotationRight.y = ((CachContextState *)(g_camera))->yaw + 0x471c;
    ((CachContextState *)(g_camera))->armEndRotationLeft.z =
        ((CachContextState *)(g_camera))->armEndRotationRight.z = (int32_t)((height * 60.0f + 90.0f) * 8192.0f / 45.0f) & 0xffff;
    ((CachContextState *)(g_camera))->armRotationLeft.x =
        ((CachContextState *)(g_camera))->armRotationRight.x = 0;
    ((CachContextState *)(g_camera))->armRotationLeft.y =
        ((CachContextState *)(g_camera))->armRotationRight.y = ((CachContextState *)(g_camera))->yaw + 0x4000;
    ((CachContextState *)(g_camera))->armRotationLeft.z =
        ((CachContextState *)(g_camera))->armRotationRight.z = (int32_t)((height * 100.0f + 90.0f) * 8192.0f / 45.0f) & 0xffff;

    MATRIX_CALL(RotateAroundY_Wrapper)(0xb8e4);
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
    MATRIX_CALL(Pop)(1);
    MATRIX_CALL(RotateAroundY_Wrapper)(0x471c);
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationRight);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationLeft, &(((CachContextState *)(g_camera))->armJointRotationLeft));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationRight, &(((CachContextState *)(g_camera))->armJointRotationRight));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationLeft, &(((CachContextState *)(g_camera))->armEndRotationLeft));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationRight, &(((CachContextState *)(g_camera))->armEndRotationRight));
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armRotationLeft, 12);
    memcpy(&g_cachArmRotationB, &((CachContextState *)(g_camera))->armRotationRight, 12);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->armJointRotationLeft);
    memcpy(&((CachContextState *)(g_camera))->handRotationLeft, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &g_cachHandRotationA, &((CachContextState *)(g_camera))->handRotationLeft);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->armJointRotationRight);
    memcpy(&((CachContextState *)(g_camera))->handRotationRight, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    memcpy(&g_cachHandRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &g_cachHandRotationB, &((CachContextState *)(g_camera))->handRotationRight);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    MATRIX_CALL(Pop)(1);
}

void PlaceHandsForHingedRelease() {
    Vector3i *handRotationA;
    Vector3i *handRotationB;
    float reach;
    float firstHeight;
    float secondHeight;
    Vector3 playerPosition;
    register float height;
    float depth;
    if (((CachContextState *)(g_camera))->primaryTransform)
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
    if (((CachContextState *)(g_camera))->secondaryTransform)
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    reach = ((CachContextState *)(g_camera))->halfExtents.x * 5.0f;
    depth = 0.099999997f;
    firstHeight = (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[1] - ((CachContextState *)(g_camera))->eyePosition.y;
    CACH_ApplyExaminationViewOffset(&((CachContextState *)(g_camera))->handTargetLeft, &((CachContextState *)(g_camera))->eyePosition, -reach, firstHeight, depth);
    secondHeight = (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[1] - ((CachContextState *)(g_camera))->eyePosition.y;
    CACH_ApplyExaminationViewOffset(&((CachContextState *)(g_camera))->handTargetRight, &((CachContextState *)(g_camera))->eyePosition, reach, secondHeight, depth);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->handTargetLeft);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->handTargetRight);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    MATRIX_CALL(RotateAroundY_Wrapper)(((CachContextState *)(g_camera))->yaw);
    Matrix4x4_Push(nullptr);
    MATRIX_CALL(RotateAroundY_Wrapper)(0x8000);

    CHAR_GetPosition(((Character *)(g_cacheTemporaryCharacter)), &playerPosition);
    height = (((CachContextState *)(g_camera))->targetPosition.y - playerPosition.y) + (-1.4f);
    if (height > 0.5f)
        height = 0.5f;
    if (height < -0.5f)
        height = -0.5f;
    ((CachContextState *)(g_camera))->armJointRotationLeft.x =
        ((CachContextState *)(g_camera))->armJointRotationRight.x = 0;
    ((CachContextState *)(g_camera))->armJointRotationLeft.y = ((CachContextState *)(g_camera))->yaw + 0x238e;
    ((CachContextState *)(g_camera))->armJointRotationRight.y = ((CachContextState *)(g_camera))->yaw + 0x5c71;
    ((CachContextState *)(g_camera))->armJointRotationLeft.z =
        ((CachContextState *)(g_camera))->armJointRotationRight.z = (int32_t)((height * 40.0f + 90.0f) * 8192.0f / 45.0f) & 0xffff;
    ((CachContextState *)(g_camera))->armEndRotationLeft.x =
        ((CachContextState *)(g_camera))->armEndRotationRight.x = 0;
    ((CachContextState *)(g_camera))->armEndRotationLeft.y = ((CachContextState *)(g_camera))->yaw + 0x31c7;
    ((CachContextState *)(g_camera))->armEndRotationRight.y = ((CachContextState *)(g_camera))->yaw + 0x4e38;
    ((CachContextState *)(g_camera))->armEndRotationLeft.z =
        ((CachContextState *)(g_camera))->armEndRotationRight.z = (int32_t)((height * 60.0f + 90.0f) * 8192.0f / 45.0f) & 0xffff;
    ((CachContextState *)(g_camera))->armRotationLeft.x =
        ((CachContextState *)(g_camera))->armRotationRight.x = 0;
    ((CachContextState *)(g_camera))->armRotationLeft.y = ((CachContextState *)(g_camera))->yaw + 0x1c71;
    ((CachContextState *)(g_camera))->armRotationRight.y = ((CachContextState *)(g_camera))->yaw + 0x638e;
    ((CachContextState *)(g_camera))->armRotationLeft.z =
        ((CachContextState *)(g_camera))->armRotationRight.z = (int32_t)((height * 100.0f + 90.0f) * 8192.0f / 45.0f) & 0xffff;
    Matrix4x4_Push(nullptr);
    MATRIX_CALL(RotateAroundY_Wrapper)(-0x4e38);
    MATRIX_CALL(RotateAroundZ_Wrapper)(0x638e);
    MATRIX_CALL(RotateAroundY_Wrapper)(-0x1555);
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
    MATRIX_CALL(Pop)(1);
    MATRIX_CALL(RotateAroundY_Wrapper)(-0x4000);
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handRotationLeft);
    MATRIX_CALL(Pop)(1);
    Matrix4x4_Push(nullptr);
    MATRIX_CALL(RotateAroundY_Wrapper)(0x4e38);
    MATRIX_CALL(RotateAroundZ_Wrapper)(0x638e);
    MATRIX_CALL(RotateAroundY_Wrapper)(0x1555);
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationRight);
    MATRIX_CALL(Pop)(1);
    MATRIX_CALL(RotateAroundY_Wrapper)(0x4000);
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationRight);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationLeft, &(((CachContextState *)(g_camera))->armJointRotationLeft));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationRight, &(((CachContextState *)(g_camera))->armJointRotationRight));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationLeft, &(((CachContextState *)(g_camera))->armEndRotationLeft));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationRight, &(((CachContextState *)(g_camera))->armEndRotationRight));
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armJointRotationLeft, 12);
    memcpy(&g_cachArmRotationB, &((CachContextState *)(g_camera))->armJointRotationRight, 12);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    handRotationA = &g_cachHandRotationA;
    memcpy(handRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), handRotationA, &((CachContextState *)(g_camera))->handRotationLeft);
    memcpy(&((CachContextState *)(g_camera))->handBaseRotationLeft, handRotationA, 12);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    handRotationB = &g_cachHandRotationB;
    memcpy(handRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), handRotationB, &((CachContextState *)(g_camera))->handRotationRight);
    memcpy(&((CachContextState *)(g_camera))->handBaseRotationRight, handRotationB, 12);
    MATRIX_CALL(Pop)(1);
}
#endif

#if SHENMUE_IS_DEMO
void PlaceSlidingOrHingedExaminationHands() {
    bool sliding;
#if MATCHING
    volatile float depth;
#else
    float depth;
#endif
#if MATCHING
    volatile float lateral;
#else
    float lateral;
#endif
    float step;
    float width;
    float lowest;
    float handHeight;
    float distance;
    Vector3 playerPosition;
    float height;
    int32_t armLean;
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->transformLink = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->transformLink = nullptr;
    if (((CachContextState *)(g_camera))->primaryTransform)
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
    if (((CachContextState *)(g_camera))->secondaryTransform)
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    sliding = ((CachContextState *)(g_camera))->interactionType == 10 || ((CachContextState *)(g_camera))->interactionType == 11;
    depth = sliding ? -0.015f : 0.0f;
    lateral = sliding ? 0.0f : 0.015f;
    CACH_LEFT_HAND.position.x =
        (((CachContextState *)(g_camera))->eye.x - lateral * ((CachContextState *)(g_camera))->yawCosine) - depth * ((CachContextState *)(g_camera))->yawSine;
    CACH_LEFT_HAND.position.y = ((CachContextState *)(g_camera))->eye.y + 0.0f;
    CACH_LEFT_HAND.position.z = SHEN_FMA(
        depth, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->eye.z - lateral * ((CachContextState *)(g_camera))->yawSine);
    CACH_RIGHT_HAND.position.x =
        SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, lateral, ((CachContextState *)(g_camera))->acceleration.x) -
        depth * ((CachContextState *)(g_camera))->yawSine;
    CACH_RIGHT_HAND.position.y = ((CachContextState *)(g_camera))->acceleration.y + 0.0f;
    CACH_RIGHT_HAND.position.z = SHEN_FMA(depth, ((CachContextState *)(g_camera))->yawCosine,
        SHEN_FMA(lateral, ((CachContextState *)(g_camera))->yawSine, ((CachContextState *)(g_camera))->acceleration.z));
    step = sliding ? 0.0f : (-0.04f);
    CACH_LEFT_HAND.step.x =
        (-(step * ((CachContextState *)(g_camera))->yawCosine) - step * ((CachContextState *)(g_camera))->yawSine) * 0.19999999f;
    CACH_LEFT_HAND.step.y = 0.0f * 0.19999999f;
    CACH_LEFT_HAND.step.z =
        SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, step, -(step * ((CachContextState *)(g_camera))->yawSine)) * 0.19999999f;
    CACH_RIGHT_HAND.step.x =
        (step * ((CachContextState *)(g_camera))->yawCosine - step * ((CachContextState *)(g_camera))->yawSine) * 0.19999999f;
    CACH_RIGHT_HAND.step.y = 0.0f * 0.19999999f;
    CACH_RIGHT_HAND.step.z =
        SHEN_FMA(((CachContextState *)(g_camera))->yawSine, step, step * ((CachContextState *)(g_camera))->yawCosine) * 0.19999999f;
    width = sliding ? 0.1f : ((CachContextState *)(g_camera))->halfExtents.x * 2.0f;
    lowest = ((CachContextState *)(g_camera))->previousEye.y;
    if (lowest > ((CachContextState *)(g_camera))->eyePosition.y)
        lowest = ((CachContextState *)(g_camera))->eyePosition.y;
    handHeight = lowest - 0.35f;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[0] =
        (((CachContextState *)(g_camera))->previousEye.x - width * ((CachContextState *)(g_camera))->yawCosine) -
        0.19999999f * ((CachContextState *)(g_camera))->yawSine;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[1] = handHeight;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[2] = SHEN_FMA(0.19999999f, ((CachContextState *)(g_camera))->yawCosine,
        ((CachContextState *)(g_camera))->previousEye.z - width * ((CachContextState *)(g_camera))->yawSine);
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[0] =
        SHEN_FMA(width, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->previousEye.x) -
        0.19999999f * ((CachContextState *)(g_camera))->yawSine;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[1] = handHeight;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[2] = SHEN_FMA(0.19999999f, ((CachContextState *)(g_camera))->yawCosine,
        SHEN_FMA(((CachContextState *)(g_camera))->yawSine, width, ((CachContextState *)(g_camera))->previousEye.z));
    distance = ((CachContextState *)(g_camera))->halfExtents.x * 1.5f;
    if (((CachContextState *)(g_camera))->primaryTransform && ((CachContextState *)(g_camera))->secondaryTransform &&
        ((CachContextState *)(g_camera))->interactionType >= 10 && ((CachContextState *)(g_camera))->interactionType < 20)
        distance *= 0.5f;
    if (((CachContextState *)(g_camera))->primaryTransform) {
        Mt5Object *const part = ((CachContextState *)(g_camera))->primaryTransform;
        ((CachContextState *)(g_camera))->acceleration3.x = sliding ? part->position.x + distance : part->position.x;
        ((CachContextState *)(g_camera))->partAngleOffset[0] = part->rotation.y - (sliding ? 0 : 0x4e38);
    }
    if (((CachContextState *)(g_camera))->secondaryTransform) {
        Mt5Object *const part = ((CachContextState *)(g_camera))->secondaryTransform;
        ((CachContextState *)(g_camera))->smoothedInput.x = sliding ? part->position.x - distance : part->position.x;
        ((CachContextState *)(g_camera))->partAngleOffset[1] = part->rotation.y + (sliding ? 0 : 0x4e38);
    }
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->handTargetLeft);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->handTargetRight);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(((CachContextState *)(g_camera))->yaw)));
    Matrix4x4_Push(nullptr);
    Matrix4x4_RotateAroundY_Wrapper(0x8000);

    CHAR_GetPosition(((Character *)(g_cacheTemporaryCharacter)), &playerPosition);
    height = (((CachContextState *)(g_camera))->targetPosition.y - playerPosition.y) + (-1.4f);
    if (height > 0.5f)
        height = 0.5f;
    if (height < -0.5f)
        height = -0.5f;
    armLean = ((uint16_t)(((int32_t)((SHEN_FMA(height, 100.0f, 90.0f) * 8192.0f) / 45.0f))));
    if (((CachContextState *)(g_camera))->interactionType == 10 || ((CachContextState *)(g_camera))->interactionType == 11) {
        const int32_t jointLean = ((uint16_t)(((int32_t)((SHEN_FMA(height, 30.0f, 90.0f) * 8192.0f) / 45.0f))));
        {
    struct Vector3i initialValue0 = {0};
    initialValue0.x = 0;
    initialValue0.y = ((CachContextState *)(g_camera))->yaw + 0x38e3;
    initialValue0.z = jointLean;
    ((CachContextState *)(g_camera))->armJointRotationLeft = initialValue0;
}
        {
    struct Vector3i initialValue1 = {0};
    initialValue1.x = 0;
    initialValue1.y = ((CachContextState *)(g_camera))->yaw + 0x471c;
    initialValue1.z = jointLean;
    ((CachContextState *)(g_camera))->armJointRotationRight = initialValue1;
}
        {
    struct Vector3i initialValue2 = {0};
    initialValue2.x = 0;
    initialValue2.y = ((CachContextState *)(g_camera))->yaw + 0x238e;
    initialValue2.z = jointLean;
    ((CachContextState *)(g_camera))->armEndRotationLeft = initialValue2;
}
        {
    struct Vector3i initialValue3 = {0};
    initialValue3.x = 0;
    initialValue3.y = ((CachContextState *)(g_camera))->yaw + 0x5c71;
    initialValue3.z = jointLean;
    ((CachContextState *)(g_camera))->armEndRotationRight = initialValue3;
}
        {
    struct Vector3i initialValue4 = {0};
    initialValue4.x = 0;
    initialValue4.y = ((CachContextState *)(g_camera))->yaw + 0x4000;
    initialValue4.z = armLean;
    ((CachContextState *)(g_camera))->armRotationLeft = initialValue4;
}
        {
    struct Vector3i initialValue5 = {0};
    initialValue5.x = 0;
    initialValue5.y = ((CachContextState *)(g_camera))->yaw + 0x4000;
    initialValue5.z = armLean;
    ((CachContextState *)(g_camera))->armRotationRight = initialValue5;
}
        Matrix4x4_RotateAroundY_Wrapper(0xc38f);
        CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
        Matrix4x4_Pop(1);
        Matrix4x4_RotateAroundY_Wrapper(0x3c71);
    } else {
        const int32_t jointLean = ((uint16_t)(((int32_t)((SHEN_FMA(height, 40.0f, 90.0f) * 8192.0f) / 45.0f))));
        const int32_t endLean = ((uint16_t)(((int32_t)((SHEN_FMA(height, 60.0f, 90.0f) * 8192.0f) / 45.0f))));
        {
    struct Vector3i initialValue6 = {0};
    initialValue6.x = 0;
    initialValue6.y = ((CachContextState *)(g_camera))->yaw + 0x2aaa;
    initialValue6.z = jointLean;
    ((CachContextState *)(g_camera))->armJointRotationLeft = initialValue6;
}
        {
    struct Vector3i initialValue7 = {0};
    initialValue7.x = 0;
    initialValue7.y = ((CachContextState *)(g_camera))->yaw + 0x5555;
    initialValue7.z = jointLean;
    ((CachContextState *)(g_camera))->armJointRotationRight = initialValue7;
}
        {
    struct Vector3i initialValue8 = {0};
    initialValue8.x = 0;
    initialValue8.y = ((CachContextState *)(g_camera))->yaw + 0x38e3;
    initialValue8.z = endLean;
    ((CachContextState *)(g_camera))->armEndRotationLeft = initialValue8;
}
        {
    struct Vector3i initialValue9 = {0};
    initialValue9.x = 0;
    initialValue9.y = ((CachContextState *)(g_camera))->yaw + 0x471c;
    initialValue9.z = endLean;
    ((CachContextState *)(g_camera))->armEndRotationRight = initialValue9;
}
        {
    struct Vector3i initialValue10 = {0};
    initialValue10.x = 0;
    initialValue10.y = ((CachContextState *)(g_camera))->yaw + 0x4000;
    initialValue10.z = armLean;
    ((CachContextState *)(g_camera))->armRotationLeft = initialValue10;
}
        {
    struct Vector3i initialValue11 = {0};
    initialValue11.x = 0;
    initialValue11.y = ((CachContextState *)(g_camera))->yaw + 0x4000;
    initialValue11.z = armLean;
    ((CachContextState *)(g_camera))->armRotationRight = initialValue11;
}
        Matrix4x4_RotateAroundY_Wrapper(0xb8e4);
        CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
        Matrix4x4_Pop(1);
        Matrix4x4_RotateAroundY_Wrapper(0x471c);
    }
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationRight);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationLeft, &(((CachContextState *)(g_camera))->armJointRotationLeft));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationRight, &(((CachContextState *)(g_camera))->armJointRotationRight));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationLeft, &(((CachContextState *)(g_camera))->armEndRotationLeft));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationRight, &(((CachContextState *)(g_camera))->armEndRotationRight));
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armRotationLeft, 12);
    memcpy(&g_cachArmRotationB, &((CachContextState *)(g_camera))->armRotationRight, 12);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->armJointRotationLeft);
    memcpy(&((CachContextState *)(g_camera))->handRotationLeft, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &g_cachHandRotationA, &((CachContextState *)(g_camera))->handRotationLeft);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->armJointRotationRight);
    memcpy(&((CachContextState *)(g_camera))->handRotationRight, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    memcpy(&g_cachHandRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &g_cachHandRotationB, &((CachContextState *)(g_camera))->handRotationRight);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    Matrix4x4_Pop(1);
}

void PlaceHandsForSlidingOrHingedRelease() {
    Vector3 playerPosition;
    float height;
    int32_t armLean;
    if (((CachContextState *)(g_camera))->primaryTransform)
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
    if (((CachContextState *)(g_camera))->secondaryTransform)
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    if (((CachContextState *)(g_camera))->interactionType == 20 || ((CachContextState *)(g_camera))->interactionType == 21) {
        const float reach = -(((CachContextState *)(g_camera))->halfExtents.x * 5.0f);
        (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[0] =
            SHEN_FMA(reach, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->eyePosition.x) -
            0.1f * ((CachContextState *)(g_camera))->yawSine;
        (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[2] = SHEN_FMA(0.1f, ((CachContextState *)(g_camera))->yawCosine,
            SHEN_FMA(((CachContextState *)(g_camera))->yawSine, reach, ((CachContextState *)(g_camera))->eyePosition.z));
        (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[0] =
            (((CachContextState *)(g_camera))->eyePosition.x - reach * ((CachContextState *)(g_camera))->yawCosine) -
            0.1f * ((CachContextState *)(g_camera))->yawSine;
        (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[2] = SHEN_FMA(0.1f, ((CachContextState *)(g_camera))->yawCosine,
            ((CachContextState *)(g_camera))->eyePosition.z - reach * ((CachContextState *)(g_camera))->yawSine);
    }
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->handTargetLeft);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->handTargetRight);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(((CachContextState *)(g_camera))->yaw)));
    Matrix4x4_Push(nullptr);
    Matrix4x4_RotateAroundY_Wrapper(0x8000);

    CHAR_GetPosition(((Character *)(g_cacheTemporaryCharacter)), &playerPosition);
    height = (((CachContextState *)(g_camera))->targetPosition.y - playerPosition.y) + (-1.4f);
    if (height > 0.5f)
        height = 0.5f;
    if (height < -0.5f)
        height = -0.5f;
    armLean = ((uint16_t)(((int32_t)((SHEN_FMA(height, 100.0f, 90.0f) * 8192.0f) / 45.0f))));
    if (((CachContextState *)(g_camera))->interactionType == 10 || ((CachContextState *)(g_camera))->interactionType == 11) {
        const int32_t jointLean = ((uint16_t)(((int32_t)((SHEN_FMA(height, 30.0f, 90.0f) * 8192.0f) / 45.0f))));
        {
    struct Vector3i initialValue12 = {0};
    initialValue12.x = 0;
    initialValue12.y = ((CachContextState *)(g_camera))->yaw + 0x238e;
    initialValue12.z = jointLean;
    ((CachContextState *)(g_camera))->armJointRotationLeft = initialValue12;
}
        {
    struct Vector3i initialValue13 = {0};
    initialValue13.x = 0;
    initialValue13.y = ((CachContextState *)(g_camera))->yaw + 0x5c71;
    initialValue13.z = jointLean;
    ((CachContextState *)(g_camera))->armJointRotationRight = initialValue13;
}
        {
    struct Vector3i initialValue14 = {0};
    initialValue14.x = 0;
    initialValue14.y = ((CachContextState *)(g_camera))->yaw + 0x38e3;
    initialValue14.z = jointLean;
    ((CachContextState *)(g_camera))->armEndRotationLeft = initialValue14;
}
        {
    struct Vector3i initialValue15 = {0};
    initialValue15.x = 0;
    initialValue15.y = ((CachContextState *)(g_camera))->yaw + 0x471c;
    initialValue15.z = jointLean;
    ((CachContextState *)(g_camera))->armEndRotationRight = initialValue15;
}
        {
    struct Vector3i initialValue16 = {0};
    initialValue16.x = 0;
    initialValue16.y = ((CachContextState *)(g_camera))->yaw + 0x4000;
    initialValue16.z = armLean;
    ((CachContextState *)(g_camera))->armRotationLeft = initialValue16;
}
        {
    struct Vector3i initialValue17 = {0};
    initialValue17.x = 0;
    initialValue17.y = ((CachContextState *)(g_camera))->yaw + 0x4000;
    initialValue17.z = armLean;
    ((CachContextState *)(g_camera))->armRotationRight = initialValue17;
}
        Matrix4x4_Push(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(0xc38f);
        Matrix4x4_RotateAroundX_Wrapper(0x6aaa);
        CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
        Matrix4x4_Pop(1);
        Matrix4x4_RotateAroundY_Wrapper(0xc38f);
        Matrix4x4_RotateAroundX_Wrapper(0x1555);
        CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handRotationLeft);
        Matrix4x4_Pop(1);
        Matrix4x4_Push(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(0x3c71);
        Matrix4x4_RotateAroundX_Wrapper(0x9556);
        CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationRight);
        Matrix4x4_Pop(1);
        Matrix4x4_RotateAroundY_Wrapper(0x3c71);
        Matrix4x4_RotateAroundX_Wrapper(0xeaab);
    } else {
        const int32_t jointLean = ((uint16_t)(((int32_t)((SHEN_FMA(height, 40.0f, 90.0f) * 8192.0f) / 45.0f))));
        const int32_t endLean = ((uint16_t)(((int32_t)((SHEN_FMA(height, 60.0f, 90.0f) * 8192.0f) / 45.0f))));
        {
    struct Vector3i initialValue18 = {0};
    initialValue18.x = 0;
    initialValue18.y = ((CachContextState *)(g_camera))->yaw + 0x238e;
    initialValue18.z = jointLean;
    ((CachContextState *)(g_camera))->armJointRotationLeft = initialValue18;
}
        {
    struct Vector3i initialValue19 = {0};
    initialValue19.x = 0;
    initialValue19.y = ((CachContextState *)(g_camera))->yaw + 0x5c71;
    initialValue19.z = jointLean;
    ((CachContextState *)(g_camera))->armJointRotationRight = initialValue19;
}
        {
    struct Vector3i initialValue20 = {0};
    initialValue20.x = 0;
    initialValue20.y = ((CachContextState *)(g_camera))->yaw + 0x31c7;
    initialValue20.z = endLean;
    ((CachContextState *)(g_camera))->armEndRotationLeft = initialValue20;
}
        {
    struct Vector3i initialValue21 = {0};
    initialValue21.x = 0;
    initialValue21.y = ((CachContextState *)(g_camera))->yaw + 0x4e38;
    initialValue21.z = endLean;
    ((CachContextState *)(g_camera))->armEndRotationRight = initialValue21;
}
        {
    struct Vector3i initialValue22 = {0};
    initialValue22.x = 0;
    initialValue22.y = ((CachContextState *)(g_camera))->yaw + 0x1c71;
    initialValue22.z = armLean;
    ((CachContextState *)(g_camera))->armRotationLeft = initialValue22;
}
        {
    struct Vector3i initialValue23 = {0};
    initialValue23.x = 0;
    initialValue23.y = ((CachContextState *)(g_camera))->yaw + 0x638e;
    initialValue23.z = armLean;
    ((CachContextState *)(g_camera))->armRotationRight = initialValue23;
}
        Matrix4x4_Push(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(0xb1c8);
        Matrix4x4_RotateAroundZ_Wrapper(0x638e);
        Matrix4x4_RotateAroundY_Wrapper(0xeaab);
        CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
        Matrix4x4_Pop(1);
        Matrix4x4_RotateAroundY_Wrapper(0xc000);
        CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handRotationLeft);
        Matrix4x4_Pop(1);
        Matrix4x4_Push(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(0x4e38);
        Matrix4x4_RotateAroundZ_Wrapper(0x638e);
        Matrix4x4_RotateAroundY_Wrapper(0x1555);
        CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationRight);
        Matrix4x4_Pop(1);
        Matrix4x4_RotateAroundY_Wrapper(0x4000);
    }
    CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationRight);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationLeft, &(((CachContextState *)(g_camera))->armJointRotationLeft));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationRight, &(((CachContextState *)(g_camera))->armJointRotationRight));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationLeft, &(((CachContextState *)(g_camera))->armEndRotationLeft));
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationRight, &(((CachContextState *)(g_camera))->armEndRotationRight));
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armJointRotationLeft, 12);
    memcpy(&g_cachArmRotationB, &((CachContextState *)(g_camera))->armJointRotationRight, 12);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &g_cachHandRotationA, &((CachContextState *)(g_camera))->handRotationLeft);
    memcpy(&((CachContextState *)(g_camera))->handBaseRotationLeft, &g_cachHandRotationA, 12);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    memcpy(&g_cachHandRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &g_cachHandRotationB, &((CachContextState *)(g_camera))->handRotationRight);
    memcpy(&((CachContextState *)(g_camera))->handBaseRotationRight, &g_cachHandRotationB, 12);
    Matrix4x4_Pop(1);
}

int32_t PollSlidingOrHingedExamination() {
    Vector3 sampleTimes;
    int32_t result = 0;
    const int32_t phase = g_cameraGlobalState;
    switch (((CachContextState *)(g_camera))->state) {
    case 4:
        switch (phase) {
        case 0:
            UpdateHandMotData();
            shenStartObserveMode();
            camCtrlSetAnchorNodeTo(kTargetGripPoseDefault, 0.0f, nullptr);
            PlaceSlidingOrHingedExaminationHands();
            ++g_cameraGlobalState;
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                ApplySceneSplineAndRotationSetup();
                switch (((CachContextState *)(g_camera))->interactionType) {
                case 10:
                case 11:
                    camCtrlSetAnchorNodeTo(kExamineReachPoseType0, g_quadraticCurveRemaining * 0.7f, nullptr);
                    break;
                default:
                    camCtrlSetAnchorNodeTo(kExamineReachPose, g_quadraticCurveRemaining * 0.7f, nullptr);
                    break;
                }
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (AdjustCameraViewAndFoV()) {
                g_quadraticCurveRemaining = 10.0f;
                switch (((CachContextState *)(g_camera))->interactionType) {
                case 10:
                case 11:
                    camCtrlSetAnchorNodeTo(kExamineGraspPoseType0, 10.0f, ((CachContextState *)(g_camera))->chara);
                    break;
                default:
                    camCtrlSetAnchorNodeTo(kExamineGraspPose, 10.0f, nullptr);
                    break;
                }
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (camCtrlResetForLooped()) {
                if (g_globalSoundCommand) {
                    sondExecuteAICACommand(g_globalSoundCommand, 0, 0);
                    g_globalSoundCommand = 0;
                }
                CaptureSlidingGrip();
                g_quadraticCurveRemaining = 40.0f;
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            if (AdvanceSlidingOrHingedExaminationEnter()) {
                int16_t type;
                if (g_soundCommand) {
                    sondExecuteAICACommand(g_soundCommand, 0, 0);
                    g_soundCommand = 0;
                }
                type = ((CachContextState *)(g_camera))->interactionType;
                if (type == 10 || type == 11) {
                    g_quadraticCurveRemaining = 40.0f;
                    sampleTimes.x = 0.0f;
                    sampleTimes.y = g_quadraticCurveRemaining * 0.5f;
                    sampleTimes.z = g_quadraticCurveRemaining;
                    g_cachCurveAnchorA.acceleration = ((CachContextState *)(g_camera))->handTargetLeft;
                    HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorA)), 7, &g_cachCurveAnchorA.position);
                    SetCachCurveMiddlePoint(0.6f, &g_cachCurveAnchorA);
                    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorA);
                    g_cachCurveAnchorB.acceleration = ((CachContextState *)(g_camera))->handTargetRight;
                    HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorB)), 7, &g_cachCurveAnchorB.position);
                    SetCachCurveMiddlePoint(0.6f, &g_cachCurveAnchorB);
                    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorB);
                } else {
                    UpdateHandMotData();
                    ++g_cameraGlobalState;
                }
                ++g_cameraGlobalState;
            }
            break;
        case 5:
            if (ApplyRelativeSmoothedCameraPos()) {
                UpdateHandMotData();
                ++g_cameraGlobalState;
            }
            break;
        default:
            g_cameraGlobalState = -1;
            result = 1;
        }
        break;
    case 5:
        switch (phase) {
        case 0:
            if (camCtrlUpdateAccelTerm()) {
                const int16_t type = ((CachContextState *)(g_camera))->interactionType;
                g_quadraticCurveRemaining = type == 10 || type == 11 ? 40.0f : 20.0f;
                camCtrlSetAnchorNodeTo(kTargetPoseDefault, 0.0f, nullptr);
                PlaceHandsForSlidingOrHingedRelease();
                ++g_cameraGlobalState;
            }
            break;
        case 1:
            if (HND_IsPlaybackComplete(((HandModelWork *)(g_cameraAnchorA)))) {
                camCtrlSetAnchorNodeTo(kTargetPoseMode8, g_quadraticCurveRemaining * 0.5f, nullptr);
                sampleTimes.x = 0.0f;
                sampleTimes.y = g_quadraticCurveRemaining * 0.5f;
                sampleTimes.z = g_quadraticCurveRemaining;
                g_cachCurveAnchorA.acceleration = CACH_LEFT_HAND.position;
                HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorA)), 7, &g_cachCurveAnchorA.position);
                SetCachCurveMiddlePoint(0.3f, &g_cachCurveAnchorA);
                FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorA);
                g_cachCurveAnchorB.acceleration = CACH_RIGHT_HAND.position;
                HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorB)), 7, &g_cachCurveAnchorB.position);
                SetCachCurveMiddlePoint(0.3f, &g_cachCurveAnchorB);
                FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorB);
                ++g_cameraGlobalState;
            }
            break;
        case 2:
            if (ApplyRelativeSmoothedCameraPos()) {
                if (g_globalSoundCommand) {
                    sondExecuteAICACommand(g_globalSoundCommand, 0, 0);
                    g_globalSoundCommand = 0;
                }
                g_quadraticCurveRemaining = 40.0f;
                camCtrlSetAnchorNodeTo(kTargetGripPoseMode8, 20.0f, ((CachContextState *)(g_camera))->chara);
                CaptureSlidingGrip();
                ++g_cameraGlobalState;
            }
            break;
        case 3:
            if (AdvanceSlidingOrHingedExaminationReturn()) {
                if (g_soundCommand) {
                    sondExecuteAICACommand(g_soundCommand, 0, 0);
                    g_soundCommand = 0;
                }
                g_quadraticCurveRemaining = 40.0f;
                camCtrlSetAnchorNodeTo(kTargetPoseMode8, 20.0f, nullptr);
                ++g_cameraGlobalState;
            }
            break;
        case 4:
            UpdateWithCurve();
            ++g_cameraGlobalState;
            break;
        case 5:
            if (CalculateAndAdjustVectorsForCameraFieldOfView()) {
                UpdateHandMotData();
                shenEndObserveMode();
                ++g_cameraGlobalState;
            }
            break;
        default:
            ((CachContextState *)(g_camera))->state = 0;
            g_cameraGlobalState = -1;
            result = 1;
        }
        break;
    default:
        ((CachContextState *)(g_camera))->state = 0;
        result = 1;
    }
    return result;
}
#endif

#if SHENMUE_IS_S1
int32_t SwingExaminationPart() {
    int32_t primaryYaw;
    int32_t secondaryYaw;
    Vector3 eye;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    const float blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    if (((CachContextState *)(g_camera))->primaryTransform) {
        primaryYaw = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->rotation.y;
        primaryYaw += (float)CACH_GetSignedAngleDifference(((CachContextState *)(g_camera))->partAngleOffset[0], primaryYaw) * blend;
    }
    if (((CachContextState *)(g_camera))->secondaryTransform) {
        secondaryYaw = ((Mt5Object *)(((CachContextState *)(g_camera))->secondaryTransform))->rotation.y;
        secondaryYaw += (float)CACH_GetSignedAngleDifference(((CachContextState *)(g_camera))->partAngleOffset[1], secondaryYaw) * blend;
    }
    BlendEulerAngles(&(g_cachArmRotationA), &(((CachContextState *)(g_camera))->armEndRotationLeft), blend);
    BlendEulerAngles(&(g_cachArmRotationB), &(((CachContextState *)(g_camera))->armEndRotationRight), blend);
    CACH_GetSwayPositions(&eye, nullptr);
    eye.x += (((CachContextState *)(g_camera))->eyePosition.x - eye.x) * blend;
    eye.y += (((CachContextState *)(g_camera))->eyePosition.y - eye.y) * blend;
    eye.z += (((CachContextState *)(g_camera))->eyePosition.z - eye.z) * blend;
    if (((CachContextState *)(g_camera))->primaryTransform)
        ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->rotation.y = primaryYaw;
    if (((CachContextState *)(g_camera))->secondaryTransform)
        ((Mt5Object *)(((CachContextState *)(g_camera))->secondaryTransform))->rotation.y = secondaryYaw;
    UpdateCameraPosAndRot();
    CACH_SetSwayPositions(&eye, &((CachContextState *)(g_camera))->targetPosition);
    return finished;
}

int32_t SwingExaminationPartBack() {
    int32_t primaryYaw;
    int32_t secondaryYaw;
    Vector3 eye;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    const float blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    if (((CachContextState *)(g_camera))->primaryTransform) {
        primaryYaw = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->rotation.y;
        primaryYaw += (float)CACH_GetSignedAngleDifference(((CachContextState *)(g_camera))->target.y, primaryYaw) * blend;
    }
    if (((CachContextState *)(g_camera))->secondaryTransform) {
        secondaryYaw = ((Mt5Object *)(((CachContextState *)(g_camera))->secondaryTransform))->rotation.y;
        secondaryYaw += (float)CACH_GetSignedAngleDifference(((CachContextState *)(g_camera))->target.z, secondaryYaw) * blend;
    }
    BlendEulerAngles(&(g_cachArmRotationA), &(((CachContextState *)(g_camera))->armEndRotationLeft), blend);
    BlendEulerAngles(&(g_cachArmRotationB), &(((CachContextState *)(g_camera))->armEndRotationRight), blend);
    CACH_GetSwayPositions(&eye, nullptr);
    eye.x += (((CachContextState *)(g_camera))->cameraAux.x - eye.x) * blend;
    eye.y += (((CachContextState *)(g_camera))->cameraAux.y - eye.y) * blend;
    eye.z += (((CachContextState *)(g_camera))->cameraAux.z - eye.z) * blend;
    if (((CachContextState *)(g_camera))->primaryTransform)
        ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->rotation.y = primaryYaw;
    if (((CachContextState *)(g_camera))->secondaryTransform)
        ((Mt5Object *)(((CachContextState *)(g_camera))->secondaryTransform))->rotation.y = secondaryYaw;
    UpdateCameraPosAndRot();
    CACH_SetSwayPositions(&eye, &((CachContextState *)(g_camera))->targetPosition);
    return finished;
}
#endif

void BeginLiftedExamination(Character *target) {
#if !SHENMUE_IS_S1
    float ratio;
#endif
    Character *player;
#if SHENMUE_IS_S1
    CachModelBounds bounds;
    CachModelBounds *box;
    float *minX, *minY, *minZ;
    float *maxX, *maxY, *maxZ;
    Vector3 position;
    Vector3 scale;
    Vector3i rotation;
    Vector3i *angles;
    Vector3 *component;
    Vector3i *orientation;
#else
    Vector3 position;
    Vector3 *positionPointer;
    Vector3i rotation;
    float far;
    Mt5Object *part;
    CachModelBounds bounds;
#endif
    float eyeY;
    float dx;
    float dz;
    float distanceSquared;
#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
    float distance;
#endif
#if SHENMUE_IS_S1
    float magnitude;
    float ratio;
#endif
    if (InitializeExaminationTarget(target))
        return;

#if SHENMUE_IS_S1
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &position);
    angles = &rotation;
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, angles);
    CHAR_GetScale(((CachContextState *)(g_camera))->chara, &scale);
    CACH_NormalizeEulerAngles(angles);
    box = &bounds;
#else
    positionPointer = &position;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, positionPointer);
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, &rotation);
    CACH_NormalizeEulerAngles(&rotation);
    far = 9999.999f;
#endif
    if (g_cachModeFlags & 0x100U) {
        ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y = ((CachContextState *)(g_camera))->eye.y;
    } else {
        if (((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->child) {
            Matrix4x4_Push(nullptr);
            UnitCurrentMatrix();
#if SHENMUE_IS_S1
            Matrix4x4_Scale(scale.x, scale.y, scale.z);
#endif
            Matrix4x4_preTranslate((*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position)[0],
                (*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position)[1],
                (*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position)[2]);
#if SHENMUE_IS_S1
            orientation = &((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->rotation;
            Matrix4x4_SetViewMatrixFromEuler(orientation->x, orientation->y, orientation->z);
            Matrix4x4_Scale((*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->scale)[0],
                (*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->scale)[1],
                (*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->scale)[2]);
#else
            Matrix4x4_SetViewMatrixFromEuler(((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->rotation.x,
                ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->rotation.y,
                ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->rotation.z);
            if ((*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->scale)[0] != 1.0f ||
                (*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->scale)[1] != 1.0f ||
                (*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->scale)[2] != 1.0f)
                Matrix4x4_Scale((*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->scale)[0],
                    (*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->scale)[1],
                    (*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->scale)[2]);
#endif
            ((CachContextState *)(g_camera))->primaryTransform = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->child;
#if SHENMUE_IS_S1
            *(minX = &box->minimum.x) = *(minY = &box->minimum.y) = *(minZ = &box->minimum.z) = 9999.9990234375f;
            *(maxX = &box->maximum.x) = *(maxY = &box->maximum.y) = *(maxZ = &box->maximum.z) = -9999.9990234375f;
            ExpandExaminationBounds(((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform)), box);
            ((CachContextState *)(g_camera))->halfExtents.x = (*maxX - *minX) * 0.5f;
            ((CachContextState *)(g_camera))->halfExtents.y = (*maxY - *minY) * 0.5f;
            ((CachContextState *)(g_camera))->halfExtents.z = (*maxZ - *minZ) * 0.5f;
            UnitCurrentMatrix();
            Matrix4x4_preTranslate(position.x, position.y, position.z);
            Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
            Matrix4x4_preTranslate((*maxX + *minX) * 0.5f, (*maxY + *minY) * 0.5f,
                (*maxZ + *minZ) * 0.5f);
#else
            bounds.minimum.x = far;
            bounds.minimum.y = far;
            bounds.minimum.z = far;
            bounds.maximum.x = -far;
            bounds.maximum.y = -far;
            bounds.maximum.z = -far;
            ExpandExaminationBounds(((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform)), &bounds);
            ((CachContextState *)(g_camera))->halfExtents.x = (bounds.maximum.x - bounds.minimum.x) * 0.5f;
            ((CachContextState *)(g_camera))->halfExtents.y = (bounds.maximum.y - bounds.minimum.y) * 0.5f;
            ((CachContextState *)(g_camera))->halfExtents.z = (bounds.maximum.z - bounds.minimum.z) * 0.5f;
            UnitCurrentMatrix();
            Matrix4x4_preTranslate(positionPointer->x, positionPointer->y, positionPointer->z);
            Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
            Matrix4x4_preTranslate((bounds.maximum.x + bounds.minimum.x) * 0.5f, (bounds.maximum.y + bounds.minimum.y) * 0.5f,
                (bounds.maximum.z + bounds.minimum.z) * 0.5f);
#endif
            GetTranslation(&((CachContextState *)(g_camera))->modelBoundsCenterWorld);
            Matrix4x4_Pop(1);
        }
        ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y -= ((CachContextState *)(g_camera))->halfExtents.y;
    }
    ((CachContextState *)(g_camera))->appliedPosition.x = (*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position)[0];
    ((CachContextState *)(g_camera))->appliedPosition.y = (*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position)[1];
    ((CachContextState *)(g_camera))->appliedPosition.z = (*(float (*)[3])&((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position)[2];
    ((CachContextState *)(g_camera))->targetPosition = ((CachContextState *)(g_camera))->modelBoundsCenterWorld;
    player = ((Character *)(g_cacheTemporaryCharacter));
    CHAR_GetPosition(player, &((CachContextState *)(g_camera))->eyePosition);
    eyeY = ((CachContextState *)(g_camera))->eyePosition.y + 1.65f;
    if (eyeY > ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + ((CachContextState *)(g_camera))->halfExtents.y)
        eyeY = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + ((CachContextState *)(g_camera))->halfExtents.y;
    if (((CachContextState *)(g_camera))->modelBoundsCenterWorld.y - ((CachContextState *)(g_camera))->halfExtents.y > eyeY)
        eyeY = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y - ((CachContextState *)(g_camera))->halfExtents.y;
    CAME_GetEyePosition(&((CachContextState *)(g_camera))->eyePosition);
    ((CachContextState *)(g_camera))->eyePosition.y = eyeY;
    dx = ((CachContextState *)(g_camera))->eyePosition.x - ((CachContextState *)(g_camera))->targetPosition.x;
    dz = ((CachContextState *)(g_camera))->eyePosition.z - ((CachContextState *)(g_camera))->targetPosition.z;
#if SHENMUE_IS_S1
    if (0.0025f > (distanceSquared = SHEN_FMA(dx, dx, dz * dz))) {
        const float offset = 0.05f;
        dx = dz = offset;
        ((CachContextState *)(g_camera))->eyePosition.x = ((CachContextState *)(g_camera))->targetPosition.x + offset;
        ((CachContextState *)(g_camera))->eyePosition.z = ((CachContextState *)(g_camera))->targetPosition.z + offset;
        distanceSquared = 0.0025f;
    }
    ((CachContextState *)(g_camera))->yaw = ArcTan2Fixed(((CachContextState *)(g_camera))->eyePosition.x - ((CachContextState *)(g_camera))->targetPosition.x, ((CachContextState *)(g_camera))->eyePosition.z - ((CachContextState *)(g_camera))->targetPosition.z) & 0xffff;
    magnitude = SHEN_SQRT(distanceSquared);
#if defined(SHENMUE_S1_SHC)
    ratio = 0.39999998f / magnitude;
#else
    distance = 0.39999998f;
    ratio = distance / magnitude;
#endif
#else
    distanceSquared = SHEN_FMA(dx, dx, dz * dz);
    if (0.0025f > distanceSquared) {
        dx = 0.05f;
        dz = dx;
        ((CachContextState *)(g_camera))->eyePosition.x = ((CachContextState *)(g_camera))->targetPosition.x + dx;
        ((CachContextState *)(g_camera))->eyePosition.z = ((CachContextState *)(g_camera))->targetPosition.z + dx;
        distanceSquared = 0.0025f;
    }
    ((CachContextState *)(g_camera))->yaw = ((uint16_t)(Shenmue_Atan2Fixed(((CachContextState *)(g_camera))->targetPosition.x - ((CachContextState *)(g_camera))->eyePosition.x, ((CachContextState *)(g_camera))->targetPosition.z - ((CachContextState *)(g_camera))->eyePosition.z)));
    distance = 0.39999998f;
    ratio = distance / SHEN_SQRT(distanceSquared);
#endif
    ((CachContextState *)(g_camera))->eyePosition.x = SHEN_FMA(ratio, dx, ((CachContextState *)(g_camera))->targetPosition.x);
    ((CachContextState *)(g_camera))->eyePosition.y = ((CachContextState *)(g_camera))->targetPosition.y + 0.5f;
    ((CachContextState *)(g_camera))->eyePosition.z = SHEN_FMA(ratio, dz, ((CachContextState *)(g_camera))->targetPosition.z);
    if (!(g_cachModeFlags & 0x100U)) {
#if SHENMUE_IS_S1
        int32_t delta = ((uint16_t)(angles->y - ((int16_t)(((CachContextState *)(g_camera))->yaw))));
#else
        uint32_t delta = ((uint16_t)(rotation.y - ((int16_t)(((CachContextState *)(g_camera))->yaw))));
#endif
        if (delta >= 0x2000) {
            if (delta < 0x6000)
                delta -= 0x4000;
            else if (delta < 0xa000)
                delta -= 0x8000;
            else if (delta < 0xe000)
                delta -= 0xc000;
        }
        ((CachContextState *)(g_camera))->yaw = ((uint16_t)(delta + ((int16_t)(((CachContextState *)(g_camera))->yaw))));
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
        ((CachContextState *)(g_camera))->eyePosition.x = ((CachContextState *)(g_camera))->targetPosition.x - njSin(-((CachContextState *)(g_camera))->yaw) * 0.39999998f;
        ((CachContextState *)(g_camera))->eyePosition.z = ((CachContextState *)(g_camera))->targetPosition.z + njCos(-((CachContextState *)(g_camera))->yaw) * 0.39999998f;
#else
        ((CachContextState *)(g_camera))->eyePosition.x = ((CachContextState *)(g_camera))->targetPosition.x - njSin(-((CachContextState *)(g_camera))->yaw) * distance;
        ((CachContextState *)(g_camera))->eyePosition.z = SHEN_FMA(njCos(-((CachContextState *)(g_camera))->yaw), distance, ((CachContextState *)(g_camera))->targetPosition.z);
#endif
    }
    ((CachContextState *)(g_camera))->cameraAux = ((CachContextState *)(g_camera))->eyePosition;
    ((CachContextState *)(g_camera))->yawSine = njSin(-((CachContextState *)(g_camera))->yaw);
    ((CachContextState *)(g_camera))->yawCosine = njCos(-((CachContextState *)(g_camera))->yaw);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
#if SHENMUE_IS_S1
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(-((CachContextState *)(g_camera))->yaw)));
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
    Matrix4x4_Scale(scale.x, scale.y, scale.z);
#else
    njRotateY(nullptr, -((CachContextState *)(g_camera))->yaw);
    Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
#endif
#if SHENMUE_IS_S1
    if (((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->parent) {
        component = &((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->parent->position;
        Matrix4x4_preTranslate(component->x, component->y, component->z);
        angles = &((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->parent->rotation;
        Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
        component = &((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->parent->scale;
        Matrix4x4_Scale(component->x, component->y, component->z);
    }
    *(minX = &box->minimum.x) = *(minY = &box->minimum.y) = *(minZ = &box->minimum.z) = 9999.9990234375f;
    *(maxX = &box->maximum.x) = *(maxY = &box->maximum.y) = *(maxZ = &box->maximum.z) = -9999.9990234375f;
    ExpandExaminationBounds(((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform)), box);
    if (*minX < *maxX) {
        ((CachContextState *)(g_camera))->halfExtents.x = (*maxX - *minX) * 0.5f;
        ((CachContextState *)(g_camera))->halfExtents.y = (*maxY - *minY) * 0.5f;
        ((CachContextState *)(g_camera))->halfExtents.z = (*maxZ - *minZ) * 0.5f;
    }
#else
    part = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform));
    if (part->parent) {
        const Mt5Object *const parent = part->parent;
        Matrix4x4_preTranslate((*(float (*)[3])&parent->position)[0], (*(float (*)[3])&parent->position)[1], (*(float (*)[3])&parent->position)[2]);
        Matrix4x4_SetViewMatrixFromEuler(parent->rotation.x, parent->rotation.y, parent->rotation.z);
        if ((*(float (*)[3])&parent->scale)[0] != 1.0f || (*(float (*)[3])&parent->scale)[1] != 1.0f || (*(float (*)[3])&parent->scale)[2] != 1.0f)
            Matrix4x4_Scale((*(float (*)[3])&parent->scale)[0], (*(float (*)[3])&parent->scale)[1], (*(float (*)[3])&parent->scale)[2]);
    }
    bounds.minimum.x = far;
    bounds.minimum.y = far;
    bounds.minimum.z = far;
    bounds.maximum.x = -far;
    bounds.maximum.y = -far;
    bounds.maximum.z = -far;
    ExpandExaminationBounds(part, &bounds);
    if (bounds.minimum.x < bounds.maximum.x) {
        ((CachContextState *)(g_camera))->halfExtents.x = (bounds.maximum.x - bounds.minimum.x) * 0.5f;
        ((CachContextState *)(g_camera))->halfExtents.y = (bounds.maximum.y - bounds.minimum.y) * 0.5f;
        ((CachContextState *)(g_camera))->halfExtents.z = (bounds.maximum.z - bounds.minimum.z) * 0.5f;
    }
#endif
    Matrix4x4_Pop(1);
#if SHENMUE_IS_DEMO
    ((CachContextState *)(g_camera))->savedPlayerOpacity = player->renderOpacity;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootPosition);
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootRotation);
    ((CachContextState *)(g_camera))->attachmentOpacity = 1.0f;
    ((CachContextState *)(g_camera))->analogDelta.y = 0.0f;
    ((CachContextState *)(g_camera))->analogDelta.x = 0.0f;
#endif
}

void PlaceLiftedExaminationHands() {
    Vector3i *handRotationA;
    Vector3i *handRotationB;
    float drop;
    float reach;
    int32_t yaw;
    int32_t characterYaw;
    float depth;
#if SHENMUE_IS_S1
    CachContextState *context;
    float side;
    float lift;
#else
    float intermediateDepth;
    float intermediateReach;
#endif
    Matrix4x4_Push(nullptr);
#if SHENMUE_IS_S1
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->child = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->child = nullptr;
#else
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->transformLink = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->transformLink = nullptr;
#endif
    if (g_cachModeFlags & 0x100U) {
#if SHENMUE_IS_S1
        if (g_cachModeFlags & 0x2000U)
            CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
        else
            CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
#else
        CHAR_SetMotionFlags(((Character *)((g_cachModeFlags & 0x2000U) ? g_cameraTargetEntity : g_shenmueCamera0)), 3, 1);
#endif
    } else {
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    }
#if SHENMUE_IS_S1
    ((CachContextState *)(g_camera))->armEndRotationRight.x = 0xe38;
    ((CachContextState *)(g_camera))->armEndRotationLeft.x = -((CachContextState *)(g_camera))->armEndRotationRight.x;
#else
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0] = 0xe38;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[0] = -0xe38;
#endif
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[1] =
        ((CachContextState *)(g_camera))->yaw + 0x4000;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[2] = 0x4000;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[0];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[1];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[2] + -0x71c;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[1];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[2] + -0x71c;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[0];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[1];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[2] + -0x2000;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[1];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[2] + -0x2000;
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationRight);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationLeft);
    Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationRight);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationLeft, &((CachContextState *)(g_camera))->armJointRotationLeft);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationRight, &((CachContextState *)(g_camera))->armJointRotationRight);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationLeft, &((CachContextState *)(g_camera))->armEndRotationLeft);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationRight, &((CachContextState *)(g_camera))->armEndRotationRight);
#if SHENMUE_IS_S1
    side = 0.19999999f;
    depth = 0.19999999f;
    context = ((CachContextState *)(g_camera));
    drop = ((CachContextState *)(g_camera))->previousEye.y;
    if (drop > ((CachContextState *)(g_camera))->eyePosition.y)
        drop = context->eyePosition.y;
    drop -= ((CachContextState *)(g_camera))->previousEye.y + 0.35f;
    CACH_ApplyExaminationViewOffset(&((CachContextState *)(g_camera))->handTargetLeft, &context->previousEye, -side, drop, depth);
    CACH_ApplyExaminationViewOffset(
        (Vector3 *)&(*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[0], &((CachContextState *)(g_camera))->previousEye, side, drop, depth);
#else
    drop = ((CachContextState *)(g_camera))->previousEye.y;
    if (((CachContextState *)(g_camera))->eyePosition.y < drop)
        drop = ((CachContextState *)(g_camera))->eyePosition.y;
    drop -= 0.35f;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[0] =
        (((CachContextState *)(g_camera))->previousEye.x - 0.19999999f * ((CachContextState *)(g_camera))->yawCosine) -
        0.19999999f * ((CachContextState *)(g_camera))->yawSine;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[1] = drop;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[2] = SHEN_FMA(0.19999999f, ((CachContextState *)(g_camera))->yawCosine,
        ((CachContextState *)(g_camera))->previousEye.z - 0.19999999f * ((CachContextState *)(g_camera))->yawSine);
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[0] =
        SHEN_FMA(0.19999999f, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->previousEye.x) -
        0.19999999f * ((CachContextState *)(g_camera))->yawSine;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[1] = drop;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[2] = SHEN_FMA(0.19999999f, ((CachContextState *)(g_camera))->yawCosine,
        SHEN_FMA(0.19999999f, ((CachContextState *)(g_camera))->yawSine, ((CachContextState *)(g_camera))->previousEye.z));
#endif
#if SHENMUE_IS_S1
    context = ((CachContextState *)(g_camera));
    if (g_cachModeFlags & 0x100U) {
        float height = 0.015f;
        float depth = -0.02f;
        side = 0.0f;
        CACH_ApplyExaminationViewOffset(&CACH_HAND_LEFT(context).position, &context->eye, -side, height, depth);
        CACH_ApplyExaminationViewOffset(&CACH_RIGHT_HAND.position, &((CachContextState *)(g_camera))->eye, side, height, depth);
    } else {
        const float width = context->halfExtents.x + 0.02f;
        float height = context->halfExtents.y;
        float depth = -0.034999997f;
        if (height < 0.03f)
            height = 0.03f;
        CACH_ApplyExaminationViewOffset(&CACH_HAND_LEFT(context).position, &context->targetPosition, -width, height, depth);
        CACH_ApplyExaminationViewOffset(
            &CACH_RIGHT_HAND.position, &((CachContextState *)(g_camera))->targetPosition, width, height, depth);
    }
#else
    if (g_cachModeFlags & 0x100U) {
        const float height = 0.015f;
        const float depth = -0.02f;
        CACH_LEFT_HAND.position.x =
            (((CachContextState *)(g_camera))->eye.x - 0.0f * ((CachContextState *)(g_camera))->yawCosine) - depth * ((CachContextState *)(g_camera))->yawSine;
        CACH_LEFT_HAND.position.y = ((CachContextState *)(g_camera))->eye.y + height;
        CACH_LEFT_HAND.position.z = SHEN_FMA(
            depth, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->eye.z - 0.0f * ((CachContextState *)(g_camera))->yawSine);
        CACH_RIGHT_HAND.position.x =
            SHEN_FMA(0.0f, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->eye.x) -
            depth * ((CachContextState *)(g_camera))->yawSine;
        CACH_RIGHT_HAND.position.y = ((CachContextState *)(g_camera))->eye.y + height;
        CACH_RIGHT_HAND.position.z = SHEN_FMA(depth, ((CachContextState *)(g_camera))->yawCosine,
            SHEN_FMA(0.0f, ((CachContextState *)(g_camera))->yawSine, ((CachContextState *)(g_camera))->eye.z));
    } else {
        const float width = ((CachContextState *)(g_camera))->halfExtents.x + 0.02f;
        float height = ((CachContextState *)(g_camera))->halfExtents.y;
        if (height < 0.03f)
            height = 0.03f;
        CACH_LEFT_HAND.position.x =
            (((CachContextState *)(g_camera))->targetPosition.x - width * ((CachContextState *)(g_camera))->yawCosine) -
            (-0.035f) * ((CachContextState *)(g_camera))->yawSine;
        CACH_LEFT_HAND.position.y = ((CachContextState *)(g_camera))->targetPosition.y + height;
        CACH_LEFT_HAND.position.z = SHEN_FMA((-0.035f), ((CachContextState *)(g_camera))->yawCosine,
            ((CachContextState *)(g_camera))->targetPosition.z - width * ((CachContextState *)(g_camera))->yawSine);
        CACH_RIGHT_HAND.position.x =
            SHEN_FMA(width, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->targetPosition.x) -
            (-0.035f) * ((CachContextState *)(g_camera))->yawSine;
        CACH_RIGHT_HAND.position.y = ((CachContextState *)(g_camera))->targetPosition.y + height;
        CACH_RIGHT_HAND.position.z = SHEN_FMA((-0.035f), ((CachContextState *)(g_camera))->yawCosine,
            SHEN_FMA(width, ((CachContextState *)(g_camera))->yawSine, ((CachContextState *)(g_camera))->targetPosition.z));
    }
#endif
    reach = ((CachContextState *)(g_camera))->halfExtents.x * 3.0f;
    if (reach < 1.0f)
        reach = 1.0f;
    depth = ((CachContextState *)(g_camera))->halfExtents.z;
    if (g_cachModeFlags & 0x2000U)
        reach = -reach;
    UnitCurrentMatrix();
    Matrix4x4_preTranslate(((CachContextState *)(g_camera))->appliedPosition.x, ((CachContextState *)(g_camera))->appliedPosition.y,
        ((CachContextState *)(g_camera))->appliedPosition.z);
    yaw = ((CachContextState *)(g_camera))->yaw;
    characterYaw = charaGetWorldYaw(((CachContextState *)(g_camera))->chara);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw + characterYaw)));
    Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate(reach, 0.099999995f, depth);
    GetTranslation(&((CachContextState *)(g_camera))->acceleration3);
#if SHENMUE_IS_S1
    depth *= 0.099999995f;
    reach *= 0.099999995f;
    lift = 0.059999992f;
    Matrix4x4_Pop(1);
    Matrix4x4_preTranslate(reach, lift, depth);
#else
    intermediateDepth = depth * 0.099999995f;
    intermediateReach = reach * 0.099999995f;
    Matrix4x4_Pop(1);
    Matrix4x4_preTranslate(intermediateReach, 0.059999992f, intermediateDepth);
#endif
    GetTranslation(&((CachContextState *)(g_camera))->smoothedInput);
    if (g_cachModeFlags & 0x100U) {
        UnitCurrentMatrix();
#if SHENMUE_IS_S1
        Matrix4x4_RotateAroundY_Wrapper(((CachContextState *)(g_camera))->yaw);
#else
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(((CachContextState *)(g_camera))->yaw)));
#endif
        if (g_cachModeFlags & 0x2000U) {
            Matrix4x4_RotateAroundY_Wrapper(0x8000);
            (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[0] = 0x7555;
            (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[1] = -0x238e;
        } else {
            (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[0] = -0x7555;
            (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[1] = 0x238e;
        }
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[2] = -0x4aaa;
        Matrix4x4_SetViewMatrixFromEuler((*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[0], (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[1],
            (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[2]);
        CACH_ExtractEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
    } else {
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[0] = 0;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[1] = ((CachContextState *)(g_camera))->yaw + 0x4000;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[2] = 0;
        CACH_NormalizeEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
    }
#if SHENMUE_IS_S1
    memcpy(&((CachContextState *)(g_camera))->handBaseRotationRight, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
#else
    ((CachContextState *)(g_camera))->handBaseRotationRight = ((CachContextState *)(g_camera))->handBaseRotationLeft;
#endif
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armJointRotationLeft, 12);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->handTargetLeft);
    handRotationA = &g_cachHandRotationA;
    memcpy(handRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    memcpy(&((CachContextState *)(g_camera))->handRotationLeft, handRotationA, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), handRotationA, &((CachContextState *)(g_camera))->handRotationLeft);
    memcpy(&g_cachArmRotationB, &((CachContextState *)(g_camera))->armJointRotationRight, 12);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->handTargetRight);
    handRotationB = &g_cachHandRotationB;
    memcpy(handRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    memcpy(&((CachContextState *)(g_camera))->handRotationRight, handRotationB, 12);
    ResolveCompositeTransformEuler(
        ((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), handRotationB, &((CachContextState *)(g_camera))->handRotationRight);
    Matrix4x4_Pop(1);
}

void PlaceHandsForLiftedRelease() {
    if (g_cachModeFlags & 0x100U) {
        if (g_cachModeFlags & 0x2000U)
            CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
        else
            CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    } else {
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    }
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &CACH_LEFT_HAND.position);
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armJointRotationLeft, 12);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CACH_ApplyCompositeHandRotation(
        ((HandModelWork *)(g_cameraAnchorA)), (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[0], (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[1], (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[2]);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    memcpy(&((CachContextState *)(g_camera))->handRotationLeft, &g_cachHandRotationA, 12);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &CACH_RIGHT_HAND.position);
    memcpy(&g_cachArmRotationB, &((CachContextState *)(g_camera))->armJointRotationRight, 12);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    CACH_ApplyCompositeHandRotation(
        ((HandModelWork *)(g_cameraAnchorB)), (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[0], (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[1], (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[2]);
    memcpy(&g_cachHandRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    memcpy(&((CachContextState *)(g_camera))->handRotationRight, &g_cachHandRotationB, 12);
}

void CaptureLiftedPartTransformRecursive(Mt5Object *node, Matrix4x4 *primary) {
    while (true) {
        if (node->sibling)
            Matrix4x4_Push(nullptr);
        Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
#if SHENMUE_IS_S1
        Matrix4x4_SetViewMatrixFromEuler(node->rotation.x, node->rotation.y, node->rotation.z);
        Matrix4x4_Scale(node->scale.x, node->scale.y, node->scale.z);
#else
        Matrix4x4_SetViewMatrixFromEuler(node->rotation.x, node->rotation.y, node->rotation.z);
        if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f)
            Matrix4x4_Scale(node->scale.x, node->scale.y, node->scale.z);
#endif
        if (node == ((CachContextState *)(g_camera))->primaryTransform)
            GetMatrix(primary);
        if (node->child)
            CaptureLiftedPartTransformRecursive(node->child, primary);
        if (!node->sibling)
            return;
        Matrix4x4_Pop(1);
        node = node->sibling;
    }
}

void CaptureLiftedExaminationGrip() {
    Matrix4x4 primary;
    Vector3 position;
    Vector3i *rotationPointer;
    Vector3i rotation;
    Matrix4x4_Push(nullptr);

    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &position);
    rotationPointer = &rotation;
#if SHENMUE_IS_S1
    CACH_GET_EXAMINATION_ROTATION(((CachContextState *)(g_camera))->chara, rotationPointer);
#else
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, rotationPointer);
#endif
    CACH_NormalizeEulerAngles(rotationPointer);
    UnitCurrentMatrix();

    GetMatrix(&primary);
    Matrix4x4_preTranslate(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(rotationPointer->x, rotationPointer->y, rotationPointer->z);
#if SHENMUE_IS_S1
    CaptureLiftedPartTransformRecursive(*((Mt5Object **)(((uintptr_t)(((CachContextState *)(g_camera))->chara)) + offsetof(Character, model))), &primary);
#else
    CaptureLiftedPartTransformRecursive(((Mt5Object *)(((CachContextState *)(g_camera))->chara->attachmentControl)), &primary);
#endif
    Matrix4x4_Invert(&primary);
    CHAR_GetPosition(((Character *)(g_cameraTargetEntity)), &position);
    LoadMatrix(&primary);
    Matrix4x4_preTranslate(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(g_cachArmRotationA.x, g_cachArmRotationA.y, g_cachArmRotationA.z);
    GetMatrix(&((CachContextState *)(g_camera))->primaryAuthoredTransform);
    CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), &((CachContextState *)(g_camera))->handBaseRotationLeft);
    CHAR_GetPosition(((Character *)(g_shenmueCamera0)), &position);
    LoadMatrix(&primary);
    Matrix4x4_preTranslate(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(g_cachArmRotationB.x, g_cachArmRotationB.y, g_cachArmRotationB.z);
    GetMatrix(&((CachContextState *)(g_camera))->secondaryAuthoredTransform);
    CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), &((CachContextState *)(g_camera))->handBaseRotationRight);
    Matrix4x4_Pop(1);
}

void UpdateLiftedExaminationTransforms() {
    Matrix4x4 primary;
    Vector3 position;
    Vector3i *rotationPointer;
    Vector3i rotation;
    Matrix4x4_Push(nullptr);

    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &position);
    rotationPointer = &rotation;
#if SHENMUE_IS_S1
    CACH_GET_EXAMINATION_ROTATION(((CachContextState *)(g_camera))->chara, rotationPointer);
#else
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, rotationPointer);
#endif
    CACH_NormalizeEulerAngles(rotationPointer);
    UnitCurrentMatrix();

    GetMatrix(&primary);
    Matrix4x4_preTranslate(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(rotationPointer->x, rotationPointer->y, rotationPointer->z);
#if SHENMUE_IS_S1
    CaptureLiftedPartTransformRecursive(*((Mt5Object **)(((uintptr_t)(((CachContextState *)(g_camera))->chara)) + offsetof(Character, model))), &primary);
#else
    CaptureLiftedPartTransformRecursive(((Mt5Object *)(((CachContextState *)(g_camera))->chara->attachmentControl)), &primary);
#endif
    LoadMatrix(&primary);
    Matrix4x4_Multiply(&((CachContextState *)(g_camera))->primaryAuthoredTransform);
    GetTranslation(&position);
    CACH_ExtractEulerAngles(rotationPointer);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &position);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), rotationPointer);
    LoadMatrix(&primary);
    Matrix4x4_Multiply(&((CachContextState *)(g_camera))->secondaryAuthoredTransform);
    GetTranslation(&position);
    CACH_ExtractEulerAngles(rotationPointer);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &position);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), rotationPointer);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    CACH_RebaseHandRotation(((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &g_cachArmRotationA, &g_cachHandRotationA);
#if SHENMUE_IS_S1
    memcpy(&g_cachHandRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
#else
    g_cachHandRotationB = ((CachContextState *)(g_camera))->handBaseRotationRight;
#endif
    CACH_RebaseHandRotation(((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &g_cachArmRotationB, &g_cachHandRotationB);
    Matrix4x4_Pop(1);
}

void FitLiftedExaminationViewCurves() {
#if SHENMUE_IS_S1
    float times[3];
    Vector3 *sample;
    CachQuadraticCurve *curve;
    g_quadraticCurveRemaining = 40.0f;
    sample = (Vector3 *)times;
    times[0] = 0.0f;
    times[1] = g_quadraticCurveRemaining * 0.79999995f;
    times[2] = g_quadraticCurveRemaining;
#if defined(SHENMUE_S1_SHC)
    g_cachCurveAnchorA.acceleration = ((CachContextState *)(g_camera))->acceleration3;
    curve = &g_cachCurveAnchorA;
#else
    curve = &g_cachCurveAnchorA;
    curve->acceleration = ((CachContextState *)(g_camera))->acceleration3;
#endif
    curve->velocity = ((CachContextState *)(g_camera))->smoothedInput;
    {
    Vector3 *const position = &curve->position;
    position->x = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position.x;
    position->y = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position.y;
    position->z = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position.z;
    }
    FitCachQuadraticCurve(sample, curve);
    times[0] = -g_quadraticCurveRemaining;
    times[1] = 0.0f;
    curve = &g_cachCurveStart;
    CACH_GetSwayPositions(&curve->acceleration, nullptr);
    {
    Vector3 *const velocity = &curve->velocity;
    velocity->x = ((CachContextState *)(g_camera))->targetPosition.x - (((CachContextState *)(g_camera))->halfExtents.z * ((CachContextState *)(g_camera))->yawSine) * 1.19999993f;
    velocity->y = SHEN_FMA(1.5f, ((CachContextState *)(g_camera))->halfExtents.y, ((CachContextState *)(g_camera))->eyePosition.y);
    velocity->z = SHEN_FMA(1.19999993f, ((CachContextState *)(g_camera))->halfExtents.z * ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->targetPosition.z);
    }
    curve->position = curve->acceleration;
    FitCachQuadraticCurve(sample, curve);
#else
    Vector3 sampleTimes;
    g_quadraticCurveRemaining = 50.0f;
    sampleTimes.x = 0.0f;
    sampleTimes.y = g_quadraticCurveRemaining * 0.8f;
    sampleTimes.z = g_quadraticCurveRemaining;
    g_cachCurveAnchorA.acceleration = ((CachContextState *)(g_camera))->acceleration3;
    g_cachCurveAnchorA.velocity = ((CachContextState *)(g_camera))->smoothedInput;
    g_cachCurveAnchorA.position = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position;
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorA);
    sampleTimes.x = -g_quadraticCurveRemaining;
    sampleTimes.y = 0.0f;
    g_cachCurveStart.acceleration = g_cachSwayEye;
    g_cachCurveStart.velocity.x = ((CachContextState *)(g_camera))->targetPosition.x - (((CachContextState *)(g_camera))->halfExtents.z * ((CachContextState *)(g_camera))->yawSine) * 1.2f;
    g_cachCurveStart.velocity.y = SHEN_FMA(1.5f, ((CachContextState *)(g_camera))->halfExtents.y, ((CachContextState *)(g_camera))->eyePosition.y);
    g_cachCurveStart.velocity.z = SHEN_FMA(1.2f, ((CachContextState *)(g_camera))->halfExtents.z * ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->targetPosition.z);
    g_cachCurveStart.position = g_cachCurveStart.acceleration;
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveStart);
#endif
}

int32_t AdvanceLiftedExaminationEnter() {
    float blend;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 part;
    Vector3 eye;
    EvaluateCachCurve(g_quadraticCurveRemaining, &part, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    BlendEulerAngles(&(g_cachArmRotationA), &((CachContextState *)(g_camera))->armEndRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), &((CachContextState *)(g_camera))->armEndRotationRight, blend);
#if SHENMUE_IS_S1
    ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position = part;
#else
    memcpy(&(((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position), &(part), sizeof(((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position));
#endif
    UpdateLiftedExaminationTransforms();
#if SHENMUE_IS_S1
    CACH_SetSwayPositions(&eye, &((CachContextState *)(g_camera))->targetPosition);
#else
    g_cachSwayEye = eye;
    g_cachSwayTarget = ((CachContextState *)(g_camera))->targetPosition;
#endif
#if SHENMUE_IS_DEMO
    if (finished)
        FinishLiftedExaminationEnter();
#endif
    return finished;
}

void FinishLiftedExaminationEnter() {
    memcpy(&((CachContextState *)(g_camera))->armEndRotationLeft, &((CachContextState *)(g_camera))->armJointRotationLeft, 12);
    memcpy(&((CachContextState *)(g_camera))->armJointRotationLeft, &g_cachArmRotationA, 12);
    CHAR_GetPosition(((Character *)(g_cameraTargetEntity)), &CACH_LEFT_HAND.position);
    CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), &((CachContextState *)(g_camera))->handBaseRotationLeft);
    CACH_NormalizeEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
    memcpy(&((CachContextState *)(g_camera))->armEndRotationRight, &((CachContextState *)(g_camera))->armJointRotationRight, 12);
    memcpy(&((CachContextState *)(g_camera))->armJointRotationRight, &g_cachArmRotationB, 12);
    CHAR_GetPosition(((Character *)(g_shenmueCamera0)), &CACH_RIGHT_HAND.position);
    CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), &((CachContextState *)(g_camera))->handBaseRotationRight);
    CACH_NormalizeEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationRight);
}

void FitLiftedExaminationReturnCurves() {
#if SHENMUE_IS_S1
    float times[3];
    Vector3 *sample;
    CachQuadraticCurve *curve;
    g_quadraticCurveRemaining = 40.0f;
    times[0] = 0.0f;
    times[1] = g_quadraticCurveRemaining * 0.19999999f;
    times[2] = g_quadraticCurveRemaining;
#if defined(SHENMUE_S1_SHC)
    g_cachCurveAnchorA.acceleration = ((CachContextState *)(g_camera))->appliedPosition;
    curve = &g_cachCurveAnchorA;
#else
    curve = &g_cachCurveAnchorA;
    curve->acceleration = ((CachContextState *)(g_camera))->appliedPosition;
#endif
    curve->velocity = ((CachContextState *)(g_camera))->smoothedInput;
    {
    Vector3 *const position = &curve->position;
    position->x = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position.x;
    position->y = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position.y;
    position->z = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position.z;
    }
    sample = (Vector3 *)times;
    FitCachQuadraticCurve(sample, curve);
    times[0] = -g_quadraticCurveRemaining;
    times[1] = 0.0f;
    curve = &g_cachCurveStart;
    CACH_GetSwayPositions(&curve->acceleration, nullptr);
    curve->velocity = ((CachContextState *)(g_camera))->cameraAux;
    curve->position = curve->acceleration;
    FitCachQuadraticCurve(sample, curve);
#else
    Vector3 sampleTimes;
    g_quadraticCurveRemaining = 50.0f;
    sampleTimes.x = 0.0f;
    sampleTimes.y = g_quadraticCurveRemaining * 0.19999999f;
    sampleTimes.z = g_quadraticCurveRemaining;
    g_cachCurveAnchorA.acceleration = ((CachContextState *)(g_camera))->appliedPosition;
    g_cachCurveAnchorA.velocity = ((CachContextState *)(g_camera))->smoothedInput;
    g_cachCurveAnchorA.position = ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position;
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorA);
    sampleTimes.x = -g_quadraticCurveRemaining;
    sampleTimes.y = 0.0f;
    g_cachCurveStart.acceleration = g_cachSwayEye;
    g_cachCurveStart.velocity = ((CachContextState *)(g_camera))->cameraAux;
    g_cachCurveStart.position = g_cachCurveStart.acceleration;
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveStart);
#endif
}

int32_t AdvanceLiftedExaminationReturn() {
    float blend;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 part;
    Vector3 eye;
    EvaluateCachCurve(g_quadraticCurveRemaining, &part, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    BlendEulerAngles(&(g_cachArmRotationA), &((CachContextState *)(g_camera))->armEndRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), &((CachContextState *)(g_camera))->armEndRotationRight, blend);
    ((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform))->position = part;
    UpdateLiftedExaminationTransforms();
#if SHENMUE_IS_S1
    CACH_SetSwayPositions(&eye, &((CachContextState *)(g_camera))->targetPosition);
#else
    g_cachSwayEye = eye;
    g_cachSwayTarget = ((CachContextState *)(g_camera))->targetPosition;
#endif
    return finished;
}

#if SHENMUE_IS_S1
void BeginTakenExamination(Character *target) {
    if (InitializeExaminationTarget(target))
        return;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->appliedPosition);
    ((CachContextState *)(g_camera))->targetPosition = ((CachContextState *)(g_camera))->modelBoundsCenterWorld;
    ((CachContextState *)(g_camera))->targetPosition.y += ((CachContextState *)(g_camera))->halfExtents.y;
    CHAR_GetPosition(((Character *)(g_cacheTemporaryCharacter)), &((CachContextState *)(g_camera))->eyePosition);
    if ((((CachContextState *)(g_camera))->eyePosition.y += 1.65f) > ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + ((CachContextState *)(g_camera))->halfExtents.y)
        ((CachContextState *)(g_camera))->eyePosition.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + ((CachContextState *)(g_camera))->halfExtents.y;
    if (((CachContextState *)(g_camera))->modelBoundsCenterWorld.y - ((CachContextState *)(g_camera))->halfExtents.y > ((CachContextState *)(g_camera))->eyePosition.y)
        ((CachContextState *)(g_camera))->eyePosition.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y - ((CachContextState *)(g_camera))->halfExtents.y;
    ((CachContextState *)(g_camera))->eyePosition.x = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.x - ((CachContextState *)(g_camera))->yawSine * 0.65f;
    ((CachContextState *)(g_camera))->eyePosition.z = SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, 0.65f, ((CachContextState *)(g_camera))->modelBoundsCenterWorld.z);
    ((CachContextState *)(g_camera))->cameraAux = ((CachContextState *)(g_camera))->eyePosition;
    if (((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + ((CachContextState *)(g_camera))->halfExtents.y > ((CachContextState *)(g_camera))->cameraAux.y)
        ((CachContextState *)(g_camera))->cameraAux.y = ((((CachContextState *)(g_camera))->cameraAux.y + ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y) + ((CachContextState *)(g_camera))->halfExtents.y) * 0.5f;
}
#endif

#if SHENMUE_IS_DEMO
void BeginTakenExamination(Character *target) {
float distance;
    if (InitializeExaminationTarget(target))
        return;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->appliedPosition);
    ((CachContextState *)(g_camera))->targetPosition = ((CachContextState *)(g_camera))->modelBoundsCenterWorld;
    ((CachContextState *)(g_camera))->targetPosition.y += ((CachContextState *)(g_camera))->halfExtents.y;
    CHAR_GetPosition(((Character *)(g_cacheTemporaryCharacter)), &((CachContextState *)(g_camera))->eyePosition);
    ((CachContextState *)(g_camera))->eyePosition.y += 1.65f;
    if (((CachContextState *)(g_camera))->eyePosition.y > ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + ((CachContextState *)(g_camera))->halfExtents.y)
        ((CachContextState *)(g_camera))->eyePosition.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + ((CachContextState *)(g_camera))->halfExtents.y;
    if (((CachContextState *)(g_camera))->modelBoundsCenterWorld.y - ((CachContextState *)(g_camera))->halfExtents.y > ((CachContextState *)(g_camera))->eyePosition.y)
        ((CachContextState *)(g_camera))->eyePosition.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y - ((CachContextState *)(g_camera))->halfExtents.y;
    distance = 0.59999996f;
    ((CachContextState *)(g_camera))->eyePosition.x = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.x - ((CachContextState *)(g_camera))->yawSine * distance;
    ((CachContextState *)(g_camera))->eyePosition.z = SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, distance, ((CachContextState *)(g_camera))->modelBoundsCenterWorld.z);
    ((CachContextState *)(g_camera))->cameraAux = ((CachContextState *)(g_camera))->eyePosition;
    if (((CachContextState *)(g_camera))->cameraAux.y < ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + ((CachContextState *)(g_camera))->halfExtents.y)
        ((CachContextState *)(g_camera))->cameraAux.y = ((((CachContextState *)(g_camera))->cameraAux.y + ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y) + ((CachContextState *)(g_camera))->halfExtents.y) * 0.5f;
    ((CachContextState *)(g_camera))->savedPlayerOpacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootPosition);
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootRotation);
    ((CachContextState *)(g_camera))->attachmentOpacity = 1.0f;
    ((CachContextState *)(g_camera))->analogDelta.y = 0.0f;
    ((CachContextState *)(g_camera))->analogDelta.x = 0.0f;
}
#endif

#if SHENMUE_IS_S1
void PlaceTakenExaminationHands() {
    float rise;
    int32_t pitch;
    float depth;
    float drop;
    float inset;
    float top;
    float side;
    Vector3i *left;
    Vector3i *right;
    Vector3i *rotation;
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->child = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->child = nullptr;
    if (g_cachModeFlags & 0x2000U)
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
    else
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    rise = ((((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + ((CachContextState *)(g_camera))->halfExtents.y) - ((CachContextState *)(g_camera))->eyePosition.y) + 0.1f;
    if (rise > 0.5f)
        rise = 0.5f;
    if (-0.5f > rise)
        rise = -0.5f;
    pitch = ((int32_t)((SHEN_FMA(rise, 100.0f, 90.0f) * 8192.0f) / 45.0f)) & 0xffff;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[0] = pitch;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[1] = ((CachContextState *)(g_camera))->yaw - 0x238e;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[2] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0] = -pitch;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[1] = ((CachContextState *)(g_camera))->yaw + 0xa38e;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[2] = 0;
    CACH_NormalizeEulerAngles(&((CachContextState *)(g_camera))->armEndRotationLeft);
    CACH_NormalizeEulerAngles((Vector3i *)&(*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0]);
    left = &g_cachArmRotationA;
    left->x = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[0];
    left->y = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[1];
    left->z = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[2];
    right = &g_cachArmRotationB;
    right->x = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0];
    right->y = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[1];
    right->z = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[2];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[0] - 0x2000;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[1];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[2];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0] + 0x2000;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[1];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[2];
    Vector3_RotateVectorWithinLimits(&(((CachContextState *)(g_camera))->armRotationLeft), &(((CachContextState *)(g_camera))->armJointRotationLeft));
    Vector3_RotateVectorWithinLimits(&(((CachContextState *)(g_camera))->armRotationRight), &(((CachContextState *)(g_camera))->armJointRotationRight));
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), left);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), right);
    side = kCachHandTargetDepth;
    {
        const CachContextState *const context = ((CachContextState *)(g_camera));
        drop = context->previousEye.y;
        if (drop > context->eyePosition.y)
            drop = context->eyePosition.y;
    }
    depth = kCachHandTargetDepth;
    drop -= ((CachContextState *)(g_camera))->previousEye.y + kCachHandTargetDrop;
    CACH_ApplyExaminationViewOffset(&((CachContextState *)(g_camera))->handTargetLeft, &((CachContextState *)(g_camera))->previousEye, -side, drop, depth);
    CACH_ApplyExaminationViewOffset(&((CachContextState *)(g_camera))->handTargetRight, &((CachContextState *)(g_camera))->previousEye, side, drop, depth);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->handTargetLeft);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->handTargetRight);
    inset = kCachTakenHandInset;
    top = ((CachContextState *)(g_camera))->halfExtents.y;
    CACH_ApplyExaminationViewOffset(&CACH_LEFT_HAND.position, &((CachContextState *)(g_camera))->modelBoundsCenterWorld, -inset, top, -inset);
    CACH_ApplyExaminationViewOffset(&CACH_RIGHT_HAND.position, &((CachContextState *)(g_camera))->modelBoundsCenterWorld, inset, top, -inset);
    side = ((CachContextState *)(g_camera))->halfExtents.x * 3.0f;
    if (side < 1.0f)
        side = 1.0f;
    if (g_cachModeFlags & 0x2000U)
        side = -side;
    CACH_ApplyExaminationViewOffset(&((CachContextState *)(g_camera))->acceleration3, &((CachContextState *)(g_camera))->appliedPosition, side, -kCachHandTargetDepth, 0.15f);
    CACH_ApplyExaminationViewOffset(&((CachContextState *)(g_camera))->smoothedInput, &((CachContextState *)(g_camera))->appliedPosition, side * 0.07f, kCachTakenTargetHeight, kCachTakenNearDepth);
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[0] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[1] = 0x1555;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[2] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[0] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[1] = -0x1555;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[2] = 0;
    rotation = &((CachContextState *)(g_camera))->handBaseRotationLeft;
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), rotation->x, rotation->y, rotation->z);
    rotation = &((CachContextState *)(g_camera))->handBaseRotationRight;
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), rotation->x, rotation->y, rotation->z);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    memcpy(&((CachContextState *)(g_camera))->handRotationLeft, &g_cachHandRotationA, 12);
    memcpy(&g_cachHandRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    memcpy(&((CachContextState *)(g_camera))->handRotationRight, &g_cachHandRotationB, 12);
}
#endif

#if SHENMUE_IS_DEMO
void PlaceTakenExaminationHands() {
    float rise;
    uint16_t pitch;
    float drop;
#if MATCHING
    volatile float inset;
#else
    float inset;
#endif
    float top;
    float side;
    Vector3i *rotation;
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->transformLink = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->transformLink = nullptr;
    CHAR_SetMotionFlags(((Character *)((g_cachModeFlags & 0x2000U) ? g_cameraTargetEntity : g_shenmueCamera0)), 3, 1);
    rise = ((((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + ((CachContextState *)(g_camera))->halfExtents.y) - ((CachContextState *)(g_camera))->eyePosition.y) + kCachHandTargetInset;
    if (rise > 0.5f)
        rise = 0.5f;
    if (-0.5f > rise)
        rise = -0.5f;
    pitch = ((uint16_t)(((int32_t)((SHEN_FMA(rise, 100.0f, 90.0f) * 8192.0f) / 45.0f))));
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[0] = pitch;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[1] = ((CachContextState *)(g_camera))->yaw - 0x238e;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[2] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0] = -((int32_t)(pitch));
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[1] = ((CachContextState *)(g_camera))->yaw + 0xa38e;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[2] = 0;
    CACH_NormalizeEulerAngles(&((CachContextState *)(g_camera))->armEndRotationLeft);
    CACH_NormalizeEulerAngles(&((CachContextState *)(g_camera))->armEndRotationRight);
    g_cachArmRotationA = ((CachContextState *)(g_camera))->armEndRotationLeft;
    ((CachContextState *)(g_camera))->armJointRotationLeft = g_cachArmRotationA;
    g_cachArmRotationB = ((CachContextState *)(g_camera))->armEndRotationRight;
    ((CachContextState *)(g_camera))->armJointRotationRight = g_cachArmRotationB;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[0] - 0x2000;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[1];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[2];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0] + 0x2000;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[1];
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[2];
    Vector3_RotateVectorWithinLimits(&(((CachContextState *)(g_camera))->armRotationLeft), &(((CachContextState *)(g_camera))->armJointRotationLeft));
    Vector3_RotateVectorWithinLimits(&(((CachContextState *)(g_camera))->armRotationRight), &(((CachContextState *)(g_camera))->armJointRotationRight));
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    drop = ((CachContextState *)(g_camera))->previousEye.y;
    if (drop > ((CachContextState *)(g_camera))->eyePosition.y)
        drop = ((CachContextState *)(g_camera))->eyePosition.y;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[0] = (((CachContextState *)(g_camera))->previousEye.x - kCachHandTargetDepth * ((CachContextState *)(g_camera))->yawCosine) - kCachHandTargetDepth * ((CachContextState *)(g_camera))->yawSine;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[1] = drop - kCachHandTargetDrop;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[2] = SHEN_FMA(kCachHandTargetDepth, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->previousEye.z - kCachHandTargetDepth * ((CachContextState *)(g_camera))->yawSine);
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[0] = SHEN_FMA(kCachHandTargetDepth, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->previousEye.x) - kCachHandTargetDepth * ((CachContextState *)(g_camera))->yawSine;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[1] = drop - kCachHandTargetDrop;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[2] = SHEN_FMA(kCachHandTargetDepth, ((CachContextState *)(g_camera))->yawCosine, SHEN_FMA(kCachHandTargetDepth, ((CachContextState *)(g_camera))->yawSine, ((CachContextState *)(g_camera))->previousEye.z));
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->handTargetLeft);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->handTargetRight);
    inset = kCachTakenHandInset;
    top = ((CachContextState *)(g_camera))->halfExtents.y;
    CACH_LEFT_HAND.position.x =
        (((CachContextState *)(g_camera))->modelBoundsCenterWorld.x - inset * ((CachContextState *)(g_camera))->yawCosine) -
            (-inset) * ((CachContextState *)(g_camera))->yawSine;
    CACH_LEFT_HAND.position.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + top;
    CACH_LEFT_HAND.position.z = SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, -inset,
        ((CachContextState *)(g_camera))->modelBoundsCenterWorld.z - inset * ((CachContextState *)(g_camera))->yawSine);
    CACH_RIGHT_HAND.position.x = SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, inset,
        ((CachContextState *)(g_camera))->modelBoundsCenterWorld.x) - (-inset) * ((CachContextState *)(g_camera))->yawSine;
    CACH_RIGHT_HAND.position.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + top;
    CACH_RIGHT_HAND.position.z =
        SHEN_FMA(-inset, ((CachContextState *)(g_camera))->yawCosine,
            SHEN_FMA(inset, ((CachContextState *)(g_camera))->yawSine, ((CachContextState *)(g_camera))->modelBoundsCenterWorld.z));
    side = ((CachContextState *)(g_camera))->halfExtents.x * 3.0f;
    if (side < 1.0f)
        side = 1.0f;
    if (g_cachModeFlags & 0x2000U)
        side = -side;
    ((CachContextState *)(g_camera))->acceleration3.x = SHEN_FMA(side, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->appliedPosition.x) - kCachTakenTargetDepth * ((CachContextState *)(g_camera))->yawSine;
    ((CachContextState *)(g_camera))->acceleration3.y = ((CachContextState *)(g_camera))->appliedPosition.y + -kCachHandTargetDepth;
    ((CachContextState *)(g_camera))->acceleration3.z = SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, kCachTakenTargetDepth, SHEN_FMA(side, ((CachContextState *)(g_camera))->yawSine, ((CachContextState *)(g_camera))->appliedPosition.z));
    side *= kCachTakenLateralScale;
    ((CachContextState *)(g_camera))->smoothedInput.x = SHEN_FMA(side, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->appliedPosition.x) - kCachTakenNearDepth * ((CachContextState *)(g_camera))->yawSine;
    ((CachContextState *)(g_camera))->smoothedInput.y = ((CachContextState *)(g_camera))->appliedPosition.y + kCachTakenTargetHeight;
    ((CachContextState *)(g_camera))->smoothedInput.z = SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, kCachTakenNearDepth, SHEN_FMA(((CachContextState *)(g_camera))->yawSine, side, ((CachContextState *)(g_camera))->appliedPosition.z));
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[0] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[1] = 0x1555;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[2] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[0] = 0;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[1] = -0x1555;
    (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[2] = 0;
    rotation = &((CachContextState *)(g_camera))->handBaseRotationLeft;
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), rotation->x, rotation->y, rotation->z);
    rotation = &((CachContextState *)(g_camera))->handBaseRotationRight;
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), rotation->x, rotation->y, rotation->z);
    memcpy(&(g_cachHandRotationA), &(((CachContextState *)(g_camera))->handBaseRotationLeft), sizeof(g_cachHandRotationA));
    memcpy(&(((CachContextState *)(g_camera))->handRotationLeft), &(g_cachHandRotationA), sizeof(((CachContextState *)(g_camera))->handRotationLeft));
    memcpy(&(g_cachHandRotationB), &(((CachContextState *)(g_camera))->handBaseRotationRight), sizeof(g_cachHandRotationB));
    memcpy(&(((CachContextState *)(g_camera))->handRotationRight), &(g_cachHandRotationB), sizeof(((CachContextState *)(g_camera))->handRotationRight));
}
#endif

void PlaceHandsForTakenRelease() {
    Vector3i *rotation;
    if (((int16_t)g_cachModeFlags) & 0x2000)
        CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
    else
        CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &CACH_LEFT_HAND.position);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &CACH_RIGHT_HAND.position);
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armJointRotationLeft, 12);
    memcpy(&g_cachArmRotationB, &(*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0], 12);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    rotation = &((CachContextState *)(g_camera))->handBaseRotationLeft;
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), rotation->x, rotation->y, rotation->z);
    rotation = &((CachContextState *)(g_camera))->handBaseRotationRight;
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), rotation->x, rotation->y, rotation->z);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    memcpy(&((CachContextState *)(g_camera))->handRotationLeft, &g_cachHandRotationA, 12);
    memcpy(&g_cachHandRotationB, &(*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[0], 12);
    memcpy(&((CachContextState *)(g_camera))->handRotationRight.x, &g_cachHandRotationB, 12);
}

void FitTakenExaminationViewCurves() {
    Vector3 sampleTimes;
    Vector3 *times;
#if SHENMUE_IS_S1
    float *middle;
    float *last;
#endif
    CachQuadraticCurve *curve;
    CachQuadraticCurve *end;
#if SHENMUE_IS_DEMO
    g_quadraticCurveRemaining = 50.0f;
#else
    g_quadraticCurveRemaining = 40.0f;
#endif
    times = &sampleTimes;
#if SHENMUE_IS_S1
    middle = &times->y;
    last = &times->z;
    times->x = 0.0f;
    *middle = g_quadraticCurveRemaining * kCachExaminationReachDurationScale;
    *last = g_quadraticCurveRemaining;
#else
    times->x = 0.0f;
    times->y = g_quadraticCurveRemaining * kCachExaminationReachDurationScale;
    times->z = g_quadraticCurveRemaining;
#endif
    curve = &g_cachCurveAnchorA;
    curve->acceleration = ((CachContextState *)(g_camera))->acceleration3;
    curve->velocity = ((CachContextState *)(g_camera))->smoothedInput;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &curve->position);
    FitCachQuadraticCurve(times, curve);
#if SHENMUE_IS_S1
    *middle = g_quadraticCurveRemaining * 0.5f;
#else
    times->y = g_quadraticCurveRemaining * 0.5f;
#endif
    curve = &g_cachCurveStart;
    end = &g_cachCurveEnd;
#if SHENMUE_IS_S1
    CACH_GetSwayPositions(&curve->position, &end->position);
#else
    memcpy(&(curve->position), &(g_cachSwayEye), sizeof(curve->position));
    end->position = g_cachSwayTarget;
#endif
    curve->acceleration.x = ((CachContextState *)(g_camera))->eyePosition.x;
    curve->acceleration.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y;
    curve->acceleration.z = ((CachContextState *)(g_camera))->eyePosition.z;
    SetCachCurveMiddlePoint(kCachHeldCurveMiddle, curve);
    FitCachQuadraticCurve(times, curve);
    end->acceleration.x = ((CachContextState *)(g_camera))->targetPosition.x;
    end->acceleration.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y;
    end->acceleration.z = ((CachContextState *)(g_camera))->targetPosition.z;
    SetCachCurveMiddlePoint(kCachHeldCurveMiddle, end);
    FitCachQuadraticCurve(times, end);
}

#if SHENMUE_IS_S1
int32_t AdvanceTakenExaminationEnter() {
    float blend;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 position;
    Vector3 eye;
    Vector3 target;
    EvaluateCachCurve(g_quadraticCurveRemaining, &position, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(g_quadraticCurveRemaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    BlendEulerAngles(&(g_cachArmRotationA), &((CachContextState *)(g_camera))->armEndRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), (Vector3i *)&(*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0], blend);
    CHAR_SetWorldPosition(((CachContextState *)(g_camera))->chara, &position);
    camCtrlUpdateMatrixStack();
    CACH_SetSwayPositions(&eye, &target);
    return finished;
}
#endif

void FitTakenExaminationReturnCurves() {
    Vector3 sampleTimes;
    Vector3 *times = &sampleTimes;
    float *const middle = &times->y;
    float *const end = &times->z;
#if SHENMUE_IS_DEMO
    g_quadraticCurveRemaining = 50.0f;
#else
    g_quadraticCurveRemaining = 40.0f;
#endif
    times->x = 0.0f;
    *middle = g_quadraticCurveRemaining * kCachHeldCurveMiddle;
    *end = g_quadraticCurveRemaining;
    g_cachCurveAnchorA.acceleration = ((CachContextState *)(g_camera))->appliedPosition;
    g_cachCurveAnchorA.velocity = ((CachContextState *)(g_camera))->smoothedInput;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &g_cachCurveAnchorA.position);
    FitCachQuadraticCurve(times, &g_cachCurveAnchorA);
    *middle = g_quadraticCurveRemaining * 0.5f;
#if SHENMUE_IS_S1
    CACH_GetSwayPositions(&g_cachCurveStart.position, &g_cachCurveEnd.position);
#else
    g_cachCurveStart.position = g_cachSwayEye;
    g_cachCurveEnd.position = g_cachSwayTarget;
#endif
    g_cachCurveStart.acceleration = ((CachContextState *)(g_camera))->cameraAux;
    SetCachCurveMiddlePoint(kCachHeldCurveMiddle, &g_cachCurveStart);
    FitCachQuadraticCurve(times, &g_cachCurveStart);
    g_cachCurveEnd.acceleration = ((CachContextState *)(g_camera))->targetPosition;
    SetCachCurveMiddlePoint(kCachHeldCurveMiddle, &g_cachCurveEnd);
    FitCachQuadraticCurve(times, &g_cachCurveEnd);
}

#if SHENMUE_IS_S1
int32_t AdvanceTakenExaminationReturn() {
    float blend;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 position;
    Vector3 eye;
    Vector3 target;
    EvaluateCachCurve(g_quadraticCurveRemaining, &position, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(g_quadraticCurveRemaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    BlendEulerAngles(&(g_cachArmRotationA), &((CachContextState *)(g_camera))->armEndRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), (Vector3i *)&(*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0], blend);
    CHAR_SetWorldPosition(((CachContextState *)(g_camera))->chara, &position);
    camCtrlUpdateMatrixStack();
    CACH_SetSwayPositions(&eye, &target);
    return finished;
}
#endif

void BeginFramedExamination(Character *target) {
    float distance;
    if (InitializeExaminationTarget(target))
        return;
    if (((CachContextState *)(g_camera))->halfExtents.x > 0.35f)
        g_cachModeFlags |= 0x200U;
    else
        g_cachModeFlags &= ~0x200;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->appliedPosition);
    ((CachContextState *)(g_camera))->targetPosition = ((CachContextState *)(g_camera))->modelBoundsCenterWorld;
    {
    CHAR_GetPosition(((Character *)(g_cacheTemporaryCharacter)), &((CachContextState *)(g_camera))->eyePosition);
    if ((((CachContextState *)(g_camera))->eyePosition.y += 1.65f) >
        ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + ((CachContextState *)(g_camera))->halfExtents.y)
        ((CachContextState *)(g_camera))->eyePosition.y =
            ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + ((CachContextState *)(g_camera))->halfExtents.y;
    if (((CachContextState *)(g_camera))->modelBoundsCenterWorld.y - ((CachContextState *)(g_camera))->halfExtents.y >
        ((CachContextState *)(g_camera))->eyePosition.y)
        ((CachContextState *)(g_camera))->eyePosition.y =
            ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y - ((CachContextState *)(g_camera))->halfExtents.y;
#if SHENMUE_IS_S1
    distance = 0.65f;
#else
    distance = 0.59999996f;
#endif
    ((CachContextState *)(g_camera))->eyePosition.x =
        ((CachContextState *)(g_camera))->modelBoundsCenterWorld.x - ((CachContextState *)(g_camera))->yawSine * distance;
    ((CachContextState *)(g_camera))->eyePosition.z =
        SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, distance, ((CachContextState *)(g_camera))->modelBoundsCenterWorld.z);
    ((CachContextState *)(g_camera))->cameraAux = ((CachContextState *)(g_camera))->eyePosition;
#if SHENMUE_IS_DEMO
    ((CachContextState *)(g_camera))->savedPlayerOpacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootPosition);
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootRotation);
    ((CachContextState *)(g_camera))->attachmentOpacity = 1.0f;
    ((CachContextState *)(g_camera))->analogDelta.y = 0.0f;
    ((CachContextState *)(g_camera))->analogDelta.x = 0.0f;
#endif
}
}

void PlaceFramedExaminationHands() {
    float drop;
    float width;
    float height;
    float depth;
    float lowered;
#if SHENMUE_IS_S1
    CachContextState *context;
    float side;
    Vector3i *rotation;
#endif
#if SHENMUE_IS_S1
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->child = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->child = nullptr;
#else
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->transformLink = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->transformLink = nullptr;
#endif
    CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
    CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    if (g_cachModeFlags & 0x200U) {
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[0] = -0x4000;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[1] = ((CachContextState *)(g_camera))->yaw + 0x8000;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[2] = 0;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0] = 0x4000;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[1] = ((CachContextState *)(g_camera))->yaw;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[2] = 0;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[0] - 0x1555;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[1];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[2];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0] + 0x1555;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[1];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[2];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[0] + 0x2000;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[1];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[2];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0] - 0x2000;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[1];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[2];
    } else {
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[0] = 0;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[1] = ((CachContextState *)(g_camera))->yaw + 0x4000;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[2] = 0x4000;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0] = 0;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[1] = ((CachContextState *)(g_camera))->yaw + 0x4000;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[2] = 0x4000;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[0];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[1];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationLeft)[2] + 0x1555;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[0];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[1];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armEndRotationRight)[2] + 0x1555;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[0];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[1];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationLeft)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationLeft)[2] - 0x2000;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[0] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[1] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[1];
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[2] = (*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[2] - 0x2000;
        Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationLeft);
        Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armJointRotationRight);
        Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationLeft);
        Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armEndRotationRight);
        Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationLeft);
        Matrix4x4_ComposeFromRotation(&((CachContextState *)(g_camera))->armRotationRight);
    }
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationLeft, &((CachContextState *)(g_camera))->armJointRotationLeft);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armRotationRight, &((CachContextState *)(g_camera))->armJointRotationRight);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationLeft, &((CachContextState *)(g_camera))->armEndRotationLeft);
    Vector3_RotateVectorWithinLimits(&((CachContextState *)(g_camera))->armJointRotationRight, &((CachContextState *)(g_camera))->armEndRotationRight);
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armJointRotationLeft, sizeof(Vector3i));
    memcpy(&g_cachArmRotationB, &((CachContextState *)(g_camera))->armJointRotationRight, sizeof(Vector3i));
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
#if SHENMUE_IS_S1
    side = 0.19999999f;
    depth = 0.19999999f;
    context = ((CachContextState *)(g_camera));
    drop = ((CachContextState *)(g_camera))->previousEye.y;
    if (drop > ((CachContextState *)(g_camera))->eyePosition.y)
        drop = context->eyePosition.y;
    drop -= context->previousEye.y + 0.35f;
    CACH_ApplyExaminationViewOffset(&context->handTargetLeft, &context->previousEye, -side, drop, depth);
    CACH_ApplyExaminationViewOffset(
        (Vector3 *)&(*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[0], &((CachContextState *)(g_camera))->previousEye, side, drop, depth);
#else
    drop = ((CachContextState *)(g_camera))->previousEye.y;
    if (((CachContextState *)(g_camera))->eyePosition.y < drop)
        drop = ((CachContextState *)(g_camera))->eyePosition.y;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[0] =
        (((CachContextState *)(g_camera))->previousEye.x - 0.19999999f * ((CachContextState *)(g_camera))->yawCosine) -
        0.19999999f * ((CachContextState *)(g_camera))->yawSine;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[1] = drop - 0.35f;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetLeft)[2] = SHEN_FMA(0.19999999f, ((CachContextState *)(g_camera))->yawCosine,
        ((CachContextState *)(g_camera))->previousEye.z - 0.19999999f * ((CachContextState *)(g_camera))->yawSine);
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[0] =
        SHEN_FMA(0.19999999f, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->previousEye.x) -
        0.19999999f * ((CachContextState *)(g_camera))->yawSine;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[1] = drop - 0.35f;
    (*(float (*)[3])&((CachContextState *)(g_camera))->handTargetRight)[2] = SHEN_FMA(0.19999999f, ((CachContextState *)(g_camera))->yawCosine,
        SHEN_FMA(0.19999999f, ((CachContextState *)(g_camera))->yawSine, ((CachContextState *)(g_camera))->previousEye.z));
#endif
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &((CachContextState *)(g_camera))->handTargetLeft);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &((CachContextState *)(g_camera))->handTargetRight);

#if SHENMUE_IS_S1
    context = ((CachContextState *)(g_camera));
    if (g_cachModeFlags & 0x200U) {
        width = ((CachContextState *)(g_camera))->halfExtents.x * 0.5f;
        height = -((CachContextState *)(g_camera))->halfExtents.y + -0.04f;
        depth = -((CachContextState *)(g_camera))->halfExtents.z + -0.069999993f;
    } else {
        width = context->halfExtents.x + 0.04f;
        height = 0.0f;
        depth = -0.049999998f;
    }
    CACH_ApplyExaminationViewOffset(&CACH_HAND_LEFT(context).position, &context->modelBoundsCenterWorld, -width, height, depth);
    CACH_ApplyExaminationViewOffset(
        &CACH_RIGHT_HAND.position, &((CachContextState *)(g_camera))->modelBoundsCenterWorld, width, height, depth);
#else
    if (g_cachModeFlags & 0x200U) {
        width = ((CachContextState *)(g_camera))->halfExtents.x * 0.5f;
        height = -((CachContextState *)(g_camera))->halfExtents.y + -0.04f;
        depth = -((CachContextState *)(g_camera))->halfExtents.z + -0.06999999f;
    } else {
        width = ((CachContextState *)(g_camera))->halfExtents.x + 0.04f;
        height = 0.0f;
        depth = -0.049999997f;
    }
    CACH_LEFT_HAND.position.x =
        (((CachContextState *)(g_camera))->modelBoundsCenterWorld.x - width * ((CachContextState *)(g_camera))->yawCosine) -
        depth * ((CachContextState *)(g_camera))->yawSine;
    CACH_LEFT_HAND.position.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + height;
    CACH_LEFT_HAND.position.z = SHEN_FMA(depth, ((CachContextState *)(g_camera))->yawCosine,
        ((CachContextState *)(g_camera))->modelBoundsCenterWorld.z - width * ((CachContextState *)(g_camera))->yawSine);
    CACH_RIGHT_HAND.position.x =
        SHEN_FMA(width, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->modelBoundsCenterWorld.x) -
        depth * ((CachContextState *)(g_camera))->yawSine;
    CACH_RIGHT_HAND.position.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y + height;
    CACH_RIGHT_HAND.position.z = SHEN_FMA(depth, ((CachContextState *)(g_camera))->yawCosine,
        SHEN_FMA(width, ((CachContextState *)(g_camera))->yawSine, ((CachContextState *)(g_camera))->modelBoundsCenterWorld.z));
#endif
    lowered = -(((CachContextState *)(g_camera))->halfExtents.y * 3.0f);
    if (lowered > -1.0f)
        lowered = -1.0f;
#if SHENMUE_IS_S1
    CACH_ApplyExaminationViewOffset(
        &((CachContextState *)(g_camera))->acceleration3, &((CachContextState *)(g_camera))->appliedPosition, -0.0f, lowered, 0.1f);
    CACH_ApplyExaminationViewOffset(
        &((CachContextState *)(g_camera))->smoothedInput, &((CachContextState *)(g_camera))->appliedPosition, 0.0f, 0.1f, 0.1f);
#else
    ((CachContextState *)(g_camera))->acceleration3.x =
        (((CachContextState *)(g_camera))->appliedPosition.x - 0.0f * ((CachContextState *)(g_camera))->yawCosine) -
        0.1f * ((CachContextState *)(g_camera))->yawSine;
    ((CachContextState *)(g_camera))->acceleration3.y = ((CachContextState *)(g_camera))->appliedPosition.y + lowered;
    ((CachContextState *)(g_camera))->acceleration3.z = SHEN_FMA(0.1f, ((CachContextState *)(g_camera))->yawCosine,
        ((CachContextState *)(g_camera))->appliedPosition.z - 0.0f * ((CachContextState *)(g_camera))->yawSine);
    ((CachContextState *)(g_camera))->smoothedInput.x =
        ((CachContextState *)(g_camera))->appliedPosition.x - 0.1f * ((CachContextState *)(g_camera))->yawSine;
    ((CachContextState *)(g_camera))->smoothedInput.y = ((CachContextState *)(g_camera))->appliedPosition.y + 0.1f;
    ((CachContextState *)(g_camera))->smoothedInput.z =
        SHEN_FMA(0.1f, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->appliedPosition.z);
#endif
    if (g_cachModeFlags & 0x200U) {
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[0] = 0;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[1] = 0x1555;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[2] = 0;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[0] = 0;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[1] = -0x1555;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[2] = 0;
    } else {
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[0] = 0;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[1] = 0;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[2] = -0x1555;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[0] = 0;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[1] = 0;
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[2] = -0x1555;
    }
#if SHENMUE_IS_S1
    rotation = &((CachContextState *)(g_camera))->handBaseRotationLeft;
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), rotation->x, rotation->y, rotation->z);
    rotation = &((CachContextState *)(g_camera))->handBaseRotationRight;
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), rotation->x, rotation->y, rotation->z);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, sizeof(Vector3i));
    memcpy(&((CachContextState *)(g_camera))->handRotationLeft, &g_cachHandRotationA, sizeof(Vector3i));
    memcpy(&g_cachHandRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, sizeof(Vector3i));
    memcpy(&((CachContextState *)(g_camera))->handRotationRight, &g_cachHandRotationB, sizeof(Vector3i));
#else
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[0],
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[1], (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[2]);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[0],
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[1], (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[2]);
    memcpy(&(g_cachHandRotationA), &(((CachContextState *)(g_camera))->handBaseRotationLeft), sizeof(g_cachHandRotationA));
    memcpy(&(((CachContextState *)(g_camera))->handRotationLeft), &(g_cachHandRotationA), sizeof(((CachContextState *)(g_camera))->handRotationLeft));
    g_cachHandRotationB = ((CachContextState *)(g_camera))->handBaseRotationRight;
    ((CachContextState *)(g_camera))->handRotationRight = g_cachHandRotationB;
#endif
}

#if SHENMUE_IS_S1
void PlaceHandsForFramedRelease() {
    Vector3i *rotation;
    CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
    CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &CACH_LEFT_HAND.position);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &CACH_RIGHT_HAND.position);
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armJointRotationLeft, 12);
    memcpy(&g_cachArmRotationB, &(*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0], 12);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    rotation = &((CachContextState *)(g_camera))->handBaseRotationLeft;
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), rotation->x, rotation->y, rotation->z);
    rotation = (Vector3i *)&(*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[0];
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), rotation->x, rotation->y, rotation->z);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    memcpy(&((CachContextState *)(g_camera))->handRotationLeft, &g_cachHandRotationA, 12);
    memcpy(&g_cachHandRotationB, &(*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[0], 12);
    memcpy(&((CachContextState *)(g_camera))->handRotationRight.x, &g_cachHandRotationB, 12);
}
#endif

void FitFramedTakeCurves() {
#if SHENMUE_IS_S1
    float times[3];
    Vector3 *sample;
    CachQuadraticCurve *curve;
    Vector3i rotation;
    g_quadraticCurveRemaining = 40.0f;
    times[0] = 0.0f;
    times[1] = g_quadraticCurveRemaining * 0.7f;
    times[2] = g_quadraticCurveRemaining;
    curve = &g_cachCurveAnchorA;
    curve->acceleration = ((CachContextState *)(g_camera))->acceleration3;
    curve->velocity = ((CachContextState *)(g_camera))->smoothedInput;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &curve->position);
    sample = (Vector3 *)times;
    FitCachQuadraticCurve(sample, curve);
    times[1] = g_quadraticCurveRemaining * 0.5f;
    curve = &g_cachCurveStart;
    curve->acceleration = ((CachContextState *)(g_camera))->eyePosition;
    CACH_GetSwayPositions(&curve->position, nullptr);
    SetCachCurveMiddlePoint(0.299999983f, curve);
    FitCachQuadraticCurve(sample, curve);
    CACH_GET_EXAMINATION_ROTATION(((CachContextState *)(g_camera))->chara, &rotation);
    ((CachContextState *)(g_camera))->target.y = rotation.x;
    ((CachContextState *)(g_camera))->target.z = rotation.x - 0xe38;
#else
    Vector3 sampleTimes;
    Vector3i rotation;
    g_quadraticCurveRemaining = 50.0f;
    sampleTimes.x = 0.0f;
    sampleTimes.y = g_quadraticCurveRemaining * 0.7f;
    sampleTimes.z = g_quadraticCurveRemaining;
    (&g_cachCurveAnchorA)->acceleration = ((CachContextState *)(g_camera))->acceleration3;
    (&g_cachCurveAnchorA)->velocity = ((CachContextState *)(g_camera))->smoothedInput;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &g_cachCurveAnchorA.position);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorA);
    sampleTimes.y = g_quadraticCurveRemaining * 0.5f;
    (&g_cachCurveStart)->acceleration = ((CachContextState *)(g_camera))->eyePosition;
    (&g_cachCurveStart)->position = g_cachSwayEye;
    SetCachCurveMiddlePoint(0.3f, &g_cachCurveStart);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveStart);
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, &rotation);
    ((CachContextState *)(g_camera))->primaryAppliedYaw = rotation.x;
    ((CachContextState *)(g_camera))->secondaryAppliedYaw = rotation.x - 0xe38;
#endif
}

int32_t AdvanceFramedExaminationEnter() {
    float blend;
    Vector3 position;
    Vector3i *rotationPointer;
    int32_t (*angles)[3];
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 eye;
    Vector3i rotation;
    EvaluateCachCurve(g_quadraticCurveRemaining, &position, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    BlendEulerAngles(&(g_cachArmRotationA), &((CachContextState *)(g_camera))->armEndRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), &((CachContextState *)(g_camera))->armEndRotationRight, blend);

    rotationPointer = &rotation;
    angles = (int32_t (*)[3])rotationPointer;
#if SHENMUE_IS_S1
    CACH_GET_EXAMINATION_ROTATION(((CachContextState *)(g_camera))->chara, rotationPointer);
    if (g_quadraticCurveRemaining < 30.0f) {
        (*angles)[0] += (float)CACH_GetSignedAngleDifference(
            ((CachContextState *)(g_camera))->target.z, (*angles)[0]) * blend;
#else
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, rotationPointer);
    if (g_quadraticCurveRemaining < 37.5f) {
        (*angles)[0] += (float)CACH_GetSignedAngleDifference(
            ((CachContextState *)(g_camera))->secondaryAppliedYaw, (*angles)[0]) * blend;
#endif
    }
    CHAR_SetWorldPosition(((CachContextState *)(g_camera))->chara, &position);
    CHAR_SetWorldRotation(((CachContextState *)(g_camera))->chara, rotationPointer);
    camCtrlUpdateMatrixStack();
#if SHENMUE_IS_S1
    CACH_SetSwayPositions(&eye, &((CachContextState *)(g_camera))->targetPosition);
#else
    g_cachSwayEye = eye;
    g_cachSwayTarget = ((CachContextState *)(g_camera))->targetPosition;
#endif
#if SHENMUE_IS_DEMO
    if (finished) {
        memcpy(&((CachContextState *)(g_camera))->armEndRotationLeft, &((CachContextState *)(g_camera))->armJointRotationLeft, 12);
        memcpy(&((CachContextState *)(g_camera))->armEndRotationRight, &((CachContextState *)(g_camera))->armJointRotationRight, 12);
        memcpy(&((CachContextState *)(g_camera))->armJointRotationLeft, &g_cachArmRotationA, 12);
        memcpy(&((CachContextState *)(g_camera))->armJointRotationRight, &g_cachArmRotationB, 12);
        CHAR_GetPosition(((Character *)(g_cameraTargetEntity)), &CACH_LEFT_HAND.position);
        CHAR_GetPosition(((Character *)(g_shenmueCamera0)), &CACH_RIGHT_HAND.position);
        CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), &((CachContextState *)(g_camera))->handBaseRotationLeft);
        CACH_NormalizeEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationLeft);
        CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), &((CachContextState *)(g_camera))->handBaseRotationRight);
        CACH_NormalizeEulerAngles(&((CachContextState *)(g_camera))->handBaseRotationRight);
    }
#endif
    return finished;
}

void FitFramedReturnCurves() {
#if SHENMUE_IS_S1
    float times[3];
    Vector3 *sample;
    CachQuadraticCurve *curve;
    g_quadraticCurveRemaining = 40.0f;
    times[0] = 0.0f;
    times[1] = g_quadraticCurveRemaining * 0.299999983f;
    times[2] = g_quadraticCurveRemaining;
    curve = &g_cachCurveAnchorA;
    curve->acceleration = ((CachContextState *)(g_camera))->appliedPosition;
    curve->velocity = ((CachContextState *)(g_camera))->smoothedInput;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &curve->position);
    sample = (Vector3 *)times;
    FitCachQuadraticCurve(sample, curve);
    times[1] = g_quadraticCurveRemaining * 0.5f;
    curve = &g_cachCurveStart;
    curve->acceleration = ((CachContextState *)(g_camera))->cameraAux;
    CACH_GetSwayPositions(&curve->position, nullptr);
    SetCachCurveMiddlePoint(0.299999983f, curve);
    FitCachQuadraticCurve(sample, curve);
#else
    Vector3 sampleTimes;
    g_quadraticCurveRemaining = 50.0f;
    sampleTimes.x = 0.0f;
    sampleTimes.y = g_quadraticCurveRemaining * 0.3f;
    sampleTimes.z = g_quadraticCurveRemaining;
    g_cachCurveAnchorA.acceleration = ((CachContextState *)(g_camera))->appliedPosition;
    g_cachCurveAnchorA.velocity = ((CachContextState *)(g_camera))->smoothedInput;
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &g_cachCurveAnchorA.position);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorA);
    sampleTimes.y = g_quadraticCurveRemaining * 0.5f;
    g_cachCurveStart.acceleration = ((CachContextState *)(g_camera))->cameraAux;
    g_cachCurveStart.position = g_cachSwayEye;
    SetCachCurveMiddlePoint(0.3f, &g_cachCurveStart);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveStart);
#endif
}

int32_t AdvanceFramedExaminationReturn() {
    float blend;
    Vector3 position;
    Vector3i *rotationPointer;
    int32_t (*angles)[3];
    float pitchBlend;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 eye;
    Vector3i rotation;
    EvaluateCachCurve(g_quadraticCurveRemaining, &position, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    BlendEulerAngles(&(g_cachArmRotationA), &((CachContextState *)(g_camera))->armEndRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), &((CachContextState *)(g_camera))->armEndRotationRight, blend);

    rotationPointer = &rotation;
    angles = (int32_t (*)[3])rotationPointer;
#if SHENMUE_IS_S1
    CACH_GET_EXAMINATION_ROTATION(((CachContextState *)(g_camera))->chara, rotationPointer);
    pitchBlend = g_quadraticCurveRemaining + -10.0f;
#else
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, rotationPointer);
    pitchBlend = g_quadraticCurveRemaining + -12.5f;
#endif
    if (pitchBlend < 1.0f)
        pitchBlend = 1.0f;
    pitchBlend = 2.0f / pitchBlend;
    if (pitchBlend > 1.0f)
        pitchBlend = 1.0f;
#if SHENMUE_IS_S1
    (*angles)[0] += (float)CACH_GetSignedAngleDifference(
        ((CachContextState *)(g_camera))->target.y, (*angles)[0]) * pitchBlend;
#else
    (*angles)[0] += (float)CACH_GetSignedAngleDifference(
        ((CachContextState *)(g_camera))->primaryAppliedYaw, (*angles)[0]) * pitchBlend;
#endif
    CHAR_SetWorldPosition(((CachContextState *)(g_camera))->chara, &position);
    CHAR_SetWorldRotation(((CachContextState *)(g_camera))->chara, rotationPointer);
    camCtrlUpdateMatrixStack();
#if SHENMUE_IS_S1
    CACH_SetSwayPositions(&eye, &((CachContextState *)(g_camera))->targetPosition);
#else
    g_cachSwayEye = eye;
    g_cachSwayTarget = ((CachContextState *)(g_camera))->targetPosition;
#endif
    return finished;
}

#if SHENMUE_IS_S1
void BeginPositionExamination(const Vector3 *position) {
    CachAttachmentRecord *attachment;
    int32_t index;
    CachModelBounds bounds;
    CachModelBounds *box;
    Vector3i *angles;

    if (position)
        ((CachContextState *)(g_camera))->attachmentRootPosition = *position;
    else
        ((CachContextState *)(g_camera))->attachmentRootPosition.x = ((CachContextState *)(g_camera))->attachmentRootPosition.y
                = ((CachContextState *)(g_camera))->attachmentRootPosition.z = 0.0f;
    angles = &((CachContextState *)(g_camera))->attachmentRootRotation;
    angles->x = angles->y = angles->z = 0;
    ((CachContextState *)(g_camera))->attachmentOpacity = 0.0f;
    ((CachContextState *)(g_camera))->primaryTransform = nullptr;
    ((CachContextState *)(g_camera))->halfExtents.x = ((CachContextState *)(g_camera))->halfExtents.y
            = ((CachContextState *)(g_camera))->halfExtents.z = 0.0f;
    ((CachContextState *)(g_camera))->modelBoundsCenterWorld = ((CachContextState *)(g_camera))->attachmentRootPosition;
    CAME_GetEyePosition(&((CachContextState *)(g_camera))->eyePosition);
    CAME_GetTargetPosition(&((CachContextState *)(g_camera))->targetPosition);
    ((CachContextState *)(g_camera))->yaw = ArcTan2Fixed(((CachContextState *)(g_camera))->eyePosition.x
            - ((CachContextState *)(g_camera))->targetPosition.x, ((CachContextState *)(g_camera))->eyePosition.z
            - ((CachContextState *)(g_camera))->targetPosition.z) & 0xffff;
    ((CachContextState *)(g_camera))->yawSine = njSin(-((CachContextState *)(g_camera))->yaw);
    ((CachContextState *)(g_camera))->yawCosine = njCos(-((CachContextState *)(g_camera))->yaw);
    attachment = nullptr;
    for (index = 0; index < 2; ++index) {
        if (((CachContextState *)(g_camera))->attachments[index].modelOwner) {
            attachment = &((CachContextState *)(g_camera))->attachments[index];
            break;
        }
    }
    if (!attachment)
        return;
    Matrix4x4_Push(nullptr);
    box = &bounds;
    if (((uintptr_t)(attachment->modelOwner)) & ~((uintptr_t)(0xf))) {
        ((CachContextState *)(g_camera))->primaryTransform = attachment->modelOwner->model;
        box->minimum.x = box->minimum.y = box->minimum.z = 9999.9990234375f;
        box->maximum.x = box->maximum.y = box->maximum.z = -9999.9990234375f;
        UnitCurrentMatrix();
        ExpandExaminationBounds(((Mt5Object *)(((CachContextState *)(g_camera))->primaryTransform)), box);
    } else {
        ((CachContextState *)(g_camera))->primaryTransform = ((void *)(((uintptr_t)(1))));
        box->minimum.x = box->minimum.y = box->minimum.z = -0.5f;
        box->maximum.x = box->maximum.y = box->maximum.z = 0.5f;
    }
    {
        const float *minX, *minY, *minZ;
        const float *maxX, *maxY, *maxZ;
        ((CachContextState *)(g_camera))->halfExtents.x = (*(maxX = &box->maximum.x) - *(minX = &box->minimum.x)) * 0.5f;
        ((CachContextState *)(g_camera))->halfExtents.y = (*(maxY = &box->maximum.y) - *(minY = &box->minimum.y)) * 0.5f;
        ((CachContextState *)(g_camera))->halfExtents.z = (*(maxZ = &box->maximum.z) - *(minZ = &box->minimum.z)) * 0.5f;
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(((CachContextState *)(g_camera))->attachmentRootPosition.x,
                ((CachContextState *)(g_camera))->attachmentRootPosition.y, ((CachContextState *)(g_camera))->attachmentRootPosition.z);
        Matrix4x4_preTranslate(attachment->position.x, attachment->position.y, attachment->position.z);
        Matrix4x4_preTranslate((*minX + *maxX) * 0.5f, (*minY + *maxY) * 0.5f,
                (*minZ + *maxZ) * 0.5f);
    }
    GetTranslation(&((CachContextState *)(g_camera))->modelBoundsCenterWorld);
    Matrix4x4_Pop(1);
    ((CachContextState *)(g_camera))->yaw = attachment->rotation.y;
    ((CachContextState *)(g_camera))->yawSine = njSin(-((CachContextState *)(g_camera))->yaw);
    ((CachContextState *)(g_camera))->yawCosine = njCos(-((CachContextState *)(g_camera))->yaw);
    ((CachContextState *)(g_camera))->targetPosition = ((CachContextState *)(g_camera))->modelBoundsCenterWorld;
    ((CachContextState *)(g_camera))->eyePosition.x = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.x
            - ((CachContextState *)(g_camera))->yawSine * 0.59999996f;
    ((CachContextState *)(g_camera))->eyePosition.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y;
    ((CachContextState *)(g_camera))->eyePosition.z = SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, 0.59999996f,
            ((CachContextState *)(g_camera))->modelBoundsCenterWorld.z);
}
#endif

#if SHENMUE_IS_DEMO
void BeginPositionExamination(const Vector3 *position) {
    CachAttachmentRecord *attachment;
    int32_t index;
    if (position)
        ((CachContextState *)(g_camera))->attachmentRootPosition = *position;
    else {
        ((CachContextState *)(g_camera))->attachmentRootPosition.z = 0.0f;
        ((CachContextState *)(g_camera))->attachmentRootPosition.y = 0.0f;
        ((CachContextState *)(g_camera))->attachmentRootPosition.x = 0.0f;
    }
    ((CachContextState *)(g_camera))->attachmentRootRotation.z = 0;
    ((CachContextState *)(g_camera))->attachmentRootRotation.y = 0;
    ((CachContextState *)(g_camera))->attachmentRootRotation.x = 0;
    ((CachContextState *)(g_camera))->attachmentOpacity = 0.0f;
    ((CachContextState *)(g_camera))->primaryTransform = nullptr;
    ((CachContextState *)(g_camera))->halfExtents.z = 0.0f;
    ((CachContextState *)(g_camera))->halfExtents.y = 0.0f;
    ((CachContextState *)(g_camera))->halfExtents.x = 0.0f;
    ((CachContextState *)(g_camera))->modelBoundsCenterWorld = ((CachContextState *)(g_camera))->attachmentRootPosition;
    CAME_GetEyePosition(&((CachContextState *)(g_camera))->eyePosition);
    CAME_GetTargetPosition(&((CachContextState *)(g_camera))->targetPosition);
    ((CachContextState *)(g_camera))->yaw = ((uint16_t)(Shenmue_Atan2Fixed(((CachContextState *)(g_camera))->targetPosition.x - ((CachContextState *)(g_camera))->eyePosition.x, ((CachContextState *)(g_camera))->targetPosition.z - ((CachContextState *)(g_camera))->eyePosition.z)));
    ((CachContextState *)(g_camera))->yawSine = njSin(-((CachContextState *)(g_camera))->yaw);
    ((CachContextState *)(g_camera))->yawCosine = njCos(-((CachContextState *)(g_camera))->yaw);
    ((CachContextState *)(g_camera))->analogDelta.y = 0.0f;
    ((CachContextState *)(g_camera))->analogDelta.x = 0.0f;
    attachment = nullptr;
    for (index = 0; index < 2; ++index) {
        if (((CachContextState *)(g_camera))->attachments[index].modelOwner) {
            attachment = &((CachContextState *)(g_camera))->attachments[index];
            break;
        }
    }
    if (!attachment)
        return;
    ((CachContextState *)(g_camera))->primaryTransform = ((Mt5Object *)(attachment->modelOwner->model));
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    {
const float far = 9999.999f;
    CachModelBounds bounds;
    bounds.minimum.x = far;
    bounds.minimum.y = far;
    bounds.minimum.z = far;
    bounds.maximum.x = -far;
    bounds.maximum.y = -far;
    bounds.maximum.z = -far;
    ExpandExaminationBounds(((CachContextState *)(g_camera))->primaryTransform, &bounds);
    ((CachContextState *)(g_camera))->halfExtents.x = (bounds.maximum.x - bounds.minimum.x) * 0.5f;
    ((CachContextState *)(g_camera))->halfExtents.y = (bounds.maximum.y - bounds.minimum.y) * 0.5f;
    ((CachContextState *)(g_camera))->halfExtents.z = (bounds.maximum.z - bounds.minimum.z) * 0.5f;
    UnitCurrentMatrix();
    njTranslate(nullptr, ((CachContextState *)(g_camera))->attachmentRootPosition.x, ((CachContextState *)(g_camera))->attachmentRootPosition.y, ((CachContextState *)(g_camera))->attachmentRootPosition.z);
    njTranslate(nullptr, attachment->position.x, attachment->position.y, attachment->position.z);
    njTranslate(
        nullptr, (bounds.minimum.x + bounds.maximum.x) * 0.5f, (bounds.minimum.y + bounds.maximum.y) * 0.5f, (bounds.minimum.z + bounds.maximum.z) * 0.5f);
    GetTranslation(&((CachContextState *)(g_camera))->modelBoundsCenterWorld);
    Matrix4x4_Pop(1);
    ((CachContextState *)(g_camera))->yaw = attachment->rotation.y;
    ((CachContextState *)(g_camera))->yawSine = njSin(-((CachContextState *)(g_camera))->yaw);
    ((CachContextState *)(g_camera))->yawCosine = njCos(-((CachContextState *)(g_camera))->yaw);
    ((CachContextState *)(g_camera))->targetPosition = ((CachContextState *)(g_camera))->modelBoundsCenterWorld;
    {
const float distance = 0.39999998f;
    ((CachContextState *)(g_camera))->eyePosition.x = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.x - ((CachContextState *)(g_camera))->yawSine * distance;
    ((CachContextState *)(g_camera))->eyePosition.y = ((CachContextState *)(g_camera))->modelBoundsCenterWorld.y;
    ((CachContextState *)(g_camera))->eyePosition.z = SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, distance, ((CachContextState *)(g_camera))->modelBoundsCenterWorld.z);
    ((CachContextState *)(g_camera))->savedPlayerOpacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;

}

}
}
#endif

#if SHENMUE_IS_S1
void FitPositionExaminationCurves() {
    Vector3 sampleTimes;
    Vector3 *sampleTimesPointer;
    g_quadraticCurveRemaining = 30.0f;
    sampleTimesPointer = &sampleTimes;
    sampleTimesPointer->x = 0.0f;
    sampleTimesPointer->y = g_quadraticCurveRemaining * 0.5f;
    sampleTimesPointer->z = g_quadraticCurveRemaining;
    CACH_GetSwayPositions(&g_cachCurveStart.position, &g_cachCurveEnd.position);
    g_cachCurveStart.acceleration = ((CachContextState *)(g_camera))->eyePosition;
    SetCachCurveMiddlePoint(0.299999983f, &g_cachCurveStart);
    g_cachCurveEnd.acceleration = ((CachContextState *)(g_camera))->targetPosition;
    SetCachCurveMiddlePoint(0.299999983f, &g_cachCurveEnd);
    FitCachQuadraticCurve(sampleTimesPointer, &g_cachCurveStart);
    FitCachQuadraticCurve(sampleTimesPointer, &g_cachCurveEnd);
}
#endif

#if SHENMUE_IS_DEMO
void FitPositionExaminationCurves() {
    Vector3 sampleTimes;
    Vector3 *sampleTimesPointer;
    g_quadraticCurveRemaining = 40.0f;
    sampleTimesPointer = &sampleTimes;
    sampleTimesPointer->x = 0.0f;
    sampleTimesPointer->y = g_quadraticCurveRemaining * 0.5f;
    sampleTimesPointer->z = g_quadraticCurveRemaining;
    g_cachCurveStart.position = g_cachSwayEye;
    g_cachCurveEnd.position = g_cachSwayTarget;
    g_cachCurveStart.acceleration = ((CachContextState *)(g_camera))->eyePosition;
    SetCachCurveMiddlePoint(0.299999983f, &g_cachCurveStart);
    g_cachCurveEnd.acceleration = ((CachContextState *)(g_camera))->targetPosition;
    SetCachCurveMiddlePoint(0.299999983f, &g_cachCurveEnd);
    FitCachQuadraticCurve(sampleTimesPointer, &g_cachCurveStart);
    FitCachQuadraticCurve(sampleTimesPointer, &g_cachCurveEnd);
}
#endif

int32_t AdjustFieldOfView() {
    CachContextState *context;
    float blend;
    float opacity;
    float playerOpacity;
#if SHENMUE_IS_S1
    int32_t fieldOfView;
#endif
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 eye;
    Vector3 target;
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(g_quadraticCurveRemaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    context = ((CachContextState *)(g_camera));
    opacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    if (opacity > context->savedPlayerOpacity)
        opacity = context->savedPlayerOpacity;
#if SHENMUE_IS_S1
    opacity = SHEN_FMA(blend, 0.0f - opacity, opacity);
#else
    playerOpacity = SHEN_FMA(blend, 0.0f - opacity, opacity);
#endif
    context->attachmentOpacity = SHEN_FMA(blend, -context->attachmentOpacity + 1.0f, context->attachmentOpacity);
#if SHENMUE_IS_S1
    fieldOfView = CAME_GetFieldOfView();
    fieldOfView += (float)CACH_GetSignedAngleDifference(((CachContextState *)(g_camera))->examineFov, fieldOfView) * blend;
#endif
    g_cachSwayEye = eye;
    g_cachSwayTarget.x = target.x;
    g_cachSwayTarget.y = target.y;
    g_cachSwayTarget.z = target.z;
#if SHENMUE_IS_S1
    ((Character *)(g_cacheTemporaryCharacter))->renderOpacity = opacity;
    CAME_SetFieldOfView(fieldOfView);
#else
    ((Character *)(g_cacheTemporaryCharacter))->renderOpacity = playerOpacity;
#endif
    return finished;
}

void EndPositionExaminationObserve() {
#if SHENMUE_IS_S1
    CAME_SetConversationInactive(0);
#else
    CAME_SetOverrideActive(0);
#endif
    ApplyPendingGameState(0);
    SetNewAuthorGameState(0);
    ((CachContextState *)(g_camera))->observeMode = -1;
#if SHENMUE_IS_S1
    g_quadraticCurveRemaining = 30.0f;
#else
    g_quadraticCurveRemaining = 40.0f;
#endif
}

int32_t camCtrlRecalcPerspectiveFov() {
#if SHENMUE_IS_S1
    int32_t currentFov;
#endif
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    const float blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    ((CachContextState *)(g_camera))->attachmentOpacity += (0.0f - ((CachContextState *)(g_camera))->attachmentOpacity) * blend;
#if SHENMUE_IS_S1
    currentFov = CAME_GetFieldOfView();
    currentFov += (float)CACH_GetSignedAngleDifference(((CachContextState *)(g_camera))->savedFov, currentFov) * blend;
    CAME_SetFieldOfView(currentFov);
#endif
    return finished;
}

#if SHENMUE_IS_S1
void CACH_SaveActiveInteraction() {
    int8_t index;
    if (((CachContextState *)(g_camera))->state == 4 && !((CachContextState *)(g_cacheData))->state
            && !((const CameraControlState *)(g_cameraControl))->mode && g_cameraGlobalState < 0) {
        memcpy(g_cacheData, g_camera, sizeof(CachContextState));
        ((CachContextState *)(g_camera))->state = 0;
        ((CachContextState *)(g_camera))->chara = nullptr;
        ((CachContextState *)(g_camera))->observeMode = 0;
        for (index = 0; index < 2; ++index)
            ((CachContextState *)(g_camera))->attachments[index].modelOwner = nullptr;
    }
}
#endif

#if SHENMUE_IS_DEMO
void CACH_SaveActiveInteraction() {
    if (((CachContextState *)(g_camera))->state == 4 && !((CachContextState *)(g_cacheData))->state && !((const CameraControlState *)(g_cameraControl))->mode && g_cameraGlobalState < 0) {
        *((CachContextState *)(g_cacheData)) = *((CachContextState *)(g_camera));
        {
        ((CachContextState *)(g_camera))->state = 0;
        ((CachContextState *)(g_camera))->chara = nullptr;
        ((CachContextState *)(g_camera))->attachments[0].modelOwner = nullptr;
        ((CachContextState *)(g_camera))->attachments[1].modelOwner = nullptr;
    }
    }
}
#endif

#if SHENMUE_IS_S1
uint32_t PickExaminationTransforms(Mt5Object *node, float accumulatedX, float centerX) {
    uint32_t result;
    float x;
    const Vector3i *angles;
    const Vector3 *vector;

    if (node->sibling)
        Matrix4x4_Push(nullptr);
    vector = &node->position;
    x = accumulatedX + vector->x;
    Matrix4x4_preTranslate(vector->x, vector->y, vector->z);
    angles = &node->rotation;
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
    vector = &node->scale;
    Matrix4x4_Scale(vector->x, vector->y, vector->z);
    if (!((CachContextState *)(g_camera))->primaryTransform && node->kind == 13)
        ((CachContextState *)(g_camera))->primaryTransform = node;
    if (!((CachContextState *)(g_camera))->secondaryTransform && node->kind == 8)
        ((CachContextState *)(g_camera))->secondaryTransform = node;
    result = 0;
    if (node->kind == 254) {
        Mt5Object *selected = node;
        if (((CachContextState *)(g_camera))->interactionType >= 10 && ((CachContextState *)(g_camera))->interactionType < 30) {
            while (selected->parent && !result) {
                selected = selected->parent;
                if (selected->kind == 13) {
                    ((CachContextState *)(g_camera))->primaryTransform = selected;
                    GetTranslation(&((CachContextState *)(g_camera))->eye);
                    result = 1;
                }
                if (selected->kind == 8) {
                    ((CachContextState *)(g_camera))->secondaryTransform = selected;
                    GetTranslation(&((CachContextState *)(g_camera))->acceleration);
                    result = 1;
                }
            }
        }
        if (!result) {
            result = 2;
            switch (((CachContextState *)(g_camera))->interactionType) {
            case 10:
            case 11:
                if (x < centerX + 0.03f) {
                    ((CachContextState *)(g_camera))->primaryTransform = selected;
                    GetTranslation(&((CachContextState *)(g_camera))->eye);
                } else {
                    ((CachContextState *)(g_camera))->secondaryTransform = selected;
                    GetTranslation(&((CachContextState *)(g_camera))->acceleration);
                }
                break;
            case 20:
            case 21:
                if (x > centerX - 0.03f) {
                    ((CachContextState *)(g_camera))->primaryTransform = selected;
                    GetTranslation(&((CachContextState *)(g_camera))->eye);
                } else {
                    ((CachContextState *)(g_camera))->secondaryTransform = selected;
                    GetTranslation(&((CachContextState *)(g_camera))->acceleration);
                }
                break;
            default:
                ((CachContextState *)(g_camera))->primaryTransform = selected;
                GetTranslation(&((CachContextState *)(g_camera))->eye);
            }
        }
    }
    if (node->child)
        result |= PickExaminationTransforms(node->child, x, centerX);
    if (node->sibling) {
        Matrix4x4_Pop(1);
        result |= PickExaminationTransforms(node->sibling, accumulatedX, centerX);
    }
    return result;
}
#endif

#if SHENMUE_IS_DEMO
uint32_t PickExaminationTransforms(Mt5Object *node, float accumulatedX, float centerX) {
    uint32_t result;
    const float x = accumulatedX + (*(float (*)[3])&node->position)[0];
    if (node->sibling)
        Matrix4x4_Push(nullptr);
    njTranslate(nullptr, (*(float (*)[3])&node->position)[0], (*(float (*)[3])&node->position)[1], (*(float (*)[3])&node->position)[2]);
    Matrix4x4_SetViewMatrixFromEuler((*(int32_t (*)[3])&node->rotation)[0], (*(int32_t (*)[3])&node->rotation)[1], (*(int32_t (*)[3])&node->rotation)[2]);
    if ((*(float (*)[3])&node->scale)[0] != 1.0f || (*(float (*)[3])&node->scale)[1] != 1.0f || (*(float (*)[3])&node->scale)[2] != 1.0f)
        Matrix4x4_Scale((*(float (*)[3])&node->scale)[0], (*(float (*)[3])&node->scale)[1], (*(float (*)[3])&node->scale)[2]);
    if (!((CachContextState *)(g_camera))->primaryTransform && node->kind == 13)
        ((CachContextState *)(g_camera))->primaryTransform = node;
    if (!((CachContextState *)(g_camera))->secondaryTransform && node->kind == 8)
        ((CachContextState *)(g_camera))->secondaryTransform = node;
    result = 0;
    if (node->kind == 254) {
        Mt5Object *selected = node;
        if (((CachContextState *)(g_camera))->interactionType > 9 && ((CachContextState *)(g_camera))->interactionType < 30 && node->parent) {
            do {
                selected = selected->parent;
                if (selected->kind == 13) {
                    ((CachContextState *)(g_camera))->primaryTransform = selected;
                    GetTranslation(&((CachContextState *)(g_camera))->eye);
                    result = 1;
                }
                if (selected->kind == 8) {
                    ((CachContextState *)(g_camera))->secondaryTransform = selected;
                    GetTranslation(&((CachContextState *)(g_camera))->acceleration);
                    result = 1;
                }
            } while (selected->parent && !result);
        }
        if (!result) {
            result = 2;
            if (((CachContextState *)(g_camera))->interactionType == 10 || ((CachContextState *)(g_camera))->interactionType == 11) {
                if (x < centerX + 0.03f) {
                    ((CachContextState *)(g_camera))->primaryTransform = selected;
                    GetTranslation(&((CachContextState *)(g_camera))->eye);
                } else {
                    ((CachContextState *)(g_camera))->secondaryTransform = selected;
                    GetTranslation(&((CachContextState *)(g_camera))->acceleration);
                }
            } else if (((CachContextState *)(g_camera))->interactionType == 20 || ((CachContextState *)(g_camera))->interactionType == 21) {
                if (x > centerX + -0.03f) {
                    ((CachContextState *)(g_camera))->primaryTransform = selected;
                    GetTranslation(&((CachContextState *)(g_camera))->eye);
                } else {
                    ((CachContextState *)(g_camera))->secondaryTransform = selected;
                    GetTranslation(&((CachContextState *)(g_camera))->acceleration);
                }
            } else {
                ((CachContextState *)(g_camera))->primaryTransform = selected;
                GetTranslation(&((CachContextState *)(g_camera))->eye);
            }
        }
    }
    if (node->child)
        result |= PickExaminationTransforms(node->child, x, centerX);
    if (node->sibling) {
        Matrix4x4_Pop(1);
        result |= PickExaminationTransforms(node->sibling, accumulatedX, centerX);
    }
    return result;
}
#endif

#if SHENMUE_IS_S1
int32_t InitializeExaminationTarget(Character *target) {
    CachModelBounds bounds;
    register CachModelBounds *boundsPointer;
    Mt5Object *model;
    Vector3 scale;
    const Vector3i *angles;
    float *minX;
    float *minY;
    float *minZ;
    float *maxX;
    float *maxY;
    float *maxZ;
    float centerX;

    if (!(((CachContextState *)(g_camera))->chara = target))
        ((CachContextState *)(g_camera))->interactionType = -1;
    else if (!(model = ((Mt5Object *)(((CachContextState *)(g_camera))->chara->model))))
        ((CachContextState *)(g_camera))->interactionType = -1;
    if (((CachContextState *)(g_camera))->interactionType < 0)
        return 1;
    Matrix4x4_Push(nullptr);
    CHAR_GetPosition(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootPosition);
    CHAR_GetWorldRotation(((CachContextState *)(g_camera))->chara, &((CachContextState *)(g_camera))->attachmentRootRotation);
    CACH_NormalizeEulerAngles(&((CachContextState *)(g_camera))->attachmentRootRotation);
    ((CachContextState *)(g_camera))->attachmentOpacity = 1.0f;
    ((CachContextState *)(g_camera))->yaw = ((CachContextState *)(g_camera))->attachmentRootRotation.y;
    ((CachContextState *)(g_camera))->yawSine = njSin(-((CachContextState *)(g_camera))->yaw);
    ((CachContextState *)(g_camera))->yawCosine = njCos(-((CachContextState *)(g_camera))->yaw);
    UnitCurrentMatrix();
    CHAR_GetScale(((CachContextState *)(g_camera))->chara, &scale);
    Matrix4x4_Scale(scale.x, scale.y, scale.z);
    boundsPointer = &bounds;
    minX = &boundsPointer->minimum.x;
    minY = &boundsPointer->minimum.y;
    minZ = &boundsPointer->minimum.z;
    maxX = &boundsPointer->maximum.x;
    maxY = &boundsPointer->maximum.y;
    maxZ = &boundsPointer->maximum.z;
    *minX = *minY = *minZ = 9999.999f;
    *maxX = *maxY = *maxZ = -9999.999f;
    ExpandExaminationBounds(model, boundsPointer);
    ((CachContextState *)(g_camera))->halfExtents.x = (*maxX - *minX) * 0.5f;
    ((CachContextState *)(g_camera))->halfExtents.y = (*maxY - *minY) * 0.5f;
    ((CachContextState *)(g_camera))->halfExtents.z = (*maxZ - *minZ) * 0.5f;
    UnitCurrentMatrix();
    Matrix4x4_preTranslate(((CachContextState *)(g_camera))->attachmentRootPosition.x,
            ((CachContextState *)(g_camera))->attachmentRootPosition.y, ((CachContextState *)(g_camera))->attachmentRootPosition.z);
    angles = &((CachContextState *)(g_camera))->attachmentRootRotation;
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
    Matrix4x4_Push(nullptr);
    centerX = (*minX + *maxX) * 0.5f;
    Matrix4x4_preTranslate(centerX, (*minY + *maxY) * 0.5f, (*minZ + *maxZ) * 0.5f);
    GetTranslation(&((CachContextState *)(g_camera))->modelBoundsCenterWorld);
    Matrix4x4_Pop(1);
    ((CachContextState *)(g_camera))->secondaryTransform = nullptr;
    ((CachContextState *)(g_camera))->primaryTransform = nullptr;
    ((CachContextState *)(g_camera))->eye = ((CachContextState *)(g_camera))->acceleration = ((CachContextState *)(g_camera))->attachmentRootPosition;
    if (PickExaminationTransforms(model, 0.0f, centerX))
        g_cachModeFlags |= 0x100U;
    else
        g_cachModeFlags &= 0xfeffU;
    if (!((CachContextState *)(g_camera))->primaryTransform && !((CachContextState *)(g_camera))->secondaryTransform)
        ((CachContextState *)(g_camera))->primaryTransform = model;
    Matrix4x4_Pop(1);
    return 0;
}
#endif

#if SHENMUE_IS_DEMO
int32_t InitializeExaminationTarget(Character *target) {
    CachModelBounds bounds;
    CachModelBounds *boundsPointer;
    Mt5Object *model;
    Vector3 position;
    Vector3i rotation;
    float far;
    float centerX;
    ((CachContextState *)(g_camera))->chara = target;

    if (!target) {
        ((CachContextState *)(g_camera))->interactionType = -1;
    } else {
        model = ((Mt5Object *)(target->attachmentControl));
        if (!model)
            ((CachContextState *)(g_camera))->interactionType = -1;
    }
    if (((CachContextState *)(g_camera))->interactionType < 0)
        return 1;
    Matrix4x4_Push(nullptr);

    CHAR_GetPosition(target, &position);
    CHAR_GetWorldRotation(target, &rotation);
    CACH_NormalizeEulerAngles(&rotation);
    ((CachContextState *)(g_camera))->yaw = rotation.y;
    ((CachContextState *)(g_camera))->yawSine = njSin(-((CachContextState *)(g_camera))->yaw);
    ((CachContextState *)(g_camera))->yawCosine = njCos(-((CachContextState *)(g_camera))->yaw);
    UnitCurrentMatrix();
    far = 9999.999f;
    boundsPointer = &bounds;
    boundsPointer->minimum.x = far;
    boundsPointer->minimum.y = far;
    boundsPointer->minimum.z = far;
    boundsPointer->maximum.x = -far;
    boundsPointer->maximum.y = -far;
    boundsPointer->maximum.z = -far;
    ExpandExaminationBounds(model, boundsPointer);
    ((CachContextState *)(g_camera))->halfExtents.x = (boundsPointer->maximum.x - boundsPointer->minimum.x) * 0.5f;
    ((CachContextState *)(g_camera))->halfExtents.y = (boundsPointer->maximum.y - boundsPointer->minimum.y) * 0.5f;
    ((CachContextState *)(g_camera))->halfExtents.z = (boundsPointer->maximum.z - boundsPointer->minimum.z) * 0.5f;
    UnitCurrentMatrix();
    njTranslate(nullptr, position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
    centerX = (boundsPointer->minimum.x + boundsPointer->maximum.x) * 0.5f;
    njTranslate(nullptr, centerX, (boundsPointer->minimum.y + boundsPointer->maximum.y) * 0.5f, (boundsPointer->minimum.z + boundsPointer->maximum.z) * 0.5f);
    GetTranslation(&((CachContextState *)(g_camera))->modelBoundsCenterWorld);
    UnitCurrentMatrix();
    njTranslate(nullptr, position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
    ((CachContextState *)(g_camera))->secondaryTransform = nullptr;
    ((CachContextState *)(g_camera))->primaryTransform = nullptr;
    ((CachContextState *)(g_camera))->acceleration = position;
    ((CachContextState *)(g_camera))->eye = position;
    if (PickExaminationTransforms(model, 0.0f, centerX))
        g_cachModeFlags |= 0x100U;
    else
        g_cachModeFlags &= 0xfeffU;
    if (!((CachContextState *)(g_camera))->primaryTransform && !((CachContextState *)(g_camera))->secondaryTransform)
        ((CachContextState *)(g_camera))->primaryTransform = model;
    Matrix4x4_Pop(1);
    return 0;
}
#endif

#if SHENMUE_IS_S1
void shenStartObserveMode() {
    if (!(((CachContextState *)(g_camera))->gameState = CAME_GetPendingGameState()))
        ((CachContextState *)(g_camera))->previousAuthorState = CAME_GetAuthorGameState();
    else
        ((CachContextState *)(g_camera))->previousAuthorState = 0;
    CAME_GetEyePosition(&((CachContextState *)(g_camera))->previousEye);
    CAME_GetTargetPosition(&((CachContextState *)(g_camera))->previousTarget);
    ApplyPendingGameState(0);
    SetNewAuthorGameState(9);
    ((CachContextState *)(g_camera))->observeMode = 1;
    CACH_SetSwayPositions(&((CachContextState *)(g_camera))->previousEye, &((CachContextState *)(g_camera))->previousTarget);
    ((CachContextState *)(g_camera))->previousHelpTokenId = ((uint8_t)(UI_GetDefaultHelp(1)));
    ((CachContextState *)(g_camera))->previousButtonId = ((int8_t)(UI_GetDefaultHelp(0)));
    UI_SetDefaultHelp(29, 0);
}
#endif

#if SHENMUE_IS_DEMO
void shenStartInvestigateMode() {
    CameraControlState *const control = ((CameraControlState *)(g_cameraControl));
    control->gameState = CAME_GetPendingGameState();
    control->newShenState = control->gameState ? 0 : CAME_GetAuthorGameState();
    CAME_GetEyePosition(&control->savedEye);
    CAME_GetTargetPosition(&control->savedTarget);
    ApplyPendingGameState(0);
    SetNewAuthorGameState(9);
    control->investigateMode = 1;
    g_cachSwayEye = control->savedEye;
    g_cachSwayTarget = control->savedTarget;
    control->helpToken = ((uint8_t)(UI_GetDefaultHelp(1)));
    control->helpButton = ((uint8_t)(UI_GetDefaultHelp(0)));
    UI_SetDefaultHelp(2, 0);
}
#endif

#if SHENMUE_IS_S1
void ApplySceneSplineAndRotationSetup() {
    Vector3 sampleTimes;
    Vector3 *times;
    float *end;
    float *middle;
    CachQuadraticCurve *start;
    CachQuadraticCurve *finish;
    CachQuadraticCurve *anchor;
    Vector3i *rotationA;
    Vector3i *rotationB;
    float pull;
    g_quadraticCurveRemaining = 30.0f;
    g_quadraticCurveProgress = 0.0f;
    times = &sampleTimes;
    end = &times->z;
    middle = &times->y;
    times->x = 0.0f;
    *end = g_quadraticCurveRemaining;
    *middle = g_quadraticCurveRemaining * 0.35f;
    finish = &g_cachCurveEnd;
    start = &g_cachCurveStart;
    CACH_GetSwayPositions(&start->position, &finish->position);
    start->acceleration = ((CachContextState *)(g_camera))->cameraAux;
    pull = 0.299999983f;
    SetCachCurveMiddlePoint(pull, start);
    FitCachQuadraticCurve(times, start);
    finish->acceleration = ((CachContextState *)(g_camera))->targetPosition;
    SetCachCurveMiddlePoint(pull, finish);
    FitCachQuadraticCurve(times, finish);
    *middle = *end * (RandomFloat() > 0.5f ? 0.42999998f : 0.57f);
    anchor = &g_cachCurveAnchorA;
    anchor->acceleration = CACH_LEFT_HAND.position;
    HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorA)), 7, &anchor->position);
    SetCachCurveMiddlePoint(pull, anchor);
    FitCachQuadraticCurve(times, anchor);
    *middle = *end - *middle;
    anchor = &g_cachCurveAnchorB;
    anchor->acceleration = CACH_RIGHT_HAND.position;
    HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorB)), 7, &anchor->position);
    SetCachCurveMiddlePoint(pull, anchor);
    FitCachQuadraticCurve(times, anchor);
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armRotationLeft, sizeof(g_cachArmRotationA));
    memcpy(&g_cachArmRotationB, &((CachContextState *)(g_camera))->armRotationRight, sizeof(g_cachArmRotationB));
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    rotationA = &g_cachHandRotationA;
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), rotationA->x, rotationA->y, rotationA->z);
    rotationB = &g_cachHandRotationB;
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), rotationB->x, rotationB->y, rotationB->z);
    Vector3_RotateVectorWithinLimits(rotationA, &((CachContextState *)(g_camera))->handRotationLeft);
    Vector3_RotateVectorWithinLimits(rotationB, &((CachContextState *)(g_camera))->handRotationRight);
}
#else
void ApplySceneSplineAndRotationSetup() {
    Vector3 sampleTimes;
    float pull;
    float split;
    g_quadraticCurveRemaining = 40.0f;
    g_quadraticCurveProgress = 0.0f;
    sampleTimes.x = 0.0f;
    sampleTimes.y = g_quadraticCurveRemaining * 0.35f;
    sampleTimes.z = g_quadraticCurveRemaining;
    g_cachCurveStart.position = g_cachSwayEye;
    g_cachCurveEnd.position = g_cachSwayTarget;
    g_cachCurveStart.acceleration = ((CachContextState *)(g_camera))->cameraAux;
    pull = 0.299999983f;
    SetCachCurveMiddlePoint(pull, &g_cachCurveStart);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveStart);
    g_cachCurveEnd.acceleration = ((CachContextState *)(g_camera))->targetPosition;
    SetCachCurveMiddlePoint(pull, &g_cachCurveEnd);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveEnd);
    split = RandomFloat() > 0.5f ? 0.42999998f : 0.57f;
    sampleTimes.y = sampleTimes.z * split;
    g_cachCurveAnchorA.acceleration = CACH_LEFT_HAND.position;
    HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorA)), 7, &g_cachCurveAnchorA.position);
    SetCachCurveMiddlePoint(pull, &g_cachCurveAnchorA);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorA);
    sampleTimes.y = sampleTimes.z - sampleTimes.y;
    memcpy(&(g_cachCurveAnchorB.acceleration), &(CACH_RIGHT_HAND.position), sizeof(g_cachCurveAnchorB.acceleration));
    HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorB)), 7, &g_cachCurveAnchorB.position);
    SetCachCurveMiddlePoint(pull, &g_cachCurveAnchorB);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorB);
    g_cachArmRotationA = ((CachContextState *)(g_camera))->armRotationLeft;
    memcpy(&(g_cachArmRotationB), &(((CachContextState *)(g_camera))->armRotationRight), sizeof(g_cachArmRotationB));
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), g_cachHandRotationA.x, g_cachHandRotationA.y, g_cachHandRotationA.z);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), g_cachHandRotationB.x, g_cachHandRotationB.y, g_cachHandRotationB.z);
    Vector3_RotateVectorWithinLimits(&g_cachHandRotationA, &(((CachContextState *)(g_camera))->handRotationLeft));
    Vector3_RotateVectorWithinLimits(&g_cachHandRotationB, &(((CachContextState *)(g_camera))->handRotationRight));
}
#endif

#if SHENMUE_IS_S1
int32_t AdjustCameraViewAndFoV() {
    float blend;
    float opacity;
    int32_t fieldOfView;
    Vector3i *handA;
    Vector3i *handB;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 firstPosition;
    Vector3 secondPosition;
    Vector3 eye;
    Vector3 target;
    EvaluateCachCurve(g_quadraticCurveRemaining, &firstPosition, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &secondPosition, &g_cachCurveAnchorB);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(g_quadraticCurveRemaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    BlendEulerAngles(&(g_cachArmRotationA), &((CachContextState *)(g_camera))->armJointRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), (Vector3i *)&(*(int32_t (*)[3])&((CachContextState *)(g_camera))->armJointRotationRight)[0], blend);
    handA = &g_cachHandRotationA;
    BlendEulerAngles(handA, &((CachContextState *)(g_camera))->handRotationLeft, blend);
    handB = &g_cachHandRotationB;
    BlendEulerAngles(handB, (Vector3i *)&((CachContextState *)(g_camera))->handRotationRight.x, blend);
    opacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    if (opacity > ((CachContextState *)(g_camera))->savedPlayerOpacity)
        opacity = ((CachContextState *)(g_camera))->savedPlayerOpacity;
    opacity += blend * (0.0f - opacity);
    fieldOfView = CAME_GetFieldOfView();
    fieldOfView += (float)CACH_GetSignedAngleDifference(((CachContextState *)(g_camera))->examineFov, fieldOfView) * blend;
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    ApplyRelativePositionToEntity(((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &firstPosition);
    ApplyRelativePositionToEntity(((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &secondPosition);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), handA->x, handA->y, handA->z);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), handB->x, handB->y, handB->z);
    CACH_SetSwayPositions(&eye, &target);
    ((Character *)(g_cacheTemporaryCharacter))->renderOpacity = opacity;
    CAME_SetFieldOfView(fieldOfView);
    return finished;
}
#else
int32_t AdjustCameraViewAndFoV() {
    Character *player;
    Character *first;
    HandModelWork *firstHand;
    Character *second;
    HandModelWork *secondHand;
    float blend;
    CachContextState *context;
    float opacity;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 firstPosition;
    Vector3 secondPosition;
    Vector3 eye;
    Vector3 target;
    EvaluateCachCurve(g_quadraticCurveRemaining, &firstPosition, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &secondPosition, &g_cachCurveAnchorB);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(g_quadraticCurveRemaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    context = ((CachContextState *)(g_camera));
    BlendEulerAngles(&(g_cachArmRotationA), &(context->armJointRotationLeft), blend);
    BlendEulerAngles(&(g_cachArmRotationB), &(context->armJointRotationRight), blend);
    BlendEulerAngles(&(g_cachHandRotationA), &(context->handRotationLeft), blend);
    BlendEulerAngles(&(g_cachHandRotationB), &(context->handRotationRight), blend);
    player = ((Character *)(g_cacheTemporaryCharacter));
    opacity = player->renderOpacity;
    if (opacity > context->savedPlayerOpacity)
        opacity = context->savedPlayerOpacity;
    opacity = SHEN_FMA(blend, 0.0f - opacity, opacity);
    first = ((Character *)(g_cameraTargetEntity));
    second = ((Character *)(g_shenmueCamera0));
    firstHand = ((HandModelWork *)(g_cameraAnchorA));
    secondHand = ((HandModelWork *)(g_cameraAnchorB));
    CHAR_SetWorldRotation(first, &g_cachArmRotationA);
    CHAR_SetWorldRotation(second, &g_cachArmRotationB);
    ApplyRelativePositionToEntity(first, firstHand, &firstPosition);
    ApplyRelativePositionToEntity(second, secondHand, &secondPosition);
    CACH_ApplyCompositeHandRotation(firstHand, g_cachHandRotationA.x, g_cachHandRotationA.y, g_cachHandRotationA.z);
    CACH_ApplyCompositeHandRotation(secondHand, g_cachHandRotationB.x, g_cachHandRotationB.y, g_cachHandRotationB.z);
    g_cachSwayEye = eye;
    g_cachSwayTarget = target;
    player->renderOpacity = opacity;
    return finished;
}
#endif

#if SHENMUE_IS_S1
void camCtrlUpdateAcceleration() {
    float scale;
    float lateral;
    float vertical;
    float depth;
    int32_t fieldOfView;
    Vector3 eye;
    Vector3 target;
#if defined(SHENMUE_S1_SHC)
    scale = 0.005208f;
#else
    scale = 0.0052079996f;
#endif
    switch (((const CachContextState *)(g_camera))->interactionType) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 30:
        vertical = 0.0f;
        lateral = (((const CachContextState *)(g_camera))->analogDelta.x * ((const CachContextState *)(g_camera))->halfExtents.x) * scale;
        depth = (((const CachContextState *)(g_camera))->analogDelta.y * ((const CachContextState *)(g_camera))->halfExtents.z) * scale;
        break;
    case 60:
        lateral = (((const CachContextState *)(g_camera))->analogDelta.x * ((const CachContextState *)(g_camera))->halfExtents.x) * scale;
        vertical = -((((const CachContextState *)(g_camera))->analogDelta.y * ((const CachContextState *)(g_camera))->halfExtents.y) * scale);
        depth = (((const CachContextState *)(g_camera))->analogDelta.y * ((const CachContextState *)(g_camera))->halfExtents.z) * scale;
        break;
    default:
        depth = 0.0f;
        lateral = (((const CachContextState *)(g_camera))->analogDelta.x * ((const CachContextState *)(g_camera))->halfExtents.x) * scale;
        vertical = -((((const CachContextState *)(g_camera))->analogDelta.y * ((const CachContextState *)(g_camera))->halfExtents.y) * scale);
        break;
    }
    CACH_ApplyExaminationViewOffset(&target, &((const CachContextState *)(g_camera))->lastAcceleratedTarget, lateral, vertical, depth);
    scale = 0.6666f;
    depth *= scale;
    vertical *= scale;
    lateral *= scale;
    CACH_ApplyExaminationViewOffset(&eye, &((const CachContextState *)(g_camera))->lastCurvePosition, lateral, vertical, depth);
    fieldOfView = ((int32_t)(((float)(((const CachContextState *)(g_camera))->examineFov)) * SHEN_FMA(0.0078125f, ((const CachContextState *)(g_camera))->analogDelta.z, 1.0f)));
    CACH_SetSwayPositions(&eye, &target);
    CAME_SetFieldOfView(fieldOfView);
}
#else
void camCtrlUpdateAcceleration() {
    int32_t type;
    float scale;
    float lateral;
    float vertical;
    float depth;
    Vector3 target;
    type = ((const CachContextState *)(g_camera))->interactionType;
    scale = 0.0078125f;
    lateral = (((const CachContextState *)(g_camera))->analogDelta.x * ((const CachContextState *)(g_camera))->halfExtents.x) * scale;
    vertical = 0.0f;
    depth = 0.0f;
    if (type == 0 || type == 1 || type == 2 || type == 3 || type == 30) {
        depth = (((const CachContextState *)(g_camera))->analogDelta.y * ((const CachContextState *)(g_camera))->halfExtents.z) * scale;
    } else if (type == 60) {
        vertical = -((((const CachContextState *)(g_camera))->analogDelta.y * ((const CachContextState *)(g_camera))->halfExtents.y) * scale);
        depth = (((const CachContextState *)(g_camera))->analogDelta.y * ((const CachContextState *)(g_camera))->halfExtents.z) * scale;
    } else {
        vertical = -((((const CachContextState *)(g_camera))->analogDelta.y * ((const CachContextState *)(g_camera))->halfExtents.y) * scale);
    }

    target.x = SHEN_FMA(lateral, ((const CachContextState *)(g_camera))->yawCosine, ((const CachContextState *)(g_camera))->lastAcceleratedTarget.x) - depth * ((const CachContextState *)(g_camera))->yawSine;
    target.y = ((const CachContextState *)(g_camera))->lastAcceleratedTarget.y + vertical;
    target.z = SHEN_FMA(depth, ((const CachContextState *)(g_camera))->yawCosine, SHEN_FMA(((const CachContextState *)(g_camera))->yawSine, lateral, ((const CachContextState *)(g_camera))->lastAcceleratedTarget.z));
    g_cachSwayEye = ((const CachContextState *)(g_camera))->lastCurvePosition;
    g_cachSwayTarget = target;
}
#endif

int32_t camCtrlUpdateAccelTerm() {
    int32_t finished;
#if SHENMUE_IS_S1
    float epsilon;
#endif
    CachContextState *const context = ((CachContextState *)(g_camera));
    finished = 1;
#if SHENMUE_IS_S1
    epsilon = 0.0001f;
    if (epsilon > context->analogDelta.x && context->analogDelta.x > -0.0001f && epsilon > context->analogDelta.y && context->analogDelta.y > -0.0001f &&
        epsilon > context->analogDelta.z && context->analogDelta.z > -0.0001f) {
        context->analogDelta.z = 0.0f;
        context->analogDelta.y = 0.0f;
        context->analogDelta.x = 0.0f;
        finished = 1;
    } else {
        context->analogDelta.x += CACH_GetReturnInputDelta(context->analogDelta.x);
        ((CachContextState *)(g_camera))->analogDelta.y += CACH_GetReturnInputDelta(((CachContextState *)(g_camera))->analogDelta.y);
        ((CachContextState *)(g_camera))->analogDelta.z += CACH_GetReturnInputDelta(((CachContextState *)(g_camera))->analogDelta.z);
        finished = 0;
    }
#else
    if (context->analogDelta.x == 0.0f && context->analogDelta.y == 0.0f) {
        finished = 1;
    } else {
        float deltaX;
        float deltaY;
        if ((deltaX = -context->analogDelta.x) > 10.0f || -10.0f > deltaX) {
            deltaX *= 0.099999994f;
        } else {
            if (deltaX > 1.0f)
                deltaX = 1.0f;
            if (-1.0f > deltaX)
                deltaX = -1.0f;
        }
        if ((deltaY = -context->analogDelta.y) > 10.0f || -10.0f > deltaY) {
            deltaY *= 0.099999994f;
        } else {
            if (deltaY > 1.0f)
                deltaY = 1.0f;
            if (-1.0f > deltaY)
                deltaY = -1.0f;
        }
        context->analogDelta.x += deltaX;
        ((CachContextState *)(g_camera))->analogDelta.y += deltaY;
        finished = 0;
    }
#endif
    camCtrlUpdateAcceleration();
    return finished;
}

#if SHENMUE_IS_S1
void UpdateWithCurve() {
    Vector3 sampleTimes;
    Vector3 *times;
    float *end;
    float *middle;
    CachQuadraticCurve *start;
    CachQuadraticCurve *finish;
    float pull;
    float side;
    float minimumY;
    float forward;
    g_quadraticCurveRemaining = 30.0f;
    g_quadraticCurveProgress = 0.0f;
    times = &sampleTimes;
    end = &times->z;
    middle = &times->y;
    times->x = 0.0f;
    *end = g_quadraticCurveRemaining;
    *middle = g_quadraticCurveRemaining * 0.35f;
    finish = &g_cachCurveEnd;
    start = &g_cachCurveStart;
    CACH_GetSwayPositions(&start->position, &finish->position);
    if (!((CachContextState *)(g_cacheData))->state) {
        CACH_UpdateSavedSearchView(&((CachContextState *)(g_camera))->previousEye, &((CachContextState *)(g_camera))->previousTarget);
    } else {
        ((CachContextState *)(g_camera))->previousEye = ((CachContextState *)(g_cacheData))->lastCurvePosition;
        ((CachContextState *)(g_camera))->previousTarget = ((CachContextState *)(g_cacheData))->lastAcceleratedTarget;
        ((CachContextState *)(g_camera))->savedFov = ((CachContextState *)(g_cacheData))->examineFov;
        ((CachContextState *)(g_cacheData))->analogDelta.z = 0.0f;
        ((CachContextState *)(g_cacheData))->analogDelta.y = 0.0f;
        ((CachContextState *)(g_cacheData))->analogDelta.x = 0.0f;
    }
    pull = 0.299999983f;
    side = ((CachContextState *)(g_camera))->interactionType == 10 || ((CachContextState *)(g_camera))->interactionType == 11 ? 0.049999998f : pull;
    minimumY = ((CachContextState *)(g_camera))->previousEye.y;
    if (minimumY > start->position.y)
        minimumY = start->position.y;
    minimumY -= ((CachContextState *)(g_camera))->previousEye.y + 0.35f;
    forward = 0.19999999f;
    start->acceleration = ((CachContextState *)(g_camera))->previousEye;
    SetCachCurveMiddlePoint(pull, start);
    FitCachQuadraticCurve(times, start);
    finish->acceleration = ((CachContextState *)(g_camera))->previousTarget;
    SetCachCurveMiddlePoint(pull, finish);
    FitCachQuadraticCurve(times, finish);
    *middle = *end * (RandomFloat() > 0.5f ? 0.42999998f : 0.57f);
    CACH_ApplyExaminationViewOffset(&g_cachCurveAnchorA.acceleration, &((CachContextState *)(g_camera))->previousEye, -side, minimumY, forward);
    HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorA)), 7, &g_cachCurveAnchorA.position);
    SetCachCurveMiddlePoint(0.59999996f, &g_cachCurveAnchorA);
    FitCachQuadraticCurve(times, &g_cachCurveAnchorA);
    *middle = *end - *middle;
    CACH_ApplyExaminationViewOffset(&g_cachCurveAnchorB.acceleration, &((CachContextState *)(g_camera))->previousEye, side, minimumY, forward);
    HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorB)), 7, &g_cachCurveAnchorB.position);
    SetCachCurveMiddlePoint(0.59999996f, &g_cachCurveAnchorB);
    FitCachQuadraticCurve(times, &g_cachCurveAnchorB);
    Vector3_RotateVectorWithinLimits(&g_cachHandRotationA, &(((CachContextState *)(g_camera))->handRotationLeft));
    Vector3_RotateVectorWithinLimits(&g_cachHandRotationB, (Vector3i *)&((CachContextState *)(g_camera))->handRotationRight.x);
}
#endif

#if SHENMUE_IS_DEMO
void UpdateWithCurve() {
    Vector3 sampleTimes;
    float pull;
    float side;
    float minimumY;
    float forward;
    float split;
    float handPull;
    g_quadraticCurveRemaining = 40.0f;
    g_quadraticCurveProgress = 0.0f;
    sampleTimes.x = 0.0f;
    sampleTimes.y = g_quadraticCurveRemaining * 0.35f;
    sampleTimes.z = g_quadraticCurveRemaining;
    g_cachCurveStart.position = g_cachSwayEye;
    g_cachCurveEnd.position = g_cachSwayTarget;
    if (!((CachContextState *)(g_cacheData))->state) {
        CACH_UpdateSavedSearchView(&((CachContextState *)(g_camera))->previousEye, &((CachContextState *)(g_camera))->previousTarget);
    } else {
        ((CachContextState *)(g_camera))->previousEye = ((CachContextState *)(g_cacheData))->lastCurvePosition;
        ((CachContextState *)(g_camera))->previousTarget = ((CachContextState *)(g_cacheData))->lastAcceleratedTarget;
        ((CachContextState *)(g_cacheData))->analogDelta.y = 0.0f;
        ((CachContextState *)(g_cacheData))->analogDelta.x = 0.0f;
    }
    pull = 0.299999983f;
    side = ((CachContextState *)(g_camera))->interactionType == 10 || ((CachContextState *)(g_camera))->interactionType == 11 ? 0.049999998f : pull;
    minimumY = ((CachContextState *)(g_camera))->previousEye.y;
    if (minimumY > g_cachCurveStart.position.y)
        minimumY = g_cachCurveStart.position.y;
    minimumY -= 0.35f;
    forward = 0.19999999f;
    g_cachCurveStart.acceleration = ((CachContextState *)(g_camera))->previousEye;
    SetCachCurveMiddlePoint(pull, &g_cachCurveStart);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveStart);
    g_cachCurveEnd.acceleration = ((CachContextState *)(g_camera))->previousTarget;
    SetCachCurveMiddlePoint(pull, &g_cachCurveEnd);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveEnd);
    split = RandomFloat() > 0.5f ? 0.42999998f : 0.57f;
    sampleTimes.y = sampleTimes.z * split;
    g_cachCurveAnchorA.acceleration.x = (((CachContextState *)(g_camera))->previousEye.x - side * ((CachContextState *)(g_camera))->yawCosine) - forward * ((CachContextState *)(g_camera))->yawSine;
    g_cachCurveAnchorA.acceleration.y = minimumY;
    g_cachCurveAnchorA.acceleration.z = SHEN_FMA(forward, ((CachContextState *)(g_camera))->yawCosine, ((CachContextState *)(g_camera))->previousEye.z - side * ((CachContextState *)(g_camera))->yawSine);
    HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorA)), 7, &g_cachCurveAnchorA.position);
    handPull = 0.59999996f;
    SetCachCurveMiddlePoint(handPull, &g_cachCurveAnchorA);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorA);
    sampleTimes.y = sampleTimes.z - sampleTimes.y;
    g_cachCurveAnchorB.acceleration.x = SHEN_FMA(((CachContextState *)(g_camera))->yawCosine, side, ((CachContextState *)(g_camera))->previousEye.x) - forward * ((CachContextState *)(g_camera))->yawSine;
    g_cachCurveAnchorB.acceleration.y = minimumY;
    g_cachCurveAnchorB.acceleration.z = SHEN_FMA(forward, ((CachContextState *)(g_camera))->yawCosine, SHEN_FMA(((CachContextState *)(g_camera))->yawSine, side, ((CachContextState *)(g_camera))->previousEye.z));
    HND_GetJointPosition(((HandModelWork *)(g_cameraAnchorB)), 7, &g_cachCurveAnchorB.position);
    SetCachCurveMiddlePoint(handPull, &g_cachCurveAnchorB);
    FitCachQuadraticCurve(&sampleTimes, &g_cachCurveAnchorB);
    Vector3_RotateVectorWithinLimits(&g_cachHandRotationA, &(((CachContextState *)(g_camera))->handRotationLeft));
    Vector3_RotateVectorWithinLimits(&g_cachHandRotationB, &(((CachContextState *)(g_camera))->handRotationRight));
}
#endif

#if SHENMUE_IS_S1
int32_t CalculateAndAdjustVectorsForCameraFieldOfView() {
    float blend;
    float opacity;
    int32_t fieldOfView;
    int32_t difference;
    Vector3i *handA;
    Vector3i *handB;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 firstPosition;
    Vector3 secondPosition;
    Vector3 eye;
    Vector3 target;
    EvaluateCachCurve(g_quadraticCurveRemaining, &firstPosition, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &secondPosition, &g_cachCurveAnchorB);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(g_quadraticCurveRemaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    BlendEulerAngles(&(g_cachArmRotationA), &((CachContextState *)(g_camera))->armRotationLeft, blend);
    BlendEulerAngles(&(g_cachArmRotationB), (Vector3i *)&(*(int32_t (*)[3])&((CachContextState *)(g_camera))->armRotationRight)[0], blend);
    handA = &g_cachHandRotationA;
    BlendEulerAngles(handA, &((CachContextState *)(g_camera))->handRotationLeft, blend);
    handB = &g_cachHandRotationB;
    BlendEulerAngles(handB, (Vector3i *)&((CachContextState *)(g_camera))->handRotationRight.x, blend);
    opacity = ((Character *)(g_cacheTemporaryCharacter))->renderOpacity;
    opacity += blend * (((CachContextState *)(g_camera))->savedPlayerOpacity - opacity);
    fieldOfView = CAME_GetFieldOfView();
    difference = CACH_GetSignedAngleDifference(((CachContextState *)(g_camera))->savedFov, fieldOfView);
    fieldOfView += (float)difference * blend;
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    ApplyRelativePositionToEntity(((Character *)(g_cameraTargetEntity)), ((HandModelWork *)(g_cameraAnchorA)), &firstPosition);
    ApplyRelativePositionToEntity(((Character *)(g_shenmueCamera0)), ((HandModelWork *)(g_cameraAnchorB)), &secondPosition);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), ((int32_t *)handA)[0], ((int32_t *)handA)[1], ((int32_t *)handA)[2]);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), ((int32_t *)handB)[0], ((int32_t *)handB)[1], ((int32_t *)handB)[2]);
    CACH_SetSwayPositions(&eye, &target);
    ((Character *)(g_cacheTemporaryCharacter))->renderOpacity = opacity;
    CAME_SetFieldOfView(fieldOfView);
    return finished;
}
#else
int32_t CalculateAndAdjustVectorsForCameraFieldOfView() {
    Character *player;
    float blend;
    float opacity;
    const int32_t finished = AdvanceQuadraticCurve(2.0f, 0.19999999f);
    Vector3 firstPosition;
    Vector3 secondPosition;
    Vector3 eye;
    Vector3 target;
    Character * first;
    Character * second;
    HandModelWork * firstHand;
    HandModelWork * secondHand;

    EvaluateCachCurve(g_quadraticCurveRemaining, &firstPosition, &g_cachCurveAnchorA);
    EvaluateCachCurve(g_quadraticCurveRemaining, &secondPosition, &g_cachCurveAnchorB);
    EvaluateCachCurve(g_quadraticCurveRemaining, &eye, &g_cachCurveStart);
    EvaluateCachCurve(g_quadraticCurveRemaining, &target, &g_cachCurveEnd);
    blend = 1.0f / (g_quadraticCurveRemaining + 1.0f);
    BlendEulerAngles(&(g_cachArmRotationA), &(((CachContextState *)(g_camera))->armRotationLeft), blend);
    BlendEulerAngles(&(g_cachArmRotationB), &(((CachContextState *)(g_camera))->armRotationRight), blend);
    BlendEulerAngles(&(g_cachHandRotationA), &(((CachContextState *)(g_camera))->handRotationLeft), blend);
    BlendEulerAngles(&(g_cachHandRotationB), &(((CachContextState *)(g_camera))->handRotationRight), blend);
    player = ((Character *)(g_cacheTemporaryCharacter));
    opacity = SHEN_FMA(blend, ((CachContextState *)(g_camera))->savedPlayerOpacity - player->renderOpacity, player->renderOpacity);
    first = ((Character *)(g_cameraTargetEntity));
    second = ((Character *)(g_shenmueCamera0));
    firstHand = ((HandModelWork *)(g_cameraAnchorA));
    secondHand = ((HandModelWork *)(g_cameraAnchorB));
    CHAR_SetWorldRotation(first, &g_cachArmRotationA);
    CHAR_SetWorldRotation(second, &g_cachArmRotationB);
    ApplyRelativePositionToEntity(first, firstHand, &firstPosition);
    ApplyRelativePositionToEntity(second, secondHand, &secondPosition);
    CACH_ApplyCompositeHandRotation(firstHand, g_cachHandRotationA.x, g_cachHandRotationA.y, g_cachHandRotationA.z);
    CACH_ApplyCompositeHandRotation(secondHand, g_cachHandRotationB.x, g_cachHandRotationB.y, g_cachHandRotationB.z);
    g_cachSwayEye = eye;
    g_cachSwayTarget = target;
    player->renderOpacity = opacity;
    return finished;
}
#endif

#if SHENMUE_IS_DEMO
void shenStartObserveMode() {
    const Vector3 *eye;
    const Vector3 *target;
    if (!(((CachContextState *)(g_camera))->gameState = CAME_GetPendingGameState()))
        ((CachContextState *)(g_camera))->previousAuthorState = CAME_GetAuthorGameState();
    else
        ((CachContextState *)(g_camera))->previousAuthorState = 0;
    CAME_GetEyePosition(&((CachContextState *)(g_camera))->previousEye);
    CAME_GetTargetPosition(&((CachContextState *)(g_camera))->previousTarget);
    ApplyPendingGameState(0);
    SetNewAuthorGameState(9);
    ((CachContextState *)(g_camera))->observeMode = 1;
    eye = &((CachContextState *)(g_camera))->previousEye;
    target = &((CachContextState *)(g_camera))->previousTarget;
    g_cachSwayEye = *eye;
    g_cachSwayTarget = *target;
    ((CachContextState *)(g_camera))->previousHelpTokenId = ((uint8_t)(UI_GetDefaultHelp(1)));
    ((CachContextState *)(g_camera))->previousButtonId = ((int8_t)(UI_GetDefaultHelp(0)));
    UI_SetDefaultHelp(31, 0);
}
#endif

void shenEndObserveMode() {
#if SHENMUE_IS_S1
    CAME_SetConversationInactive(0);
    ApplyPendingGameState(((CachContextState *)(g_camera))->gameState);
    SetNewAuthorGameState(((CachContextState *)(g_camera))->previousAuthorState);
    ((CachContextState *)(g_camera))->observeMode = -1;
    UI_SetDefaultHelp(((int8_t)(((CachContextState *)(g_camera))->previousHelpTokenId)), ((int8_t)(((CachContextState *)(g_camera))->previousButtonId)));
#else
    CAME_SetOverrideActive(0);
    ApplyPendingGameState(((CachContextState *)(g_camera))->gameState);
    SetNewAuthorGameState(((CachContextState *)(g_camera))->previousAuthorState);
    ((CachContextState *)(g_camera))->observeMode = -1;
    UI_SetDefaultHelp(((int8_t)(((CachContextState *)(g_camera))->previousHelpTokenId)), ((uint8_t)(((CachContextState *)(g_camera))->previousButtonId)));
#endif
}

void ApplyRelativePositionToEntity(Character *character, HandModelWork *hand, const Vector3 *position) {
#if SHENMUE_IS_S1
    Vector3 joint;
    HND_GetJointPosition(hand, 7, &joint);
    joint.x = position->x - joint.x;
    joint.y = position->y - joint.y;
    joint.z = position->z - joint.z;
    CACH_OffsetCharacterPosition(character, &joint);
#else
    Vector3 current;
    Vector3 joint;
    CHAR_GetPosition(character, &current);
    HND_GetJointPosition(hand, 7, &joint);
    current.x += position->x - joint.x;
    current.y += position->y - joint.y;
    current.z += position->z - joint.z;
    CHAR_SetWorldPosition(character, &current);
#endif
}

#if SHENMUE_IS_S1
void CACH_AttachHandsToTarget(Character *target) {
    CharacterNode *link;
    Vector3 position;
    if (target)
        link = CHAR_GetTransformNode(target);
    else
        link = nullptr;
#else
void UpdateEntityPositionRotation() {
    CharacterNodePrefix *const link = CHAR_GetTransformNode(((CameraControlState *)(g_cameraControl))->chara);
    Vector3 position;
#endif
    CHAR_GetPosition(((Character *)(g_cameraTargetEntity)), &position);
#if SHENMUE_IS_S1
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->child = link;
#else
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->transformLink = link;
#endif
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &position);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_GetPosition(((Character *)(g_shenmueCamera0)), &position);
#if SHENMUE_IS_S1
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->child = link;
#else
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->transformLink = link;
#endif
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &position);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
}

void ResolveCompositeTransformEuler(Character *character, HandModelWork *hand, Vector3i *handRotation, Vector3i *composite) {
    Matrix4x4 rotation;
    UnitCurrentMatrix();
#if SHENMUE_IS_S1
    Matrix4x4_SetViewMatrixFromEuler(((int32_t *)composite)[0], ((int32_t *)composite)[1], ((int32_t *)composite)[2]);
#else
    CACH_HAND_MATRIX(SetViewMatrixFromEuler)(((int32_t *)composite)[0], ((int32_t *)composite)[1], ((int32_t *)composite)[2]);
#endif

    GetMatrix(&rotation);
    CACH_ApplyCompositeHandRotation(hand, 0, 0, 0);
    HND_CaptureRootTransform(character, hand);
    Matrix4x4_Invert(nullptr);
    Matrix4x4_Push(nullptr);
    CACH_HAND_MATRIX(Multiply)(&rotation);
    CACH_ExtractEulerAngles(composite);
    UnitCurrentMatrix();
#if SHENMUE_IS_S1
    Matrix4x4_SetViewMatrixFromEuler(((int32_t *)handRotation)[0], ((int32_t *)handRotation)[1], ((int32_t *)handRotation)[2]);
#else
    CACH_HAND_MATRIX(SetViewMatrixFromEuler)(((int32_t *)handRotation)[0], ((int32_t *)handRotation)[1], ((int32_t *)handRotation)[2]);
#endif
    GetMatrix(&rotation);
    CACH_HAND_MATRIX(Pop)(1);
    CACH_HAND_MATRIX(Multiply)(&rotation);
    CACH_ExtractEulerAngles(handRotation);
    CACH_ApplyCompositeHandRotation(hand, ((int32_t *)handRotation)[0], ((int32_t *)handRotation)[1], ((int32_t *)handRotation)[2]);
}

void CACH_RebaseHandRotation(Character *character, HandModelWork *hand, const Vector3i *armRotation, Vector3i *handRotation) {
    Matrix4x4 rotation;
    CACH_ApplyCompositeHandRotation(hand, ((int32_t *)handRotation)[0], ((int32_t *)handRotation)[1], ((int32_t *)handRotation)[2]);
    HND_CaptureRootTransform(character, hand);
    CHAR_SetWorldRotation(character, armRotation);

    GetMatrix(&rotation);
    CACH_ApplyCompositeHandRotation(hand, 0, 0, 0);
    HND_CaptureRootTransform(character, hand);
    Matrix4x4_Invert(nullptr);
    CACH_HAND_MATRIX(Multiply)(&rotation);
    CACH_ExtractEulerAngles(handRotation);
    CACH_ApplyCompositeHandRotation(hand, ((int32_t *)handRotation)[0], ((int32_t *)handRotation)[1], ((int32_t *)handRotation)[2]);
}

void CACH_UpdateSavedSearchView(Vector3 *eye, Vector3 *target) {
    Vector3 searchEye;
    Vector3 searchTarget;
    if (SRCH_GetCameraEyeAndTarget(&searchEye, &searchTarget)) {
        *eye = searchEye;
        *target = searchTarget;
    }
}

#if SHENMUE_IS_S1
void UpdateHandMotData() {
    HandModelWork *first;
    Vector3 hidden;
    Character *const entity = ((Character *)(g_cameraTargetEntity));
    hidden.x = kCachHiddenPosition;
    hidden.y = kCachHiddenPosition;
    hidden.z = kCachHiddenPosition;
    CHAR_GetTransformNode(entity)->child = nullptr;
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->child = nullptr;
    CHAR_SetWorldPosition(entity, &hidden);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &hidden);
    CHAR_SetMotionFlags(entity, 3, 0);
    CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 0);
    first = ((HandModelWork *)(g_cameraAnchorA));
    HND_ResetMotion(first, 1, 0, 1);
    HND_ResetMotion(((HandModelWork *)(g_cameraAnchorB)), 1, 0, 1);
    CACH_ApplyCompositeHandRotation(first, 0, 0, 0);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), 0, 0, 0);
}
#else
void UpdateHandMotData() {
    Vector3 hidden;
    hidden.x = kCachHiddenPosition;
    hidden.y = kCachHiddenPosition;
    hidden.z = kCachHiddenPosition;
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &hidden);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &hidden);
    CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 0);
    CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 0);
    HND_ResetMotion(((HandModelWork *)(g_cameraAnchorA)), 1, 0, 1);
    HND_ResetMotion(((HandModelWork *)(g_cameraAnchorB)), 1, 0, 1);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), 0, 0, 0);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), 0, 0, 0);
}
#endif

#if SHENMUE_IS_DEMO
void PlaceHandsForFramedRelease() {
    CHAR_SetMotionFlags(((Character *)(g_cameraTargetEntity)), 3, 1);
    CHAR_SetMotionFlags(((Character *)(g_shenmueCamera0)), 3, 1);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &CACH_LEFT_HAND.position);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &CACH_RIGHT_HAND.position);
    memcpy(&g_cachArmRotationA, &((CachContextState *)(g_camera))->armJointRotationLeft, 12);
    memcpy(&g_cachArmRotationB, &((CachContextState *)(g_camera))->armJointRotationRight, 12);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[0],
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[1], (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationLeft)[2]);
    CACH_ApplyCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[0],
        (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[1], (*(int32_t (*)[3])&((CachContextState *)(g_camera))->handBaseRotationRight)[2]);
    memcpy(&g_cachHandRotationA, &((CachContextState *)(g_camera))->handBaseRotationLeft, 12);
    memcpy(&((CachContextState *)(g_camera))->handRotationLeft, &g_cachHandRotationA, 12);
    memcpy(&g_cachHandRotationB, &((CachContextState *)(g_camera))->handBaseRotationRight, 12);
    memcpy(&((CachContextState *)(g_camera))->handRotationRight, &g_cachHandRotationB, 12);
}
#endif

void SyncCurrentPositionAndRotationFromCamera() {
#if SHENMUE_IS_S1
    CACH_AttachHandsToTarget(((CachContextState *)(g_camera))->chara);
    CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), &g_cachHandRotationA);
    CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), &g_cachHandRotationB);
#else
    Vector3 position;
    CHAR_GetPosition(((Character *)(g_cameraTargetEntity)), &position);
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->transformLink = CHAR_GetTransformNode(((const CachContextState *)(g_camera))->chara);
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &position);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorA)), &g_cachHandRotationA);
    CHAR_GetPosition(((Character *)(g_shenmueCamera0)), &position);
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->transformLink = CHAR_GetTransformNode(((const CachContextState *)(g_camera))->chara);
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &position);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
    CACH_GetCompositeHandRotation(((HandModelWork *)(g_cameraAnchorB)), &g_cachHandRotationB);
#endif
}

#if SHENMUE_IS_DEMO
void CACH_DetachHandsFromTarget() {
    Vector3 position;

    CHAR_GetPosition(((Character *)(g_cameraTargetEntity)), &position);
    CHAR_GetTransformNode(((Character *)(g_cameraTargetEntity)))->transformLink = nullptr;
    CHAR_SetWorldPosition(((Character *)(g_cameraTargetEntity)), &position);
    CHAR_SetWorldRotation(((Character *)(g_cameraTargetEntity)), &g_cachArmRotationA);
    CHAR_GetPosition(((Character *)(g_shenmueCamera0)), &position);
    CHAR_GetTransformNode(((Character *)(g_shenmueCamera0)))->transformLink = nullptr;
    CHAR_SetWorldPosition(((Character *)(g_shenmueCamera0)), &position);
    CHAR_SetWorldRotation(((Character *)(g_shenmueCamera0)), &g_cachArmRotationB);
}
#endif

void ExpandExaminationBounds(Mt5Object *node, CachModelBounds *bounds) {
    const Vector3 *vector;
    const Vector3i *angles;
    if (node->sibling)
        Matrix4x4_Push(nullptr);
    if (node->kind != 254) {
        vector = &node->position;
        Matrix4x4_preTranslate(vector->x, vector->y, vector->z);
        angles = &node->rotation;
#if SHENMUE_IS_S1
        Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
        vector = &node->scale;
#else
        Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
        vector = &node->scale;
        if (vector->x != 1.0f || vector->y != 1.0f || vector->z != 1.0f)
#endif
        Matrix4x4_Scale(vector->x, vector->y, vector->z);
        if (node->mesh) {
            const BuiltInModel *const model = ((const BuiltInModel *)(node->mesh));
            int32_t count = model->vertexCount;
            const BuiltInModelVertex *vertex = model->vertices;
            float *const maxY = &bounds->maximum.y;
            float *const maxZ = &bounds->maximum.z;
            float *const minY = &bounds->minimum.y;
            float *const minZ = &bounds->minimum.z;
            float *const maxX = &bounds->maximum.x;
            for (; count > 0; --count, ++vertex) {
                Vector3 position;
                Matrix4x4_Push(nullptr);
                vector = &vertex->position;
                Matrix4x4_preTranslate(vector->x, vector->y, vector->z);
                GetTranslation(&position);
                Matrix4x4_Pop(1);
                if (bounds->minimum.x > position.x)
                    bounds->minimum.x = position.x;
                if (*minY > position.y)
                    *minY = position.y;
                if (*minZ > position.z)
                    *minZ = position.z;
                if (position.x > *maxX)
                    *maxX = position.x;
                if (position.y > *maxY)
                    *maxY = position.y;
                if (position.z > *maxZ)
                    *maxZ = position.z;
            }
        }
        if (node->child)
            ExpandExaminationBounds(node->child, bounds);
    }
    if (node->sibling) {
        Matrix4x4_Pop(1);
        ExpandExaminationBounds(node->sibling, bounds);
    }
}

#if SHENMUE_IS_S1
void ExpandExaminationBoundsWithin(Mt5Object *node, CachModelBounds *bounds, const CachModelBounds *box) {
    const Vector3 *vector;
    const Vector3i *angles;
    if (node->sibling)
        Matrix4x4_Push(nullptr);
    if (node->kind != 254) {
        vector = &node->position;
        Matrix4x4_preTranslate(vector->x, vector->y, vector->z);
        angles = &node->rotation;
        Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
        vector = &node->scale;
        Matrix4x4_Scale(vector->x, vector->y, vector->z);
        if (node->mesh) {
            const BuiltInModel *const model = ((const BuiltInModel *)(node->mesh));
            const float *const lowY = &box->minimum.y;
            const float *const lowZ = &box->minimum.z;
            const float *const highX = &box->maximum.x;
            const float *const highY = &box->maximum.y;
            const float *const highZ = &box->maximum.z;
            float *const minY = &bounds->minimum.y;
            float *const minZ = &bounds->minimum.z;
            float *const maxX = &bounds->maximum.x;
            float *const maxY = &bounds->maximum.y;
            float *const maxZ = &bounds->maximum.z;
            int32_t count = model->vertexCount;
            const BuiltInModelVertex *vertex = model->vertices;
            for (; count > 0; --count, ++vertex) {
                Vector3 point;
                Matrix4x4_Push(nullptr);
                vector = &vertex->position;
                Matrix4x4_preTranslate(vector->x, vector->y, vector->z);
                GetTranslation(&point);
                Matrix4x4_Pop(1);
                if (point.x > box->minimum.x && point.y > *lowY && point.z > *lowZ && *highX > point.x && *highY > point.y && *highZ > point.z) {
                    if (bounds->minimum.x > point.x)
                        bounds->minimum.x = point.x;
                    if (*minY > point.y)
                        *minY = point.y;
                    if (*minZ > point.z)
                        *minZ = point.z;
                    if (point.x > *maxX)
                        *maxX = point.x;
                    if (point.y > *maxY)
                        *maxY = point.y;
                    if (point.z > *maxZ)
                        *maxZ = point.z;
                }
            }
        }
        if (node->child)
            ExpandExaminationBoundsWithin(node->child, bounds, box);
    }
    if (node->sibling) {
        Matrix4x4_Pop(1);
        ExpandExaminationBoundsWithin(node->sibling, bounds, box);
    }
}
#else
void ExpandExaminationBoundsWithin(Mt5Object *node, CachModelBounds *bounds, const CachModelBounds *box) {
    Vector3 *minimum = &(bounds->minimum);
    Vector3 *maximum = &(bounds->maximum);
    Vector3 boxMinimum;
    Vector3 boxMaximum;
    boxMinimum = box->minimum;
    boxMaximum = box->maximum;
    while (true) {
        if (node->sibling)
            Matrix4x4_Push(nullptr);
        if (node->kind != 254)
        {
            const BuiltInModel *model;
            Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
            Matrix4x4_SetViewMatrixFromEuler(node->rotation.x, node->rotation.y, node->rotation.z);
            if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f)
                Matrix4x4_Scale(node->scale.x, node->scale.y, node->scale.z);
            model = ((const BuiltInModel *)(node->mesh));
            if (model) {
                const BuiltInModelVertex *vertex = model->vertices;
                int32_t index;
                for (index = 0; index < model->vertexCount; ++index, ++vertex) {
                    Vector3 local;
                    Vector3 point;
                    local = vertex->position;
                    Matrix4x4_Push(nullptr);
                    Matrix4x4_preTranslate(local.x, local.y, local.z);
                    GetTranslation(&point);
                    Matrix4x4_Pop(1);
                    if (point.x > boxMinimum.x && point.y > boxMinimum.y && point.z > boxMinimum.z && boxMaximum.x > point.x && boxMaximum.y > point.y &&
                        boxMaximum.z > point.z) {
                        if (minimum->x > point.x)
                            minimum->x = point.x;
                        if (minimum->y > point.y)
                            minimum->y = point.y;
                        if (minimum->z > point.z)
                            minimum->z = point.z;
                        if (point.x > maximum->x)
                            maximum->x = point.x;
                        if (point.y > maximum->y)
                            maximum->y = point.y;
                        if (point.z > maximum->z)
                            maximum->z = point.z;
                    }
                }
            }
            if (node->child)
                ExpandExaminationBoundsWithin(node->child, bounds, box);
        }
        if (!node->sibling)
            return;
        Matrix4x4_Pop(1);
        node = node->sibling;
    }
}
#endif

#if SHENMUE_IS_S1
void camCtrlSetAnchorNodeTo(const int8_t *pose, float blendFrames, Character *target) {
    HND_SetGripTarget(((HandModelWork *)(g_cameraAnchorA)), target);
    HND_SetGripTarget(((HandModelWork *)(g_cameraAnchorB)), target);
    HND_SetJointAnglesDegrees(((HandModelWork *)(g_cameraAnchorA)), pose, blendFrames);
    HND_SetJointAnglesDegrees(((HandModelWork *)(g_cameraAnchorB)), pose, blendFrames);
}
#endif

#if SHENMUE_IS_DEMO
void camCtrlSetAnchorNodeTo(const Vector3s *pose, float blendFrames, Character *target) {
#if MATCHING
    volatile int16_t frames;
#else
    int16_t frames;
#endif
    HND_SetGripTarget(((HandModelWork *)(g_cameraAnchorA)), target);
    HND_SetGripTarget(((HandModelWork *)(g_cameraAnchorB)), target);
    frames = ((int16_t)(((int32_t)(blendFrames))));
    HND_SetJointAngles16(((HandModelWork *)(g_cameraAnchorA)), pose, frames);
    HND_SetJointAngles16(((HandModelWork *)(g_cameraAnchorB)), pose, frames);
}
#endif

#if SHENMUE_IS_S1
void CACH_ApplyCompositeHandRotation(HandModelWork *hand, int32_t x, int32_t y, int32_t z) {
    Vector3i rotation;
    Vector3i *angles;
    Mt5Object *parent;
    Mt5Object *root = hand->primaryRoot;
    if (!root)
        return;
    angles = &rotation;
    angles->x = x;
    angles->y = y;
    angles->z = z;
    CACH_NormalizeEulerAngles(angles);
    parent = root->parent;
    if (parent) {
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        parent->rotation.x = (*(int32_t (*)[3])angles)[0] / 2;
        Matrix4x4_SetViewMatrixFromEuler((*(int32_t (*)[3])&parent->rotation)[0], (*(int32_t (*)[3])&parent->rotation)[1], (*(int32_t (*)[3])&parent->rotation)[2]);
        Matrix4x4_Invert(nullptr);
        Matrix4x4_SetViewMatrixFromEuler((*(int32_t (*)[3])angles)[0], angles->y, angles->z);
        CACH_ExtractEulerAngles(angles);
        MATRIX_CALL(Pop)(1);
    }
    HND_SetRootRotation(hand, angles->x, angles->y, angles->z);
}
#else
void CACH_ApplyCompositeHandRotation(HandModelWork *hand, int32_t x, int32_t y, int32_t z) {
    Vector3i rotation;
    Mt5Object *const root = hand->primaryRoot;
    if (!root)
        return;
    rotation.x = x;
    rotation.y = y;
    rotation.z = z;
    CACH_NormalizeEulerAngles(&rotation);
    if (root->parent) {
        root->parent->rotation.x = rotation.x / 2;
        root->parent->rotation.y = rotation.y / 4;
        root->parent->rotation.z = rotation.z / 4;
        PushUnitMatrix();
        MATRIX_CALL(SetViewMatrixFromEuler)(root->parent->rotation.x, root->parent->rotation.y, root->parent->rotation.z);
        Matrix4x4_Invert(nullptr);
        MATRIX_CALL(SetViewMatrixFromEuler)(rotation.x, rotation.y, rotation.z);
        CACH_ExtractEulerAngles(&rotation);
        MATRIX_CALL(Pop)(1);
    }
    HND_SetRootRotation(hand, rotation.x, rotation.y, rotation.z);
}
#endif

#if SHENMUE_IS_S1
void CACH_ApplyTargetViewOffset(Vector3 *output, const Vector3 *base, float lateral, float vertical, float depth) {
    output->x = SHEN_FMA(lateral, ((const CameraControlState *)(g_cameraControl))->yawCosine, base->x) - depth * ((const CameraControlState *)(g_cameraControl))->yawSine;
    output->y = base->y + vertical;
    output->z = SHEN_FMA(depth, ((const CameraControlState *)(g_cameraControl))->yawCosine, SHEN_FMA(lateral, ((const CameraControlState *)(g_cameraControl))->yawSine, base->z));
}

void CACH_ApplyExaminationViewOffset(Vector3 *output, const Vector3 *base, float lateral, float vertical, float depth) {
    output->x = SHEN_FMA(lateral, ((const CachContextState *)(g_camera))->yawCosine, base->x) - depth * ((const CachContextState *)(g_camera))->yawSine;
    output->y = base->y + vertical;
    output->z = SHEN_FMA(((const CachContextState *)(g_camera))->yawCosine, depth, SHEN_FMA(lateral, ((const CachContextState *)(g_camera))->yawSine, base->z));
}
#endif

#if SHENMUE_IS_DEMO
void ApplyPosAndEulerAnglesForNodes() {
    CameraControlState *const control = ((CameraControlState *)(g_cameraControl));
    CHAR_GetTransformNode(control->chara)->transformLink = control->savedLink;
    CHAR_SetWorldPosition(control->chara, &control->savedPosition);
    CHAR_SetWorldRotation(control->chara, &control->savedRotation);
}
#endif

void CACH_GetCompositeHandRotation(HandModelWork *hand, Vector3i *rotation) {
    Mt5Object *const root = hand->primaryRoot;
    if (!root) {
        rotation->z = 0;
        rotation->y = 0;
        rotation->x = 0;
        return;
    }
    HND_GetRootRotation(hand, rotation);
    if (root->parent) {
        Vector3i *parent;
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        parent = &(root->parent->rotation);
#if SHENMUE_IS_S1
        Matrix4x4_SetViewMatrixFromEuler(parent->x, parent->y, parent->z);
        Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
#else
        CACH_HAND_MATRIX(SetViewMatrixFromEuler)(parent->x, parent->y, parent->z);
        CACH_HAND_MATRIX(SetViewMatrixFromEuler)(rotation->x, rotation->y, rotation->z);
#endif
        CACH_ExtractEulerAngles(rotation);
        CACH_HAND_MATRIX(Pop)(1);
    }
}

void CACH_OffsetCharacterPosition(Character *character, const Vector3 *delta) {
    Vector3 position;
    CHAR_GetPosition(character, &position);
    position.x += delta->x;
    position.y += delta->y;
    position.z += delta->z;
    CHAR_SetWorldPosition(character, &position);
}

void BlendEulerAngles(Vector3i *angles, const Vector3i *target, float amount) {
#if SHENMUE_IS_S1
    (*(int32_t (*)[3])angles)[0] = ((int32_t)(((float)(CACH_GetSignedAngleDifference(target->x, (*(int32_t (*)[3])angles)[0]))) * amount + ((float)((*(int32_t (*)[3])angles)[0]))));
    (*(int32_t (*)[3])angles)[1] = ((int32_t)(((float)(CACH_GetSignedAngleDifference(target->y, (*(int32_t (*)[3])angles)[1]))) * amount + ((float)((*(int32_t (*)[3])angles)[1]))));
    (*(int32_t (*)[3])angles)[2] = ((int32_t)(((float)(CACH_GetSignedAngleDifference(target->z, (*(int32_t (*)[3])angles)[2]))) * amount + ((float)((*(int32_t (*)[3])angles)[2]))));
#else
    int32_t *angle;
    angles->x = ((int32_t)(((float)(CACH_GetSignedAngleDifference(target->x, angles->x))) * amount + ((float)(angles->x))));
    angle = &angles->y;
    *angle = ((int32_t)(((float)(CACH_GetSignedAngleDifference(target->y, *angle))) * amount + ((float)(*angle))));
    angle = &angles->z;
    *angle = ((int32_t)(((float)(CACH_GetSignedAngleDifference(target->z, *angle))) * amount + ((float)(*angle))));
#endif
    CACH_NormalizeEulerAngles(angles);
}

void Matrix4x4_ComposeFromRotation(Vector3i *rotation) {
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    CACH_NormalizeEulerAngles(rotation);
    MATRIX_CALL(RotateAroundY_Wrapper)(rotation->y);
    MATRIX_CALL(RotateAroundZ_Wrapper)(rotation->z);
    MATRIX_CALL(RotateAroundX_Wrapper)(rotation->x);
    CACH_ExtractEulerAngles(rotation);
    MATRIX_CALL(Pop)(1);
}

void CACH_NormalizeEulerAngles(Vector3i *rotation) {
    int32_t *angle;
    if (rotation->x & 0x8000)
        rotation->x = rotation->x | 0xffff0000;
    else
        rotation->x = ((uint16_t)(rotation->x));
    angle = &rotation->y;
    if (*angle & 0x8000)
        *angle = *angle | 0xffff0000;
    else
        *angle = ((uint16_t)(*angle));
    angle = &rotation->z;
    if (*angle & 0x8000)
        *angle = *angle | 0xffff0000;
    else
        *angle = ((uint16_t)(*angle));
}

int32_t CACH_GetSignedAngleDifference(int32_t target, int32_t current) {
    int32_t difference = target - current;
    if (difference & 0x8000)
        difference |= 0xffff0000;
    else
        difference = ((uint16_t)(difference));
    return difference;
}

#if SHENMUE_IS_S1
static void CACH_FoldAngleMagnitude(int32_t *value) {
    *value = -(*value | 0xffff0000);
}

void Vector3_RotateVectorWithinLimits(const Vector3i *reference, Vector3i *angles) {
    int32_t direct;
    int32_t flipped;
    int32_t *value;
    const int32_t *referenceY;
    int32_t *angleY;
    const int32_t *referenceZ;
    int32_t *angleZ;
    Vector3i magnitude;
    Vector3i *const m = &magnitude;
    flipped = 0;
    direct = 0;
    m->x = ((uint16_t)(angles->x - reference->x));
    if (m->x & 0x8000)
        CACH_FoldAngleMagnitude(&m->x);
    referenceY = &reference->y;
    angleY = &angles->y;
    m->y = ((uint16_t)(*angleY - *referenceY));
    if (m->y & 0x8000)
        CACH_FoldAngleMagnitude(&m->y);
    referenceZ = &reference->z;
    angleZ = &angles->z;
    if ((m->z = ((uint16_t)(*angleZ - *referenceZ))) & 0x8000)
        CACH_FoldAngleMagnitude(&m->z);
    value = &m->x;
    if (*value > 0x4000)
        direct++;
    if (m->y > 0x4000)
        direct++;
    if (m->z > 0x4000)
        direct++;
    *value = ((uint16_t)(angles->x - reference->x + 0x8000));
    if (*value & 0x8000)
        CACH_FoldAngleMagnitude(&m->x);
    m->y = ((uint16_t)(0x8000 - *angleY - *referenceY));
    if (m->y & 0x8000)
        CACH_FoldAngleMagnitude(&m->y);
    m->z = ((uint16_t)(*angleZ - *referenceZ + 0x8000));
    if (m->z & 0x8000)
        CACH_FoldAngleMagnitude(&m->z);
    if (m->x > 0x4000)
        flipped++;
    if (m->y > 0x4000)
        flipped++;
    if (m->z > 0x4000)
        flipped++;
    if (direct > flipped) {
        angles->x -= 0x8000;
        *angleY = 0x8000 - *angleY;
        *angleZ -= 0x8000;
        CACH_NormalizeEulerAngles(angles);
    }
}
#else
void Vector3_RotateVectorWithinLimits(const Vector3i *reference, Vector3i *angles) {
    int32_t direct;
    int32_t flipped;
    int32_t *value;
    const int32_t *referenceY;
    int32_t *angleY;
    const int32_t *referenceZ;
    int32_t *angleZ;
    Vector3i magnitude;
    flipped = 0;
    direct = 0;
    value = &magnitude.x;
    *value = ((uint16_t)(angles->x - reference->x));
    if (*value & 0x8000)
        *value = -(*value | 0xffff0000);
    referenceY = &reference->y;
    angleY = &angles->y;
    value = &magnitude.y;
    *value = ((uint16_t)(*angleY - *referenceY));
    if (*value & 0x8000)
        *value = -(*value | 0xffff0000);
    referenceZ = &reference->z;
    angleZ = &angles->z;
    value = &magnitude.z;
    *value = ((uint16_t)(*angleZ - *referenceZ));
    if (*value & 0x8000)
        *value = -(*value | 0xffff0000);
    value = &magnitude.x;
    if (*value > 0x4000)
        direct++;
    if (magnitude.y > 0x4000)
        direct++;
    if (magnitude.z > 0x4000)
        direct++;
    *value = ((uint16_t)(angles->x - reference->x + 0x8000));
    if (*value & 0x8000)
        *value = -(*value | 0xffff0000);
    value = &magnitude.y;
    *value = ((uint16_t)(0x8000 - *angleY - *referenceY));
    if (*value & 0x8000)
        *value = -(*value | 0xffff0000);
    value = &magnitude.z;
    *value = ((uint16_t)(*angleZ - *referenceZ + 0x8000));
    if (*value & 0x8000)
        *value = -(*value | 0xffff0000);
    if (magnitude.x > 0x4000)
        flipped++;
    if (magnitude.y > 0x4000)
        flipped++;
    if (magnitude.z > 0x4000)
        flipped++;
    if (direct > flipped) {
        angles->x -= 0x8000;
        *angleY = 0x8000 - *angleY;
        *angleZ -= 0x8000;
        CACH_NormalizeEulerAngles(angles);
    }
}
#endif

#if SHENMUE_IS_S1
void CACH_ExtractEulerAngles(Vector3i *rotation) {
    int32_t currentCount;
    int32_t alternateCount;
    float sine;
    int32_t *value;
    int32_t *angleY;
    int32_t *angleZ;
    Matrix4x4 matrix;
    Vector3i magnitude;
    int32_t *cursor;
    GetMatrix(&matrix);
    angleZ = &rotation->z;
    angleY = &rotation->y;
    sine = -matrix.rows[0].z;
    if (sine > 0.999999f) {
        *(&cursor) = (int32_t *)&matrix;
        rotation->x = ArcTan2Fixed(((float *)cursor)[4], ((float *)cursor)[5]);
        *angleY = 0x4000;
        *angleZ = 0;
    } else if (-0.999999f > sine) {
        *(&cursor) = (int32_t *)&matrix;
        rotation->x = ArcTan2Fixed(-((float *)cursor)[4], ((float *)cursor)[5]);
        *angleY = 0xc000;
        *angleZ = 0;
    } else {
        float normalizedY;
        float normalizedX;
        float cosine = 1.0f - sine * sine;
        cosine = SHEN_SQRT(cosine);
        normalizedY = matrix.rows[0].y / cosine;
        normalizedX = matrix.rows[0].x / cosine;
#if defined(SHENMUE_S1_SHC)
        {
            float pitchY = matrix.rows[1].z / cosine;
            float pitchX = matrix.rows[2].z / cosine;
            rotation->x = ArcTan2Fixed(pitchY, pitchX);
        }
#else
        rotation->x = ArcTan2Fixed(matrix.rows[1].z / cosine, matrix.rows[2].z / cosine);
#endif
        *angleY = ArcTan2Fixed(sine, cosine);
        *angleZ = ArcTan2Fixed(normalizedY, normalizedX);
    }
    if (((uint16_t)(rotation->x)) >= 0x8000 && ((uint16_t)(*angleZ)) >= 0x8000) {
        rotation->x = ((uint16_t)(rotation->x)) - 0x8000;
        *angleY = 0x8000 - ((uint16_t)(*angleY));
        *angleZ = ((uint16_t)(*angleZ)) - 0x8000;
    }
    alternateCount = 0;
    currentCount = 0;
    if ((magnitude.x = ((uint16_t)(rotation->x))) & 0x8000) {
        *(&cursor) = &magnitude.x;
        *cursor = -(*cursor | 0xffff0000);
    }
    if ((magnitude.y = ((uint16_t)(*angleY))) & 0x8000) {
        *(&cursor) = &magnitude.y;
        *cursor = -(*cursor | 0xffff0000);
    }
    if ((magnitude.z = ((uint16_t)(*angleZ))) & 0x8000) {
        *(&cursor) = &magnitude.z;
        *cursor = -(*cursor | 0xffff0000);
    }
    value = &magnitude.x;
    if (*value > 0x4000)
        currentCount++;
    if (magnitude.y > 0x4000)
        currentCount++;
    if (magnitude.z > 0x4000)
        currentCount++;
    *value = ((uint16_t)(rotation->x + 0x8000));
    if (*value & 0x8000) {
        *(&cursor) = &magnitude.x;
        *cursor = -(*cursor | 0xffff0000);
    }
    if ((magnitude.y = ((uint16_t)(0x8000 - *angleY))) & 0x8000) {
        *(&cursor) = &magnitude.y;
        *cursor = -(*cursor | 0xffff0000);
    }
    if ((magnitude.z = ((uint16_t)(*angleZ + 0x8000))) & 0x8000) {
        *(&cursor) = &magnitude.z;
        *cursor = -(*cursor | 0xffff0000);
    }
    if (magnitude.x > 0x4000)
        alternateCount++;
    if (magnitude.y > 0x4000)
        alternateCount++;
    if (magnitude.z > 0x4000)
        alternateCount++;
    if (currentCount > alternateCount) {
        rotation->x -= 0x8000;
        *angleY = 0x8000 - *angleY;
        *angleZ -= 0x8000;
    }
    CACH_NormalizeEulerAngles(rotation);
}
#else
void CACH_ExtractEulerAngles(Vector3i *rotation) {
    int32_t currentCount;
    int32_t alternateCount;
    float sine;
    Matrix4x4 matrix;
    Vector3i magnitude;
    GetMatrix(&matrix);
    sine = -matrix.rows[0].z;
    if (sine > 0.999999f) {
        rotation->x = ArcTan2Fixed(matrix.rows[1].x, matrix.rows[1].y);
        rotation->y = 0x4000;
        rotation->z = 0;
    } else if (-0.999999f > sine) {
        rotation->x = ArcTan2Fixed(-matrix.rows[1].x, matrix.rows[1].y);
        rotation->y = 0xc000;
        rotation->z = 0;
    } else {
        float normalizedX;
        float normalizedY;
        float cosine = 1.0f - sine * sine;
        cosine = SHEN_SQRT(cosine);
        normalizedY = matrix.rows[0].y / cosine;
        normalizedX = matrix.rows[0].x / cosine;
        rotation->x = ArcTan2Fixed(matrix.rows[1].z / cosine, matrix.rows[2].z / cosine);
        rotation->y = ArcTan2Fixed(sine, cosine);
        rotation->z = ArcTan2Fixed(normalizedY, normalizedX);
    }
    if (((uint16_t)(rotation->x)) >= 0x8000 && ((uint16_t)(rotation->z)) >= 0x8000) {
        rotation->x = ((uint16_t)(rotation->x)) - 0x8000;
        rotation->y = 0x8000 - ((uint16_t)(rotation->y));
        rotation->z = ((uint16_t)(rotation->z)) - 0x8000;
    }
    magnitude.x = ((uint16_t)(rotation->x));
    if (magnitude.x & 0x8000)
        magnitude.x = -(magnitude.x | 0xffff0000);
    magnitude.y = ((uint16_t)(rotation->y));
    if (magnitude.y & 0x8000)
        magnitude.y = -(magnitude.y | 0xffff0000);
    magnitude.z = ((uint16_t)(rotation->z));
    if (magnitude.z & 0x8000)
        magnitude.z = -(magnitude.z | 0xffff0000);
    currentCount = 0;
    if (magnitude.x > 0x4000)
        currentCount++;
    if (magnitude.y > 0x4000)
        currentCount++;
    if (magnitude.z > 0x4000)
        currentCount++;
    magnitude.x = ((uint16_t)(rotation->x + 0x8000));
    if (magnitude.x & 0x8000)
        magnitude.x = -(magnitude.x | 0xffff0000);
    magnitude.y = ((uint16_t)(0x8000 - rotation->y));
    if (magnitude.y & 0x8000)
        magnitude.y = -(magnitude.y | 0xffff0000);
    magnitude.z = ((uint16_t)(rotation->z + 0x8000));
    if (magnitude.z & 0x8000)
        magnitude.z = -(magnitude.z | 0xffff0000);
    alternateCount = 0;
    if (magnitude.x > 0x4000)
        alternateCount++;
    if (magnitude.y > 0x4000)
        alternateCount++;
    if (magnitude.z > 0x4000)
        alternateCount++;
    if (currentCount > alternateCount) {
        rotation->x -= 0x8000;
        rotation->y = 0x8000 - rotation->y;
        rotation->z -= 0x8000;
    }
    CACH_NormalizeEulerAngles(rotation);
}
#endif

void SetCachCurveMiddlePoint(float amount, CachQuadraticCurve *curve) {
    Vector3 *const velocity = &curve->velocity;
    const Vector3 *const position = &curve->position;
    const Vector3 *const start = &curve->acceleration;
    velocity->x = SHEN_FMA(amount, position->x - start->x, start->x);
    velocity->y = SHEN_FMA(amount, position->y - start->y, start->y);
    velocity->z = SHEN_FMA(amount, position->z - start->z, start->z);
}

void FitCachQuadraticCurve(const Vector3 *sampleTimes, CachQuadraticCurve *curve) {
    int32_t axis;
    float *acceleration;
    float *velocity;
    float *position;
    const float first = sampleTimes->x;
    const float middle = sampleTimes->y;
    const float last = sampleTimes->z;
    const float firstSquared = first * first;
    const float middleSquared = middle * middle;
    const float firstMinusMiddle = first - middle;
    const float lastSquared = last * last;
    const float firstSquaresDifference = firstSquared - middleSquared;
    const float middleMinusLast = middle - last;
    const float lastSquaresDifference = middleSquared - lastSquared;
    const float denominator = firstSquaresDifference * middleMinusLast - firstMinusMiddle * lastSquaresDifference;
    position = &curve->position.x;
    acceleration = &curve->acceleration.x;
    velocity = &curve->velocity.x;
    for (axis = 0; axis < 3; ++axis) {
        const float centre = *velocity;
        const float a = ((*acceleration - centre) * middleMinusLast - (centre - *position) * firstMinusMiddle) / denominator;
        const float v = ((*acceleration - firstSquaresDifference * a) - centre) / firstMinusMiddle;
        const float start = *acceleration - firstSquared * a;
        *acceleration++ = a;
        *velocity++ = v;
        *position++ = start - first * v;
    }
}

void EvaluateCachCurve(float frame, Vector3 *output, const CachQuadraticCurve *curve) {
    float *out = (float *)(output);
    register const float *acceleration = &curve->acceleration.x;
    register const float *velocity = &curve->velocity.x;
    const float squared = frame * frame;
    const float *position = &curve->position.x;
    int32_t axis;
    for (axis = 0; axis < 3; ++axis)
        *out++ = *acceleration++ * squared + *velocity++ * frame + *position++;
}

int32_t AdvanceQuadraticCurve(float targetProgress, float stepSize) {
    if (((targetProgress * targetProgress) / stepSize) / 2.0f > g_quadraticCurveRemaining) {
        if ((g_quadraticCurveProgress -= stepSize) < stepSize)
            g_quadraticCurveProgress = stepSize;
    } else {
        if ((g_quadraticCurveProgress += stepSize) > targetProgress)
            g_quadraticCurveProgress = targetProgress;
    }
    g_quadraticCurveRemaining -= g_quadraticCurveProgress;
    if (g_quadraticCurveRemaining > 0.0f)
        return 0;
    g_quadraticCurveRemaining = 0.0f;
    return 1;
}

float CACH_GetInputDelta(float previous, int32_t input) {
    float delta = ((float)(input)) - previous;
    if (delta > 3.0f || -3.0f > delta) {
        delta *= 0.03333f;
    } else {
        if (delta > 0.1f)
            delta = 0.1f;
        if (-0.1f > delta)
            delta = -0.1f;
    }
    return delta;
}

#if SHENMUE_IS_S1
float CACH_GetReturnInputDelta(float value) {
    float delta = -value;
    (void)&value;
    if (delta > 10.0f || -10.0f > delta)
        delta *= 0.1f;
    else {
        if (delta > 1.0f)
            delta = 1.0f;
        if (-1.0f > delta)
            delta = -1.0f;
    }
    return delta;
}

void CACH_Init() {
    int32_t index;
    for (index = 0; index < 8; ++index) {
        strcpy(g_faceModelCache[index].filename, "NULL");
        g_faceModelCache[index].state = 0;
        g_faceModelCache[index].modelRoot = nullptr;
        g_faceModelCache[index].modelOwner = nullptr;
    }
    AssignHNDP();
    HLib_EnqueueTaskWithoutParameter(SetupESOP, 14, 0);
    HLib_EnqueueTaskWithoutParameter(UPDB_Callback, 3, 0);
    UpdateScenarioProgressStep();
}
#endif

#if SHENMUE_IS_DEMO
void CACH_Init() {
    FACE_ResetModelCache();
    g_faceCacheUpdateState = 0;
    AssignHNDP();
    g_faceCacheStartupState = 0;
    HLib_EnqueueTaskWithoutParameter(UPDB_Callback, 3, 0);
    UpdateScenarioProgressStep();
}
#endif

#endif
