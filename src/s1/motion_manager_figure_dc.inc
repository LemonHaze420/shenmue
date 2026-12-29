#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
CharacterDrawCallback CHAR_GetDrawCallback(Character *character);
#endif

void MOTM_DrawFigure(Character *character) {
    CharacterDrawCallback draw;
    Mt5Object *model;
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
    model = ((Mt5Object *)*(void *const *)((const SHEN_BYTE *)(character) + offsetof(Character, model)));
#else
    model = ((Mt5Object *)(character->model));
#endif
#else
    model = ((Mt5Object *)(character->attachmentControl));
#endif
    if (!model)
        return;
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    draw = CHAR_GetDrawCallback(character);
#else
    draw = character->drawCallback;
#endif
    CLMD_ApplyMotionPose(model, character);
    OSAG_UpdatePose(model, character);
#if SHENMUE_IS_S1
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    if (OBJE_ShouldReflectCharacter(character)) {
        MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
        if (Shenmue_nPauseState)
            MOTI_PublishModelPose(&work->motion, model);
        draw(model, character->renderOpacity);
        MOTI_PublishReflectedModelPose(&work->motion, model);
        SetModelCullMode(1);
        draw(model, 1.0f);
        SetModelCullMode(0);
        return;
    }
#endif
    draw(model, character->renderOpacity);
#if SHENMUE_IS_DEMO
    if (OBJE_ShouldReflectCharacter(character)) {
        MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
        MOTI_PublishReflectedModelPose(&work->motion, model);
        g_is_busy_transform = 1;
        draw(model, 1.0f);
        g_is_busy_transform = 0;
    }
#endif
}
