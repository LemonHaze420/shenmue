void VEHI_SetPedalPhase(Mt5Object *model, int32_t phase) {
    Mt5Object *node = shenGetNodeByChildIdx(model, 1);
    if (node) {
        node->rotation.x = ((int32_t)(0U - ((uint32_t)(phase))));
        node = node->child;
        if (node) {
            node->rotation.x = phase;
            node = node->sibling;
            if (node)
                node->rotation.x = phase;
        }
    }
}
