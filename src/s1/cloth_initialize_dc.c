#include "shenmue_dc.h"
#include "s1/cloth_model_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/cloth_presets_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <string.h>

void CLMD_ReleaseChains(ClothModelWork *work);
void CLMD_AllocateRenderLink(ClothChain *chain, Mt5Object *model, int16_t kind);

void CLMD_Allocate(Character *character, uint8_t mode) {
    ClothModelWork *work;
    Mt5Object *const model = ((Mt5Object *)(character->attachmentControl));
    if (!shenGetNodeByChildIdx(model, -71) &&
        !shenGetNodeByChildIdx(model, -72) &&
        !shenGetNodeByChildIdx(model, -73) &&
        !shenGetNodeByChildIdx(model, -74) &&
        !shenGetNodeByChildIdx(model, -75) &&
        !shenGetNodeByChildIdx(model, -76) &&
        !shenGetNodeByChildIdx(model, -77) &&
        !shenGetNodeByChildIdx(model, -78) &&
        !shenGetNodeByChildIdx(model, -70))
        return;
    work = ((ClothModelWork *)(AllocateHeapMemoryMODL(character, COMPONENT_CLMD, sizeof(ClothModelWork), CLMD_Callback)));
    work->nameFlags = IMGM_GetSelectedModelName(character) & 0xffffffU;
    work->nameFlags |= 0x20000000U;
    work->model = model;
    model->attachment = work;
    if (mode == 3)
        mode = 4;
    if (mode == 4 && (work->nameFlags != SHEN_NAME4('S', 'I', 'N', ' ') || work->nameFlags != SHEN_NAME4('H', 'G', 'R', ' ')))
        mode = 0;
    work->mode = mode;
    CLMD_InitializeChains(work);
    SetHeapMemoryFreeCallback(character, COMPONENT_CLMD, CLMD_Cleanup);
}

void CLMD_Flag(Character *character) {
    ClothModelWork *work;
    Mt5Object *const model = ((Mt5Object *)(character->attachmentControl));
    if (!shenGetNodeByChildIdx(model, -71) &&
        !shenGetNodeByChildIdx(model, -72) &&
        !shenGetNodeByChildIdx(model, -73) &&
        !shenGetNodeByChildIdx(model, -74) &&
        !shenGetNodeByChildIdx(model, -75) &&
        !shenGetNodeByChildIdx(model, -76) &&
        !shenGetNodeByChildIdx(model, -77) &&
        !shenGetNodeByChildIdx(model, -78) &&
        !shenGetNodeByChildIdx(model, -70))
        return;
    work = ((ClothModelWork *)(GetHeapMemoryForMODL(character, COMPONENT_CLMD)));
    if (!work)
        work = ((ClothModelWork *)(AllocateHeapMemoryMODL(character, COMPONENT_CLMD, sizeof(ClothModelWork), CLMD_Callback)));
    work->nameFlags = IMGM_GetSelectedModelName(character) & 0xffffffU;
    work->nameFlags |= 0x20000000U;
    work->model = model;
    model->attachment = work;
    CLMD_ReleaseChains(work);
    CLMD_InitializeChains(work);
    work->flags |= 0x20U;
    work->setupCountdown = 30;
}

void CLMD_Cleanup(Character *character, void *payload) {
    ClothModelWork *const work = ((ClothModelWork *)(payload));
    Mt5Object *model;
    if (work->spheres) {
        HLib_FreeTaskDataDefault(((TaskData *)(work->spheres)));
        work->spheres = nullptr;
    }
    CLMD_ReleaseChains(work);
    model = ((Mt5Object *)(character->attachmentControl));
    if (model)
        model->attachment = nullptr;
}

void CLMD_ReleaseChains(ClothModelWork *work) {
    uint8_t index;
    for (index = 0; index < 4; ++index) {
        ClothChain *const chain = work->meshParts[index];
        if (!chain)
            continue;
        if (chain->current)
            HLib_FreeTaskDataDefault(((TaskData *)(chain->current)));
        if (chain->previous)
            HLib_FreeTaskDataDefault(((TaskData *)(chain->previous)));
        if (chain->renderLink) {
            if (chain->renderLink->current)
                HLib_FreeTaskDataDefault(((TaskData *)(chain->renderLink->current)));
            HLib_FreeTaskDataDefault(((TaskData *)(chain->renderLink)));
        }
        HLib_FreeTaskDataDefault(((TaskData *)(chain)));
    }
}

void Script_SetupClothData(ScenarioContext *context, void *rawParams) {
    Character *character;
    if ((character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)rawParams)[0])))
        CLMD_Setup(character, (uint8_t)((const uint32_t *)rawParams)[1]);
}

void CLMD_Setup(Character *character, uint8_t mode) {
    ClothModelWork *work;
    CharacterAttachmentControl *const control = character->attachmentControl;
    if (!control)
        return;
    work = ((ClothModelWork *)(control->flags));
    if (!work)
        return;
    if (mode == 3)
        mode = 4;
    work->mode = mode;
    CLMD_InitializeCollisionData(work);
}

void Script_clmdSetFlags(ScenarioContext *context, void *params) {
    Character *character;
    if (!(character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)params)[0])))
        return;
    CHAR_SetAttachedControlFlags(character, (uint8_t)((const uint32_t *)params)[1], (int32_t)((const uint32_t *)params)[2]);
}

void CHAR_SetAttachedControlFlags(Character *character, uint8_t flags, int32_t enable) {
    CharacterAttachmentControl *const control = character->attachmentControl;
    uint8_t *state;
    if (!control)
        return;
    state = control->flags;
    if (!state)
        return;
    if (enable)
        *state |= flags;
    else
        *state &= ~flags;
}

void CLMD_InitializeCollisionData(ClothModelWork *work) {
    uint8_t preset;
    switch (work->mode) {
    case 1:
        preset = 32;
        break;
    case 2:
        preset = 33;
        break;
    case 4:
        preset = 110;
        break;
    default:
        switch (work->nameFlags) {
        case SHEN_NAME4('S', 'I', 'H', ' '):
            preset = 2;
            break;
        case SHEN_NAME4('S', 'I', 'N', ' '):
            preset = 2;
            break;
        case SHEN_NAME4('H', 'G', 'R', ' '):
            preset = 2;
            break;
        case SHEN_NAME4('S', 'I', 'X', ' '):
            preset = 2;
            break;
        case SHEN_NAME4('T', 'O', 'G', ' '):
            preset = 3;
            break;
        case SHEN_NAME4('C', 'H', 'A', ' '):
            preset = 6;
            break;
        case SHEN_NAME4('K', 'R', 'Y', ' '):
            preset = 18;
            break;
        case SHEN_NAME4('R', 'K', 'N', ' '):
            preset = 19;
            break;
        case SHEN_NAME4('R', 'V', 'D', ' '):
            preset = 20;
            break;
        case SHEN_NAME4('S', 'Y', 'J', ' '):
            preset = 15;
            break;
        case SHEN_NAME4('C', 'H', 'J', ' '):
            preset = 17;
            break;
        case SHEN_NAME4('S', 'D', 'J', ' '):
            preset = 12;
            break;
        case SHEN_NAME4('S', 'Y', 'G', ' '):
            preset = 7;
            break;
        case SHEN_NAME4('K', 'M', 'M', ' '):
            preset = 9;
            break;
        case SHEN_NAME4('K', 'O', 'T', ' '):
            preset = 13;
            break;
        case SHEN_NAME4('T', 'V', 'F', ' '):
            preset = 8;
            break;
        case SHEN_NAME4('A', 'S', 'O', ' '):
            preset = 14;
            break;
        case SHEN_NAME4('T', 'V', 'H', ' '):
        case SHEN_NAME4('T', 'V', 'J', ' '):
            preset = 16;
            break;
        case SHEN_NAME4('K', 'O', 'K', ' '):
            preset = 21;
            break;
        case SHEN_NAME4('R', 'R', 'N', ' '):
            preset = 10;
            break;
        case SHEN_NAME4('K', 'A', 'L', ' '):
            preset = 11;
            break;
        case SHEN_NAME4('S', 'A', 'I', ' '):
            preset = 22;
            break;
        case SHEN_NAME4('Q', 'H', 'G', ' '):
            preset = 23;
            break;
        case SHEN_NAME4('Q', 'H', 'I', ' '):
            preset = 24;
            break;
        case SHEN_NAME4('Q', 'H', 'A', ' '):
            preset = 25;
            break;
        case SHEN_NAME4('H', 'I', 'R', ' '):
            preset = 26;
            break;
        case SHEN_NAME4('M', 'N', 'K', ' '):
            preset = 27;
            break;
        case SHEN_NAME4('X', '5', '0', ' '):
            preset = 28;
            break;
        case SHEN_NAME4('G', 'A', 'U', ' '):
            preset = 29;
            break;
        case SHEN_NAME4('S', 'Y', 'W', ' '):
            preset = 30;
            break;
        case SHEN_NAME4('Q', 'H', 'J', ' '):
            preset = 31;
            break;
        case SHEN_NAME4('J', 'R', 'N', ' '):
            preset = 34;
            break;
        case SHEN_NAME4('A', 'S', 'D', ' '):
            preset = 35;
            break;
        case SHEN_NAME4('C', 'H', 'U', ' '):
            preset = 36;
            break;
        case SHEN_NAME4('T', 'O', 'K', ' '):
            preset = 37;
            break;
        case SHEN_NAME4('T', 'U', 'B', ' '):
            preset = 38;
            break;
        case SHEN_NAME4('T', 'A', 'T', ' '):
            preset = 39;
            break;
        case SHEN_NAME4('Y', 'E', 'G', ' '):
            preset = 40;
            break;
        case SHEN_NAME4('K', 'Y', 'F', ' '):
            preset = 41;
            break;
        case SHEN_NAME4('S', 'A', 'N', ' '):
            preset = 42;
            break;
        case SHEN_NAME4('S', 'I', 'A', ' '):
            preset = 43;
            break;
        case SHEN_NAME4('H', 'G', 'C', ' '):
            preset = 44;
            break;
        case SHEN_NAME4('S', 'Y', 'U', ' '):
            preset = 45;
            break;
        case SHEN_NAME4('Y', 'M', 'O', ' '):
            preset = 46;
            break;
        case SHEN_NAME4('B', 'O', 'B', ' '):
            preset = 47;
            break;
        case SHEN_NAME4('K', 'J', 'M', ' '):
            preset = 48;
            break;
        case SHEN_NAME4('Y', 'Y', 'I', ' '):
            preset = 49;
            break;
        case SHEN_NAME4('K', 'I', 'M', ' '):
            preset = 50;
            break;
        case SHEN_NAME4('O', 'Y', 'C', ' '):
            preset = 51;
            break;
        case SHEN_NAME4('H', 'N', 'D', ' '):
            preset = 52;
            break;
        case SHEN_NAME4('S', 'H', 'A', ' '):
            preset = 53;
            break;
        case SHEN_NAME4('S', 'I', 'B', ' '):
            preset = 54;
            break;
        case SHEN_NAME4('R', 'F', 'A', ' '):
            preset = 55;
            break;
        case SHEN_NAME4('R', 'F', 'B', ' '):
            preset = 83;
            break;
        case SHEN_NAME4('R', 'F', 'C', ' '):
            preset = 91;
            break;
        case SHEN_NAME4('X', '7', '7', ' '):
            preset = 56;
            break;
        case SHEN_NAME4('Y', 'P', 'A', ' '):
            preset = 57;
            break;
        case SHEN_NAME4('T', 'O', 'F', ' '):
            preset = 58;
            break;
        case SHEN_NAME4('Y', 'A', 'A', ' '):
            preset = 59;
            break;
        case SHEN_NAME4('J', 'M', 'E', ' '):
            preset = 60;
            break;
        case SHEN_NAME4('J', 'M', 'D', ' '):
            preset = 61;
            break;
        case SHEN_NAME4('Y', 'A', 'B', ' '):
            preset = 62;
            break;
        case SHEN_NAME4('Z', 'Z', 'E', ' '):
            preset = 63;
            break;
        case SHEN_NAME4('H', 'S', 'A', ' '):
            preset = 64;
            break;
        case SHEN_NAME4('H', 'R', 'N', ' '):
            preset = 65;
            break;
        case SHEN_NAME4('O', 'B', 'A', ' '):
            preset = 66;
            break;
        case SHEN_NAME4('O', 'Y', 'B', ' '):
            preset = 67;
            break;
        case SHEN_NAME4('F', 'R', 'G', ' '):
            preset = 68;
            break;
        case SHEN_NAME4('S', 'H', 'E', ' '):
            preset = 69;
            break;
        case SHEN_NAME4('T', 'W', 'A', ' '):
            preset = 70;
            break;
        case SHEN_NAME4('P', 'A', 'L', ' '):
            preset = 71;
            break;
        case SHEN_NAME4('O', 'Y', 'A', ' '):
            preset = 73;
            break;
        case SHEN_NAME4('F', 'R', 'A', ' '):
            preset = 74;
            break;
        case SHEN_NAME4('H', 'P', 'E', ' '):
            preset = 75;
            break;
        case SHEN_NAME4('K', 'M', 'N', ' '):
            preset = 76;
            break;
        case SHEN_NAME4('J', 'M', 'C', ' '):
            preset = 77;
            break;
        case SHEN_NAME4('H', 'P', 'G', ' '):
            preset = 78;
            break;
        case SHEN_NAME4('B', 'A', 'U', ' '):
            preset = 79;
            break;
        case SHEN_NAME4('B', 'G', 'A', ' '):
            preset = 80;
            break;
        case SHEN_NAME4('J', 'M', 'G', ' '):
            preset = 81;
            break;
        case SHEN_NAME4('I', 'N', 'E', ' '):
            preset = 82;
            break;
        case SHEN_NAME4('H', 'P', 'F', ' '):
            preset = 84;
            break;
        case SHEN_NAME4('U', 'B', 'A', ' '):
            preset = 85;
            break;
        case SHEN_NAME4('S', 'H', 'X', ' '):
            preset = 86;
            break;
        case SHEN_NAME4('H', 'P', 'D', ' '):
            preset = 87;
            break;
        case SHEN_NAME4('H', 'P', 'I', ' '):
            preset = 88;
            break;
        case SHEN_NAME4('H', 'P', 'J', ' '):
            preset = 89;
            break;
        case SHEN_NAME4('H', 'P', 'H', ' '):
            preset = 90;
            break;
        case SHEN_NAME4('R', 'F', 'D', ' '):
            preset = 92;
            break;
        case SHEN_NAME4('S', 'H', 'Y', ' '):
            preset = 93;
            break;
        case SHEN_NAME4('K', 'A', 'S', ' '):
            preset = 94;
            break;
        case SHEN_NAME4('F', 'R', 'M', ' '):
            preset = 96;
            break;
        case SHEN_NAME4('J', 'M', 'B', ' '):
            preset = 97;
            break;
        case SHEN_NAME4('S', 'N', 'D', ' '):
            preset = 98;
            break;
        case SHEN_NAME4('K', 'H', 'I', ' '):
            preset = 99;
            break;
        case SHEN_NAME4('F', 'U', 'U', ' '):
            preset = 100;
            break;
        case SHEN_NAME4('A', 'C', 'S', ' '):
            preset = 101;
            break;
        case SHEN_NAME4('S', 'E', 'U', ' '):
            preset = 102;
            break;
        case SHEN_NAME4('O', 'G', 'M', ' '):
            preset = 103;
            break;
        case SHEN_NAME4('N', 'Z', 'M', ' '):
            preset = 104;
            break;
        case SHEN_NAME4('M', 'R', 'U', ' '):
            preset = 105;
            break;
        case SHEN_NAME4('S', 'S', 'I', ' '):
            preset = 106;
            break;
        case SHEN_NAME4('S', 'A', 'K', ' '):
            preset = 107;
            break;
        case SHEN_NAME4('S', 'F', 'F', ' '):
        case SHEN_NAME4('S', 'F', 'S', ' '):
            preset = 95;
            break;
        case SHEN_NAME4('Y', 'K', 'W', ' '):
            preset = 108;
            break;
        case SHEN_NAME4('K', 'U', 'U', ' '):
            preset = 109;
            break;
        case SHEN_NAME4('H', 'P', 'B', ' '):
            preset = 111;
            break;
        case SHEN_NAME4('N', 'A', 'T', ' '):
            preset = 112;
            break;
        case SHEN_NAME4('M', 'A', 'L', ' '):
            preset = 113;
            break;
        case SHEN_NAME4('Y', 'W', 'T', ' '):
            preset = 114;
            break;
        case SHEN_NAME4('X', '6', '0', ' '):
            preset = 115;
            break;
        case SHEN_NAME4('B', 'U', 'R', ' '):
            preset = 116;
            break;
        case SHEN_NAME4('J', 'E', 'A', ' '):
            preset = 117;
            break;
        case SHEN_NAME4('B', 'G', 'W', ' '):
            preset = 118;
            break;
        case SHEN_NAME4('H', 'P', 'A', ' '):
            preset = 119;
            break;
        case SHEN_NAME4('F', 'R', 'B', ' '):
            preset = 120;
            break;
        case SHEN_NAME4('F', 'U', 'W', ' '):
            preset = 121;
            break;
        case SHEN_NAME4('H', 'S', 'B', ' '):
            preset = 122;
            break;
        case SHEN_NAME4('G', 'K', 'A', ' '):
            preset = 123;
            break;
        case SHEN_NAME4('G', 'R', 'L', ' '):
            preset = 124;
            break;
        case SHEN_NAME4('J', 'M', 'A', ' '):
            preset = 125;
            break;
        case SHEN_NAME4('M', 'I', 'B', ' '):
            preset = 126;
            break;
        case SHEN_NAME4('Y', 'K', 'B', ' '):
        case SHEN_NAME4('Y', 'K', 'C', ' '):
        case SHEN_NAME4('Y', 'K', 'E', ' '):
        case SHEN_NAME4('Y', 'K', 'V', ' '):
        case SHEN_NAME4('H', 'G', 'Y', ' '):
            preset = 0;
            break;
        case SHEN_NAME4('X', '6', '1', ' '):
            preset = 128;
            break;
        case SHEN_NAME4('H', 'P', 'C', ' '):
            preset = 129;
            break;
        case SHEN_NAME4('N', 'A', 'N', ' '):
            preset = 127;
            break;
        case SHEN_NAME4('O', 'N', 'L', ' '):
            preset = 130;
            break;
        case SHEN_NAME4('B', 'W', 'W', ' '):
            preset = 131;
            break;
        case SHEN_NAME4('T', 'K', 'I', ' '):
            preset = 132;
            break;
        case SHEN_NAME4('K', 'Y', 'K', ' '):
            preset = 133;
            break;
        case SHEN_NAME4('K', 'Y', 'S', ' '):
            preset = 134;
            break;
        default:
            switch (work->rig) {
            case 12:
                preset = 1;
                break;
            case 15:
                preset = 2;
                break;
            case 1:
                preset = 3;
                break;
            case 7:
                preset = 4;
                break;
            case 2:
                preset = 6;
                break;
            default:
                preset = 5;
                break;
            }
        }
    }
    work->sphereSources = kClothSpherePresets[preset];
    work->presetIndex = preset;
    work->sphereCount = 0;
    do {
        ++work->sphereCount;
    } while (work->sphereSources[work->sphereCount].group != 255);
    if (work->spheres)
        HLib_FreeTaskDataDefault(((TaskData *)(work->spheres)));
    work->spheres = ((ClothCollisionSphere *)(HLib_AllocHeapMemBlock(work->sphereCount * sizeof(ClothCollisionSphere), CLOTH_COLLISION_DATA)));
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
    int32_t row;
    int32_t bytes;
    int32_t relatedKind;
    Mt5Object *related;
    ClothChain *const chain = ((ClothChain *)(HLib_AllocHeapMemBlock(sizeof(ClothChain), CLOTH_CHAIN_DATA)));
    model->attachment = chain;
    work->meshParts[work->meshCount++] = chain;
    chain->flags = 0;
    chain->rows = 0;
    chain->vertexCount = 0;
    chain->current = nullptr;
    chain->previous = nullptr;
    chain->owner = work;
    chain->nodeKind = kind;
    chain->model = model;
    chain->renderLink = nullptr;
    chain->collisionMask = 0xffffU;
    for (row = 0; row < 9; ++row) {
        int32_t column;
        chain->columns[row] = 0;
        chain->pivotColumns[row] = -1;
        for (column = 0; column < 20; ++column) {
            chain->nodes[row][column].vertexIndex = -1;
            chain->nodes[row][column].collisionIndex = -1;
            chain->nodes[row][column].groundContact = 0;
            chain->nodes[row][column].pinFlags = 0;
            chain->nodes[row][column].current = nullptr;
            chain->nodes[row][column].previous = nullptr;
            chain->nodes[row][column].above.vertexIndex = -1;
            chain->nodes[row][column].above.restLength = 0.0f;
            chain->nodes[row][column].above.current = nullptr;
            chain->nodes[row][column].above.previous = nullptr;
            chain->nodes[row][column].below.vertexIndex = -1;
            chain->nodes[row][column].below.restLength = 0.0f;
            chain->nodes[row][column].below.current = nullptr;
            chain->nodes[row][column].below.previous = nullptr;
            chain->nodes[row][column].left.vertexIndex = -1;
            chain->nodes[row][column].left.restLength = 0.0f;
            chain->nodes[row][column].left.current = nullptr;
            chain->nodes[row][column].left.previous = nullptr;
            chain->nodes[row][column].right.vertexIndex = -1;
            chain->nodes[row][column].right.restLength = 0.0f;
            chain->nodes[row][column].right.current = nullptr;
            chain->nodes[row][column].right.previous = nullptr;
        }
    }
    chain->flags |= 1U;
    chain->mesh = *((ClothMesh *)(model->mesh));
    chain->vertexCount = ((ClothMesh *)(model->mesh))->vertexCount;
    if (chain->vertexCount > 180) {
    }
    bytes = chain->vertexCount * sizeof(ClothVertex);
    chain->current = ((ClothVertex *)(HLib_AllocHeapMemBlock(bytes, CLOTH_CURRENT_VERTICES)));
    chain->previous = ((ClothVertex *)(HLib_AllocHeapMemBlock(bytes, CLOTH_PREVIOUS_VERTICES)));
    chain->originalVertices = ((ClothMesh *)(model->mesh))->vertices;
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
        CLMD_AllocateRenderLink(chain, related, relatedKind);
}

void CLMD_AllocateRenderLink(ClothChain *chain, Mt5Object *model, int16_t kind) {
    int32_t row;
    int32_t bytes;
    ClothRenderLink *const link = ((ClothRenderLink *)(HLib_AllocHeapMemBlock(sizeof(ClothRenderLink), CLOTH_RENDER_LINK)));
    chain->renderLink = link;
    link->nodeKind = kind;
    link->model = model;
    link->vertexCount = ((ClothMesh *)(model->mesh))->vertexCount;
    if (chain->vertexCount == link->vertexCount) {
    }
    bytes = link->vertexCount * sizeof(ClothVertex);
    link->current = ((ClothVertex *)(HLib_AllocHeapMemBlock(bytes, CLOTH_CURRENT_VERTICES)));
    link->originalVertices = ((ClothMesh *)(model->mesh))->vertices;
    memcpy(link->current, link->originalVertices, bytes);
    link->mesh = *((ClothMesh *)(model->mesh));
    for (row = 0; row < 9; ++row) {
        int32_t column;
        for (column = 0; column < 20; ++column) {
            link->links[row][column].vertexIndex = 255;
            link->links[row][column].vertex = nullptr;
        }
    }
}

void CLMD_Callback(Character * unused, void *payload) {
    int32_t index;
    ClothModelWork *const work = ((ClothModelWork *)(payload));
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
        if (work->setupCountdown) {
            { int32_t index = 0;
for (; index < 4; ++index) {
                if (work->meshParts[index])
                    work->meshParts[index]->flags |= 0x40U;
            }
}
        } else {
            work->flags &= ~0x20U;
        }
    }
    work->updateCount = 0;
    if (work->mode == 4)
        CLMD_UpdateWind(work);
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int16_t kClothNodeKinds[9] = {-71, -72, -73, -74, -75, -76, -77, -78, -70};
#endif
