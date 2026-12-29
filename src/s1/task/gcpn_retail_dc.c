#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/gcpn_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/input_dc.h"
#include "s1/player_control_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/file_loader_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <stdio.h>
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#include <string.h>
#endif

static const char *g_gachaponModelTable = nullptr;

void GCPN_ResetModelTable() {
    g_gachaponModelTable = nullptr;
}

static void Destroy(Character *character, void *payload) {
    GCPNWork *work = ((GCPNWork *)(payload));
#if defined(SHENMUE_S1_SHC)
    void **const model = &character->model;
    *model = nullptr;
#else
    character->model = nullptr;
#endif
    CHAR_SetRenderOpacity(character, 0.0f);
    if (work->modelOwner) {
        PAKF_ReleaseCharacterModel(work->modelOwner);
        work->modelOwner = nullptr;
    }
}

static PackModel *LoadModel(int32_t index) {
    PakChunkHeader *chunk;
    shen_name area;
    char directory[64];
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    char filename[16];
#endif
    int32_t prefix;
#if defined(SHENMUE_S1_SHC)
    const char *item;
#endif
    PackModel *result = nullptr;
    const char *selected = nullptr;
    const char *cursor = g_gachaponModelTable;
    while (!selected && *cursor) {
        if (--index < 0)
            selected = cursor;
        while (*cursor)
            ++cursor;
        ++cursor;
    }
    if (selected) {
        prefix = 1;
        switch (*selected) {
#if defined(SHENMUE_S1_SHC)
        case '@':
            sprintf(directory, "scene/%02d/model/chara", ((int)(g_sceneId)));
            break;
#endif
        case '#':
            sprintf(directory, "scene/%02d/model/item", ((int)(g_sceneId)));
            break;
        case '$': {
            const char *name;
            area = g_areaId;
            name = ((const char *)(&area));
            sprintf(directory, "scene/%02d/%c%c%c%c", ((int)(g_sceneId)), name[0], name[1], name[2], name[3]);
            break;
        }
        case '%':
            sprintf(directory, "model/item");
            break;
#if !defined(SHENMUE_S1_SHC)
        case '@':
            sprintf(directory, "scene/%02d/model/chara", ((int)(g_sceneId)));
            break;
#endif
        default:
            sprintf(directory, "model/chara");
            prefix = 0;
            break;
        }
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        item = selected + prefix;
        strncpy(filename, item, sizeof(filename) - 1);
        filename[sizeof(filename) - 1] = '\0';
        if (!memcmp(filename, "GACRCASG", 8))
            strcpy(filename, "GAPRCASG.MT5");
        if (!memcmp(filename, "GACGSHEG", 8))
            strcpy(filename, "GACGSHPG.MT5");
        chunk = ((PakChunkHeader *)(ReadFile(directory, filename, SHEN_NAME_VALUE(COMPONENT_GCPN))));
#elif defined(SHENMUE_S1_SHC)
        item = selected + prefix;
        chunk = ((PakChunkHeader *)(ReadFile(directory, item, SHEN_NAME_VALUE(COMPONENT_GCPN))));
#else
        chunk = ((PakChunkHeader *)(ReadFile(directory, selected + prefix, SHEN_NAME_VALUE(COMPONENT_GCPN))));
#endif
        if (chunk)
            result = PAKF_ReadStandalone(chunk);
    }
    return result;
}

GCPNWork *GCPN_Find(Character *character) {
    return ((GCPNWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_GCPN))));
}

static void ApplyCamera(Character *character, GCPNWork *work) {
    Vector3 eye;
    float amount;
    float horizontal;
    float vertical;
    float negativeVertical;
    float fieldOfView;
    int32_t perspective;
    float noise;
    Vector3 position;
    CHAR_GetPosition(character, &position);
    amount = 0.7f;
    position.x = SHEN_FMA(amount, position.x - work->actorPosition.x, work->actorPosition.x);
    position.y = SHEN_FMA(amount, position.y - work->actorPosition.y, work->actorPosition.y);
    position.z = SHEN_FMA(amount, position.z - work->actorPosition.z, work->actorPosition.z);
    horizontal = work->horizontalOffset;
    vertical = work->verticalOffset;
    horizontal *= 0.00039062498f;
    vertical *= 0.00039062498f;
    negativeVertical = -vertical;
    position.x += horizontal * work->directionZ - vertical * work->directionX;
    position.y += negativeVertical;
    {
        float directionX = work->directionX;
        float directionZ = work->directionZ;
        position.z += SHEN_FMA(directionX, horizontal, vertical * directionZ);
    }
    horizontal *= 0.5f;
    vertical *= 0.5f;
    negativeVertical *= 0.5f;
    eye.x = SHEN_FMA(horizontal, work->directionZ, work->cameraTarget.x) - vertical * work->directionX;
    eye.y = work->cameraTarget.y + negativeVertical;
    eye.z = SHEN_FMA(horizontal, work->directionX, work->cameraTarget.z) + vertical * work->directionZ;
    fieldOfView = SHEN_FMA(0.0078125f, work->fovOffset, 1.0f);
    fieldOfView *= 10922.0f;
    perspective = ((int32_t)(fieldOfView));
    work->noisePhaseX += 728U;
    work->noisePhaseY += 546U;
    work->noisePhaseZ += 364U;
    noise = 0.005f;
    eye.x = SHEN_FMA(noise, njSin(work->noisePhaseX &= 0xffffU), eye.x);
    eye.y = SHEN_FMA(noise, njSin(work->noisePhaseY &= 0xffffU), eye.y);
    eye.z = SHEN_FMA(noise, njSin(work->noisePhaseZ &= 0xffffU), eye.z);
    CAME_SetEyePosition(&eye);
    CAME_SetTargetPosition(&position);
    CAME_SetFieldOfView(perspective);
}

static float SmoothedInputDelta(float current, float target) {
    float delta = target - current;
    if (delta > 3.0f || delta < -3.0f)
        delta *= 0.033329998f;
    else {
        if (delta > 0.099999995f)
            delta = 0.099999995f;
        if (delta < -0.099999995f)
            delta = -0.099999995f;
    }
    return delta;
}

static void Update(Character *character, void *payload) {
    const InputSlot *input;
    float targetY;
    int32_t triggers;
    GCPNWork *work = ((GCPNWork *)(payload));
    if (!work->cameraActive)
        return;
    input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    work->horizontalOffset += SmoothedInputDelta(work->horizontalOffset, ((float)(input->leftStickX)) - 128.0f);
    targetY = (((float)(input->leftStickY)) - 128.0f) * ((float)(navGetCameraVerticalDirection()));
    work->verticalOffset += SmoothedInputDelta(work->verticalOffset, targetY);
    triggers = ((int32_t)(input->triggers[1])) - ((int32_t)(input->triggers[0])) - 256;
    work->fovOffset += SmoothedInputDelta(work->fovOffset, ((float)(triggers)) / 8.0f);
    ApplyCamera(character, &((*work)));
}

void Script_gachaponUtils(ScenarioContext *context, void *parameters) {
#if defined(SHENMUE_S1_SHC)
    GCPNScriptParameters *arguments;
    int32_t *model;
    int32_t *identifier;
    const char **const modelTableSlot = &g_gachaponModelTable;
    int32_t result;
    register int32_t reflection = 0;
    arguments = ((GCPNScriptParameters *)(parameters));
#else
    GCPNScriptParameters *const arguments = ((GCPNScriptParameters *)(parameters));
    int32_t *model;
    int32_t *identifier;
    int32_t result;
    int32_t reflection = 0;
#endif
    if (arguments->mode == 5) {
        reflection = 1;
        arguments->mode = 1;
    }
    model = &arguments->modelIndexOrVectorOffset;
    identifier = &arguments->characterOrTableOffset;
    result = 0;
    switch (arguments->mode) {
    case 0:
#if defined(SHENMUE_S1_SHC)
        *modelTableSlot = ((const char *)(*identifier));
#else
        g_gachaponModelTable = ((const char *)(*identifier));
#endif
        break;
    case 1: {
        Character *character;
        const MapControlData *control;
        GCPNWork *work;
        if (!g_gachaponModelTable || SCEN_FindCharacterByFunctionId(context, ((uint32_t)(*identifier)))) {
            result = -1;
            break;
        }
        character = CHAR_AddMapCharacter(3);
        if (!character) {
            result = -1;
            break;
        }
        control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        CHID_Init(control->scenarioTask, ((uint32_t)(*identifier)), character);
        FIXO_Allocate(character);
        work = ((GCPNWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_GCPN), sizeof(GCPNWork), Update)));
        SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_GCPN), Destroy);
        if (work) {
            if (reflection) {
                REFB_Allocate(character, 6);
                CHAR_SetDefaultShadow(character);
                CHAR_SetShadowVisible(character, 0);
            }
            work->modelOwner = LoadModel(*model);
            if (work->modelOwner)
                character->model = work->modelOwner->model;
            CHAR_SetRenderOpacity(character, 1.0f);
            work->cameraActive = 0;
        }
        break;
    }
    case 2: {
        Character *const character = SCEN_FindCharacterByFunctionId(context, ((uint32_t)(*identifier)));
        if (!character || !GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_GCPN))) {
            result = -1;
            break;
        }
        CHAR_RequestRetirement(character, 1);
        break;
    }
    case 3: {
        GCPNWork *work;
        const Vector3 *offset;
        Vector3i rotation;
        float x;
        float z;
        float distance;
        Character *const character = SCEN_FindCharacterByFunctionId(context, ((uint32_t)(*identifier)));
        if (!character) {
            result = -1;
            break;
        }
        work = ((GCPNWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_GCPN))));
        if (!work) {
            result = -1;
            break;
        }
        CHAR_GetPosition(character, &work->actorPosition);

        CHAR_GetWorldRotation(character, &rotation);
        offset = ((const Vector3 *)(*model));
        Matrix4x4_Push(nullptr);
#if defined(SHENMUE_S1_SHC)
        UnitCurrentMatrix();
#else
        njUnitMatrix(nullptr);
#endif
        Matrix4x4_preTranslate(work->actorPosition.x, work->actorPosition.y, work->actorPosition.z);
        Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
        Matrix4x4_preTranslate(offset->x, offset->y, offset->z);
        GetTranslation(&work->cameraTarget);
        Matrix4x4_Pop(1);
        x = work->actorPosition.x - work->cameraTarget.x;
        z = work->actorPosition.z - work->cameraTarget.z;
        distance = SHEN_SQRT(SHEN_FMA(x, x, z * z));
        work->directionX = x / distance;
        work->directionZ = -z / distance;
        work->reserved30 = work->reserved34 = work->reserved38 = 0.0f;
        work->noisePhaseX = work->noisePhaseY = work->noisePhaseZ = 0;
        work->horizontalOffset = work->verticalOffset = 0.0f;
        work->fovOffset = -32.0f;
        ApplyPendingGameState(0);
        SetNewAuthorGameState(9);
        ApplyCamera(character, work);
        work->cameraActive = 1;
        break;
    }
    case 4: {
        GCPNWork *work;
        Character *const character = SCEN_FindCharacterByFunctionId(context, ((uint32_t)(*identifier)));
        if (!character) {
            result = -1;
            break;
        }
        work = ((GCPNWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_GCPN))));
        if (!work) {
            result = -1;
            break;
        }
        work->cameraActive = 0;
        break;
    }
    default:
        break;
    }
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(result)));
}

#endif
