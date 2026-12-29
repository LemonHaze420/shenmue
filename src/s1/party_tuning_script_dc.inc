void Script_ptmvSetFollowTuning(ScenarioContext *context, void *parameters) {
    const float *value;
    const uint32_t *const words = ((const uint32_t *)(parameters));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    PartyWork *const work = ((PartyWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_PTMV))));
    value = ((const float *)(&words[2]));
    switch (words[1]) {
    case 0:
        work->followSpeedScale = 1.0f > *value ? *value : 1.0f;
        if (work->followSpeedScale != 1.0f) {
            work->walkDistance = 1.5f;
            work->runDistance = 3.5f;
            work->lateralOffset = -0.39999998f;
            work->forwardOffset = 0.0f;
        }
        break;
    case 1:
        work->lateralOffset = *value;
        break;
    case 2:
        work->walkDistance = *value;
        work->runDistance = ((const float *)(words))[3];
        break;
    }
}
