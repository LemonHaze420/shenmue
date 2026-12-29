#include "s1/cloth_model_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "s1/collision_dc.h"
#include "s1/player_control_dc.h"
#include "platform/dc/sdk_dc.h"
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
void CLMD_EnableDenormalFlush(void);
void CLMD_RestoreDenormalMode(void);
#else
#include "s1/motion_update_dc.h"
#endif
#endif
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/qte_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <string.h>

#if SHENMUE_IS_S1

float g_clothRenderLinkVisibleDistance = 4.0f;

int32_t CLMD_UpdateMesh(Mt5Object *model) {
    ClothChain *const chain = ((ClothChain *)(model->attachment));
    if (!chain || g_modelCullXor == 0xffffffffU)
        return 0;
    if (PAUS_GetMenuPauseState() || (chain->owner->flags & 4U))
        return 1;
    memcpy(chain->current, chain->originalVertices, chain->vertexCount * sizeof(ClothVertex));
    if (chain->owner->flags & 2U) {
        chain->mesh.vertices = chain->originalVertices;
        model->mesh = &chain->mesh;
        if (chain->renderLink) {
            chain->renderLink->mesh.vertices = chain->renderLink->originalVertices;
            chain->renderLink->model->mesh = &chain->renderLink->mesh;
        }
        return 0;
    }
    if (chain->flags & 1U) {
        ClothModelWork *owner;
        CLMD_TransformBindVertices(chain->current, chain->vertexCount);
        memcpy(chain->previous, chain->current, chain->vertexCount * sizeof(ClothVertex));
        CLMD_InitializeGrid(chain);
        CLMD_InitializeRenderLink(chain);
        CLMD_ConfigurePins(chain);
        chain->flags &= ~1U;
        chain->collisionSpheres = chain->owner->spheres;
#if MATCHING
        *(&owner) = chain->owner;
#else
        owner = chain->owner;
#endif
        owner->maximumRowLength = CLMD_GetMinimumSphereRadius(owner);
        chain->mesh.vertices = ((ClothMesh *)(model->mesh))->vertices;
        model->mesh = &chain->mesh;
        return 0;
    }
    CLMD_TransformWorldVertices(chain->current, chain->vertexCount);
    CLMD_SimulateChain(chain);
    CLMD_UpdateNormals(chain);
    memcpy(chain->previous, chain->current, chain->vertexCount * sizeof(ClothVertex));
    CLMD_TransformLocalVertices(chain->current, chain->vertexCount);
    CLMD_UpdateRenderLink(chain);
    chain->mesh.vertices = chain->current;
    model->mesh = &chain->mesh;
    if (chain->renderLink) {
        float distance;
        Vector3 eye;
        Vector3 position;
        CAME_GetEyePosition(&eye);
        CHAR_GetPosition(chain->owner->character, &position);
        distance = CalculateDistanceBetweenPoints(&eye, &position);
        chain->renderLink->mesh.vertices = chain->renderLink->current;
        if (!GetQteSessionActive() && !SCNC_GetCurrentActionType() && ShouldRun()) {
            if (ShouldRun() && distance < g_clothRenderLinkVisibleDistance)
                chain->renderLink->model->mesh = &chain->renderLink->mesh;
            else
                chain->renderLink->model->mesh = nullptr;
        } else {
            chain->renderLink->model->mesh = &chain->renderLink->mesh;
        }
    }
    chain->flags |= 0x20U;
    ++chain->owner->updateCount;
    return 1;
}
#else
void CLMD_UpdateMesh(Mt5Object *model) {
    uint32_t bytes;
    ClothChain * chain;

    if (PAUS_GetMenuPauseState())
        return;
    chain = ((ClothChain *)(model->attachment));
    if (!chain || (chain->owner->flags & 4U))
        return;
    bytes = chain->vertexCount * sizeof(ClothVertex);
    memcpy(chain->current, chain->originalVertices, bytes);
    if (chain->owner->flags & 2U) {
        chain->mesh.vertices = chain->originalVertices;
        model->mesh = &chain->mesh;
        if (chain->renderLink) {
            chain->renderLink->mesh.vertices = chain->renderLink->originalVertices;
            chain->renderLink->model->mesh = &chain->renderLink->mesh;
        }
        return;
    }
    if (chain->flags & 1U) {
        ClothModelWork *owner;
        CLMD_TransformBindVertices(chain->current, chain->vertexCount);
        memcpy(chain->previous, chain->current, bytes);
        CLMD_InitializeGrid(chain);
        CLMD_InitializeRenderLink(chain);
        CLMD_ConfigurePins(chain);
        chain->flags &= ~1U;
        chain->collisionSpheres = chain->owner->spheres;
        owner = chain->owner;
        owner->maximumRowLength = CLMD_GetMinimumSphereRadius(owner);
        chain->mesh.vertices = ((ClothMesh *)(model->mesh))->vertices;
        model->mesh = &chain->mesh;
        return;
    }
    CLMD_TransformWorldVertices(chain->current, chain->vertexCount);
    CLMD_SimulateChain(chain);
    CLMD_UpdateNormals(chain);
    memcpy(chain->previous, chain->current, bytes);
    CLMD_TransformLocalVertices(chain->current, chain->vertexCount);
    CLMD_UpdateRenderLink(chain);
    chain->mesh.vertices = chain->current;
    model->mesh = &chain->mesh;
    if (chain->renderLink) {
        float distance;
        Vector3 eye;
        Vector3 position;
        Vector3 delta;
        CAME_GetEyePosition(&eye);
        CHAR_GetPosition(chain->owner->character, &position);
        delta.x = eye.x - position.x;
        delta.y = eye.y - position.y;
        delta.z = eye.z - position.z;
        distance = Vector3_CalcMagnitude(&delta);
        chain->renderLink->mesh.vertices = chain->renderLink->current;
        if (!GetQteSessionActive() && !SCNC_GetCurrentActionType() && navIsNavigationControlBlocked()) {
            if (navIsNavigationControlBlocked() && distance < 4.0f)
                chain->renderLink->model->mesh = &chain->renderLink->mesh;
            else
                chain->renderLink->model->mesh = nullptr;
        } else {
            chain->renderLink->model->mesh = &chain->renderLink->mesh;
        }
    }
    chain->flags |= 0x20U;
    ++chain->owner->updateCount;
}

#endif

uint32_t hmdlDrawSkinnedNode(Mt5Object *node, float opacity) {
    int32_t pairedKind;
    ClothChain *const chain = ((ClothChain *)(node->attachment));
    if (!chain)
        return 0;
    if (chain->flags & 0x20U)
        return 0;
#if SHENMUE_IS_S1
    if (!chain->owner)
        return 0;
    if (chain->owner->flags & 0x20U)
        return 0;
#if defined(SHENMUE_S1_SHC)
    CLMD_EnableDenormalFlush();
#else
    MOTN_EnableDenormalFlush();
#endif
#endif
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(chain->owner->character));
    CLMD_UpdateMesh(node);

    switch (chain->nodeKind) {
    case -74:
        pairedKind = -73;
        break;
    case -73:
        pairedKind = -74;
        break;
    case -72:
        pairedKind = -71;
        break;
    case -71:
        pairedKind = -72;
        break;
    default:
        pairedKind = -1;
        break;
    }
    if (pairedKind != -1) {
#if SHENMUE_IS_S1
        Mt5Object *const paired = shenGetNodeByChildIdx(chain->owner->model, pairedKind);
#else
        Mt5Object *const paired = MT5_FindPart(chain->owner->model, pairedKind, 0);
#endif
        if (paired) {
#if SHENMUE_IS_S1
            if (CLMD_UpdateMesh(paired))
                CLMD_JoinSeams(node, paired);
#else
            CLMD_UpdateMesh(paired);
            CLMD_JoinSeams(node, paired);
#endif
        }
    }
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
    CLMD_RestoreDenormalMode();
#else
    MOTN_RestoreDenormalMode();
#endif
    chain->owner->previousFlags = chain->owner->flags;
#endif
    return 0;
}

#endif
