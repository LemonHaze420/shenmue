#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

Mt5Object *shenGetNodeByChildIdx(Mt5Object *node, int32_t kind) {
    if (!node)
        return nullptr;
    if (node->kind == kind)
        return node;
    if (node->child) {
        Mt5Object *const found = shenGetNodeByChildIdx(node->child, kind);
        if (found)
            return found;
    }
    return node->sibling ? shenGetNodeByChildIdx(node->sibling, kind) : nullptr;
}

#if SHENMUE_IS_S1
void SHEN_NoOp_0(void) {
}
#endif

#if SHENMUE_IS_S1
void SHEN_NoOp_1(void) {
}
#endif

#endif
