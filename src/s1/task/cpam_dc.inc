void CPAM_Callback(Character *character, void *param) {
    float opacity;
    Vector3 position;
    Vector3 view;
#if SHENMUE_IS_S1
    if (MOTM_HasComponent(character)) {
        if (character->viewDistance > CAME_GetTertiaryLodDistance()) {
            float opacity = character->renderOpacity - 0.049999997f;
            if (opacity < 0.0f)
                opacity = 0.0f;
            character->renderOpacity = opacity;
            return;
        }
        view = character->viewPosition;
    } else
#endif
    {
        CHAR_GetPosition(character, &position);
        Matrix4x4_TransformPoint(&position, &view);
    }
    if (view.z < 0.5f && view.z > -0.5f && view.x > -0.5f && view.x < 0.5f) {
        opacity = -(view.z * 2.0f);
        if (opacity < 0.0f)
            opacity = 0.0f;
    } else {
        opacity = character->renderOpacity + 0.049999998f;
        if (opacity > 1.0f)
            opacity = 1.0f;
    }
    character->renderOpacity = opacity;
}

void CPAM_Allocate(Character *character) {
    (&character->renderOpacity)[0] = 0.0f;
    AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_CPAM), sizeof(uint32_t), CPAM_Callback);
}

int32_t CPAM_SetEnabled(Character *character, int32_t enabled) {
    int32_t previous;
#if SHENMUE_IS_S1
    if (!character)
        return 0;
#endif
    previous = CHAR_IsComponentActive(character, SHEN_NAME_VALUE(COMPONENT_CPAM));
#if SHENMUE_IS_S1
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_CPAM), enabled);
#else
    CHAR_SetComponentActive(character, COMPONENT_CPAM, enabled);
#endif
    if (!enabled)
        *((float *)(((uintptr_t)(character)) + offsetof(Character, renderOpacity))) = 1.0f;
    return previous;
}
