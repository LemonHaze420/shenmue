#include "shenmue_dc.h"
#include "s1/cloth_model_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
#include "s1/cloth_presets_retail_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/ctrl_dc.h"
#include <string.h>

uint8_t g_clothPlayerAnimationLatch = 0;
int32_t g_clothPreviousControlBlocked = 0;

void CLMD_Allocate(Character *character, uint8_t mode) {
    ClothModelWork *work;
    Mt5Object *const model = ((Mt5Object *)(character->model));
    if (shenGetNodeByChildIdx(model, -71) || shenGetNodeByChildIdx(model, -72) || shenGetNodeByChildIdx(model, -73) ||
        shenGetNodeByChildIdx(model, -74) || shenGetNodeByChildIdx(model, -75) || shenGetNodeByChildIdx(model, -76) ||
        shenGetNodeByChildIdx(model, -77) || shenGetNodeByChildIdx(model, -78) || shenGetNodeByChildIdx(model, -70)) {
        work = ((ClothModelWork *)(
            AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_CLMD), sizeof(ClothModelWork), CLMD_Callback)));
        work->nameFlags = IMGM_GetSelectedModelName(character) & 0xffffffU;
        work->nameFlags |= 0x20000000U;
        work->model = model;
        model->attachment = work;
        work->mode = mode;
        if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo == character) {
            g_clothPlayerAnimationLatch = 0;
            g_clothPreviousControlBlocked = 1;
        }
        CLMD_InitializeChains(work);
        SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_CLMD), CLMD_Cleanup);
    }
}

void CLMD_Cleanup(Character *character, void *payload) {
    ClothModelWork *work;
    Mt5Object *model;
    work = ((ClothModelWork *)(payload));
    if (work->spheres) {
        HLib_DisableTokenCheck(work->spheres);
        HLib_FreeTaskDataDefault(((TaskData *)(work->spheres)));
        work->spheres = nullptr;
    }
    CLMD_ReleaseChains(work);
    model = ((Mt5Object *)(character->model));
    if (model)
        model->attachment = nullptr;
}

void CLMD_Setup(Character *character, uint8_t mode) {
    ClothModelWork *work;
    Mt5Object *const model = ((Mt5Object *)(character->model));
    if (!model)
        return;
    work = ((ClothModelWork *)(model->attachment));
    if (!work)
        return;
    work->mode = mode;
    CLMD_InitializeCollisionData(work);
}

void CLMD_RestoreVertexBindings(Character *character) {
    ClothModelWork *work;
    int32_t index;
    work = ((ClothModelWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLMD))));
    if (!work)
        return;
    for (index = 0; index < 4; ++index) {
        ClothChain *const chain = work->meshParts[index];
        if (!chain)
            continue;
        chain->model->mesh = chain->originalMesh;
        if (chain->renderLink)
            chain->renderLink->model->mesh = chain->renderLink->originalMesh;
    }
    work->flags |= 0x40U;
}

void CLMD_ReleaseChains(ClothModelWork *work) {
    uint8_t index;
    for (index = 0; index < 4; ++index) {
        ClothChain *const chain = work->meshParts[index];
        if (!chain)
            continue;
        if (chain->current) {
            HLib_DisableTokenCheck(chain->current);
            HLib_FreeTaskDataDefault(((TaskData *)(chain->current)));
            chain->current = nullptr;
        }
        if (chain->previous) {
            HLib_DisableTokenCheck(chain->previous);
            HLib_FreeTaskDataDefault(((TaskData *)(chain->previous)));
            chain->previous = nullptr;
        }
        if (chain->nodes) {
            HLib_DisableTokenCheck(chain->nodes);
            HLib_FreeTaskDataDefault(((TaskData *)(chain->nodes)));
            chain->nodes = nullptr;
        }
        chain->model->attachment = nullptr;
        if (chain->renderLink) {
            if (chain->renderLink->current) {
                HLib_DisableTokenCheck(chain->renderLink->current);
                HLib_FreeTaskDataDefault(((TaskData *)(chain->renderLink->current)));
                chain->renderLink->current = nullptr;
            }
            if (chain->renderLink->links) {
                HLib_DisableTokenCheck(chain->renderLink->links);
                HLib_FreeTaskDataDefault(((TaskData *)(chain->renderLink->links)));
                chain->renderLink->links = nullptr;
            }
            chain->renderLink->model->attachment = nullptr;
            HLib_DisableTokenCheck(chain->renderLink);
            HLib_FreeTaskDataDefault(((TaskData *)(chain->renderLink)));
        }
        HLib_DisableTokenCheck(chain);
        HLib_FreeTaskDataDefault(((TaskData *)(chain)));
        work->meshParts[index] = nullptr;
    }
}

void CLMD_InitializeCollisionData(ClothModelWork *work) {
    const ClothSphereSource *source;
    uint16_t preset = 0;
    while (kClothNamePresets[preset].name != CLOTH_PRESET_END && SHEN_NAME_VALUE(kClothNamePresets[preset].name) != work->nameFlags)
        ++preset;
    work->presetIndex = preset;

    switch (work->mode) {
    case 1:
        source = kClothSpheresMode1;
        break;
    case 2:
        source = kClothSpheresMode2;
        break;
    case 4:
        source = kClothSpheresMode4;
        break;
    case 6:
        source = kClothSpheresMode6;
        break;
    case 7:
        source = kClothSpheresMode7;
        break;
    default:
        source = kClothNamePresets[work->presetIndex].spheres;
        break;
    }
    work->sphereSources = source;
    work->sphereCount = 0;
    do {
        ++work->sphereCount;
        ++source;
    } while (source->group != 255);
    if (work->spheres) {
        HLib_DisableTokenCheck(work->spheres);
        HLib_FreeTaskDataDefault(((TaskData *)(work->spheres)));
    }
    work->spheres = ((ClothCollisionSphere *)(HLib_AllocHeapMemBlock(work->sphereCount * sizeof(ClothCollisionSphere), SHEN_NAME_VALUE(CLOTH_COLLISION_DATA))));
    HLib_EnableTokenCheck(work->spheres);
}

void CLMD_InitializeChains(ClothModelWork *work) {
    uint8_t index;
    Mt5Object *part;
    Mt5Object *const model = work->model;
    work->flags = 0;
    work->meshCount = 0;
    work->wind.z = 0.0f;
    work->wind.y = 0.0f;
    work->wind.x = 0.0f;
    work->sphereSources = nullptr;
    for (index = 0; index < 4; ++index)
        work->meshParts[index] = nullptr;
    if (work->nameFlags != SHEN_NAME4('C', 'H', 'A', ' ') && work->nameFlags != SHEN_NAME4('S', 'Y', 'U', ' ') && work->nameFlags != SHEN_NAME4('K', 'O', 'K', ' '))
        work->flags |= 8U;
    CLMD_InitializeCollisionData(work);
    part = shenGetNodeByChildIdx(model, -71);
    if (part)
        CLMD_AllocateChain(work, part, -71);
    part = shenGetNodeByChildIdx(model, -72);
    if (part)
        CLMD_AllocateChain(work, part, -72);
    part = shenGetNodeByChildIdx(model, -73);
    if (part)
        CLMD_AllocateChain(work, part, -73);
    part = shenGetNodeByChildIdx(model, -74);
    if (part)
        CLMD_AllocateChain(work, part, -74);
    part = shenGetNodeByChildIdx(model, -75);
    if (part)
        CLMD_AllocateChain(work, part, -75);
    part = shenGetNodeByChildIdx(model, -76);
    if (part)
        CLMD_AllocateChain(work, part, -76);
    part = shenGetNodeByChildIdx(model, -77);
    if (part)
        CLMD_AllocateChain(work, part, -77);
    part = shenGetNodeByChildIdx(model, -78);
    if (part)
        CLMD_AllocateChain(work, part, -78);
    part = shenGetNodeByChildIdx(model, -70);
    if (part)
        CLMD_AllocateChain(work, part, -70);
}

void CLMD_AllocateChain(ClothModelWork *work, Mt5Object *model, int16_t kind) {
    Mt5Object *related;
    int32_t index;
    uint32_t bytes;
    int32_t relatedKind;
    ClothChain *const chain = ((ClothChain *)(HLib_AllocHeapMemBlock(sizeof(ClothChain), SHEN_NAME_VALUE(CLOTH_CHAIN_DATA))));
    HLib_EnableTokenCheck(chain);
    model->attachment = chain;
    work->meshParts[work->meshCount++] = chain;
    chain->flags = 0;
    chain->rows = 0;
    chain->columns = 0;
    chain->vertexCount = 0;
    chain->current = nullptr;
    chain->previous = nullptr;
    chain->owner = work;
    chain->nodeKind = kind;
    chain->model = model;
    chain->renderLink = nullptr;
    chain->collisionMask = 0xffffU;
    chain->originalMesh = ((ClothMesh *)(model->mesh));
    chain->flags |= 1U;
    memcpy(&chain->mesh, model->mesh, sizeof(ClothMesh));
    chain->vertexCount = ((ClothMesh *)(model->mesh))->vertexCount;
    chain->nodes = ((
        ClothSimulationNode *)(HLib_AllocHeapMemBlock(((uint32_t)(chain->vertexCount)) * sizeof(ClothSimulationNode), SHEN_NAME_VALUE(CLOTH_SIMULATION_DATA))));
    HLib_EnableTokenCheck(chain->nodes);
    for (index = 0; index < 9; ++index)
        chain->pivotColumns[index] = -1;
    for (index = 0; index < chain->vertexCount; ++index) {
        chain->nodes[index].vertexIndex = -1;
        chain->nodes[index].collisionIndex = -1;
        chain->nodes[index].groundContact = 0;
        chain->nodes[index].pinFlags = 0;
        chain->nodes[index].current = nullptr;
        chain->nodes[index].previous = nullptr;
        chain->nodes[index].above.vertexIndex = -1;
        chain->nodes[index].above.restLength = 0.0f;
        chain->nodes[index].above.current = nullptr;
        chain->nodes[index].above.previous = nullptr;
        chain->nodes[index].below.vertexIndex = -1;
        chain->nodes[index].below.restLength = 0.0f;
        chain->nodes[index].below.current = nullptr;
        chain->nodes[index].below.previous = nullptr;
        chain->nodes[index].left.vertexIndex = -1;
        chain->nodes[index].left.restLength = 0.0f;
        chain->nodes[index].left.current = nullptr;
        chain->nodes[index].left.previous = nullptr;
        chain->nodes[index].right.vertexIndex = -1;
        chain->nodes[index].right.restLength = 0.0f;
        chain->nodes[index].right.current = nullptr;
        chain->nodes[index].right.previous = nullptr;
    }
    bytes = ((uint32_t)(chain->vertexCount)) * sizeof(ClothVertex);
    chain->current = ((ClothVertex *)(HLib_AllocHeapMemBlock(bytes, SHEN_NAME_VALUE(CLOTH_CURRENT_VERTICES))));
    HLib_EnableTokenCheck(chain->current);
    chain->previous = ((ClothVertex *)(HLib_AllocHeapMemBlock(bytes, SHEN_NAME_VALUE(CLOTH_PREVIOUS_VERTICES))));
    HLib_EnableTokenCheck(chain->previous);
    chain->originalVertices = ((ClothMesh *)(model->mesh))->vertices;
    relatedKind = ((int32_t)(bytes));
    switch (chain->nodeKind) {
    case -71:
        relatedKind = 86;
        break;
    case -72:
        relatedKind = 87;
        break;
    case -73:
        relatedKind = 88;
        break;
    case -74:
        relatedKind = 89;
        break;
    case -75:
        relatedKind = 146;
        break;
    case -76:
        relatedKind = 147;
        break;
    case -77:
        relatedKind = 148;
        break;
    case -78:
        relatedKind = 149;
        break;
    case -70:
        relatedKind = 90;
        break;
    }
    related = shenGetNodeByChildIdx(work->model, relatedKind);
    if (related)
        CLMD_AllocateRenderLink(chain, related, ((int16_t)(relatedKind)));
}

void CLMD_AllocateRenderLink(ClothChain *chain, Mt5Object *model, int16_t kind) {
    uint32_t bytes;
    int32_t index;
    ClothRenderLink *const link = ((ClothRenderLink *)(HLib_AllocHeapMemBlock(sizeof(ClothRenderLink), SHEN_NAME_VALUE(CLOTH_RENDER_LINK))));
    HLib_EnableTokenCheck(link);
    chain->renderLink = link;
    link->nodeKind = kind;
    link->model = model;
    link->originalMesh = ((ClothMesh *)(model->mesh));
    link->vertexCount = ((ClothMesh *)(model->mesh))->vertexCount;
    bytes = ((uint32_t)(link->vertexCount)) * sizeof(ClothVertex);
    link->current = ((ClothVertex *)(HLib_AllocHeapMemBlock(bytes, SHEN_NAME_VALUE(CLOTH_CURRENT_VERTICES))));
    HLib_EnableTokenCheck(link->current);
    link->originalVertices = ((ClothMesh *)(model->mesh))->vertices;
    memcpy(link->current, link->originalVertices, bytes);
    memcpy(&link->mesh, model->mesh, sizeof(ClothMesh));
    link->links = ((ClothRenderVertexLink *)(HLib_AllocHeapMemBlock(
        ((uint32_t)(link->vertexCount)) * sizeof(ClothRenderVertexLink), SHEN_NAME_VALUE(CLOTH_RENDER_VERTEX_LINKS))));
    HLib_EnableTokenCheck(link->links);
    for (index = 0; index < link->vertexCount; ++index) {
        link->links[index].vertexIndex = 255;
        link->links[index].vertex = nullptr;
    }
}

void CLMD_Callback(Character *character, void *payload) {
    uint8_t index;
    ClothModelWork *const work = ((ClothModelWork *)(payload));
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo == character) {
        if (ShouldRun()) {
            uint16_t animation;
            MotionInformationWork *const motion = MOTN_getMOTM(character);
            animation = ((uint16_t)(MOTN_GetSignedCurrentAnimationId(motion)));
            switch (g_clothPlayerAnimationLatch) {
            case 0:
                if (animation == 903 || animation == 89)
                    ++g_clothPlayerAnimationLatch;
                break;
            case 1:
                if (motion->motionFlags & 2U) {
                    if (animation == 903 || animation == 89)
                        ++g_clothPlayerAnimationLatch;
                    else
                        g_clothPlayerAnimationLatch = 0;
                }
                break;
            case 2:
                if (animation != 903 && animation != 89)
                    g_clothPlayerAnimationLatch = 0;
                break;
            }
            if (g_clothPlayerAnimationLatch == 2 || animation == 1374 || animation == 603 || animation == 604 || animation == 605 || animation == 607 ||
                animation == 608 || animation == 609)
                work->flags |= 4U;
            else
                work->flags &= ~4U;
        } else if (g_clothPreviousControlBlocked) {
            work->flags &= ~4U;
        }
        g_clothPreviousControlBlocked = ShouldRun();
    }
    if (!(work->flags & 4U) && ((work->flags ^ work->previousFlags) & 4U))
        work->flags |= 0x10U;
    for (index = 0; index < 4; ++index) {
        ClothChain *const chain = work->meshParts[index];
        if (!chain)
            continue;
        chain->flags &= ~0x20U;
        if (work->flags & 0x10U)
            chain->flags |= 0x40U;
    }
    if (work->flags & 0x10U)
        work->flags &= ~0x10U;
    if (work->flags & 0x20U) {
        --work->setupCountdown;
        if (!work->setupCountdown) {
            CLMD_Flag(character);
            work->flags &= ~0x20U;
        } else {
            for (index = 0; index < 4; ++index) {
                if (work->meshParts[index])
                    work->meshParts[index]->flags |= 0x40U;
            }
        }
    }
    work->updateCount = 0;
    CLMD_UpdateWind(work);
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_S1)
const shen_name kClothFlag08ExemptModels[3] = {SHEN_NAME4('C', 'H', 'A', ' '), SHEN_NAME4('S', 'Y', 'U', ' '), SHEN_NAME4('K', 'O', 'K', ' ')};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_S1)
const uint16_t kClothPlayerSuspendedMotions[7] = {1374, 603, 604, 605, 607, 608, 609};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const ClothSphereSource kClothSpheresMode1[] = {{{-30, 10, -45}, 135, 31, 10}, {{23, 0, -45}, 158, 31, 10}, {{125, 0, -55}, 181, 31, 10},
    {{15, -75, -40}, 218, 32, 11}, {{235, -75, -50}, 224, 32, 11}, {{390, -80, -25}, 184, 32, 11}, {{-25, -120, -10}, 163, 34, 12},
    {{-30, 10, 45}, 135, 24, 13}, {{23, 0, 45}, 158, 24, 13}, {{125, 0, 55}, 181, 24, 13}, {{15, -75, 40}, 218, 25, 14}, {{235, -75, 50}, 224, 25, 14},
    {{390, -80, 25}, 184, 25, 14}, {{25, -120, -10}, 163, 27, 15}, {{0, 0, 0}, 0, 48, 255}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const ClothSphereSource kClothSpheresMode2[] = {{{-30, 10, -45}, 135, 31, 10}, {{23, 0, -45}, 158, 31, 10}, {{105, 0, -55}, 176, 31, 10},
    {{95, 0, 0}, 158, 32, 11}, {{210, -5, -15}, 204, 32, 11}, {{340, -20, 5}, 173, 32, 11}, {{-30, -65, 0}, 134, 34, 12}, {{-30, 10, 45}, 135, 24, 13},
    {{23, 0, 45}, 158, 24, 13}, {{250, 0, 55}, 193, 24, 13}, {{50, -15, 45}, 187, 25, 14}, {{90, -15, 65}, 189, 25, 14}, {{250, 5, 45}, 167, 25, 14},
    {{30, -65, 0}, 159, 27, 15}, {{0, 0, 0}, 0, 48, 255}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const ClothSphereSource kClothSpheresMode4[] = {{{-30, 10, -60}, 142, 31, 10}, {{33, -10, -45}, 154, 31, 10}, {{125, -25, -55}, 154, 31, 10},
    {{-95, -35, 0}, 142, 32, 11}, {{50, -35, -15}, 178, 32, 11}, {{210, -45, -20}, 172, 32, 11}, {{-30, 10, 60}, 142, 24, 13}, {{33, -10, 45}, 154, 24, 13},
    {{125, -25, 55}, 154, 24, 13}, {{-95, -35, 0}, 142, 25, 14}, {{50, -35, 15}, 178, 25, 14}, {{210, -45, 20}, 172, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const ClothSphereSource kClothSpheresMode6[] = {{{-20, 20, -25}, 129, 31, 10}, {{55, 15, -25}, 136, 31, 10}, {{155, 15, -15}, 109, 31, 10},
    {{275, -5, -15}, 133, 31, 10}, {{125, -25, 0}, 114, 32, 11}, {{-20, 20, 25}, 129, 24, 13}, {{55, 15, 25}, 136, 24, 13}, {{155, 15, 15}, 119, 24, 13},
    {{275, -5, 0}, 126, 24, 13}, {{45, -15, 0}, 115, 25, 14}, {{45, -15, 0}, 115, 25, 14}, {{210, -50, 0}, 106, 25, 14}, {{355, -20, 0}, 95, 25, 14},
    {{-10, -95, 5}, 107, 27, 15}, {{0, 0, 0}, 0, 48, 255}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const ClothSphereSource kClothSpheresMode7[] = {{{-20, 20, -25}, 129, 31, 10}, {{55, 15, -25}, 136, 31, 10}, {{155, 15, -15}, 139, 31, 10},
    {{275, -5, -20}, 129, 31, 10}, {{65, 20, -30}, 140, 32, 11}, {{-20, 20, 25}, 129, 24, 13}, {{55, 15, 25}, 136, 24, 13}, {{155, 15, 15}, 157, 24, 13},
    {{275, -5, 20}, 142, 24, 13}, {{-5, -15, 30}, 142, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
#endif
