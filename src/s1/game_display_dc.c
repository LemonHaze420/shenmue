#include "shenmue_dc.h"
#include "s1/game_display_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/render_callbacks_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#endif
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

void GAME_Draw(void *parameter) {
#if SHENMUE_IS_S1
    Mt5Object *root;
#endif
#if SHENMUE_IS_S1
#else
    Mt5Object *root;
#endif
    Character *character;
    GameDisplayWork *work;
    int32_t index;
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission || !g_bShouldDraw)
        return;
#endif
    character = ((Character *)(parameter));
    if (!character)
        return;
    work = ((GameDisplayWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_GAME))));
    if (!work)
        return;
#if SHENMUE_IS_S1
    root = ((Mt5Object *)(character->model));
#else
    root = ((Mt5Object *)(character->attachmentControl));
#endif
    Matrix4x4_Push(nullptr);
    TransformCharacterHierarchyZYX(CHAR_GetTransformNode(character));
    njTranslate(nullptr, root->position.x, root->position.y, root->position.z);
    if (root->rotation.z)
        njRotateZ(nullptr, root->rotation.z);
    if (root->rotation.y)
        njRotateY(nullptr, root->rotation.y);
    if (root->rotation.x)
        njRotateX(nullptr, root->rotation.x);
    if (root->scale.x != 1.0f || root->scale.y != 1.0f || root->scale.z != 1.0f)
        njScale(nullptr, root->scale.x, root->scale.y, root->scale.z);
    Matrix4x4_Push(nullptr);
    for (index = 0; index < work->count; ++index) {
        const GameDisplayEntry *entry = &(work->entries[index]);
        Mt5Object *const node = entry->node;
        LoadMatrix(g_matrixStack.top.stack - 1);
        njTranslate(nullptr, entry->position.x, entry->position.y, entry->position.z);
        njScale(nullptr, entry->scale.x, entry->scale.y, entry->scale.z);
        njTranslate(nullptr, node->position.x, node->position.y, node->position.z);
        if (node->rotation.z)
            njRotateZ(nullptr, node->rotation.z);
        if (node->rotation.y)
            njRotateY(nullptr, node->rotation.y);
        if (node->rotation.x)
            njRotateX(nullptr, node->rotation.x);
        if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f)
            njScale(nullptr, node->scale.x, node->scale.y, node->scale.z);
        if (entry->opacity == 1.0f)
            DrawBuiltInModel(node->mesh);
        else if (entry->opacity != 0.0f)
            DrawBuiltInModelAlpha(node->mesh, entry->opacity);
    }
    Matrix4x4_Pop(1);
    Matrix4x4_Pop(1);
}

void GAME_Callback(Character *character, void *payload) {
    const GameDisplayWork *const work = ((const GameDisplayWork *)(payload));
    if (work->count)
        SubmitRenderCallback(GAME_Draw, character);
}

void GAME_Allocate(Character *character) {
    GameDisplayWork *work;
    Mt5Object *root;
    Mt5Object *node;
    Mt5Object *found;
    Mt5Object *previous;
    if (GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_GAME)))
        return;
    work = ((GameDisplayWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_GAME), sizeof(GameDisplayWork), GAME_Callback)));
    memset(work, 0, sizeof(*work));
    work->baseNode = 0x100;
    work->digitStep.x = -0.02f;
    work->maximum = 99999999;
    work->decimalShift = 0;
    work->retained20 = 0;
#if SHENMUE_IS_S1
    root = ((Mt5Object *)(character->model));
#else
    root = ((Mt5Object *)(character->attachmentControl));
#endif
    found = nullptr;
    previous = nullptr;
    if (root) {
        for (node = root->child; node; node = node->sibling) {
            if (node->kind == 255) {
                found = node;
                break;
            }
            previous = node;
        }
    }
    work->model = found;
    if (found) {
        if (previous)
            previous->sibling = found->sibling;
        else
            root->child = found->sibling;
        found->sibling = nullptr;
    }
}

void GAME_StageNode(GameDisplayWork *work, int32_t kind, const Vector3 *position, float opacity, const Vector3 *scale) {
    GameDisplayEntry *entry;
    Mt5Object *node;
    if (!work || !position || work->count >= kGameDisplayCapacity)
        return;
    node = shenGetNodeByChildIdx(work->model, kind);
    if (!node || !node->mesh)
        return;
    entry = &(work->entries[work->count]);
    entry->node = node;
    entry->position.x = position->x;
    entry->position.y = position->y;
    entry->position.z = position->z;
    entry->opacity = opacity;
    if (scale) {
        entry->scale.x = scale->x;
        entry->scale.y = scale->y;
        entry->scale.z = scale->z;
    } else {
        entry->scale.x = 1.0f;
        entry->scale.y = 1.0f;
        entry->scale.z = 1.0f;
    }
    ++work->count;
}

void GAME_StageNumericDisplay(GameDisplayWork *work, uint32_t value, const Vector3 *origin, float opacity, const Vector3 *scale) {
    uint32_t shift;
    bool emittedNonZero;
    int32_t digitIndex;
    for (shift = 0; shift < ((uint32_t)(work->decimalShift)); ++shift)
        value *= 10U;
    if (value > ((uint32_t)(work->maximum)))
        value = ((uint32_t)(work->maximum));
    emittedNonZero = false;
    for (digitIndex = 7; digitIndex >= 0; --digitIndex) {
        int32_t step;
        uint32_t digit;
        Vector3 position;
        uint32_t divisor;
        position.x = origin->x;
        position.y = origin->y;
        position.z = origin->z;
        divisor = 1;
        for (step = 0; step < digitIndex; ++step) {
            divisor *= 10U;
            position.x += work->digitStep.x;
            position.y += work->digitStep.y;
            position.z += work->digitStep.z;
        }
        digit = value / divisor;
        value %= divisor;
        if (digit)
            emittedNonZero = true;
        if (emittedNonZero || digitIndex == 0)
            GAME_StageNode(work, ((int32_t)(((uint32_t)(work->baseNode)) + digit)), &position, opacity, scale);
    }
}

void GAME_Disable(Character *character) {
    GameDisplayWork *const work = ((GameDisplayWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_GAME))));
    if (work)
        work->count = 0;
}

void GAME_StageCharacterNode(Character *character, int32_t kind, const Vector3 *position, float opacity, const Vector3 *scale) {
    GameDisplayWork *const work = ((GameDisplayWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_GAME))));
    if (work)
        GAME_StageNode(work, kind, position, opacity, scale);
}

extern uint32_t g_qtePrngSeed;
void GAME_SetQtePrngSeed(uint32_t value) {
    g_qtePrngSeed = value;
}

#endif
