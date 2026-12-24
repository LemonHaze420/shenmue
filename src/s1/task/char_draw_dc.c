#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/debug_print_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/collision_dc.h"
#include "s1/initialization_dc.h"
#include "s1/lighting_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_tmnm_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/shadow_volume_dc.h"
#include "s1/task/obje_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/drwp_dc.h"
#include "s1/task/paus_dc.h"


DRWPEntitySlot g_characterDrawSlots[33] = {0};
int32_t g_characterDrawCount = 0;
int32_t g_characterAcceptedDrawCount = 0;
int32_t g_characterObjectDrawCount = 0;
int32_t g_MaxEntitiesPerType = 6;
Character *g_CEWP_Ptr_0 = nullptr;
float g_fLightingIntensity = 0.0f;
int32_t g_attachedModelForcedVisible = 1;

int32_t DRWP_SetMaximumCharacters(int32_t count) {
    const int32_t previous = g_MaxEntitiesPerType;
    g_MaxEntitiesPerType = count;
    return previous;
}

void CHAR_DrawDefaultFigure(Character *character) {
     CharacterDrawCallback draw;

    if (!character->attachmentControl)
        return;
    Matrix4x4_Push(nullptr);
    TransformCharacterHierarchyZYX(CHAR_GetTransformNode(character));
    if (character->scale.x != 1.0f || character->scale.y != 1.0f || character->scale.z != 1.0f)
        njScale(nullptr, character->scale.x, character->scale.y, character->scale.z);
    draw = character->drawCallback;
    ResetGraphicsWorkspace();
    draw(character->attachmentControl, character->renderOpacity);
    if (OBJE_ShouldReflectCharacter(character)) {
        Matrix4x4_Pop(1);
        Matrix4x4_Push(nullptr);
        Matrix4x4_Multiply(OBJE_GetReflectionMatrix());
        TransformCharacterHierarchyZYX(CHAR_GetTransformNode(character));
        if (character->scale.x != 1.0f || character->scale.y != 1.0f || character->scale.z != 1.0f)
            njScale(nullptr, character->scale.x, character->scale.y, character->scale.z);
        g_is_busy_transform = 1;
        ResetGraphicsWorkspace();
        draw(character->attachmentControl, 1.0f);
        g_is_busy_transform = 0;
    }
    Matrix4x4_Pop(1);
}

void CHAR_DrawDefaultShadow(Character *character) {
    Vector3 position;
    float height;
    Vector3i rotation;
     CharacterDrawCallback draw;

    if (!character->shadowObject)
        return;
    Matrix4x4_Push(nullptr);

    CHAR_GetLocalPosition(character, &position);

    if (!(character->flags.value & 0x100U)) {
        COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
        height = MapProbe_UpdateIntersectionStateAtPoint(&position);
    } else {
        height = character->shadowHeight;
    }
    CHAR_GetPosition(character, &position);

    CHAR_GetWorldRotation(character, &rotation);
    draw = character->alphaDrawCallback;
    ResetGraphicsWorkspace();
    if (character->shadowMode == 2 || character->shadowMode == 3) {
        Vector3 offset;
        int32_t yaw;
        Vector3 scale;
        BuiltInModel *const model = GetBuiltInModel(character->shadowMode == 2 ? 5 : 4);
        offset = character->shadowPosition;
        yaw = character->shadowParameter;
        scale = character->shadowScale;
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        rotation.y = ((int32_t)(((uint32_t)(rotation.y)) + ((uint32_t)(yaw))));
        DrawProjectedBuiltInShadow(&position, &rotation, &scale, model, character, height);
    } else {
        Vector3 scale;
        void *model = character->attachmentControl;
        float direction = -1.0f;
        if (character->shadowMode == 1) {
            model = character->shadowObject == GetShadowMeshData() ? character->attachmentControl : character->shadowObject;
            direction = 1.0f;
        } else if (character->shadowMode == 6) {
            direction = 0.5f;
        }
        scale = character->scale;
        DrawProjectedCharacterShadow(draw, &position, &rotation, &scale, character->attachmentControl, model, character, height, direction);
    }
    Matrix4x4_Pop(1);
}

Character *FIXO_GetOwner(Character *character) {
    const FixedObjectWork *const work = ((const FixedObjectWork *)(GetHeapMemoryForMODL(character, COMPONENT_FIXO)));
    return work->owner;
}

void CHAR_UpdateAttachedModelPose(Character *character) {
    Mt5Object *node;
    float frame;
    int32_t parameter;
    int32_t mode;
    int32_t index;
    Character * owner;
    const MapControlData * control;

    if (PAUS_GetMenuPauseState())
        return;
    owner = FIXO_GetOwner(character);
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    node = ((Mt5Object *)(character->attachmentControl));
    if (!owner || owner != control->ryo)
        return;
    if (!CHAR_HasMotionFlags(owner, 3)) {
        CHAR_SetMotionFlags(character, 3, 0);
        g_attachedModelForcedVisible = 0;
        return;
    }
    if (!CHAR_HasMotionFlags(character, 3) && !g_attachedModelForcedVisible) {
        CHAR_SetMotionFlags(character, 3, 1);
        g_attachedModelForcedVisible = 1;
    }
    frame = MOTI_GetCameraPresetMetric(MOTN_getMOTM(owner));

    mode = MOTM_GetChannelState(owner, 0, &parameter);
    index = 1;
    if (mode == 5) {
        TMNM_ApplyIntegerPose(frame, MOTN_GetDataForAnimId(0x2fb), node);
        do {
            if (index == 1)
                node->rotation.y = 0;
            else if (index == 5)
                node->rotation.z = ((int32_t)(((uint32_t)(node->rotation.z)) - 0x30eU));
            node = node->child;
            ++index;
        } while (node);
    } else if (mode == 6) {
        TMNM_ApplyIntegerPose(frame, MOTN_GetDataForAnimId(0x2fc), node);
        do {
            if (index == 1)
                node->rotation.y = 0;
            else if (index == 5)
                node->rotation.z = ((int32_t)(((uint32_t)(node->rotation.z)) - 0x1111U));
            else if (index == 6)
                node->rotation.z = 0xfe62;
            else if (index == 7)
                node->rotation.z = 0;
            node = node->child;
            ++index;
        } while (node);
    } else {
        do {
            if (index == 1)
                node->rotation.y = 0;
            node->rotation.z = 0;
            node = node->child;
            ++index;
        } while (node);
    }
}

#if SHENMUE_IS_DEMO
Character * DRWP_GetCEWP_Ptr_0() {
    return g_CEWP_Ptr_0;
}
#endif

int32_t DRWP_DispatchCharacter(Character *character, int32_t unused) {
    g_CEWP_Ptr_0 = character;
    CHAR_DrawComponentCallbacks(character);
    CHAR_DrawFigure(character);
    CHAR_DrawShadow(character);
    g_CEWP_Ptr_0 = nullptr;
    return 1;
}

void DRWP_DrawSortedCharacters() {
    int32_t index;
    for (index = 0; index < g_characterDrawCount && index < g_MaxEntitiesPerType; ++index) {
        float boost = (20.0f - g_characterDrawSlots[index].renderDistance) * 0.037499998f;
        if (boost < 0.0f)
            boost = 0.0f;
        SetLightIntensity(0, (boost + 1.0f) * g_fLightingIntensity);
        CommitLightState();
        DRWP_DispatchCharacter(g_characterDrawSlots[index].character, 0);
    }
}

int32_t DRWP_CollectCharacter(Character *character, int32_t unused) {
    const MapControlData * control;

    if (!character)
        return 1;
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (character == control->ryo) {
        if (CHAR_HasMotionFlags(character, 0)) {
            float boost = (20.0f - character->cachedCullDistance) * 0.037499998f;
            if (boost < 0.0f)
                boost = 0.0f;
            SetLightIntensity(0, (boost + 1.0f) * g_fLightingIntensity);
            CommitLightState();
            DRWP_DispatchCharacter(character, 0);
            ++g_characterAcceptedDrawCount;
        }
    } else if (MOTM_HasComponent(character) && CHAR_HasMotionFlags(character, 0) && character->renderOpacity != 0.0f) {
        const float distance = character->cachedViewPosition.z < 0.0f ? character->cachedCullDistance : 1000.0f;
        int32_t index = 0;
        for (; index < g_characterDrawCount; ++index) {
            if (distance < g_characterDrawSlots[index].renderDistance) {
                int32_t next;
                for (next = g_characterDrawCount; next > index; --next)
                    g_characterDrawSlots[next] = g_characterDrawSlots[next - 1];
                break;
            }
        }
        {
    struct DRWPEntitySlot initialValue0 = {0};
    initialValue0.renderDistance = distance;
    initialValue0.character = character;
    g_characterDrawSlots[index] = initialValue0;
}
        ++g_characterDrawCount;
        if (g_characterDrawCount > g_MaxEntitiesPerType)
            g_characterDrawCount = g_MaxEntitiesPerType;
        ++g_characterAcceptedDrawCount;
    }
    return 1;
}

int32_t DRWP_DrawObject(Character *character, int32_t unused) {
    if (character && !MOTM_HasComponent(character)) {
        DRWP_DispatchCharacter(character, 0);
        ++g_characterObjectDrawCount;
    }
    return 1;
}

void CharDraw_DRWP(TaskData * unused) {
    g_characterDrawCount = 0;
    g_characterObjectDrawCount = 0;
    g_characterAcceptedDrawCount = 0;
    g_fLightingIntensity = GetLightIntensity(0);
    ForEachCewpEntityApplyCallback(0, DRWP_CollectCharacter, 0);
    DRWP_DrawSortedCharacters();
    SetLightIntensity(0, g_fLightingIntensity);
    CommitLightState();
    ForEachCewpEntityApplyCallback(0, DRWP_DrawObject, 0);
}

#endif
