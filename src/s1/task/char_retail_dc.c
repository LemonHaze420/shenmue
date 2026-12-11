#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/model_loader_dc.h"

#if !MATCHING
int32_t CCOW_CheckStateFlags(Character *character, uint32_t mask);
#endif

bool ccowHasAnyCharaFlags(Character *character, uint32_t flags) {
    return CCOW_CheckStateFlags(character, flags) != 0;
}

void CHAR_SetAttachedControlFlags(Character *character, uint8_t flags, int32_t enable) {
    const Mt5Object *const model = ((const Mt5Object *)(character->model));
    if (model && model->attachment) {
        uint8_t *const state = ((uint8_t *)(model->attachment));
        *state = enable ? ((uint8_t)(*state | flags)) : ((uint8_t)(*state & ~flags));
    }
}

uint32_t CHAR_GetEventGroup(Character *character) {
    return character ? character->eventGroup : 0;
}

void *CHAR_GetModelCycleData(Character *character) {
    return character->model ? ((Mt5Object *)(character->model))->attachment : nullptr;
}

#endif
