int32_t MOTM_GetLocalYaw(Character *character) {
    const SHEN_BYTE *component;
#if SHENMUE_IS_S1
    const CharacterNode *node;
#else
    const CharacterNodePrefix *node;
#endif
    uint32_t yaw;
    component = ((const SHEN_BYTE *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    if (component) {
#if SHENMUE_IS_S1
        yaw = ((uint32_t)(((const MotionInformationWork *)(component + 0x14))->extractedYaw));
        for (node = CHAR_GetTransformNode(character)->child; node; node = node->child)
            yaw -= ((uint32_t)(node->rotation.y));
#else
        yaw = ((uint32_t)(((const MotionInformationPrefix *)(component + 0x14))->extractedYaw));
        for (node = CHAR_GetTransformNode(character)->transformLink; node; node = node->transformLink)
            yaw -= ((uint32_t)(node->localRotation.y));
#endif
        return ((int16_t)(yaw));
    }
    return CHAR_GetLocalYaw(character);
}
