#include "shenmue_dc.h"

#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/hlib_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/osage_profiles_retail_dc.h"
#endif
#include "s1/task/char_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/scen/scen_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/cloth_model_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/mdlm_dc.h"
#include "s1/chrd_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_dc.h"
#include "s1/face_dc.h"
#include "s1/collision_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/motion_tmnm_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/motion_manager_dc.h"
#include "common/matrix_stack_dc.h"
#include "s1/model_loader_dc.h"
#include "common/types_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/char_navigation_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/mbst_dc.h"
#include "s1/matrix_stack_dc.h"
#include "s1/task/came_dc.h"
#include "s1/character_components_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/task/vf_fighting_style_dc.h"
#include "s1/motion_primary_dc.h"
#endif
#if SHENMUE_IS_S1
#include "s1/cloth_model_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/cloth_presets_retail_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/ctrl_dc.h"
#include <string.h>
#include "common/matrix_stack_dc.h"
#include "s1/collision_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/mdlm_dc.h"
#include "s1/chrd_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_dc.h"
#include "s1/face_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/motion_tmnm_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/effe_parameters_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/mobj_dc.h"
#include "s1/lighting_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/save_format_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/input_dc.h"
#include "s1/task/drwp_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/timing_dc.h"
#include <ctype.h>
#include "s1/task/scrl_dc.h"
#include "s1/task/scnt_dc.h"
#include "platform/dc/ninja_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/inventory_retail_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/walk3d_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/task/char_map_events_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/task/came_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/navigation_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/ewzo_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/motion_model_dc.h"
#include <stdio.h>
#include "common/types_dc.h"
#include "s1/task/char_navigation_dc.h"
#include "s1/task/mbst_dc.h"
#include "s1/matrix_stack_dc.h"
#include "common/math_dc.h"
#endif

#if !SHENMUE_IS_S1
void OSAG_Callback(Character *unused, void *unused1) {
}
#endif

#if SHENMUE_IS_S1

#if defined(SHENMUE_S1_SHC)
typedef int16_t OsageCollisionNodeId;
#else
typedef uint16_t OsageCollisionNodeId;
#endif
static const OsageReference kOsageReferences[5];
static const OsageCollisionNodeId kOsageCollisionNodeIds[28];
static const int16_t kOsageNodeKinds[15];

#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#define OSAG_RETAIL_INIT 1
#else
#define OSAG_RETAIL_INIT 0
#pragma inline(InitializeOsageWork)
static void InitializeOsageWork(OsageWork *work, Character *character, Mt5Object *model) {
#include "s1/osage_initialize_dc.inc"
}
#endif

void OSAG_Allocate(Character *character) {
#if OSAG_RETAIL_INIT
    const int16_t *kind;
    OsageWork *work;
    void *const *const modelPtr = &character->model;
    Mt5Object *const model = (Mt5Object *)*modelPtr;
    if (!model)
        return;
    for (kind = kOsageNodeKinds; ; ++kind) {
        if (*kind < 0)
            return;
        if (shenGetNodeByChildIdx(model, *kind))
            break;
    }
    work = (OsageWork *)AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_OSAG), sizeof(OsageWork), OSAG_Callback);
    if (!work)
        return;
    SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_OSAG), OSAG_Cleanup);
#include "s1/osage_initialize_dc.inc"
#else
    const int16_t *kind;
    OsageWork *work;
    Mt5Object *const model = ((Mt5Object *)(character->model));
    if (!model)
        return;
    for (kind = kOsageNodeKinds; ; ++kind) {
        if (*kind < 0)
            return;
        if (shenGetNodeByChildIdx(model, *kind)) {
            work = ((OsageWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_OSAG), sizeof(OsageWork), OSAG_Callback)));
            if (!work)
                return;
            SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_OSAG), OSAG_Cleanup);
            InitializeOsageWork(work, character, model);
            return;
        }
    }
#endif
}

#endif

void OSAG_AllocateSegments(OsageWork *work, Mt5Object *model) {
    int16_t index;
    const Vector3 *position;
    const Vector3i *rotation;
    if (model->sibling)
        Matrix4x4_Push(nullptr);
    position = &model->position;
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_preTranslate(position->x, position->y, position->z);
#else
    njTranslate(nullptr, position->x, position->y, position->z);
#endif
    rotation = &model->rotation;
    Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
    for (index = 0; kOsageNodeKinds[index] >= 0; ++index) {
        if (model->kind == kOsageNodeKinds[index]) {
            OSAG_AllocateSegment(work, model);
            break;
        }
    }
    if (model->child)
        OSAG_AllocateSegments(work, model->child);
    if (model->sibling) {
        MATRIX_CALL(Pop)(1);
        OSAG_AllocateSegments(work, model->sibling);
    }
}

void OSAG_AllocateSegment(OsageWork *work, Mt5Object *model) {
    Vector3 position;
    OsageSegment *const segment = ((OsageSegment *)(HLib_AllocHeapMemBlock(sizeof(OsageSegment), SHEN_NAME_VALUE(COMPONENT_OSAG))));
    if (!segment)
        return;

    GetTranslation(&position);
    segment->tag = COMPONENT_OSAG;
    segment->owner = work;
    segment->model = model;
    model->attachment = segment;
    segment->nodeKind = -1;
    segment->linkFlags = 0;
#if SHENMUE_IS_S1
    if (position.z > 0.0f)
#else
    if (position.z < 0.0f)
#endif
        segment->linkFlags |= 0x40U;
    if (position.x > 0.0f)
        segment->linkFlags |= 0x20U;
    segment->updateFlags = 0x80;
#if SHENMUE_IS_S1
    segment->localEndpoint.z = 0.0f;
    segment->localEndpoint.y = 0.0f;
    segment->localEndpoint.x = 0.0f;
    segment->previousEndpoint.z = 0.0f;
    segment->previousEndpoint.y = 0.0f;
    segment->previousEndpoint.x = 0.0f;
    segment->baseRotation = 0;
    {
        Vector3i *const rotation = &segment->rotation;
        rotation->z = 0;
        rotation->y = 0;
        rotation->x = 0;
    }
    segment->motionMagnitude = 0.0f;
    {
        Vector3 *const motion = &segment->motionAccumulator;
        motion->z = 0.0f;
        motion->y = 0.0f;
        motion->x = 0.0f;
    }
    segment->windPhaseZ = 0.0f;
    segment->windPhaseX = 0.0f;
    segment->angleX = RandomFloat() * 360.0f;
    segment->angleZ = RandomFloat() * 360.0f;
    {
        Vector2 *const pairs = ((Vector2 *)(&(segment->oscillatedAngleX)));
        int16_t index;
        for (index = 0; index < 10; ++index) {
            pairs[index].y = 0.0f;
            pairs[index].x = 0.0f;
        }
    }
#else
    memset(&(segment->localEndpoint), 0, sizeof(segment->localEndpoint));
    memset(&(segment->previousEndpoint), 0, sizeof(segment->previousEndpoint));
    segment->baseRotation = 0;
    memset(&(segment->rotation), 0, sizeof(segment->rotation));
    memset(&(segment->motionAccumulator), 0, sizeof(segment->motionAccumulator));
    segment->motionMagnitude = 0.0f;
    segment->windPhaseX = 0.0f;
    segment->windPhaseZ = 0.0f;
    segment->angleX = RandomFloat() * 360.0f;
    segment->angleZ = RandomFloat() * 360.0f;
    segment->oscillatedAngleX = 0.0f;
    segment->oscillatedAngleZ = 0.0f;
    { int16_t index = 0;
for (; index < 18; ++index)
        segment->u.history[index] = 0.0f;
}
#endif
    GetMatrix(&segment->transform);
    segment->state = 0;
#if SHENMUE_IS_S1
    segment->savedVertices = nullptr;
#endif

    segment->child = nullptr;
    segment->parent = nullptr;
    segment->next = work->segments;
    work->segments = segment;
#if SHENMUE_IS_S1
    if (model->kind == 131 && model->mesh) {
        BuiltInModelVertex *vertices = ((BuiltInModel *)model->mesh)->vertices;
        BuiltInModelVertex *saved =
            ((BuiltInModelVertex *)(HLib_AllocHeapMemBlock(((BuiltInModel *)model->mesh)->vertexCount * sizeof(BuiltInModelVertex), SHEN_NAME_VALUE(COMPONENT_OSAG))));
        segment->savedVertices = saved;
        if (vertices && saved) {
            int16_t index;
            for (index = 0; index < ((BuiltInModel *)(model->mesh))->vertexCount; index = ((int16_t)(index + 1)))
                *saved++ = *vertices++;
        }
    }
#endif
    if (model->parent) {
        OsageSegment *const parent = ((OsageSegment *)(model->parent->attachment));
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        if (parent && parent->tag == COMPONENT_OSAG && parent->model->kind == segment->model->kind) {
#else
        if (parent && parent->tag == COMPONENT_OSAG && parent->model->kind == model->kind) {
#endif
            segment->linkFlags = parent->linkFlags + 1;
            segment->parent = parent;
            parent->child = segment;
        }
    }
}

#if SHENMUE_IS_S1

void OSAG_Refresh(Character *character) {
#if OSAG_RETAIL_INIT
    const int16_t *kind;
    register OsageWork *work;
    if ((work = (OsageWork *)GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_OSAG)))) {
        OSAG_FreeSegments(work);
        work->imageName = 0;
    }
    {
        void *const *const modelPtr = &character->model;
        register Mt5Object *const model = (Mt5Object *)*modelPtr;
        if (!model)
            return;
        for (kind = kOsageNodeKinds; ; ++kind) {
            if (*kind < 0)
                return;
            if (shenGetNodeByChildIdx(model, *kind))
                break;
        }
        if (!work) {
            work = (OsageWork *)AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_OSAG), sizeof(OsageWork), OSAG_Callback);
            if (!work)
                return;
            SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_OSAG), OSAG_Cleanup);
        }
#include "s1/osage_initialize_dc.inc"
    }
#else
    register const int16_t *kind;
    OsageWork *work = ((OsageWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_OSAG))));
    if (work) {
        OSAG_FreeSegments(work);
        work->imageName = 0;
    }
    {
    Mt5Object *const model = ((Mt5Object *)(character->model));
    if (!model)
        return;
    for (kind = kOsageNodeKinds; *kind >= 0; ++kind) {
        if (!shenGetNodeByChildIdx(model, *kind))
            continue;
        if (!work) {
            work = ((OsageWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_OSAG), sizeof(OsageWork), OSAG_Callback)));
            if (!work)
                return;
            SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_OSAG), OSAG_Cleanup);
        }
        InitializeOsageWork(work, character, model);
        return;
    }
}
#endif
}
#undef OSAG_RETAIL_INIT
#endif

void OSAG_Cleanup(Character *unused, void *payload) {
    OSAG_FreeSegments(((OsageWork *)(payload)));
}

void Script_osageSetTarget(ScenarioContext *context, void *rawParams) {
    Character *character;
    OsageWork *work;
    if (!(character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)))))
        return;
    if (!(work = ((OsageWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_OSAG))))))
        return;
    work->targetProfile = nullptr;
    if (!(work->targetCharacter = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)((const uint32_t *)(rawParams) + 1)))))
        return;
    work->targetProfile = OSAG_SelectCollisionProfile(IMGM_GetSelectedModelName(work->targetCharacter));
}

void Script_InitializeOsag(ScenarioContext *context, void *params) {
    Character *character;
    if ((character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)))))
        CHAR_ResetAttachedSimulation(character);
}

void CHAR_ResetAttachedSimulation(Character *character) {
#if SHENMUE_IS_S1
    OsageWork *component;
    if ((component = ((OsageWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_OSAG))))) != nullptr) {
        OsageSegment *node;
        for (node = component->segments; node; node = node->next)
            node->updateFlags = ((uint8_t)((node->updateFlags & 0xfU) | 0x80U));
    }
#else
    CharacterAttachmentComponent *const component = ((CharacterAttachmentComponent *)(GetHeapMemoryForMODL(character, COMPONENT_OSAG)));
    if (component) {
        CharacterAttachmentNode *node;
        for (node = component->nodes; node; node = node->next)
            node->flags = ((uint8_t)((node->flags & 0xfU) | 0x80U));
    }
#endif
    CHAR_SetAttachedControlFlags(character, 0x10, 1);
}

void Script_osagUtil(ScenarioContext *context, void *rawParams) {
    Character *character;
    OsageWork *osage;
    if (!(character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)))))
        return;
    if ((osage = (OsageWork *)GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_OSAG))) != nullptr)
        osage->deltaOverride = *((const float *)((const uint32_t *)(rawParams) + 1));
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void Script_SetOsageFlags(ScenarioContext *unused0, void *rawParams) {
    const int32_t *const parameters = ((const int32_t *)(rawParams));
    const float *const value = ((const float *)(&(parameters[1])));
    switch (parameters[0]) {
    case 0:
    case 1:
        g_osageScaleControls[parameters[0]] = *value;
        break;
    case 10:
    case 11:
    case 20:
    case 21:
    case 30:
    case 31:
        g_osageAngleOffsets[parameters[0] % 10][parameters[0] / 10 - 1] = *value;
        break;
    case 2:
        g_osageHairOffset = *value;
        break;
    case 3:
        g_osageHairDelta = *value;
        break;
    }
}
#else
void Script_SetOsageFlags(ScenarioContext *unused0, void *rawParams) {
    const uint32_t *parameters;
    int32_t mode;
    if (!rawParams)
        return;
    parameters = ((const uint32_t *)(rawParams));
    mode = ((int32_t)(parameters[0]));
    switch (mode) {
    case 0:
    case 1:
        g_osageAngleControls[mode] = (*((const float *)(&(parameters[1]))));
        break;
    case 2:
        g_osageHairOffset = (*((const float *)(&(parameters[1]))));
        break;
    case 10:
    case 11:
    case 20:
    case 21:
        g_osageAngleControls[2 + 2 * (mode % 10) + mode / 10 - 1] = u32AsFloat((uint32_t)(parameters[1]));
        break;
    default:
        break;
    }
}

#endif

void OSAG_FreeSegments(OsageWork *work) {
    OsageSegment *segment;
    for (segment = work->segments; segment; segment = segment->next) {
        if (segment->model)
            segment->model->attachment = nullptr;
#if SHENMUE_IS_S1
        {
            BuiltInModelVertex *vertex;
            const BuiltInModelVertex *saved = segment->savedVertices;
            if (saved) {
                vertex = ((BuiltInModel *)(segment->model->mesh))->vertices;
                if (vertex) {
                    int16_t index;
                    for (index = 0; index < ((BuiltInModel *)(segment->model->mesh))->vertexCount; index = ((int16_t)(index + 1)))
                        *vertex++ = *saved++;
                }
                HLib_FreeTaskDataDefault(((TaskData *)(segment->savedVertices)));
            }
        }
#endif
        HLib_FreeTaskDataDefault(((TaskData *)(segment)));
    }
    work->segments = nullptr;
}

const OsageProfilePoint *OSAG_SelectCollisionProfile(uint32_t name) {
    int32_t index;
#if SHENMUE_IS_S1
    switch (name) {
    case SHEN_NAME4('S', 'H', 'D', 0):
    case SHEN_NAME4('H', 'P', 'E', 0):
    case SHEN_NAME4('S', 'I', 'H', 0):
    case SHEN_NAME4('S', 'I', 'N', 0):
    case SHEN_NAME4('H', 'G', 'R', 0):
    case SHEN_NAME4('M', 'G', 'R', 0):
    case SHEN_NAME4('S', 'I', 'X', 0):
    case SHEN_NAME4('S', 'H', 'Y', 0):
        return kOsageCollisionProfile0;
    case SHEN_NAME4('S', 'I', 'Y', 0):
        return kOsageCollisionProfile1;
    case SHEN_NAME4('H', 'S', 'A', 0):
    case SHEN_NAME4('H', 'S', 'B', 0):
    case SHEN_NAME4('R', 'F', 'D', 0):
    case SHEN_NAME4('M', 'M', 'E', 0):
    case SHEN_NAME4('S', 'Y', 'E', 0):
    case SHEN_NAME4('S', 'Y', 'J', 0):
    case SHEN_NAME4('N', 'Z', 'M', 0):
    case SHEN_NAME4('H', 'G', 'N', 0):
    case SHEN_NAME4('F', 'R', 'O', 0):
    case SHEN_NAME4('S', 'Y', 'P', 0):
    case SHEN_NAME4('N', 'A', 'T', 0):
    case SHEN_NAME4('S', 'E', 'U', 0):
        return kOsageCollisionProfile2;
    case SHEN_NAME4('R', 'E', 'N', 0):
        return kOsageCollisionProfile3;
    case SHEN_NAME4('C', 'H', 'J', 0):
        return kOsageCollisionProfile4;
    case SHEN_NAME4('K', 'O', 'K', 0):
        return kOsageCollisionProfile5;
    case SHEN_NAME4('X', '6', '2', 0):
        return kOsageCollisionProfile6;
    case SHEN_NAME4('I', 'W', 'A', 0):
    case SHEN_NAME4('I', 'W', 'O', 0):
        return kOsageCollisionProfile7;
    case SHEN_NAME4('F', 'U', 'B', 0):
    case SHEN_NAME4('F', 'U', 'C', 0):
    case SHEN_NAME4('F', 'U', 'D', 0):
    case SHEN_NAME4('F', 'U', 'K', 0):
        return kOsageCollisionProfile8;
    case SHEN_NAME4('J', 'K', 'A', 0):
    case SHEN_NAME4('J', 'K', 'B', 0):
        return kOsageCollisionProfile9;
    case SHEN_NAME4('T', 'O', 'G', 0):
        return kOsageCollisionProfile10;
    case SHEN_NAME4('A', 'M', 'E', 0):
    case SHEN_NAME4('A', 'M', 'G', 0):
        return kOsageCollisionProfile12;
    case SHEN_NAME4('S', 'I', 'A', 0):
        return kOsageCollisionProfile13;
    case SHEN_NAME4('H', 'G', 'C', 0):
        return kOsageCollisionProfile14;
    case SHEN_NAME4('M', 'I', 'H', 0):
        return kOsageCollisionProfile15;
    case SHEN_NAME4('Y', 'A', 'A', 0):
    case SHEN_NAME4('A', 'C', 'S', 0):
        return kOsageCollisionProfile16;
    case SHEN_NAME4('Y', 'Y', 'I', 0):
        return kOsageCollisionProfile17;
    case SHEN_NAME4('Z', 'Z', 'E', 0):
        return kOsageCollisionProfile18;
    case SHEN_NAME4('T', 'O', 'S', 0):
    case SHEN_NAME4('M', 'C', 'Z', 0):
        return kOsageCollisionProfile19;
    case SHEN_NAME4('K', 'A', 'Z', 0):
        return kOsageCollisionProfile20;
    case SHEN_NAME4('T', 'W', 'A', 0):
        return kOsageCollisionProfile21;
    case SHEN_NAME4('H', 'P', 'X', 0):
    case SHEN_NAME4('H', 'P', 'Y', 0):
        return kOsageCollisionProfile22;
    case SHEN_NAME4('G', 'K', 'B', 0):
        return kOsageCollisionProfile23;
    case SHEN_NAME4('J', 'O', 'J', 'L'):
    case SHEN_NAME4('K', 'A', 'O', 0):
    case SHEN_NAME4('T', 'H', 'S', 0):
    case SHEN_NAME4('K', 'H', 'Y', 0):
        return kOsageCollisionProfile24;
    case SHEN_NAME4('J', 'O', 'J', 'M'):
        return kOsageCollisionProfile25;
    case SHEN_NAME4('H', 'H', 'M', 0):
    case SHEN_NAME4('H', 'H', 'N', 0):
    case SHEN_NAME4('H', 'H', 'T', 0):
    case SHEN_NAME4('H', 'H', 'Y', 0):
        return kOsageCollisionProfile26;
    case SHEN_NAME4('S', 'Y', 'U', 0):
        return kOsageCollisionProfile27;
    case SHEN_NAME4('Y', 'A', 'B', 0):
        return kOsageCollisionProfile28;
    default:
        return kOsageCollisionProfile11;
    }
#else
    switch (name) {
    case SHEN_NAME4('X', '6', '2', '\0'):
        index = 5;
        break;
    case SHEN_NAME4('S', 'I', 'A', '\0'):
        index = 12;
        break;
    case SHEN_NAME4('J', 'K', 'A', '\0'):
    case SHEN_NAME4('J', 'K', 'B', '\0'):
        index = 8;
        break;
    case SHEN_NAME4('H', 'S', 'A', '\0'):
    case SHEN_NAME4('H', 'S', 'B', '\0'):
    case SHEN_NAME4('S', 'Y', 'E', '\0'):
    case SHEN_NAME4('S', 'Y', 'J', '\0'):
    case SHEN_NAME4('S', 'Y', 'P', '\0'):
    case SHEN_NAME4('N', 'A', 'T', '\0'):
    case SHEN_NAME4('S', 'E', 'U', '\0'):
    case SHEN_NAME4('N', 'Z', 'M', '\0'):
        index = 1;
        break;
    case SHEN_NAME4('I', 'W', 'A', '\0'):
        index = 6;
        break;
    case SHEN_NAME4('T', 'W', 'A', '\0'):
        index = 20;
        break;
    case SHEN_NAME4('G', 'K', 'B', '\0'):
        index = 22;
        break;
    case SHEN_NAME4('F', 'U', 'B', '\0'):
    case SHEN_NAME4('F', 'U', 'C', '\0'):
    case SHEN_NAME4('F', 'U', 'D', '\0'):
    case SHEN_NAME4('F', 'U', 'K', '\0'):
        index = 7;
        break;
    case SHEN_NAME4('H', 'G', 'C', '\0'):
        index = 13;
        break;
    case SHEN_NAME4('S', 'H', 'D', '\0'):
    case SHEN_NAME4('H', 'P', 'E', '\0'):
    case SHEN_NAME4('S', 'I', 'H', '\0'):
    case SHEN_NAME4('S', 'I', 'N', '\0'):
    case SHEN_NAME4('H', 'G', 'R', '\0'):
    case SHEN_NAME4('S', 'I', 'X', '\0'):
    case SHEN_NAME4('S', 'I', 'Y', '\0'):
    case SHEN_NAME4('S', 'H', 'Y', '\0'):
        index = 0;
        break;
    case SHEN_NAME4('A', 'M', 'E', '\0'):
    case SHEN_NAME4('A', 'M', 'G', '\0'):
        index = 11;
        break;
    case SHEN_NAME4('Z', 'Z', 'E', '\0'):
        index = 17;
        break;
    case SHEN_NAME4('T', 'O', 'G', '\0'):
        index = 9;
        break;
    case SHEN_NAME4('M', 'I', 'H', '\0'):
        index = 14;
        break;
    case SHEN_NAME4('Y', 'Y', 'I', '\0'):
        index = 16;
        break;
    case SHEN_NAME4('C', 'H', 'J', '\0'):
        index = 3;
        break;
    case SHEN_NAME4('J', 'O', 'J', '\0'):
    case SHEN_NAME4('K', 'A', 'O', '\0'):
    case SHEN_NAME4('T', 'H', 'S', '\0'):
    case SHEN_NAME4('K', 'H', 'Y', '\0'):
        index = 23;
        break;
    case SHEN_NAME4('K', 'O', 'K', '\0'):
        index = 4;
        break;
    case SHEN_NAME4('R', 'E', 'N', '\0'):
        index = 2;
        break;
    case SHEN_NAME4('A', 'C', 'S', '\0'):
        index = 15;
        break;
    case SHEN_NAME4('T', 'O', 'S', '\0'):
        index = 18;
        break;
    case SHEN_NAME4('H', 'P', 'X', '\0'):
    case SHEN_NAME4('H', 'P', 'Y', '\0'):
        index = 21;
        break;
    case SHEN_NAME4('K', 'A', 'Z', '\0'):
        index = 19;
        break;
    default:
        index = 10;
        break;
    }
    return kOsageCollisionProfiles[index];
#endif
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void OSAG_NoOp_2(void) {
}
#endif

#if SHENMUE_IS_DEMO
void OSAG_NoOp_3(void) {
}
#endif

#if SHENMUE_S1_DC_WESTERN
void OSAG_NoOp_1(void) {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_JP)
void OSAG_NoOp_0(void) {
}
#endif

#if SHENMUE_IS_S1
void OSAG_Callback(Character *unused, void *unused1) {
}

void OSAG_UpdatePose(Mt5Object *model, Character *character) {
    MotionInformationWork *motion;
    OsageWork *work;
    int16_t index;
    Vector3 origin;
    Vector3 endpoint;
    Vector3i rotation;
    Vector3i *angles;
    motion = MOTN_getMOTM(character);
    if (!motion)
        return;
    work = ((OsageWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_OSAG))));
    if (!work || !work->imageName)
        return;
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) || (defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU))
    if (!g_framePresentationPermission)
        return;
#endif
#if !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    if (SCNC_GetCurrentActionType()) {
        g_osageCameraDistanceSquared = 0.0f;
    } else if (!CHAR_IsActive(character) || !CHAR_HasMotionFlags(character, 0) || CHAR_GetOpacity(character) < 0.01f) {
        g_osageCameraDistanceSquared = 10000.0f;
    } else {
        float x;
        float z;
        CHAR_GetPosition(character, &origin);
        CAME_GetEyePosition(&endpoint);
        x = endpoint.x - origin.x;
        z = endpoint.z - origin.z;
        g_osageCameraDistanceSquared = SHEN_FMA(x, x, z * z);
    }
#endif
    Matrix4x4_Push(nullptr);
    for (index = 0; index < 5; ++index) {
        LoadMatrix(MOTN_GetNodeTransform(kOsageReferences[index].nodeId, ((MotionNodeRuntime *)(motion->previousNodes))));
        GetTranslation(&origin);
        Matrix4x4_Push(nullptr);
        Matrix4x4_preTranslate(kOsageReferences[index].base.x, kOsageReferences[index].base.y, kOsageReferences[index].base.z);
        GetTranslation(&endpoint);
        Matrix4x4_Pop(1);
        if ((endpoint.y -= origin.y) > 0.5f) {
            Matrix4x4_preTranslate(kOsageReferences[index].positive.x, kOsageReferences[index].positive.y, kOsageReferences[index].positive.z);
            GetTranslation(&endpoint);
        } else if (-0.5f > endpoint.y) {
            Matrix4x4_preTranslate(kOsageReferences[index].negative.x, kOsageReferences[index].negative.y, kOsageReferences[index].negative.z);
            GetTranslation(&endpoint);
        }
        endpoint.x -= origin.x;
        endpoint.z -= origin.z;
        work->referenceAngles[index] = Shenmue_Atan2Fixed(-endpoint.x, -endpoint.z) & 0xffff;
    }
    {
        const OsageCollisionNodeId *ids = kOsageCollisionNodeIds;
        const OsageProfilePoint *profile = work->profile;
        Vector4 *output = work->collisionPoints;
        for (index = 0; index < 28; ++index) {
            LoadMatrix(MOTN_GetNodeTransform(*ids++, ((MotionNodeRuntime *)(motion->previousNodes))));
            Matrix4x4_preTranslate(((float)(profile->x)) * 0.01f, ((float)(profile->y)) * 0.01f, ((float)(profile->z)) * 0.01f);
            GetTranslation((Vector3 *)output);
            (output++)->w = ((float)(profile->radius)) * 0.01f;
            ++profile;
        }
    }
    g_osageHasTargetCollision = 0;
    if (work->targetCharacter && work->targetProfile) {
        MotionInformationWork *const target = MOTN_getMOTM(work->targetCharacter);
        if (target) {
            const OsageCollisionNodeId *ids = kOsageCollisionNodeIds;
            const OsageProfilePoint *profile = work->targetProfile;
            Vector4 *output = g_osageTargetCollisionPoints;
            for (index = 0; index < 28; ++index) {
                LoadMatrix(MOTN_GetNodeTransform(*ids++, ((MotionNodeRuntime *)(target->previousNodes))));
                Matrix4x4_preTranslate(((float)(profile->x)) * 0.01f, ((float)(profile->y)) * 0.01f, ((float)(profile->z)) * 0.01f);
                GetTranslation((Vector3 *)output);
                (output++)->w = ((float)(profile->radius)) * 0.01f;
                ++profile;
            }
            g_osageHasTargetCollision = 1;
        }
    }
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    g_osageGroundHeight = -99999.992f;
    g_osageFrameDelta = work->deltaOverride;
    if (!(g_osageFrameDelta > 0.000001f)) {
        g_osageFrameDelta = motion->playbackRate;
        if (!(g_osageFrameDelta > 0.000001f))
            g_osageFrameDelta = 1.0f;
    }
    g_osageInverseDelta = 1.0f / g_osageFrameDelta;
    g_osageSharedStateReady = 0;
    UnitCurrentMatrix();
    CHAR_GetPosition(character, &endpoint);
    angles = &rotation;
    CHAR_GetWorldRotation(character, angles);
    Matrix4x4_preTranslate(endpoint.x, endpoint.y, endpoint.z);
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
    OSAG_UpdateNodeTree(model);
    Matrix4x4_Pop(1);
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#include "s1/task/paus_dc.h"
#include "s1/osage_tree_dc.inc"
#endif
#endif

#if !SHENMUE_IS_S1
void OSAG_Allocate(Character *character) {
    int16_t index;
    OsageWork *work;
    {
    Mt5Object * model;

    work = ((OsageWork *)(GetHeapMemoryForMODL(character, COMPONENT_OSAG)));
    if (work) {
        OSAG_FreeSegments(work);
        work->imageName = 0;
    }
    model = ((Mt5Object *)(character->attachmentControl));
    if (!model)
        return;
    for (index = 0; kOsageNodeKinds[index] >= 0; ++index) {
        if (!shenGetNodeByChildIdx(model, kOsageNodeKinds[index]))
            continue;
        if (!work) {
            work = ((OsageWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_OSAG), sizeof(OsageWork), OSAG_Callback)));
            if (!work)
                return;
            SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_OSAG), OSAG_Cleanup);
        }
        work->character = character;
        work->targetCharacter = nullptr;
        work->targetProfile = nullptr;
        work->profile = nullptr;
        work->deltaOverride = 0.0f;
        work->segments = nullptr;
        work->imageName = IMGM_GetSelectedModelName(character);
        if (!work->imageName)
            return;
        work->imageName &= 0xffffffU;
        work->profile = OSAG_SelectCollisionProfile(work->imageName);
        g_osageAngleControls[0] = 0.0f;
        g_osageAngleControls[1] = 0.0f;
        if (work->imageName == SHEN_NAME4('K', 'O', 'K', '\0')) {
            int32_t control;
            for (control = 0; control < 6; ++control)
                g_osageAngleControls[control] = 0.0f;
        } else if (work->imageName == SHEN_NAME4('S', 'I', 'H', '\0') || work->imageName == SHEN_NAME4('S', 'I', 'N', '\0') ||
            work->imageName == SHEN_NAME4('H', 'G', 'R', '\0') || work->imageName == SHEN_NAME4('S', 'I', 'X', '\0') ||
            work->imageName == SHEN_NAME4('S', 'I', 'Y', '\0')) {
            g_osageHairOffset = 0.0f;
        }
        Matrix4x4_Push(nullptr);
        njUnitMatrix(nullptr);
        OSAG_AllocateSegments(work, model);
        Matrix4x4_Pop(1);
        return;
    }
}
}
#endif

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
static const OsageReference kOsageReferences[5] = {{47, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f, -1.0f}, {1.0f, 0.0f, 1.0f}},
    {2, {0.0f, -1.0f, 0.0f}, {-1.0f, -1.0f, 0.0f}, {1.0f, -1.0f, 0.0f}}, {20, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, {-1.0f, 1.0f, 0.0f}},
    {10, {1.0f, 0.0f, 0.0f}, {1.0f, -1.0f, 0.0f}, {1.0f, 1.0f, 0.0f}}, {16, {1.0f, 0.0f, 0.0f}, {1.0f, -1.0f, 0.0f}, {1.0f, 1.0f, 0.0f}}};
static const OsageCollisionNodeId kOsageCollisionNodeIds[28] = {
    47, 47, 47, 47, 2, 2, 2, 2, 7, 7, 13, 13, 9, 9, 15, 15, 10, 10, 16, 16, 20, 20, 20, 20, 24, 24, 31, 31};
const OsageProfilePoint kOsageCollisionProfile0[28] = {{1, 0, 9, 10}, {4, 0, 4, 8}, {0, 0, 4, 7}, {0, 0, -8, 7}, {22, -1, -7, 10}, {22, -1, 7, 10},
    {16, -4, 4, 10}, {16, -4, -4, 10}, {-1, 0, -7, 8}, {0, 0, 6, 10}, {-1, 0, 7, 8}, {0, 0, -6, 10}, {2, 0, 1, 6}, {18, 0, 1, 6}, {2, 0, -1, 6},
    {18, 0, -1, 6}, {0, 0, 0, 6}, {29, 0, 0, 6}, {0, 0, 0, 6}, {29, 0, 0, 6}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1},
    {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}};
const OsageProfilePoint kOsageCollisionProfile1[28] = {{0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {40, -20, -10, 25}, {40, -20, 10, 25},
    {10, -15, 10, 25}, {10, -15, -10, 25}, {0, -5, -10, 13}, {0, -5, 5, 13}, {0, -5, 10, 13}, {0, -5, -5, 13}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1},
    {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1},
    {0, 0, 0, 1}, {0, 0, 0, 1}};
const OsageProfilePoint kOsageCollisionProfile2[28] = {{3, 0, 13, 10}, {5, 0, 9, 8}, {2, 0, 8, 7}, {0, 0, -3, 7}, {22, -1, -8, 10}, {22, -1, 8, 10},
    {15, -3, 3, 12}, {15, -3, -3, 12}, {-1, 0, -6, 8}, {0, 0, 5, 10}, {-1, 0, 6, 8}, {0, 0, -5, 10}, {4, 0, 0, 6}, {24, 0, 0, 5}, {4, 0, 0, 6},
    {24, 0, 0, 5}, {0, 0, 0, 5}, {30, 0, 0, 5}, {0, 0, 0, 5}, {30, 0, 0, 5}, {-8, 3, -2, 10}, {-8, 3, 2, 10}, {8, 2, 4, 11}, {8, 2, -4, 11}, {-3, 2, 0, 10},
    {32, 1, 1, 8}, {-3, 2, 0, 10}, {32, 1, -1, 8}};
const OsageProfilePoint kOsageCollisionProfile3[28] = {{1, 0, 16, 11}, {4, 0, 9, 8}, {1, 0, 8, 10}, {1, 0, -4, 10}, {25, 0, -12, 13}, {25, 0, 12, 13},
    {8, -2, 7, 12}, {8, -2, -7, 12}, {0, 0, -14, 10}, {5, 1, 4, 13}, {0, 0, 14, 10}, {5, 1, -4, 13}, {2, 0, 1, 9}, {20, 0, 1, 8}, {2, 0, -1, 9},
    {20, 0, -1, 8}, {0, 0, 0, 7}, {35, 0, 0, 6}, {0, 0, 0, 7}, {35, 0, 0, 6}, {-2, 2, -5, 11}, {-2, 2, 5, 11}, {16, 0, 6, 12}, {16, 0, -6, 12},
    {0, 0, 1, 11}, {34, 1, 0, 10}, {0, 0, -1, 11}, {34, 1, 0, 10}};
const OsageProfilePoint kOsageCollisionProfile4[28] = {{3, 0, 16, 10}, {6, 0, 11, 7}, {2, 0, 12, 10}, {0, 0, -3, 8}, {24, 0, -11, 10}, {24, 0, 11, 10},
    {3, -4, 4, 10}, {3, -4, -4, 10}, {1, 0, -7, 9}, {6, 0, 4, 9}, {1, 0, 7, 9}, {6, 0, -4, 9}, {2, 0, 0, 8}, {22, 0, -1, 7}, {2, 0, 0, 8}, {22, 0, 1, 7},
    {0, 0, 0, 7}, {26, -2, 0, 12}, {0, 0, 0, 7}, {26, -2, 0, 12}, {1, 4, -5, 9}, {1, 4, 5, 9}, {13, 1, 4, 16}, {13, 1, -4, 16}, {-1, 1, 1, 16},
    {30, -6, -1, 18}, {-1, 1, -1, 16}, {30, -6, 1, 18}};
const OsageProfilePoint kOsageCollisionProfile5[28] = {{1, 0, 12, 11}, {4, 0, 4, 8}, {1, 0, 8, 8}, {1, 0, -7, 9}, {25, 0, -12, 14}, {25, 0, 12, 14},
    {-1, 1, 7, 11}, {-1, -1, -7, 11}, {-1, 0, -15, 10}, {4, 1, 5, 12}, {-1, 0, 15, 10}, {4, 1, -5, 12}, {2, 0, 1, 9}, {24, 0, 0, 9}, {2, 0, -1, 9},
    {24, 0, 0, 9}, {0, 0, 0, 9}, {32, -2, 0, 10}, {0, 0, 0, 9}, {32, -2, 0, 10}, {-1, 0, -6, 12}, {-1, 0, 6, 12}, {20, -2, 4, 18}, {20, -2, -4, 18},
    {0, 1, 1, 14}, {34, -1, 2, 13}, {0, 1, -1, 14}, {34, -1, -2, 13}};
const OsageProfilePoint kOsageCollisionProfile6[28] = {{2, 0, 11, 10}, {6, 0, 4, 5}, {2, 0, 8, 8}, {1, 0, -4, 6}, {16, 0, -7, 8}, {16, 0, 7, 8},
    {1, -3, 6, 9}, {1, -3, -6, 9}, {0, 0, -7, 7}, {1, 0, 2, 8}, {0, 0, 7, 7}, {1, 0, -2, 8}, {0, 0, 1, 6}, {15, 0, 0, 6}, {0, 0, -1, 6}, {15, 0, 0, 6},
    {0, 0, 0, 6}, {18, 0, 0, 5}, {0, 0, 0, 6}, {18, 0, 0, 5}, {0, 0, -4, 1}, {0, 0, 4, 1}, {4, 0, 4, 1}, {4, 0, -4, 1}, {0, 0, 0, 1}, {4, 0, 0, 1},
    {0, 0, 0, 1}, {4, 0, 0, 1}};
const OsageProfilePoint kOsageCollisionProfile7[28] = {{1, 0, 14, 11}, {4, 0, 7, 8}, {0, 0, 8, 9}, {1, 0, -8, 12}, {25, 0, -10, 15}, {25, 0, 10, 15},
    {0, -3, 4, 18}, {0, -3, -4, 18}, {-1, 0, -12, 11}, {0, 1, 4, 16}, {-1, 0, 12, 11}, {0, 1, -4, 16}, {1, 0, 1, 9}, {24, -1, -3, 8}, {1, 0, -1, 9},
    {24, -1, 3, 8}, {0, -1, -3, 8}, {30, 0, 0, 8}, {0, -1, 3, 8}, {30, 0, 0, 8}, {0, 3, -4, 18}, {0, 3, 4, 18}, {18, 2, 6, 17}, {18, 2, -6, 17},
    {0, 2, 2, 17}, {44, -1, -2, 16}, {0, 2, -2, 17}, {44, -1, 2, 16}};
const OsageProfilePoint kOsageCollisionProfile8[28] = {{2, 0, 13, 12}, {6, 0, 6, 8}, {1, 0, 8, 9}, {2, 0, -6, 10}, {26, 0, -14, 12}, {26, 0, 14, 12},
    {0, -3, 5, 14}, {0, -3, -5, 14}, {0, 0, -12, 10}, {4, 0, 4, 13}, {0, 0, 12, 10}, {4, 0, -4, 13}, {2, 0, 2, 9}, {24, 0, 0, 8}, {2, 0, -2, 9},
    {24, 0, 0, 8}, {0, 0, 0, 8}, {32, 0, 0, 6}, {0, 0, 0, 8}, {32, 0, 0, 6}, {0, 3, -7, 14}, {0, 3, 7, 14}, {20, 2, 9, 16}, {20, 2, -9, 16}, {0, 2, 0, 16},
    {36, 0, -4, 16}, {0, 2, 0, 16}, {36, 0, 4, 16}};
const OsageProfilePoint kOsageCollisionProfile9[28] = {{1, 0, 16, 10}, {4, 0, 10, 7}, {0, 0, 8, 6}, {0, 0, 0, 8}, {20, 1, -10, 10}, {20, 1, 10, 10},
    {4, -1, 2, 11}, {4, -1, -2, 11}, {0, 1, -8, 8}, {2, 1, 2, 10}, {0, 1, 8, 8}, {2, 1, -2, 10}, {3, -1, 3, 7}, {20, 0, 0, 7}, {3, -1, -3, 7}, {20, 0, 0, 7},
    {0, 0, 0, 7}, {24, 0, 0, 6}, {0, 0, 0, 7}, {24, 0, 0, 6}, {0, 1, -2, 11}, {0, 1, 2, 11}, {13, 1, 6, 11}, {13, 1, -6, 11}, {0, 1, 0, 12}, {26, 0, -2, 12},
    {0, 1, 0, 12}, {26, 0, 2, 12}};
const OsageProfilePoint kOsageCollisionProfile10[28] = {{1, 0, 10, 13}, {5, 0, 2, 11}, {1, 0, 3, 12}, {0, 0, -19, 18}, {38, 2, -14, 24}, {38, 2, 14, 24},
    {0, -1, 6, 38}, {0, -1, -6, 38}, {3, 2, -14, 16}, {2, 6, 8, 22}, {3, 2, 14, 16}, {2, 6, -8, 22}, {4, 0, 0, 14}, {30, 1, -1, 11}, {4, 0, 0, 14},
    {30, 1, 1, 11}, {4, -1, -1, 11}, {38, 0, 3, 8}, {4, -1, 1, 11}, {38, 0, -3, 8}, {0, 2, -6, 38}, {0, 2, 6, 38}, {6, 4, 8, 38}, {6, 4, -8, 38},
    {6, 0, 0, 22}, {46, 0, 0, 20}, {6, 0, 0, 22}, {46, 0, 0, 20}};
const OsageProfilePoint kOsageCollisionProfile11[28] = {{1, 0, 14, 12}, {5, 0, 10, 8}, {1, 0, 9, 9}, {0, 0, -8, 12}, {23, -1, -12, 16}, {23, -1, 12, 16},
    {-1, 1, 8, 15}, {-1, 1, -8, 15}, {0, 0, -14, 11}, {2, 1, 4, 14}, {0, 0, 14, 11}, {2, 1, -4, 14}, {0, 0, 2, 10}, {24, 1, -1, 9}, {0, 0, -2, 10},
    {24, 1, 1, 9}, {0, 1, -2, 9}, {34, 1, 0, 7}, {0, 1, 2, 9}, {34, 1, 0, 7}, {-1, -2, -8, 15}, {-1, -2, 8, 15}, {20, -1, 7, 16}, {20, -1, -7, 16},
    {0, 0, 1, 14}, {34, -2, 0, 10}, {0, 1, -1, 14}, {34, -2, 0, 10}};
const OsageProfilePoint kOsageCollisionProfile12[28] = {{3, 0, 11, 10}, {7, 0, 3, 6}, {2, 0, 4, 8}, {2, 0, -6, 10}, {26, 0, -14, 12}, {26, 0, 14, 12},
    {0, -3, 5, 14}, {0, -3, -5, 14}, {0, 0, -12, 11}, {1, 0, 4, 14}, {0, 0, 12, 11}, {1, 0, -4, 14}, {2, 0, 2, 9}, {24, 0, 0, 8}, {2, 0, -2, 9},
    {24, 0, 0, 8}, {0, 0, 0, 8}, {32, 0, 0, 6}, {0, 0, 0, 8}, {32, 0, 0, 6}, {0, 3, -7, 14}, {0, 3, 7, 14}, {20, 2, 9, 16}, {20, 2, -9, 16}, {0, 2, 0, 16},
    {36, 0, -4, 16}, {0, 2, 0, 16}, {36, 0, 4, 16}};
const OsageProfilePoint kOsageCollisionProfile13[28] = {{2, 0, 11, 8}, {6, 0, 4, 5}, {2, 0, 8, 8}, {1, 0, -4, 6}, {16, 0, -7, 8}, {16, 0, 7, 8},
    {1, -3, 6, 9}, {1, -3, -6, 9}, {0, 0, -7, 7}, {1, 0, 2, 8}, {0, 0, 7, 7}, {1, 0, -2, 8}, {0, 0, 1, 6}, {15, 0, 0, 6}, {0, 0, -1, 6}, {15, 0, 0, 6},
    {0, 0, 0, 6}, {18, 0, 0, 5}, {0, 0, 0, 6}, {18, 0, 0, 5}, {0, 0, -4, 1}, {0, 0, 4, 1}, {4, 0, 4, 1}, {4, 0, -4, 1}, {0, 0, 0, 1}, {4, 0, 0, 1},
    {0, 0, 0, 1}, {4, 0, 0, 1}};
const OsageProfilePoint kOsageCollisionProfile14[28] = {{7, 0, 16, 12}, {11, 0, 8, 8}, {4, 0, 7, 7}, {-4, 0, -3, 8}, {27, 3, -10, 14}, {27, 3, 10, 14},
    {0, 8, 2, 15}, {0, 8, -2, 15}, {3, 1, -14, 10}, {1, 5, 3, 16}, {3, 1, 14, 10}, {1, 5, -3, 16}, {1, 0, 1, 9}, {28, 0, 0, 5}, {1, 0, -1, 9}, {28, 0, 0, 5},
    {3, -1, 0, 5}, {33, 1, 2, 6}, {3, -1, 0, 5}, {33, 1, -2, 6}, {0, -8, -3, 14}, {0, -8, 3, 14}, {17, -4, 6, 14}, {17, -4, -6, 14}, {0, -1, 1, 12},
    {38, -1, 0, 8}, {0, -1, -1, 12}, {38, -1, 0, 8}};
const OsageProfilePoint kOsageCollisionProfile15[28] = {{4, 0, 14, 11}, {9, 0, 7, 6}, {2, 0, 8, 7}, {1, 0, -4, 8}, {23, -1, -8, 12}, {23, -1, 8, 12},
    {1, -2, 7, 11}, {1, -2, -7, 11}, {-2, 0, -7, 9}, {-2, 0, 6, 12}, {-2, 0, 7, 9}, {-2, 0, -6, 12}, {3, 0, 2, 7}, {24, 0, 1, 7}, {3, 0, -2, 7},
    {24, 0, -1, 7}, {0, 0, 0, 6}, {27, 0, 0, 5}, {0, 0, 0, 6}, {27, 0, 0, 5}, {0, 0, -4, 1}, {0, 0, 4, 1}, {4, 0, 4, 1}, {4, 0, -4, 1}, {0, 0, 0, 1},
    {4, 0, 0, 1}, {0, 0, 0, 1}, {4, 0, 0, 1}};
const OsageProfilePoint kOsageCollisionProfile16[28] = {{3, 0, 13, 11}, {8, 0, 4, 6}, {2, 0, 8, 6}, {1, 0, -1, 6}, {25, -1, -13, 12}, {25, -1, 13, 12},
    {1, -1, 6, 12}, {1, -1, -6, 12}, {-1, 0, -12, 11}, {6, 0, 4, 12}, {-1, 0, 12, 11}, {6, 0, -4, 12}, {1, 1, 3, 8}, {24, 0, 0, 7}, {1, 1, -3, 8},
    {24, 0, 0, 7}, {0, 0, 0, 7}, {33, 0, 0, 6}, {0, 0, 0, 7}, {33, 0, 0, 6}, {0, 0, -4, 1}, {0, 0, 4, 1}, {4, 0, 4, 1}, {4, 0, -4, 1}, {0, 0, 0, 1},
    {4, 0, 0, 1}, {0, 0, 0, 1}, {4, 0, 0, 1}};
const OsageProfilePoint kOsageCollisionProfile17[28] = {{0, 0, 17, 11}, {5, 0, 11, 7}, {2, 0, 11, 8}, {-1, 0, -3, 10}, {26, 0, -10, 11}, {26, 0, 10, 11},
    {0, -3, 4, 10}, {0, -3, -4, 10}, {1, 1, -9, 7}, {6, 1, 5, 9}, {1, 1, 9, 7}, {6, 1, -5, 9}, {4, -1, 2, 7}, {26, 0, 0, 6}, {4, -1, -2, 7}, {26, 0, 0, 6},
    {0, 0, 0, 6}, {26, 0, 0, 4}, {0, 0, 0, 6}, {26, 0, 0, 4}, {0, 3, -4, 10}, {0, 3, 4, 10}, {22, 3, 3, 14}, {22, 3, -3, 14}, {0, 0, 0, 1}, {20, 0, 0, 1},
    {0, 0, 0, 1}, {20, 0, 0, 1}};
const OsageProfilePoint kOsageCollisionProfile18[28] = {{1, 0, 12, 11}, {4, 0, 4, 9}, {2, 0, 6, 9}, {2, 0, -5, 8}, {23, 0, -8, 14}, {23, 0, 8, 14},
    {0, -3, 5, 16}, {0, -3, -5, 16}, {-3, 0, -7, 1}, {-2, 1, 5, 1}, {-3, 0, 7, 1}, {-2, 1, -5, 1}, {3, 0, 2, 9}, {25, 1, 0, 7}, {3, 0, -2, 9}, {25, 1, 0, 7},
    {0, 1, 0, 8}, {30, 0, 1, 6}, {0, 1, 0, 8}, {30, 0, -1, 6}, {0, 3, -8, 16}, {0, 3, 5, 16}, {18, 0, 6, 16}, {18, 0, -6, 16}, {0, 1, -6, 14},
    {34, -2, 0, 11}, {0, 1, 10, 14}, {34, -2, 0, 11}};
const OsageProfilePoint kOsageCollisionProfile19[28] = {{4, 0, 13, 11}, {8, 0, 5, 7}, {3, 0, 10, 9}, {1, 0, -4, 8}, {25, -1, -10, 13}, {25, -1, 10, 13},
    {0, -1, 7, 14}, {0, -1, -7, 14}, {0, -2, -9, 11}, {2, 1, 5, 13}, {0, -2, 9, 11}, {2, 1, -5, 13}, {3, 1, 1, 9}, {27, 0, 0, 8}, {3, 1, -1, 9},
    {27, 0, 0, 8}, {0, 0, 0, 8}, {31, 0, 0, 6}, {0, 0, 0, 8}, {31, 0, 0, 6}, {0, 1, -7, 14}, {0, 1, 7, 14}, {18, 0, 8, 15}, {18, 0, -8, 15}, {0, 0, 1, 15},
    {40, 0, 0, 11}, {0, 0, -1, 15}, {40, 0, 0, 11}};
const OsageProfilePoint kOsageCollisionProfile20[28] = {{3, 0, 15, 13}, {9, 0, 7, 7}, {3, 0, 10, 8}, {0, 0, -4, 9}, {28, 1, -10, 14}, {28, 1, 10, 14},
    {0, -2, 7, 14}, {0, -2, -7, 14}, {-1, -1, -11, 12}, {4, 2, 5, 14}, {-1, -1, 11, 12}, {4, 2, -5, 14}, {2, 0, 1, 9}, {27, 1, 0, 8}, {2, 0, -1, 9},
    {27, 1, 0, 8}, {0, 1, 0, 8}, {31, 0, 1, 6}, {0, 1, 0, 8}, {31, 0, -1, 6}, {0, 2, -7, 14}, {0, 2, 7, 14}, {18, 0, 8, 15}, {18, 0, -8, 15}, {0, 0, 1, 15},
    {40, -5, 0, 12}, {0, 0, -1, 15}, {40, -5, 0, 12}};
const OsageProfilePoint kOsageCollisionProfile21[28] = {{1, 0, 14, 9}, {5, 0, 8, 6}, {1, 0, 9, 6}, {-1, 0, -3, 7}, {22, 1, -8, 10}, {22, 1, 8, 10},
    {0, -1, 3, 10}, {0, -1, -3, 10}, {-1, 0, -6, 8}, {0, 1, 4, 10}, {-1, 0, 6, 8}, {0, 1, -4, 10}, {5, 0, 1, 7}, {26, 0, 0, 6}, {5, 0, -1, 7}, {26, 0, 0, 6},
    {0, 0, 0, 6}, {30, 0, 0, 4}, {0, 0, 0, 6}, {30, 0, 0, 4}, {0, 0, -10, 1}, {0, 0, 10, 1}, {10, 0, 10, 1}, {10, 0, -10, 1}, {0, 0, 0, 1}, {20, 0, 0, 1},
    {0, 0, 0, 1}, {20, 0, 0, 1}};
const OsageProfilePoint kOsageCollisionProfile22[28] = {{1, 0, 9, 9}, {4, 0, 4, 7}, {0, 0, 4, 7}, {0, 0, -8, 8},
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    {24, 0, -7, 10}, {24, 0, 7, 10},
#else
    {35, 0, -3, 8}, {35, 0, 3, 8},
#endif
    {16, -3, 4, 11}, {16, -3, -4, 11}, {-1, 1, -3, 10}, {0, -1, 6, 11}, {-1, -1, 3, 10}, {0, -1, -6, 11}, {2, 0, 1, 6}, {22, 0, 1, 6}, {2, 0, -1, 6},
    {22, 0, -1, 6}, {0, 0, 0, 6}, {29, 0, 0, 6}, {0, 0, 0, 6}, {29, 0, 0, 6}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1},
    {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}};
const OsageProfilePoint kOsageCollisionProfile23[28] = {{1, 0, 13, 9}, {5, 0, 6, 5}, {2, 0, 9, 7}, {0, 0, -4, 7}, {21, 1, -11, 10}, {21, 1, 11, 10},
    {0, -2, 6, 11}, {0, -2, -6, 11}, {-1, 1, -8, 8}, {0, 1, 4, 9}, {-1, 1, 8, 8}, {0, 1, -4, 9}, {2, -1, 2, 6}, {20, 0, 0, 7}, {2, -1, -2, 6}, {20, 0, 0, 7},
    {0, 0, 0, 7}, {26, 0, 0, 5}, {0, 0, 0, 7}, {26, 0, 0, 5}, {0, 0, -4, 1}, {0, 0, 4, 1}, {4, 0, 4, 1}, {4, 0, -4, 1}, {0, 0, 0, 1}, {4, 0, 0, 1},
    {0, 0, 0, 1}, {4, 0, 0, 1}};
const OsageProfilePoint kOsageCollisionProfile24[28] = {{1, 0, 17, 10}, {5, 0, 9, 6}, {2, 0, 11, 7}, {-1, 0, -4, 8}, {22, -1, -8, 10}, {22, -1, 8, 10},
    {15, -3, 3, 12}, {15, -3, -3, 12}, {0, 0, -5, 8}, {1, 0, 5, 10}, {0, 0, 5, 8}, {1, 0, -5, 10}, {3, 0, 1, 7}, {24, 0, 0, 6}, {3, 0, -1, 7}, {24, 0, 0, 6},
    {0, 0, 0, 6}, {32, 0, 0, 5}, {0, 0, 0, 6}, {32, 0, 0, 5}, {-8, 3, -2, 10}, {-8, 3, 2, 10}, {8, 2, 4, 11}, {8, 2, -4, 11}, {-3, 2, 0, 10}, {32, 1, 1, 8},
    {-3, 2, 0, 10}, {32, 1, -1, 8}};
const OsageProfilePoint kOsageCollisionProfile25[28] = {{1, 0, 17, 10}, {5, 0, 9, 6}, {2, 0, 11, 7}, {-1, 0, -4, 8}, {22, -1, -10, 11}, {22, -1, 10, 11},
    {15, -3, 3, 12}, {15, -3, -3, 12}, {0, 0, -6, 9}, {1, 0, 5, 10}, {0, 0, 6, 9}, {1, 0, -5, 10}, {3, 0, 1, 8}, {24, 0, 0, 6}, {3, 0, -1, 8}, {24, 0, 0, 6},
    {0, 0, 0, 6}, {32, 0, 0, 5}, {0, 0, 0, 6}, {32, 0, 0, 5}, {-8, 3, -2, 10}, {-8, 3, 2, 10}, {8, 2, 4, 11}, {8, 2, -4, 11}, {-3, 2, 0, 10}, {32, 1, 1, 8},
    {-3, 2, 0, 10}, {32, 1, -1, 8}};
const OsageProfilePoint kOsageCollisionProfile26[28] = {{3, 0, 13, 10}, {5, 0, 9, 8}, {2, 0, 8, 7}, {0, 0, -3, 7}, {22, -1, -8, 12}, {22, -1, 8, 12},
    {0, 2, 2, 19}, {0, 2, -2, 19}, {-1, 0, -6, 8}, {0, 0, 5, 10}, {-1, 0, 6, 8}, {0, 0, -5, 10}, {4, 0, 0, 6}, {24, 0, 0, 9}, {4, 0, 0, 6}, {24, 0, 0, 9},
    {0, 0, 0, 9}, {30, 0, 0, 9}, {0, 0, 0, 9}, {30, 0, 0, 9}, {0, -2, -2, 20}, {0, -2, 2, 20}, {25, 2, 4, 20}, {25, 2, -4, 20}, {0, 0, 5, 20},
    {40, -3, 2, 22}, {0, 0, -5, 20}, {40, -3, -2, 22}};
const OsageProfilePoint kOsageCollisionProfile27[28] = {{6, 0, 5, 9}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1},
    {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1},
    {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}};
const OsageProfilePoint kOsageCollisionProfile28[28] = {{9, 0, 9, 9}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1},
    {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1},
    {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}};
static const int16_t kOsageNodeKinds[15] = {120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 141, 131, 65, -1};
const shen_name kOsageLongModelNames[2] = {SHEN_NAME4('J', 'O', 'J', 'L'), SHEN_NAME4('J', 'O', 'J', 'M')};
#endif
