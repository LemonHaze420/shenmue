int32_t VEHI_GetPedalPhase(Mt5Object *model) {
    Mt5Object *node = shenGetNodeByChildIdx(model, 1);
    if (node)
        node = node->child;
    return node ? node->rotation.x : 0;
}
