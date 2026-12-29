#include "shenmue_dc.h"
#include "s1/cloth_model_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
#include "s1/cloth_presets_retail_dc.h"
#include "s1/cloth_wind_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/ctrl_dc.h"
#include <string.h>

uint8_t g_clothPlayerAnimationLatch = 0;
int32_t g_clothPreviousControlBlocked = 0;

void CLMD_Allocate(Character *character, uint8_t mode) {
    ClothModelWork *work;
    void *const *modelSlot = &character->model;
    Mt5Object *const model = (Mt5Object *)*modelSlot;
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

void CLMD_Flag(Character *character) {
#if !defined(SHENMUE_S1_SHC)
    size_t kindIndex;
    int16_t kind;
    bool found;
#endif
    ClothModelWork *work;
    void *const *modelSlot = &character->model;
    Mt5Object *const model = (Mt5Object *)*modelSlot;
    ClothModelWork *const existing = ((ClothModelWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLMD))));
#if defined(SHENMUE_S1_SHC)
    if (!(shenGetNodeByChildIdx(model, -71) || shenGetNodeByChildIdx(model, -72) || shenGetNodeByChildIdx(model, -73) ||
            shenGetNodeByChildIdx(model, -74) || shenGetNodeByChildIdx(model, -75) || shenGetNodeByChildIdx(model, -76) ||
            shenGetNodeByChildIdx(model, -77) || shenGetNodeByChildIdx(model, -78) || shenGetNodeByChildIdx(model, -70)) && !existing)
        return;
#else
    found = false;
    for (kindIndex = 0; kindIndex < sizeof(kClothNodeKinds) / sizeof((kClothNodeKinds)[0]); ++kindIndex) {
        kind = (kClothNodeKinds)[kindIndex];
        if (shenGetNodeByChildIdx(model, kind)) {
            found = true;
            break;
        }
    }
    if (!found && !existing)
        return;
#endif
    if (!(work = ((ClothModelWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLMD))))))
        work = ((ClothModelWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_CLMD), sizeof(ClothModelWork), CLMD_Callback)));
    CLMD_Cleanup(character, work);
    work->nameFlags = IMGM_GetSelectedModelName(character) & 0xffffffU;
    work->nameFlags |= 0x20000000U;
    work->model = model;
    model->attachment = work;
    CLMD_InitializeChains(work);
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
    if ((model = ((Mt5Object *)(character->model))))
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
    if (!(work = ((ClothModelWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLMD))))))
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
#if defined(SHENMUE_S1_SHC)
    uint16_t preset;
    for (preset = 0; kClothNamePresets[preset].name != CLOTH_PRESET_END; ++preset) {
        if (SHEN_NAME_VALUE(kClothNamePresets[preset].name) == work->nameFlags)
            break;
    }
#else
    uint16_t preset = 0;
    while (kClothNamePresets[preset].name != CLOTH_PRESET_END && SHEN_NAME_VALUE(kClothNamePresets[preset].name) != work->nameFlags)
        ++preset;
#endif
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
    if ((part = shenGetNodeByChildIdx(model, -71)))
        CLMD_AllocateChain(work, part, -71);
    if ((part = shenGetNodeByChildIdx(model, -72)))
        CLMD_AllocateChain(work, part, -72);
    if ((part = shenGetNodeByChildIdx(model, -73)))
        CLMD_AllocateChain(work, part, -73);
    if ((part = shenGetNodeByChildIdx(model, -74)))
        CLMD_AllocateChain(work, part, -74);
    if ((part = shenGetNodeByChildIdx(model, -75)))
        CLMD_AllocateChain(work, part, -75);
    if ((part = shenGetNodeByChildIdx(model, -76)))
        CLMD_AllocateChain(work, part, -76);
    if ((part = shenGetNodeByChildIdx(model, -77)))
        CLMD_AllocateChain(work, part, -77);
    if ((part = shenGetNodeByChildIdx(model, -78)))
        CLMD_AllocateChain(work, part, -78);
    if ((part = shenGetNodeByChildIdx(model, -70)))
        CLMD_AllocateChain(work, part, -70);
}

#if defined(SHENMUE_S1_SHC)
void CLMD_AllocateChain(ClothModelWork *work, Mt5Object *model, int16_t kind) {
#else
void CLMD_AllocateChain(register ClothModelWork *work, Mt5Object *model, int16_t kind) {
#endif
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
#if defined(SHENMUE_S1_SHC)
    if ((chain->vertexCount = ((ClothMesh *)(model->mesh))->vertexCount) > 180) {

    }
#else
    chain->vertexCount = ((ClothMesh *)(model->mesh))->vertexCount;
#endif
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
    if ((related = shenGetNodeByChildIdx(work->model, relatedKind)))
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

#if defined(SHENMUE_S1_SHC)
#include "platform/dc/sdk_dc.h"
#include "s1/cloth_update_wind_dc.inc"
#endif

void CLMD_Callback(Character *character, void *payload) {
    register uint8_t index;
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
const uint16_t kClothPlayerSuspendedMotions[7] = {1374, 603, 604, 605, 607, 608, 609};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_S1)
const shen_name kClothFlag08ExemptModels[3] = {SHEN_NAME4('C', 'H', 'A', ' '), SHEN_NAME4('S', 'Y', 'U', ' '), SHEN_NAME4('K', 'O', 'K', ' ')};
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

const float kClothMode4WindProfile[8][20] = {
    {0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f,
        0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f},
    {0.299999983f, 0.39999998f, 0.39999998f, 0.299999983f, 0.299999983f, 0.099999995f, 0.299999983f, 0.299999983f, 0.39999998f, 0.39999998f, 0.39999998f,
        0.299999983f, 0.19999999f, 0.099999995f, 0.099999995f, 0.00000000f, 0.00000000f, 0.099999995f, 0.099999995f, 0.19999999f},
    {0.299999983f, 0.5f, 0.5f, 0.39999998f, 0.299999983f, 0.19999999f, 0.299999983f, 0.299999983f, 0.5f, 0.5f, 0.5f, 0.299999983f, 0.19999999f, 0.19999999f,
        0.099999995f, 0.00000000f, 0.00000000f, 0.099999995f, 0.19999999f, 0.19999999f},
    {0.39999998f, 0.599999965f, 0.599999965f, 0.39999998f, 0.39999998f, 0.299999983f, 0.39999998f, 0.39999998f, 0.599999965f, 0.599999965f, 0.599999965f, 0.39999998f,
        0.299999983f, 0.19999999f, 0.099999995f, 0.00000000f, 0.00000000f, 0.099999995f, 0.19999999f, 0.299999983f},
    {0.5f, 0.7f, 0.7f, 0.5f, 0.599999965f, 0.599999965f, 0.599999965f, 0.599999965f, 0.7f, 0.7f, 0.7f, 0.5f, 0.39999998f, 0.299999983f, 0.19999999f, 0.00000000f,
        0.00000000f, 0.19999999f, 0.299999983f, 0.39999998f},
    {0.799999953f, 0.799999953f, 0.799999953f, 0.799999953f, 0.799999953f, 0.9f, 0.799999953f, 0.799999953f, 0.799999953f, 0.799999953f, 0.799999953f, 0.799999953f, 0.7f,
        0.599999965f, 0.5f, 0.00000000f, 0.00000000f, 0.5f, 0.599999965f, 0.7f},
    {0.799999953f, 0.9f, 0.9f, 0.799999953f, 0.9f, 1.00000000f, 0.9f, 0.799999953f, 0.9f, 0.9f, 0.9f, 0.799999953f, 0.799999953f, 0.799999953f, 0.599999965f,
        0.099999995f, 0.099999995f, 0.599999965f, 0.799999953f, 0.799999953f},
    {1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.19999993f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f,
        0.9f, 0.9f, 0.799999953f, 0.19999999f, 0.19999999f, 0.799999953f, 0.9f, 0.9f}};
const float kClothMode4ColumnEnvelope[20] = {1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 0.799999953f, 1.00000000f,
    1.00000000f, 1.00000000f, 1.00000000f, 0.799999953f, 0.599999965f, 0.39999998f, 0.19999999f, 0.00000000f, 0.19999999f, 0.39999998f, 0.599999965f, 0.799999953f,
    1.00000000f};
const float kClothMode4RowEnvelope[8] = {0.00000000f, 0.19999999f, 0.5f, 0.799999953f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f};
const float kClothMode7WindProfile[4][10] = {
    {0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f},
    {0.299999983f, 0.099999995f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.19999999f, 0.299999983f, 0.5f},
    {0.599999965f, 0.39999998f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.39999998f, 0.599999965f, 0.799999953f},
    {0.799999953f, 0.5f, 0.099999995f, 0.00000000f, 0.00000000f, 0.00000000f, 0.099999995f, 0.5f, 0.799999953f, 1.00000000f}};

const float kClothMode9RowEnvelope[6] = {0.00000000f, 0.19999999f, 0.39999998f, 0.799999953f, 0.9f, 1.00000000f};

static const ClothSphereSource kClothSpheresYKB[] = {{{50, 0, 0}, 189, 20, 9}, {{-30, -15, -30}, 169, 31, 10}, {{100, -10, -15}, 188, 31, 10},
    {{240, -45, -10}, 174, 31, 10}, {{-30, -15, 30}, 169, 24, 13}, {{100, -10, 15}, 188, 24, 13}, {{240, -45, 10}, 174, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresBYR[] = {{{70, -30, 60}, 205, 20, 9}, {{70, -30, -60}, 205, 20, 9}, {{10, -15, -30}, 196, 31, 10},
    {{175, -10, -15}, 204, 31, 10}, {{10, -15, 30}, 196, 24, 13}, {{175, -10, 15}, 204, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSIN[] = {{{-30, 10, -45}, 135, 31, 10}, {{23, 0, -45}, 158, 31, 10}, {{105, 0, -55}, 176, 31, 10},
    {{15, 0, 0}, 190, 32, 11}, {{210, -5, 0}, 204, 32, 11}, {{385, -20, 0}, 173, 32, 11}, {{0, -65, 0}, 202, 34, 12}, {{-30, 10, 45}, 135, 24, 13},
    {{23, 0, 45}, 158, 24, 13}, {{105, 0, 55}, 176, 24, 13}, {{15, 0, 0}, 190, 25, 14}, {{210, -5, 0}, 204, 25, 14}, {{385, -20, 0}, 173, 25, 14},
    {{0, -65, 0}, 202, 27, 15}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHOB[] = {{{-30, -20, -30}, 150, 31, 10}, {{100, -10, -20}, 150, 31, 10}, {{200, 0, -10}, 150, 31, 10},
    {{300, 0, -20}, 150, 31, 10}, {{0, 0, 0}, 150, 32, 11}, {{150, 0, 0}, 150, 32, 11}, {{300, 0, 0}, 150, 32, 11}, {{430, 10, 0}, 152, 32, 11},
    {{-30, -20, 30}, 150, 24, 13}, {{100, -10, 20}, 150, 24, 13}, {{200, 0, 10}, 150, 24, 13}, {{300, 0, 20}, 150, 24, 13}, {{0, 0, 0}, 150, 25, 14},
    {{150, 0, 0}, 150, 25, 14}, {{300, 0, 0}, 150, 25, 14}, {{430, 10, 0}, 152, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresCHA[] = {{{25, 10, 0}, 259, 20, 9}, {{-25, 0, -40}, 258, 31, 10}, {{140, -20, 20}, 210, 31, 10},
    {{235, -25, -10}, 196, 31, 10}, {{-25, 0, 40}, 258, 24, 13}, {{140, -20, -20}, 210, 24, 13}, {{235, -25, 10}, 196, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKOT[] = {{{195, 0, 80}, 188, 20, 9}, {{195, 0, -80}, 188, 20, 9}, {{155, 0, 0}, 191, 31, 10},
    {{255, -30, -20}, 206, 31, 10}, {{155, 0, 0}, 191, 24, 13}, {{255, -30, 20}, 206, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresASO[] = {{{155, 50, 80}, 222, 20, 9}, {{155, 50, -80}, 222, 20, 9}, {{65, 15, -10}, 220, 31, 10},
    {{195, 40, 20}, 210, 31, 10}, {{370, 15, 15}, 208, 31, 10}, {{120, 0, 5}, 218, 32, 11}, {{305, 0, -5}, 232, 32, 11}, {{65, 15, 10}, 220, 24, 13},
    {{195, 40, -20}, 210, 24, 13}, {{370, 15, -15}, 208, 24, 13}, {{120, 0, -5}, 218, 25, 14}, {{305, 0, 5}, 232, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresRKN[] = {{{30, 0, -20}, 207, 31, 10}, {{30, 0, 20}, 207, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKOK[] = {{{170, -25, 45}, 169, 20, 9}, {{170, -25, -45}, 169, 20, 9}, {{105, 10, -15}, 170, 31, 10},
    {{265, -30, -30}, 187, 31, 10}, {{-30, -10, -25}, 179, 32, 11}, {{150, -25, 0}, 166, 32, 11}, {{300, -5, 0}, 168, 32, 11}, {{440, 15, 0}, 199, 32, 11},
    {{105, 10, 15}, 170, 24, 13}, {{265, -30, 30}, 187, 24, 13}, {{-30, -10, 25}, 179, 25, 14}, {{150, -25, 0}, 166, 25, 14}, {{300, -5, 0}, 168, 25, 14},
    {{440, 15, 0}, 199, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHIR[] = {
    {{15, 10, -25}, 177, 31, 10}, {{125, 0, 5}, 180, 31, 10}, {{15, 10, 25}, 177, 24, 13}, {{125, 0, -5}, 180, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresASD[] = {{{-25, -15, 5}, 164, 31, 10}, {{100, -20, -20}, 179, 31, 10}, {{200, -45, -10}, 173, 31, 10},
    {{90, 0, -15}, 186, 32, 11}, {{-25, -15, -5}, 164, 24, 13}, {{100, -20, 20}, 179, 24, 13}, {{200, -45, 10}, 173, 24, 13}, {{90, 0, 15}, 186, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresCHU[] = {{{135, 0, 55}, 173, 20, 9}, {{135, 0, -55}, 173, 20, 9}, {{105, 10, -20}, 184, 31, 10},
    {{200, 15, -10}, 180, 31, 10}, {{0, -20, -15}, 195, 32, 11}, {{105, 10, 20}, 184, 24, 13}, {{200, 15, 10}, 180, 24, 13}, {{0, -20, 15}, 195, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresTUB[] = {{{95, 0, -40}, 169, 31, 10}, {{210, -5, -50}, 172, 31, 10}, {{-30, -5, -35}, 160, 32, 11},
    {{105, -20, -40}, 167, 32, 11}, {{215, -20, -10}, 167, 32, 11}, {{95, 0, 40}, 169, 24, 13}, {{210, -5, 50}, 172, 24, 13}, {{-30, -5, 35}, 160, 25, 14},
    {{105, -20, 40}, 167, 25, 14}, {{215, -20, 10}, 167, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresTAT[] = {{{65, -10, 35}, 163, 20, 9}, {{65, -10, -35}, 163, 20, 9}, {{-10, -20, -30}, 171, 31, 10},
    {{170, -10, -20}, 167, 31, 10}, {{-10, -20, 30}, 171, 24, 13}, {{170, -10, 20}, 167, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresYEG[] = {{{0, -10, -40}, 197, 31, 10}, {{125, -15, -20}, 205, 31, 10}, {{235, -20, -10}, 205, 31, 10},
    {{15, 0, 0}, 185, 32, 11}, {{0, -10, 40}, 197, 24, 13}, {{125, -15, 20}, 205, 24, 13}, {{235, -20, 10}, 205, 24, 13}, {{15, 0, 0}, 185, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKYF[] = {{{-30, 10, -45}, 135, 31, 10}, {{23, 0, -45}, 158, 31, 10}, {{120, -15, -40}, 163, 31, 10},
    {{-110, -35, 5}, 132, 32, 11}, {{35, -20, -30}, 177, 32, 11}, {{245, -20, -30}, 173, 32, 11}, {{-30, 10, 45}, 135, 24, 13}, {{23, 0, 45}, 158, 24, 13},
    {{120, -15, 40}, 163, 24, 13}, {{-110, -35, -5}, 132, 25, 14}, {{35, -20, 30}, 177, 25, 14}, {{245, -20, 30}, 173, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSIA[] = {{{85, 15, 40}, 153, 20, 9}, {{85, 15, -40}, 153, 20, 9}, {{5, 5, -5}, 161, 31, 10},
    {{85, 10, -10}, 150, 31, 10}, {{130, -15, 5}, 145, 31, 10}, {{10, -25, -25}, 155, 32, 11}, {{130, -20, -40}, 172, 32, 11}, {{5, 5, 5}, 161, 24, 13},
    {{85, 10, 10}, 150, 24, 13}, {{130, -15, -5}, 145, 24, 13}, {{10, -25, 25}, 155, 25, 14}, {{130, -20, 40}, 172, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHGC[] = {{{75, -5, 0}, 112, 16, 4}, {{210, -10, 0}, 108, 16, 4}, {{75, -5, 0}, 112, 10, 7},
    {{210, -10, 0}, 108, 10, 7}, {{25, 10, 0}, 259, 20, 9}, {{-25, 0, -40}, 258, 31, 10}, {{150, -10, 50}, 240, 31, 10}, {{265, -25, 50}, 251, 31, 10},
    {{35, -25, 45}, 239, 32, 11}, {{185, -5, 0}, 223, 32, 11}, {{335, -10, 0}, 231, 32, 11}, {{-25, 0, 40}, 258, 24, 13}, {{150, -10, -50}, 240, 24, 13},
    {{265, -25, -50}, 251, 24, 13}, {{35, -25, -45}, 239, 25, 14}, {{185, -5, 0}, 223, 25, 14}, {{335, -10, 0}, 231, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSYU[] = {{{195, 0, 80}, 209, 20, 9}, {{195, 0, -80}, 209, 20, 9}, {{195, -25, 15}, 200, 31, 10},
    {{295, -5, 35}, 168, 31, 10}, {{165, -25, 0}, 172, 32, 11}, {{335, -30, 0}, 164, 32, 11}, {{450, -20, 0}, 234, 32, 11}, {{195, -25, -15}, 195, 24, 13},
    {{295, 0, -35}, 180, 24, 13}, {{165, -25, 0}, 172, 25, 14}, {{335, -30, 0}, 164, 25, 14}, {{450, -20, 0}, 234, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresYMO[] = {{{5, 10, -55}, 182, 31, 10}, {{100, 10, -45}, 192, 31, 10}, {{170, 0, -35}, 194, 31, 10},
    {{5, 10, 55}, 182, 24, 13}, {{100, 10, 45}, 192, 24, 13}, {{170, 0, 35}, 194, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresBOB[] = {
    {{100, 10, -10}, 213, 20, 9}, {{45, 10, -30}, 207, 31, 10}, {{45, 10, 30}, 207, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKJM[] = {
    {{65, -25, -30}, 233, 31, 10}, {{195, -35, -20}, 228, 31, 10}, {{65, -25, 30}, 233, 24, 13}, {{195, -35, 20}, 228, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresYYI[] = {{{25, 0, -70}, 173, 31, 10}, {{140, -5, -55}, 163, 31, 10}, {{285, -25, -60}, 185, 31, 10},
    {{90, -35, -55}, 242, 32, 11}, {{350, 30, -35}, 232, 32, 11}, {{25, 0, 70}, 173, 24, 13}, {{140, -5, 55}, 163, 24, 13}, {{285, -25, 60}, 185, 24, 13},
    {{90, -35, 55}, 242, 25, 14}, {{350, 30, 35}, 232, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKIM[] = {{{150, 15, 75}, 224, 20, 9}, {{150, 15, -75}, 224, 20, 9}, {{155, -15, -45}, 240, 31, 10},
    {{300, -25, -40}, 241, 31, 10}, {{155, -15, 45}, 240, 24, 13}, {{300, -25, 40}, 241, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresOYC[] = {{{0, 15, -30}, 203, 31, 10}, {{65, 15, -20}, 194, 31, 10}, {{150, 15, -10}, 181, 31, 10},
    {{240, 0, -20}, 185, 31, 10}, {{0, 15, 30}, 203, 24, 13}, {{65, 15, 20}, 194, 24, 13}, {{150, 15, 10}, 181, 24, 13}, {{240, 0, 20}, 185, 24, 13},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHND[] = {{{35, -5, -30}, 179, 31, 10}, {{115, 0, -10}, 179, 31, 10}, {{225, 0, -50}, 165, 31, 10},
    {{300, -5, 5}, 190, 31, 10}, {{-40, 45, -15}, 177, 32, 11}, {{35, -5, 30}, 179, 24, 13}, {{115, 0, 10}, 179, 24, 13}, {{225, 0, 50}, 165, 24, 13},
    {{300, -5, -5}, 190, 24, 13}, {{-40, 45, 15}, 177, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSHA[] = {{{35, 25, -90}, 148, 31, 10}, {{143, 10, -40}, 151, 31, 10}, {{275, -65, -25}, 201, 31, 10},
    {{90, -35, -35}, 183, 32, 11}, {{70, -5, -45}, 168, 32, 11}, {{325, -20, -45}, 148, 32, 11}, {{35, 25, 90}, 148, 24, 13}, {{143, 10, 40}, 151, 24, 13},
    {{275, -65, 25}, 201, 24, 13}, {{-105, -35, 35}, 183, 25, 14}, {{70, -5, 45}, 168, 25, 14}, {{325, -20, 45}, 148, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSIB[] = {{{25, 5, -20}, 173, 31, 10}, {{43, -20, -40}, 162, 31, 10}, {{165, -20, -25}, 172, 31, 10},
    {{45, -35, -35}, 165, 32, 11}, {{25, 5, 20}, 173, 24, 13}, {{43, -20, 40}, 162, 24, 13}, {{165, -20, 25}, 172, 24, 13}, {{45, -35, 35}, 165, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresRFA[] = {{{-15, 0, -30}, 187, 31, 10}, {{95, -15, -20}, 192, 31, 10}, {{200, 5, -10}, 167, 31, 10},
    {{-15, 0, 30}, 187, 24, 13}, {{95, -15, 20}, 192, 24, 13}, {{200, 5, 10}, 167, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresX77[] = {{{10, 35, -45}, 166, 31, 10}, {{45, 10, -35}, 167, 31, 10}, {{135, 15, -35}, 192, 31, 10},
    {{220, 15, -50}, 207, 31, 10}, {{-60, 0, -40}, 199, 32, 11}, {{80, 5, -55}, 219, 32, 11}, {{215, 10, -25}, 208, 32, 11}, {{300, 10, -35}, 215, 32, 11},
    {{10, 35, 45}, 166, 24, 13}, {{45, 10, 35}, 167, 24, 13}, {{135, 15, 35}, 192, 24, 13}, {{220, 15, 50}, 207, 24, 13}, {{-60, 0, 40}, 199, 25, 14},
    {{80, 5, 55}, 219, 25, 14}, {{215, 10, 25}, 208, 25, 14}, {{300, 10, 35}, 215, 25, 14}, {{-15, 25, -30}, 185, 31, 10}, {{105, 15, -20}, 178, 31, 10},
    {{-15, 25, 30}, 185, 24, 13}, {{105, 15, 20}, 178, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresTOF[] = {{{-80, -20, -30}, 201, 31, 10}, {{70, -40, -20}, 198, 31, 10}, {{185, -30, -10}, 187, 31, 10},
    {{-5, -50, 0}, 187, 32, 11}, {{-80, -20, 30}, 201, 24, 13}, {{70, -40, 20}, 198, 24, 13}, {{185, -30, 10}, 187, 24, 13}, {{-5, -50, 0}, 187, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresYAA[] = {{{155, 0, 75}, 193, 20, 9}, {{155, 0, -75}, 193, 20, 9}, {{115, 0, -15}, 214, 31, 10},
    {{235, 5, -15}, 205, 31, 10}, {{75, -50, 0}, 222, 32, 11}, {{115, 0, 15}, 214, 24, 13}, {{235, 5, 15}, 205, 24, 13}, {{75, -50, 0}, 222, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresJME[] = {{{140, -25, 50}, 151, 20, 9}, {{140, -25, -50}, 151, 20, 9}, {{55, -10, -30}, 165, 31, 10},
    {{175, -10, -40}, 170, 31, 10}, {{55, -10, 30}, 165, 24, 13}, {{175, -10, 40}, 170, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresJMD[] = {{{180, 0, 80}, 171, 20, 9}, {{180, 0, -80}, 171, 20, 9}, {{-15, 0, -25}, 182, 31, 10},
    {{60, -10, -35}, 180, 31, 10}, {{185, -20, -25}, 180, 31, 10}, {{-15, 0, 25}, 182, 24, 13}, {{60, -10, 35}, 180, 24, 13}, {{185, -20, 25}, 180, 24, 13},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresYAB[] = {{{215, 0, 85}, 179, 20, 9}, {{215, 0, -85}, 179, 20, 9}, {{105, 0, -5}, 181, 31, 10},
    {{235, 5, -20}, 188, 31, 10}, {{5, -40, 0}, 192, 32, 11}, {{105, 0, 5}, 181, 24, 13}, {{235, 5, 20}, 188, 24, 13}, {{5, -40, 0}, 192, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresZZE[] = {{{-35, 10, 10}, 159, 31, 10}, {{60, 5, -5}, 159, 31, 10}, {{200, 0, -10}, 164, 31, 10},
    {{-35, 10, -10}, 159, 24, 13}, {{60, 5, 5}, 159, 24, 13}, {{200, 0, 10}, 164, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHSA[] = {{{10, 5, -15}, 169, 31, 10}, {{130, 0, -55}, 193, 31, 10}, {{220, -5, -30}, 203, 31, 10},
    {{-10, 0, -25}, 212, 32, 11}, {{130, -10, -50}, 222, 32, 11}, {{290, 5, -35}, 228, 32, 11}, {{10, 5, 15}, 169, 24, 13}, {{130, 0, 55}, 193, 24, 13},
    {{220, -5, 30}, 203, 24, 13}, {{-10, 0, 25}, 212, 25, 14}, {{130, -10, 50}, 222, 25, 14}, {{290, 5, 35}, 228, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHRN[] = {{{45, 15, -15}, 180, 31, 10}, {{130, -15, -30}, 184, 31, 10}, {{200, -15, -10}, 169, 31, 10},
    {{45, 15, 15}, 180, 24, 13}, {{130, -15, 30}, 184, 24, 13}, {{200, -15, 10}, 169, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresOBA[] = {{{-75, 20, -40}, 188, 31, 10}, {{30, -5, -70}, 207, 31, 10}, {{145, -25, -50}, 201, 31, 10},
    {{-90, -30, -35}, 192, 32, 11}, {{25, -30, -30}, 189, 32, 11}, {{-75, 20, 40}, 188, 24, 13}, {{30, -5, 70}, 207, 24, 13}, {{145, -25, 50}, 201, 24, 13},
    {{-90, -30, 35}, 192, 25, 14}, {{25, -30, 30}, 189, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresOYB[] = {{{-20, 15, -15}, 182, 31, 10}, {{100, 5, -20}, 182, 31, 10}, {{200, 0, -10}, 184, 31, 10},
    {{-20, 15, 15}, 182, 24, 13}, {{100, 5, 20}, 182, 24, 13}, {{200, 0, 10}, 184, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresFRG[] = {{{-30, 5, -30}, 164, 31, 10}, {{25, -10, -50}, 182, 31, 10}, {{160, -5, -40}, 168, 31, 10},
    {{-30, 5, 30}, 164, 24, 13}, {{25, -10, 50}, 182, 24, 13}, {{160, -5, 40}, 168, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSHE[] = {{{150, 10, -45}, 150, 20, 9}, {{150, 10, 45}, 150, 20, 9}, {{115, 5, -20}, 148, 31, 10},
    {{245, 10, -30}, 133, 31, 10}, {{365, -10, -20}, 125, 31, 10}, {{75, -15, -25}, 134, 32, 11}, {{115, 5, 20}, 148, 24, 13}, {{245, 10, 30}, 133, 24, 13},
    {{365, -10, 20}, 125, 24, 13}, {{75, -15, 25}, 134, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresPAL[] = {{{-50, 10, -30}, 190, 31, 10}, {{55, -5, -20}, 186, 31, 10}, {{200, 15, -10}, 180, 31, 10},
    {{-50, 10, 30}, 190, 24, 13}, {{55, -5, 20}, 186, 24, 13}, {{200, 15, 10}, 180, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresOYA[] = {{{-30, -35, -5}, 186, 31, 10}, {{100, -5, -35}, 177, 31, 10}, {{200, 0, -35}, 175, 31, 10},
    {{-30, -35, 5}, 186, 24, 13}, {{100, -5, 35}, 177, 24, 13}, {{200, 0, 35}, 175, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresFRA[] = {{{15, 10, -30}, 236, 31, 10}, {{175, -10, -20}, 240, 31, 10}, {{275, -5, -10}, 237, 31, 10},
    {{55, 0, -5}, 218, 32, 11}, {{230, 0, -10}, 212, 32, 11}, {{15, 10, 30}, 236, 24, 13}, {{175, -10, 20}, 240, 24, 13}, {{275, -5, 10}, 237, 24, 13},
    {{55, 0, 5}, 218, 25, 14}, {{230, 0, 10}, 212, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHPE[] = {{{-30, 10, -45}, 135, 31, 10}, {{73, -15, -60}, 142, 31, 10}, {{190, -15, -80}, 170, 31, 10},
    {{-40, -25, -40}, 154, 32, 11}, {{140, -10, -25}, 184, 32, 11}, {{350, 5, 0}, 179, 32, 11}, {{-30, 10, 45}, 135, 24, 13}, {{73, -15, 60}, 142, 24, 13},
    {{190, -15, 80}, 170, 24, 13}, {{-40, -25, 40}, 154, 25, 14}, {{140, -10, 25}, 184, 25, 14}, {{350, 5, 0}, 179, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKMN[] = {{{190, 10, 80}, 226, 20, 9}, {{190, 10, -80}, 226, 20, 9}, {{135, 20, -15}, 223, 31, 10},
    {{255, 25, 0}, 227, 31, 10}, {{-5, 5, 0}, 234, 32, 11}, {{150, -5, -35}, 267, 32, 11}, {{325, 0, -20}, 219, 32, 11}, {{135, 20, 15}, 223, 24, 13},
    {{255, 25, 0}, 227, 24, 13}, {{-5, 5, 0}, 234, 25, 14}, {{150, -5, 35}, 267, 25, 14}, {{325, 0, 20}, 219, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresJMC[] = {{{190, -15, 70}, 251, 20, 9}, {{190, -15, -70}, 251, 20, 9}, {{140, -15, -30}, 232, 31, 10},
    {{315, -35, -20}, 241, 31, 10}, {{140, -15, 30}, 232, 24, 13}, {{315, -35, 20}, 241, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHPG[] = {{{45, -5, -50}, 152, 31, 10}, {{168, -15, -45}, 166, 31, 10}, {{275, 0, -50}, 185, 31, 10},
    {{30, -20, -25}, 175, 32, 11}, {{190, -20, -30}, 179, 32, 11}, {{45, -5, 50}, 152, 24, 13}, {{168, -15, 45}, 166, 24, 13}, {{275, 0, 50}, 185, 24, 13},
    {{30, -20, 25}, 175, 25, 14}, {{190, -20, 30}, 179, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresBAU[] = {{{190, -5, 70}, 175, 20, 9}, {{190, -5, -70}, 175, 20, 9}, {{100, -20, -25}, 183, 31, 10},
    {{200, -20, -10}, 182, 31, 10}, {{100, -20, 25}, 183, 24, 13}, {{200, -20, 10}, 182, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresBGA[] = {{{45, 5, -50}, 240, 31, 10}, {{265, -25, -30}, 214, 31, 10}, {{125, -20, -35}, 212, 32, 11},
    {{340, 15, -10}, 195, 32, 11}, {{45, 5, 50}, 240, 24, 13}, {{265, -25, 30}, 214, 24, 13}, {{125, -20, 35}, 212, 25, 14}, {{340, 15, 10}, 195, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresJMG[] = {{{155, -5, 40}, 150, 20, 9}, {{155, -5, -40}, 150, 20, 9}, {{100, 0, -30}, 174, 31, 10},
    {{210, 10, -20}, 164, 31, 10}, {{100, 0, 30}, 174, 24, 13}, {{210, 10, 20}, 164, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresINE[] = {{{20, 0, -35}, 149, 31, 10}, {{140, -5, -45}, 162, 31, 10}, {{270, -15, -40}, 163, 31, 10},
    {{0, -25, -55}, 171, 32, 11}, {{100, -20, -55}, 181, 32, 11}, {{180, -15, -55}, 188, 32, 11}, {{415, 20, -15}, 174, 32, 11}, {{20, 0, 35}, 149, 24, 13},
    {{140, -5, 45}, 162, 24, 13}, {{270, -15, 40}, 163, 24, 13}, {{0, -25, 55}, 171, 25, 14}, {{100, -20, 55}, 181, 25, 14}, {{180, -15, 55}, 188, 25, 14},
    {{415, 20, 15}, 174, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHPF[] = {{{65, 10, 45}, 138, 20, 9}, {{65, 10, -45}, 138, 20, 9}, {{35, 15, -35}, 161, 31, 10},
    {{165, 5, -55}, 189, 31, 10}, {{35, 15, 35}, 161, 24, 13}, {{165, 5, 55}, 189, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresUBA[] = {{{-5, -10, -30}, 193, 31, 10}, {{95, -10, -35}, 200, 31, 10}, {{200, -25, -30}, 191, 31, 10},
    {{-5, -10, 30}, 193, 24, 13}, {{95, -10, 35}, 200, 24, 13}, {{200, -25, 30}, 191, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSHX[] = {{{55, 10, -30}, 180, 31, 10}, {{150, 0, -35}, 184, 31, 10}, {{225, -5, -10}, 181, 31, 10},
    {{330, -5, -35}, 207, 31, 10}, {{45, 0, -20}, 204, 32, 11}, {{150, 10, -5}, 219, 32, 11}, {{275, 0, -10}, 240, 32, 11}, {{495, 20, -35}, 257, 32, 11},
    {{55, 10, 30}, 180, 24, 13}, {{150, 0, 35}, 184, 24, 13}, {{225, -5, 10}, 181, 24, 13}, {{330, -5, 35}, 207, 24, 13}, {{45, 0, 20}, 204, 25, 14},
    {{150, 10, 5}, 219, 25, 14}, {{275, 0, 10}, 240, 25, 14}, {{495, 20, 35}, 257, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHPD[] = {{{60, -25, 35}, 136, 2, 1}, {{60, -25, -35}, 136, 2, 1}, {{70, 10, 45}, 138, 20, 9},
    {{70, 10, -45}, 138, 20, 9}, {{165, 5, -40}, 164, 31, 10}, {{270, -15, -25}, 164, 31, 10}, {{60, -30, -25}, 181, 32, 11}, {{320, -30, -30}, 187, 32, 11},
    {{165, 5, 40}, 164, 24, 13}, {{270, -15, 25}, 164, 24, 13}, {{60, -30, 25}, 181, 25, 14}, {{320, -30, 30}, 187, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHPI[] = {{{-10, 15, -50}, 154, 31, 10}, {{68, 10, -55}, 172, 31, 10}, {{180, 0, -55}, 180, 31, 10},
    {{280, 0, -50}, 192, 31, 10}, {{15, 0, -30}, 190, 32, 11}, {{-10, 15, 50}, 154, 24, 13}, {{68, 10, 55}, 172, 24, 13}, {{180, 0, 55}, 180, 24, 13},
    {{280, 0, 50}, 192, 24, 13}, {{15, 0, 30}, 190, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHPJ[] = {{{-20, 15, -50}, 136, 31, 10}, {{43, 10, -30}, 151, 31, 10}, {{140, 0, -20}, 153, 31, 10},
    {{255, 0, -5}, 157, 31, 10}, {{-20, -15, -10}, 170, 32, 11}, {{85, -30, -15}, 168, 32, 11}, {{255, -25, -20}, 170, 32, 11}, {{-20, 15, 50}, 136, 24, 13},
    {{43, 10, 30}, 151, 24, 13}, {{140, 0, 20}, 153, 24, 13}, {{255, 0, 5}, 157, 24, 13}, {{-20, -15, 10}, 170, 25, 14}, {{85, -30, 15}, 168, 25, 14},
    {{255, -25, 20}, 170, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHPH[] = {{{15, 10, -40}, 153, 31, 10}, {{113, -20, -30}, 174, 31, 10}, {{195, 10, -45}, 190, 31, 10},
    {{295, 10, -40}, 184, 31, 10}, {{30, 0, -30}, 190, 32, 11}, {{15, 10, 40}, 153, 24, 13}, {{113, -20, 30}, 174, 24, 13}, {{195, 10, 45}, 190, 24, 13},
    {{295, 10, 40}, 184, 24, 13}, {{30, 0, 30}, 190, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresRFC[] = {{{30, 10, -35}, 196, 31, 10}, {{195, -5, -25}, 175, 31, 10}, {{310, 25, -25}, 172, 31, 10},
    {{30, 10, 35}, 196, 24, 13}, {{195, -5, 25}, 175, 24, 13}, {{310, 25, 25}, 172, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresRFD[] = {{{80, 0, 45}, 139, 20, 9}, {{80, 0, -45}, 139, 20, 9}, {{-10, 5, -30}, 176, 31, 10},
    {{125, -5, -45}, 201, 31, 10}, {{265, -10, -30}, 169, 31, 10}, {{-10, 5, 30}, 176, 24, 13}, {{125, -5, 45}, 201, 24, 13}, {{265, -10, 30}, 169, 24, 13},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSHY[] = {{{5, 5, -40}, 155, 31, 10}, {{100, 10, -45}, 165, 31, 10}, {{200, 15, -35}, 191, 31, 10},
    {{315, 0, -35}, 215, 31, 10}, {{65, 10, -20}, 237, 32, 11}, {{175, 0, -15}, 212, 32, 11}, {{300, 0, -10}, 235, 32, 11}, {{430, 10, 0}, 218, 32, 11},
    {{5, 5, 40}, 155, 24, 13}, {{100, 10, 45}, 165, 24, 13}, {{200, 15, 35}, 191, 24, 13}, {{315, 0, 35}, 215, 24, 13}, {{65, 10, 20}, 237, 25, 14},
    {{175, 0, 15}, 212, 25, 14}, {{300, 0, 10}, 235, 25, 14}, {{430, 10, 0}, 218, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKAS[] = {{{45, -5, -30}, 167, 31, 10}, {{160, -20, -40}, 173, 31, 10}, {{305, -25, -35}, 178, 31, 10},
    {{60, -30, -30}, 198, 32, 11}, {{155, -20, -30}, 180, 32, 11}, {{300, -5, -50}, 214, 32, 11}, {{45, -5, 30}, 167, 24, 13}, {{160, -20, 40}, 173, 24, 13},
    {{305, -25, 35}, 178, 24, 13}, {{60, -30, 30}, 198, 25, 14}, {{155, -20, 30}, 180, 25, 14}, {{300, -5, 50}, 214, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSFF[] = {{{50, 10, 120}, 152, 20, 9}, {{50, 10, -120}, 152, 20, 9}, {{-55, 15, 35}, 158, 31, 10},
    {{5, -10, 0}, 169, 31, 10}, {{155, -30, 10}, 193, 31, 10}, {{-55, 15, -35}, 158, 24, 13}, {{5, -10, 0}, 169, 24, 13}, {{155, -30, -10}, 193, 24, 13},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresFRM[] = {{{65, 15, -25}, 138, 20, 9}, {{65, 15, 25}, 138, 20, 9}, {{5, -15, -35}, 159, 31, 10},
    {{145, 0, -40}, 174, 31, 10}, {{315, -15, -35}, 185, 31, 10}, {{70, -15, -15}, 179, 32, 11}, {{210, -15, -20}, 183, 32, 11}, {{390, -20, 0}, 191, 32, 11},
    {{5, -15, 35}, 159, 24, 13}, {{145, 0, 40}, 174, 24, 13}, {{315, -15, 35}, 185, 24, 13}, {{70, -15, 15}, 179, 25, 14}, {{210, -15, 20}, 183, 25, 14},
    {{390, -20, 0}, 191, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresJMB[] = {{{135, -10, 45}, 152, 20, 9}, {{135, -10, -45}, 152, 20, 9}, {{55, -10, -25}, 147, 31, 10},
    {{135, -60, -20}, 125, 31, 10}, {{55, -10, 25}, 147, 24, 13}, {{135, -60, 20}, 125, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSND[] = {{{35, 15, -20}, 175, 31, 10}, {{175, 0, -25}, 184, 31, 10}, {{300, 0, -35}, 180, 31, 10},
    {{35, 15, 20}, 175, 24, 13}, {{175, 0, 25}, 184, 24, 13}, {{300, 0, 35}, 180, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKHI[] = {{{120, 0, -75}, 189, 20, 9}, {{120, 0, 75}, 189, 20, 9}, {{-15, -25, 0}, 191, 31, 10},
    {{75, 5, -20}, 222, 31, 10}, {{255, 0, -70}, 226, 31, 10}, {{-15, -25, 0}, 191, 24, 13}, {{75, 5, 20}, 222, 24, 13}, {{255, 0, 70}, 226, 24, 13},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresFUU[] = {{{20, 0, 0}, 182, 31, 10}, {{100, -10, -20}, 186, 31, 10}, {{250, 0, -10}, 187, 31, 10},
    {{20, 0, 0}, 182, 24, 13}, {{100, -10, 20}, 186, 24, 13}, {{250, 0, 10}, 187, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresACS[] = {{{85, -10, -45}, 186, 20, 9}, {{85, -10, 45}, 186, 20, 9}, {{15, -20, -35}, 193, 31, 10},
    {{115, -5, -35}, 186, 31, 10}, {{235, -5, -20}, 187, 31, 10}, {{0, -20, 0}, 181, 32, 11}, {{15, -20, 35}, 193, 24, 13}, {{115, -5, 35}, 186, 24, 13},
    {{235, -5, 20}, 187, 24, 13}, {{0, -20, 0}, 181, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSEU[] = {{{145, 0, -75}, 192, 20, 9}, {{145, 0, 75}, 192, 20, 9}, {{100, 25, 5}, 185, 31, 10},
    {{200, 25, 0}, 182, 31, 10}, {{300, 30, 0}, 172, 31, 10}, {{35, 0, -5}, 177, 32, 11}, {{100, 25, -5}, 185, 24, 13}, {{200, 25, 0}, 182, 24, 13},
    {{300, 30, 0}, 172, 24, 13}, {{35, 0, 5}, 177, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresOGM[] = {{{105, 5, 50}, 184, 20, 9}, {{105, -5, -50}, 194, 20, 9}, {{5, -10, -10}, 177, 31, 10},
    {{65, -25, 10}, 152, 31, 10}, {{165, 0, -25}, 165, 31, 10}, {{240, 0, -35}, 172, 31, 10}, {{-15, 0, -30}, 160, 32, 11}, {{5, -10, 10}, 177, 24, 13},
    {{65, -25, -10}, 152, 24, 13}, {{165, 0, 25}, 165, 24, 13}, {{240, 0, 35}, 172, 24, 13}, {{-15, 0, 30}, 160, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresNZM[] = {{{-20, 20, -25}, 129, 31, 10}, {{55, 15, -25}, 136, 31, 10}, {{155, 15, -15}, 119, 31, 10},
    {{275, -5, 0}, 107, 31, 10}, {{45, -15, 0}, 115, 32, 11}, {{-20, 20, 25}, 129, 24, 13}, {{55, 15, 25}, 136, 24, 13}, {{155, 15, 15}, 119, 24, 13},
    {{275, -5, 0}, 107, 24, 13}, {{45, -15, 0}, 115, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresMRU[] = {{{95, -10, -70}, 246, 31, 10}, {{260, 0, -40}, 238, 31, 10}, {{0, 0, -25}, 229, 32, 11},
    {{240, 0, -55}, 224, 32, 11}, {{95, -10, 70}, 246, 24, 13}, {{260, 0, 40}, 238, 24, 13}, {{0, 0, 25}, 229, 25, 14}, {{240, 0, 55}, 224, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSSI[] = {{{195, 20, -75}, 164, 20, 9}, {{195, 20, 75}, 164, 20, 9}, {{120, 15, -45}, 191, 31, 10},
    {{255, 15, -25}, 185, 31, 10}, {{0, 5, -25}, 168, 32, 11}, {{120, 15, 45}, 191, 24, 13}, {{255, 15, 25}, 185, 24, 13}, {{0, 5, 25}, 168, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSAK[] = {{{-30, -20, -30}, 150, 31, 10}, {{100, -10, -20}, 150, 31, 10}, {{200, 0, -10}, 150, 31, 10},
    {{300, 0, -20}, 150, 31, 10}, {{0, 0, 0}, 150, 32, 11}, {{150, 0, 0}, 150, 32, 11}, {{-30, -20, 30}, 150, 24, 13}, {{100, -10, 20}, 150, 24, 13},
    {{200, 0, 10}, 150, 24, 13}, {{300, 0, 20}, 150, 24, 13}, {{0, 0, 0}, 150, 25, 14}, {{150, 0, 0}, 150, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresYKW[] = {{{-5, 0, -30}, 193, 20, 9}, {{-5, 0, 30}, 193, 20, 9}, {{130, 5, -30}, 216, 20, 9},
    {{130, 5, 30}, 216, 20, 9}, {{100, -5, -5}, 200, 31, 10}, {{300, 0, -10}, 198, 31, 10}, {{75, -30, 0}, 202, 32, 11}, {{100, -5, 5}, 200, 24, 13},
    {{300, 0, 10}, 198, 24, 13}, {{75, -30, 0}, 202, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKUU[] = {{{195, 25, -60}, 226, 20, 9}, {{195, 25, 55}, 226, 20, 9}, {{130, -5, -30}, 208, 31, 10},
    {{330, 0, -25}, 209, 31, 10}, {{170, -15, -20}, 217, 32, 11}, {{130, -5, 30}, 208, 24, 13}, {{330, 0, 25}, 209, 24, 13}, {{170, -15, 20}, 217, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHPB[] = {{{15, 0, -30}, 166, 31, 10}, {{100, 15, -35}, 160, 31, 10}, {{200, 15, -25}, 172, 31, 10},
    {{300, 0, -30}, 177, 31, 10}, {{0, 0, -25}, 167, 32, 11}, {{150, 0, 0}, 150, 32, 11}, {{300, 0, 0}, 150, 32, 11}, {{430, 10, 0}, 152, 32, 11},
    {{15, 0, 30}, 166, 24, 13}, {{100, 15, 35}, 160, 24, 13}, {{200, 15, 25}, 172, 24, 13}, {{300, 0, 30}, 177, 24, 13}, {{0, 0, 25}, 167, 25, 14},
    {{150, 0, 0}, 150, 25, 14}, {{300, 0, 0}, 150, 25, 14}, {{430, 10, 0}, 152, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresNAT[] = {{{170, 15, 55}, 138, 2, 1}, {{170, 15, -55}, 138, 2, 1}, {{0, 0, 65}, 138, 47, 2},
    {{25, 5, -55}, 142, 15, 3}, {{130, 15, -15}, 133, 15, 3}, {{25, 5, 55}, 142, 9, 6}, {{130, 15, 15}, 133, 9, 6}, {{45, -10, -50}, 179, 31, 10},
    {{200, 20, -60}, 165, 31, 10}, {{330, 5, -45}, 185, 31, 10}, {{125, 0, -60}, 229, 32, 11}, {{225, 10, -50}, 232, 32, 11}, {{390, -5, -35}, 234, 32, 11},
    {{45, -10, 50}, 179, 24, 13}, {{200, 20, 60}, 165, 24, 13}, {{330, 5, 45}, 185, 24, 13}, {{125, 0, 60}, 229, 25, 14}, {{225, 10, 50}, 232, 25, 14},
    {{390, -5, 35}, 234, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresMAL[] = {{{195, 0, -85}, 255, 20, 9}, {{195, 0, 85}, 255, 20, 9}, {{165, -5, -20}, 267, 31, 10},
    {{305, -35, -65}, 245, 31, 10}, {{70, 5, -65}, 240, 32, 11}, {{165, -5, 20}, 267, 24, 13}, {{305, -35, 65}, 245, 24, 13}, {{70, 5, 65}, 240, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresYWT[] = {{{160, 20, -40}, 214, 20, 9}, {{160, 20, 40}, 214, 20, 9}, {{120, 10, -50}, 216, 31, 10},
    {{235, 15, -55}, 208, 31, 10}, {{350, 0, -35}, 206, 31, 10}, {{115, 0, -25}, 213, 32, 11}, {{120, 10, 50}, 216, 24, 13}, {{235, 15, 55}, 208, 24, 13},
    {{350, 0, 35}, 206, 24, 13}, {{115, 0, 25}, 213, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresBUR[] = {{{15, -5, -30}, 179, 31, 10}, {{150, -5, -20}, 186, 31, 10}, {{315, -15, -10}, 175, 31, 10},
    {{0, -25, 0}, 180, 32, 11}, {{150, 0, 0}, 188, 32, 11}, {{15, -5, 30}, 179, 24, 13}, {{150, -5, 20}, 186, 24, 13}, {{315, -15, 10}, 175, 24, 13},
    {{0, -25, 0}, 180, 25, 14}, {{150, 0, 0}, 188, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresJEA[] = {{{5, 35, 0}, 159, 31, 10}, {{150, 20, -25}, 185, 31, 10}, {{270, 35, -10}, 186, 31, 10},
    {{0, -10, -15}, 190, 32, 11}, {{150, 0, -10}, 200, 32, 11}, {{5, 35, 0}, 159, 24, 13}, {{150, 20, 25}, 185, 24, 13}, {{270, 35, 10}, 186, 24, 13},
    {{0, -10, 15}, 190, 25, 14}, {{150, 0, 10}, 200, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresFRB[] = {{{85, 40, -55}, 147, 31, 10}, {{215, 0, -45}, 166, 31, 10}, {{335, -35, -85}, 206, 31, 10},
    {{85, 20, -55}, 195, 32, 11}, {{230, -20, -35}, 133, 32, 11}, {{85, 40, 55}, 147, 24, 13}, {{215, 0, 45}, 166, 24, 13}, {{335, -35, 70}, 197, 24, 13},
    {{85, 20, 55}, 195, 25, 14}, {{230, -20, 35}, 133, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresFUW[] = {{{-30, -25, -60}, 183, 31, 10}, {{130, -5, 5}, 155, 31, 10}, {{280, -20, -25}, 176, 31, 10},
    {{85, -30, -25}, 182, 32, 11}, {{280, -40, -25}, 201, 32, 11}, {{-30, -25, 60}, 183, 24, 13}, {{130, -5, -5}, 155, 24, 13}, {{280, -20, 25}, 176, 24, 13},
    {{85, -30, 25}, 182, 25, 14}, {{280, -40, 25}, 201, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHSB[] = {{{35, 5, -40}, 191, 31, 10}, {{150, 5, -35}, 188, 31, 10}, {{275, 10, -25}, 194, 31, 10},
    {{25, 5, -20}, 207, 32, 11}, {{200, 0, -15}, 216, 32, 11}, {{395, 0, -15}, 216, 32, 11}, {{35, 5, 40}, 191, 24, 13}, {{150, 5, 35}, 188, 24, 13},
    {{275, 10, 25}, 194, 24, 13}, {{25, 5, 20}, 207, 25, 14}, {{200, 0, 15}, 216, 25, 14}, {{395, 0, 15}, 216, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresGKA[] = {{{-30, -20, -30}, 150, 31, 10}, {{100, -10, -20}, 150, 31, 10}, {{200, 0, -10}, 150, 31, 10},
    {{300, 0, -20}, 150, 31, 10}, {{0, 0, 0}, 150, 32, 11}, {{150, 0, 0}, 150, 32, 11}, {{300, 0, 0}, 150, 32, 11}, {{430, 10, 0}, 152, 32, 11},
    {{-30, -20, 30}, 150, 24, 13}, {{100, -10, 20}, 150, 24, 13}, {{200, 0, 10}, 150, 24, 13}, {{300, 0, 20}, 150, 24, 13}, {{0, 0, 0}, 150, 25, 14},
    {{150, 0, 0}, 150, 25, 14}, {{300, 0, 0}, 150, 25, 14}, {{430, 10, 0}, 152, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresGRL[] = {{{125, -5, 75}, 158, 20, 9}, {{125, -5, -75}, 158, 20, 9}, {{-20, -20, -30}, 165, 31, 10},
    {{25, -35, -20}, 165, 31, 10}, {{75, -30, -20}, 165, 31, 10}, {{180, 0, -30}, 157, 31, 10}, {{-20, -20, 30}, 165, 24, 13}, {{25, -35, 20}, 165, 24, 13},
    {{75, -30, 20}, 165, 24, 13}, {{180, 0, 30}, 157, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresJMA[] = {{{155, 5, 40}, 173, 20, 9}, {{155, 5, -40}, 173, 20, 9}, {{70, 15, -60}, 185, 31, 10},
    {{165, 20, -75}, 200, 31, 10}, {{70, 15, 60}, 185, 24, 13}, {{165, 20, 75}, 200, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresMIB[] = {{{40, 15, -45}, 145, 31, 10}, {{145, -15, -55}, 171, 31, 10}, {{250, -10, -40}, 170, 31, 10},
    {{0, -20, -15}, 173, 32, 11}, {{125, -25, -25}, 201, 32, 11}, {{300, -20, 15}, 180, 32, 11}, {{430, 10, 0}, 186, 32, 11}, {{40, 15, 45}, 145, 24, 13},
    {{145, -15, 55}, 171, 24, 13}, {{250, -10, 40}, 170, 24, 13}, {{0, -20, 15}, 173, 25, 14}, {{125, -25, 25}, 201, 25, 14}, {{300, -20, -15}, 180, 25, 14},
    {{430, 10, 0}, 186, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresNAN[] = {{{70, 5, -35}, 200, 31, 10}, {{175, -5, -45}, 202, 31, 10}, {{280, -15, -25}, 211, 31, 10},
    {{335, -15, -25}, 212, 31, 10}, {{60, -25, -20}, 233, 32, 11}, {{190, -10, -30}, 232, 32, 11}, {{350, 0, -20}, 235, 32, 11}, {{500, 10, 0}, 224, 32, 11},
    {{70, 5, 35}, 200, 24, 13}, {{175, -5, 45}, 202, 24, 13}, {{280, -15, 25}, 211, 24, 13}, {{335, -15, 25}, 212, 24, 13}, {{60, -25, 20}, 233, 25, 14},
    {{190, -10, 30}, 232, 25, 14}, {{350, 0, 20}, 235, 25, 14}, {{500, 10, 0}, 224, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresX61[] = {{{110, 10, -40}, 139, 20, 9}, {{110, 10, 40}, 139, 20, 9}, {{50, 15, -25}, 159, 31, 10},
    {{140, 10, 5}, 154, 31, 10}, {{30, 45, 30}, 141, 32, 11}, {{50, 15, 25}, 159, 24, 13}, {{140, 10, -5}, 154, 24, 13}, {{30, 45, -30}, 141, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHPC[] = {{{40, 5, -40}, 151, 31, 10}, {{78, 5, -60}, 163, 31, 10}, {{200, -15, -50}, 164, 31, 10},
    {{5, -30, -40}, 163, 32, 11}, {{40, 5, 40}, 151, 24, 13}, {{78, 5, 60}, 163, 24, 13}, {{200, -15, 50}, 164, 24, 13}, {{5, -30, 40}, 163, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresONL[] = {{{-60, 15, -85}, 185, 31, 10}, {{0, 0, -70}, 190, 31, 10}, {{108, -15, -55}, 192, 31, 10},
    {{225, -25, -25}, 199, 31, 10}, {{-60, 15, 85}, 185, 24, 13}, {{0, 0, 70}, 190, 24, 13}, {{108, -15, 55}, 192, 24, 13}, {{225, -25, 25}, 199, 24, 13},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresBWW[] = {{{-20, -5, -35}, 206, 31, 10}, {{125, 0, -20}, 199, 31, 10}, {{300, -15, -20}, 204, 31, 10},
    {{30, -25, -15}, 209, 32, 11}, {{150, 0, -10}, 195, 32, 11}, {{365, 30, 0}, 199, 32, 11}, {{-20, -5, 35}, 206, 24, 13}, {{125, 0, 20}, 199, 24, 13},
    {{300, -15, 20}, 204, 24, 13}, {{30, -25, 15}, 209, 25, 14}, {{150, 0, 10}, 195, 25, 14}, {{365, 30, 0}, 199, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresTKI[] = {{{20, -25, -25}, 187, 31, 10}, {{170, -25, -10}, 175, 31, 10}, {{300, -15, 5}, 187, 31, 10},
    {{105, -20, 0}, 198, 32, 11}, {{280, -15, 0}, 220, 32, 11}, {{405, -5, 0}, 221, 32, 11}, {{20, -25, 25}, 187, 24, 13}, {{170, -25, 10}, 175, 24, 13},
    {{300, -15, -5}, 187, 24, 13}, {{105, -20, 0}, 198, 25, 14}, {{280, -15, 0}, 220, 25, 14}, {{405, -5, 0}, 221, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKYK[] = {{{155, 20, -15}, 154, 20, 9}, {{155, 20, 15}, 154, 20, 9}, {{80, 10, -30}, 138, 31, 10},
    {{165, 10, -10}, 133, 31, 10}, {{40, -15, 5}, 130, 32, 11}, {{165, -20, -10}, 136, 32, 11}, {{270, -20, -10}, 150, 32, 11}, {{80, 10, 30}, 138, 24, 13},
    {{165, 10, 10}, 133, 24, 13}, {{40, -15, -5}, 130, 25, 14}, {{165, -20, 10}, 136, 25, 14}, {{270, -20, 10}, 150, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKYS[] = {{{175, -20, -35}, 159, 20, 9}, {{175, -20, 35}, 159, 20, 9}, {{170, 30, -50}, 161, 31, 10},
    {{275, -15, -50}, 176, 31, 10}, {{55, -5, -35}, 164, 32, 11}, {{170, 30, 50}, 161, 24, 13}, {{275, -15, 50}, 176, 24, 13}, {{55, -5, 35}, 164, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresJEN[] = {{{25, 10, -80}, 167, 31, 10}, {{175, 15, -55}, 183, 31, 10}, {{280, 5, -60}, 198, 31, 10},
    {{25, 0, -40}, 205, 32, 11}, {{170, 0, -25}, 216, 32, 11}, {{430, 0, -30}, 206, 32, 11}, {{25, 10, 80}, 167, 24, 13}, {{175, 15, 55}, 183, 24, 13},
    {{280, 5, 60}, 198, 24, 13}, {{25, 0, 40}, 205, 25, 14}, {{170, 0, 25}, 216, 25, 14}, {{430, 0, 30}, 206, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresYNF[] = {{{180, 15, -75}, 200, 20, 9}, {{180, 15, 75}, 200, 20, 9}, {{150, 10, -5}, 193, 31, 10},
    {{295, 0, 5}, 202, 31, 10}, {{150, 10, 5}, 193, 24, 13}, {{295, 0, -5}, 202, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKIS[] = {{{145, 20, 45}, 178, 20, 9}, {{145, 20, -45}, 178, 20, 9}, {{75, 10, -10}, 164, 31, 10},
    {{190, 5, -20}, 166, 31, 10}, {{360, -25, 10}, 165, 31, 10}, {{75, 10, 10}, 164, 24, 13}, {{190, 5, 20}, 166, 24, 13}, {{360, -25, -10}, 165, 24, 13},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresRKB[] = {{{140, 20, 55}, 168, 20, 9}, {{140, 20, -55}, 168, 20, 9}, {{75, 10, 10}, 159, 31, 10},
    {{225, 5, -45}, 167, 31, 10}, {{315, 10, -10}, 179, 31, 10}, {{75, 10, -10}, 159, 24, 13}, {{225, 5, 45}, 167, 24, 13}, {{315, 10, 10}, 179, 24, 13},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHOS[] = {{{135, -10, -35}, 146, 31, 10}, {{255, -45, -20}, 155, 31, 10}, {{0, -65, -25}, 165, 32, 11},
    {{145, -35, -30}, 180, 32, 11}, {{300, 0, -15}, 184, 32, 11}, {{135, -10, 35}, 146, 24, 13}, {{255, -45, 20}, 155, 24, 13}, {{0, -65, 25}, 165, 25, 14},
    {{145, -35, 30}, 180, 25, 14}, {{300, 0, 15}, 184, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSNT[] = {{{185, 50, 50}, 232, 20, 9}, {{185, 50, -50}, 232, 20, 9}, {{180, 0, -20}, 247, 31, 10},
    {{320, 15, 25}, 234, 31, 10}, {{0, 0, 0}, 234, 32, 11}, {{180, 0, 20}, 247, 24, 13}, {{320, 15, -25}, 234, 24, 13}, {{0, 0, 0}, 234, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresSCA[] = {{{-60, 25, -20}, 164, 31, 10}, {{45, 5, -30}, 172, 31, 10}, {{180, 0, 0}, 195, 31, 10},
    {{-60, 25, 20}, 164, 24, 13}, {{45, 5, 30}, 172, 24, 13}, {{180, 0, 0}, 195, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHHN[] = {{{60, -20, -40}, 179, 31, 10}, {{195, 0, -15}, 144, 31, 10}, {{340, 0, -20}, 155, 31, 10},
    {{110, -5, -20}, 155, 32, 11}, {{240, -5, -20}, 163, 32, 11}, {{335, 0, -25}, 163, 32, 11}, {{-20, -85, -15}, 146, 34, 12}, {{60, -20, 40}, 179, 24, 13},
    {{195, 0, 15}, 144, 24, 13}, {{340, 0, 20}, 155, 24, 13}, {{110, -5, 20}, 155, 25, 14}, {{240, -5, 20}, 163, 25, 14}, {{335, 0, 25}, 163, 25, 14},
    {{-15, -85, -15}, 146, 27, 15}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHHY[] = {{{60, -20, -40}, 179, 31, 10}, {{195, 0, -15}, 144, 31, 10}, {{340, 0, -20}, 155, 31, 10},
    {{110, -5, -20}, 155, 32, 11}, {{240, -5, -20}, 163, 32, 11}, {{350, 0, -10}, 168, 32, 11}, {{-10, -25, -15}, 153, 34, 12}, {{60, -20, 40}, 179, 24, 13},
    {{195, 0, 15}, 144, 24, 13}, {{340, 0, 20}, 155, 24, 13}, {{110, -5, 20}, 155, 25, 14}, {{240, -5, 20}, 163, 25, 14}, {{350, 0, 10}, 168, 25, 14},
    {{-15, -85, -15}, 146, 27, 15}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresMYT[] = {{{230, 20, 60}, 245, 20, 9}, {{215, 20, -60}, 245, 20, 9}, {{180, -5, -25}, 237, 31, 10},
    {{340, -20, -10}, 220, 31, 10}, {{95, -35, -5}, 210, 32, 11}, {{180, -5, 25}, 237, 24, 13}, {{340, -20, 10}, 220, 24, 13}, {{95, -35, 5}, 210, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresNKK[] = {{{50, 10, 110}, 179, 20, 9}, {{50, 10, -110}, 179, 20, 9}, {{-20, 15, -5}, 205, 31, 10},
    {{135, -10, -15}, 224, 31, 10}, {{320, -30, -10}, 189, 31, 10}, {{-20, 15, 5}, 205, 24, 13}, {{135, -10, 15}, 224, 24, 13}, {{320, -30, 10}, 189, 24, 13},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresCMA[] = {{{155, 20, 75}, 161, 20, 9}, {{155, 20, -75}, 161, 20, 9}, {{95, 10, -10}, 168, 31, 10},
    {{255, 20, 0}, 176, 31, 10}, {{95, 10, 10}, 168, 24, 13}, {{255, 20, 0}, 176, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKWD[] = {{{155, 5, 65}, 223, 20, 9}, {{155, 5, -65}, 223, 20, 9}, {{110, -5, -20}, 222, 31, 10},
    {{255, -20, 15}, 219, 31, 10}, {{110, -5, 20}, 222, 24, 13}, {{255, -20, -15}, 219, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresMME[] = {{{-10, 0, -55}, 162, 31, 10}, {{150, -15, -30}, 147, 31, 10}, {{280, -20, -20}, 143, 31, 10},
    {{35, -10, -20}, 143, 32, 11}, {{205, 0, -25}, 138, 32, 11}, {{-10, 0, 55}, 162, 24, 13}, {{150, -15, 30}, 147, 24, 13}, {{280, -20, 20}, 143, 24, 13},
    {{35, -10, 20}, 143, 25, 14}, {{205, 0, 25}, 138, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresTPR[] = {{{235, -35, 35}, 231, 20, 9}, {{235, -35, -35}, 231, 20, 9}, {{175, -5, -10}, 192, 31, 10},
    {{345, -20, 0}, 202, 31, 10}, {{175, -5, 10}, 192, 24, 13}, {{345, -20, 0}, 202, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresHPX[] = {{{68, 5, -25}, 169, 31, 10}, {{180, -5, -15}, 168, 31, 10}, {{-15, -10, -10}, 146, 32, 11},
    {{68, 5, 25}, 169, 24, 13}, {{180, -5, 15}, 168, 24, 13}, {{-15, -10, 10}, 146, 25, 14}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresTOK[] = {{{170, 10, 70}, 212, 20, 9}, {{170, 10, -70}, 212, 20, 9}, {{105, 10, -40}, 209, 31, 10},
    {{255, 15, 10}, 197, 31, 10}, {{0, -55, -35}, 246, 32, 11}, {{105, 10, 40}, 209, 24, 13}, {{255, 15, -10}, 197, 24, 13}, {{0, -55, 35}, 246, 25, 14},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKVD[] = {{{-30, 5, -30}, 182, 31, 10}, {{100, 10, -35}, 186, 31, 10}, {{225, 0, -35}, 197, 31, 10},
    {{300, 0, -35}, 196, 31, 10}, {{-30, 5, 30}, 182, 24, 13}, {{100, 10, 35}, 186, 24, 13}, {{225, 0, 35}, 197, 24, 13}, {{300, 0, 35}, 196, 24, 13},
    {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresKMB[] = {{{60, -45, 75}, 133, 2, 1}, {{60, -45, -75}, 133, 2, 1}, {{35, 10, 65}, 168, 20, 9},
    {{35, 10, -65}, 168, 20, 9}, {{25, 5, -25}, 192, 31, 10}, {{25, 5, 25}, 192, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
static const ClothSphereSource kClothSpheresBAT[] = {{{125, 0, 55}, 158, 20, 9}, {{125, 0, -55}, 158, 20, 9}, {{20, 5, -40}, 179, 31, 10},
    {{195, -10, -30}, 182, 31, 10}, {{20, 5, 40}, 179, 24, 13}, {{195, -10, 30}, 182, 24, 13}, {{0, 0, 0}, 0, 48, 255}};
#define kClothSpheresYPA (kClothSpheresX77 + 16)

const ClothNamePreset kClothNamePresets[] = {{SHEN_NAME4('Y', 'K', 'B', ' '), kClothSpheresYKB, 2, 3, 2, 0, 0, 1, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'K', 'C', ' '), kClothSpheresYKB, 2, 3, 2, 0, 0, 1, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'K', 'E', ' '), kClothSpheresYKB, 2, 3, 2, 0, 0, 1, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'K', 'V', ' '), kClothSpheresYKB, 2, 3, 2, 0, 0, 1, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'K', 'G', ' '), kClothSpheresYKB, 2, 3, 2, 0, 0, 1, {0x00, 0x00}},
    {SHEN_NAME4('B', 'Y', 'R', ' '), kClothSpheresBYR, 2, 3, 2, 0, 0, 1, {0x00, 0x00}},
    {SHEN_NAME4('R', 'K', 'N', ' '), kClothSpheresRKN, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'O', 'T', ' '), kClothSpheresKOT, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('A', 'S', 'O', ' '), kClothSpheresASO, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('F', 'U', 'U', ' '), kClothSpheresFUU, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('C', 'H', 'A', ' '), kClothSpheresCHA, 5, -3, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'I', 'N', ' '), kClothSpheresSIN, 0, 6, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'O', 'B', ' '), kClothSpheresHOB, 0, 2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'O', 'K', ' '), kClothSpheresKOK, 0, -2, 3, 1, 3, 0, {0x00, 0x00}},
    {SHEN_NAME4('T', 'A', 'T', ' '), kClothSpheresTAT, 4, -1, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'I', 'R', ' '), kClothSpheresHIR, 0, 2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('A', 'S', 'D', ' '), kClothSpheresASD, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('C', 'H', 'U', ' '), kClothSpheresCHU, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('T', 'U', 'B', ' '), kClothSpheresTUB, 0, -2, 3, 1, 3, 0, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'E', 'G', ' '), kClothSpheresYEG, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'Y', 'F', ' '), kClothSpheresKYF, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'I', 'A', ' '), kClothSpheresSIA, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'G', 'C', ' '), kClothSpheresHGC, 2, -1, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'Y', 'U', ' '), kClothSpheresSYU, 0, -2, 3, 1, 3, 0, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'M', 'O', ' '), kClothSpheresYMO, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('B', 'O', 'B', ' '), kClothSpheresBOB, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'J', 'M', ' '), kClothSpheresKJM, 0, -2, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'Y', 'I', ' '), kClothSpheresYYI, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'I', 'M', ' '), kClothSpheresKIM, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('O', 'Y', 'C', ' '), kClothSpheresOYC, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'N', 'D', ' '), kClothSpheresHND, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'H', 'A', ' '), kClothSpheresSHA, 0, -2, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'I', 'B', ' '), kClothSpheresSIB, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('R', 'F', 'A', ' '), kClothSpheresRFA, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('R', 'F', 'C', ' '), kClothSpheresRFC, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('X', '7', '7', ' '), kClothSpheresX77, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'P', 'A', ' '), kClothSpheresYPA, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('T', 'O', 'F', ' '), kClothSpheresTOF, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'A', 'A', ' '), kClothSpheresYAA, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('J', 'M', 'E', ' '), kClothSpheresJME, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('J', 'M', 'D', ' '), kClothSpheresJMD, 0, 4, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'A', 'B', ' '), kClothSpheresYAB, 2, -1, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('Z', 'Z', 'E', ' '), kClothSpheresZZE, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'S', 'A', ' '), kClothSpheresHSA, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'R', 'N', ' '), kClothSpheresHRN, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('O', 'B', 'A', ' '), kClothSpheresOBA, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('O', 'Y', 'B', ' '), kClothSpheresOYB, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('F', 'R', 'G', ' '), kClothSpheresFRG, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'H', 'E', ' '), kClothSpheresSHE, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('P', 'A', 'L', ' '), kClothSpheresPAL, 2, -2, 3, 0, 0, 1, {0x00, 0x00}},
    {SHEN_NAME4('O', 'Y', 'A', ' '), kClothSpheresOYA, 0, -1, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('F', 'R', 'A', ' '), kClothSpheresFRA, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'P', 'E', ' '), kClothSpheresHPE, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'M', 'N', ' '), kClothSpheresKMN, 1, 0, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('J', 'M', 'C', ' '), kClothSpheresJMC, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'P', 'G', ' '), kClothSpheresHPG, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('B', 'A', 'U', ' '), kClothSpheresBAU, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('B', 'G', 'A', ' '), kClothSpheresBGA, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('J', 'M', 'G', ' '), kClothSpheresJMG, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('I', 'N', 'E', ' '), kClothSpheresINE, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'P', 'F', ' '), kClothSpheresHPF, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('U', 'B', 'A', ' '), kClothSpheresUBA, 6, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'H', 'X', ' '), kClothSpheresSHX, 0, -2, 3, 1, 4, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'P', 'D', ' '), kClothSpheresHPD, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'P', 'I', ' '), kClothSpheresHPI, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'P', 'J', ' '), kClothSpheresHPJ, 2, -1, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'P', 'H', ' '), kClothSpheresHPH, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('R', 'F', 'D', ' '), kClothSpheresRFD, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'H', 'Y', ' '), kClothSpheresSHY, 0, -2, 3, 1, 4, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'A', 'S', ' '), kClothSpheresKAS, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'F', 'F', ' '), kClothSpheresSFF, 2, -2, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('F', 'R', 'M', ' '), kClothSpheresFRM, 0, -2, 3, 1, 4, 0, {0x00, 0x00}},
    {SHEN_NAME4('J', 'M', 'B', ' '), kClothSpheresJMB, 2, -1, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'I', 'X', ' '), kClothSpheresSIN, 0, 6, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'N', 'D', ' '), kClothSpheresSND, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'H', 'I', ' '), kClothSpheresKHI, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'I', 'H', ' '), kClothSpheresSIN, 0, 6, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'G', 'R', ' '), kClothSpheresSIN, 0, 6, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('A', 'C', 'S', ' '), kClothSpheresACS, 2, -1, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'E', 'U', ' '), kClothSpheresSEU, 1, 0, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('O', 'G', 'M', ' '), kClothSpheresOGM, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('N', 'Z', 'M', ' '), kClothSpheresNZM, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('M', 'R', 'U', ' '), kClothSpheresMRU, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'S', 'I', ' '), kClothSpheresSSI, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'A', 'K', ' '), kClothSpheresSAK, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'F', 'S', ' '), kClothSpheresSFF, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'K', 'W', ' '), kClothSpheresYKW, 6, -5, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'U', 'U', ' '), kClothSpheresKUU, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'P', 'B', ' '), kClothSpheresHPB, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('N', 'A', 'T', ' '), kClothSpheresNAT, 7, -1, 3, 1, 4, 0, {0x00, 0x00}},
    {SHEN_NAME4('M', 'A', 'L', ' '), kClothSpheresMAL, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'W', 'T', ' '), kClothSpheresYWT, 1, 0, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('B', 'U', 'R', ' '), kClothSpheresBUR, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('J', 'E', 'A', ' '), kClothSpheresJEA, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('F', 'R', 'B', ' '), kClothSpheresFRB, 0, -2, 3, 1, 3, 0, {0x00, 0x00}},
    {SHEN_NAME4('F', 'U', 'W', ' '), kClothSpheresFUW, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'S', 'B', ' '), kClothSpheresHSB, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('G', 'K', 'A', ' '), kClothSpheresGKA, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('G', 'R', 'L', ' '), kClothSpheresGRL, 2, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('J', 'M', 'A', ' '), kClothSpheresJMA, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('M', 'I', 'B', ' '), kClothSpheresMIB, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('N', 'A', 'N', ' '), kClothSpheresNAN, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'G', 'Y', ' '), kClothSpheresYKB, 2, -2, 2, 0, 0, 1, {0x00, 0x00}},
    {SHEN_NAME4('X', '6', '1', ' '), kClothSpheresX61, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'P', 'C', ' '), kClothSpheresHPC, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('O', 'N', 'L', ' '), kClothSpheresONL, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('B', 'W', 'W', ' '), kClothSpheresBWW, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('T', 'K', 'I', ' '), kClothSpheresTKI, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'Y', 'K', ' '), kClothSpheresKYK, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'Y', 'S', ' '), kClothSpheresKYS, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('J', 'E', 'N', ' '), kClothSpheresJEN, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'A', 'C', ' '), kClothSpheresYAB, 2, -1, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'A', 'E', ' '), kClothSpheresYAB, 2, -1, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('Y', 'N', 'F', ' '), kClothSpheresYNF, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'I', 'S', ' '), kClothSpheresKIS, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('B', 'K', 'R', ' '), kClothSpheresKIS, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('R', 'K', 'B', ' '), kClothSpheresRKB, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'O', 'S', ' '), kClothSpheresHOS, 0, -2, 3, 1, 3, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'N', 'T', ' '), kClothSpheresSNT, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('S', 'C', 'A', ' '), kClothSpheresSCA, 0, -2, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'H', 'N', ' '), kClothSpheresHHN, 0, -2, 3, 1, 3, 3, {0x00, 0x00}},
    {SHEN_NAME4('H', 'H', 'T', ' '), kClothSpheresHHN, 0, -2, 3, 1, 3, 3, {0x00, 0x00}},
    {SHEN_NAME4('H', 'H', 'Y', ' '), kClothSpheresHHY, 0, -2, 3, 1, 3, 3, {0x00, 0x00}},
    {SHEN_NAME4('H', 'H', 'M', ' '), kClothSpheresHHY, 0, -2, 3, 1, 3, 3, {0x00, 0x00}},
    {SHEN_NAME4('M', 'Y', 'T', ' '), kClothSpheresMYT, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('N', 'K', 'K', ' '), kClothSpheresNKK, 2, -1, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('N', 'K', 'S', ' '), kClothSpheresNKK, 2, -1, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('C', 'M', 'A', ' '), kClothSpheresCMA, 0, -2, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'W', 'D', ' '), kClothSpheresKWD, 0, -2, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('M', 'M', 'E', ' '), kClothSpheresMME, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('T', 'P', 'R', ' '), kClothSpheresTPR, 6, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('J', 'M', 'F', ' '), kClothSpheresJMB, 2, -2, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'P', 'X', ' '), kClothSpheresHPX, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('H', 'P', 'Y', ' '), kClothSpheresHPX, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('T', 'O', 'K', ' '), kClothSpheresTOK, 0, -2, 1, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'V', 'D', ' '), kClothSpheresKVD, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'V', 'K', ' '), kClothSpheresKVD, 0, -2, 3, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('K', 'M', 'B', ' '), kClothSpheresKMB, 2, -1, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('B', 'A', 'T', ' '), kClothSpheresBAT, 2, -2, 2, 0, 0, 0, {0x00, 0x00}},
    {SHEN_NAME4('O', 'Y', 'D', ' '), kClothSpheresOYA, 0, -1, 1, 0, 0, 0, {0x00, 0x00}}, {CLOTH_PRESET_END, kClothSpheresHOB, 0, -2, 1, 0, 0, 0, {0x00, 0x00}}};
#endif
