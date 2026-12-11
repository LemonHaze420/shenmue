#include "s1/vending_model_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

Mt5Object *g_vendingModelNodes[12] = SHEN_ZERO;

void VEND_Initialize(Character *character, int32_t variant) {
    int32_t index;
    float step;
#if SHENMUE_IS_S1
    Mt5Object *const root = ((Mt5Object *)(character->model));
#else
    Mt5Object *const root = ((Mt5Object *)(character->attachmentControl));
#endif
    for (index = 0; index < 12; ++index)
        g_vendingModelNodes[index] = nullptr;
    step = 0.085999995f;
    if (variant == 1) {
#if SHENMUE_IS_DEMO
        Mt5Object *node = shenGetNodeByChildIdx(root, 242);
        int32_t index;
        Mt5Object *firstButton;
        Mt5Object *row;
        Mt5Object *button;
        node->kind = 172;
        node->position.x -= 0.21499999f;
        for (index = 0; index < 5; ++index) {
            Mt5Object *const previous = node;
            node = MT5_CloneInstance(node);
            previous->sibling = node;
            node->kind = ((int16_t)(node->kind + 1));
            node->position.x += step;
        }
        {
            Mt5Object *const previous = node;
            node = MT5_CloneInstance(node);
            previous->sibling = node;
        }
        node->kind = 182;
        node->position.x = shenGetNodeByChildIdx(root, 176)->position.x;
        node->position.y += -0.29999998f;
        firstButton = node;
        node = MT5_CloneInstance(node);
        firstButton->sibling = node;
        node->kind = ((int16_t)(node->kind + 1));
        node->position.x += step;
        node = shenGetNodeByChildIdx(root, 152);
        node->position.x = shenGetNodeByChildIdx(root, 172)->position.x;
        node->position.y += 1.0f;
        for (index = 0; index < 2; ++index) {
            Mt5Object *const source = node;
            node = MT5_CloneInstance(node);
            source->sibling = node;
            node->kind = ((int16_t)(node->kind + 1));
            node->position.x += step;
        }
        node = shenGetNodeByChildIdx(root, 155);
        node->position.x = shenGetNodeByChildIdx(root, 174)->position.x;
        node->position.y += 1.0f;
        row = node;
        node = MT5_CloneInstance(node);
        row->sibling = node;
        node->kind = ((int16_t)(node->kind + 1));
        node->position.x += step;
        node = shenGetNodeByChildIdx(root, 157);
        node->position.x = shenGetNodeByChildIdx(root, 176)->position.x;
        node->position.y += 1.0f;
        node = shenGetNodeByChildIdx(root, 162);
        node->position.x = shenGetNodeByChildIdx(root, 182)->position.x;
        node->position.y += 0.715f;
        button = node;
        node = MT5_CloneInstance(node);
        button->sibling = node;
        node->kind = ((int16_t)(node->kind + 1));
        node->position.x += step;
#endif
    } else if (variant == 2) {
        Mt5Object *node = shenGetNodeByChildIdx(root, 242);
        Mt5Object *previous;
        Mt5Object **slot;
        node->kind = 172;
        node->position.x -= 0.21499999f;
        slot = &g_vendingModelNodes[1];
        for (index = 1; index < 6; ++index) {
            previous = node;
            *slot = MT5_CloneInstance(previous);
            node = *slot++;
            previous->sibling = node;
            node->kind = ((int16_t)(node->kind + 1));
            node->position.x += step;
        }
        previous = node;
        slot = &g_vendingModelNodes[10];
        *slot = MT5_CloneInstance(previous);
        node = *slot;
        previous->sibling = node;
        node->kind = 182;
        node->position.x = shenGetNodeByChildIdx(root, 176)->position.x;
        node->position.y += -0.29999998f;
        slot = &g_vendingModelNodes[11];
        *slot = MT5_CloneInstance(node);
        previous = *slot;
        node->sibling = previous;
        previous->kind = ((int16_t)(previous->kind + 1));
        previous->position.x += step;
        for (index = 0; index < 6; ++index) {
            Mt5Object *const display = shenGetNodeByChildIdx(root, 152 + index);
            display->position.x = shenGetNodeByChildIdx(root, 172 + index)->position.x;
            display->position.y += 1.0f;
        }
        for (index = 0; index < 2; ++index) {
            Mt5Object *const display = shenGetNodeByChildIdx(root, 162 + index);
            display->position.x = shenGetNodeByChildIdx(root, 182 + index)->position.x;
            display->position.y += 0.715f;
        }
    }
}

#endif
