void MOTN_LinkSecondaryNodes(MotionNodeRuntime *nodes, MotionNodeRuntime *source) {
    int32_t child;
    nodes->pairedSourceNode = source;
    for (child = 0; child < ((int8_t)(nodes->childCount)); ++child)
        MOTN_LinkSecondaryNodes(nodes->children[child], source->children[child]);
}
