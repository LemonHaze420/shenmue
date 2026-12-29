#if SHENMUE_IS_DC && SHENMUE_IS_S1
void Script_vehiUtils(ScenarioContext *context, void *rawParams) {
    const int32_t *words = (const int32_t *)rawParams;
    int32_t result = -1;
    Character *character;
    if (words[0] <= 8 || words[0] >= 12)
        character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, words[1]);
    switch (words[0]) {
    case 0:
        result = vehiAttachRiderToVehicle(character, CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, words[2]), words[3]);
        break;
    case 1:
        result = vehiDetachRiderFromVehicle(character);
        break;
    case 2:
        result = vehiSetRiderPoseMode(character, words[2]);
        break;
    case 3:
        result = vehiStartFollowPathFromScript(character, ((const Vector2 *)(words[2])), words[3], words[4]);
        break;
    case 4:
        result = vehiSetMaximumSpeed(character, ((const float *)(words))[2]);
        break;
    case 5:
        result = vehiSetRideMotion(character, words[2], words[3]);
        break;
    case 6:
        result = vehiSetDriveState(character, words[2], ((const float *)(words))[3]);
        break;
    case 7:
        result = vehiGetDriveState(character);
        break;
    case 8:
        result = vehiSetCenterConstraint(character, words[2]);
        break;
    case 9:
        if (g_vehicleStayMountedOnStop)
            result = 0;
        break;
    case 10:
        if (g_vehicleMountAnimationActive)
            result = 0;
        break;
    case 11:
        *((float *)(words[1])) = vehiGetGauge();
        result = 0;
        break;
    case 12:
        result = vehiSetGaugeDecayTier(character, words[2]);
        LGHT_SetSelectionCapacity(0x18);
        break;
    case 13:
        result = vehiGetLienTransform(character, ((Vector3 *)(words[2])), ((Vector3i *)(words[3])));
        break;
    case 14:
        result = vehiRequestRideExit(character);
        break;
    case 15:
        result = vehiGetRoadEdgePosition(character, ((Vector3 *)(words[2])));
        break;
    case 16:
        result = vehiGetRoadEdgeContact(character);
        break;
    case 17:
        result = vehiGetShadowTransform(character, ((Vector3 *)(words[2])), ((Vector3i *)(words[3])));
        break;
    }
    SCEN_WriteAccumulatorWord(context, result);
}
#else
void Script_vehiUtils(ScenarioContext *context, void *rawParams) {
    int32_t mode;
    Character *character;
    int32_t result;
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    mode = (int32_t)(words ? words[0] : 0);
    character = nullptr;
    if (mode < 9 || mode > 10) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        character = CHID_Find(control->scenarioTask, (words ? words[1] : 0));
    }
    result = -1;
    switch (mode) {
    case 0: {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        result = vehiAttachRiderToVehicle(character, CHID_Find(control->scenarioTask, (words ? words[2] : 0)), ((int32_t)(words ? words[3] : 0)));
        break;
    }
    case 1:
        result = vehiDetachRiderFromVehicle(character);
        break;
    case 2:
        result = vehiSetRiderPoseMode(character, ((int32_t)(words ? words[2] : 0)));
        break;
    case 3:
        result = vehiStartFollowPathFromScript(character, ((const Vector2 *)(words ? words[2] : 0)), ((int32_t)(words ? words[3] : 0)), ((int32_t)(words ? words[4] : 0)));
        break;
    case 4:
        result = vehiSetMaximumSpeed(character, u32AsFloat(words ? words[2] : 0));
        break;
    case 5:
        result = vehiSetRideMotion(character, ((int32_t)(words ? words[2] : 0)), (words ? words[3] : 0));
        break;
    case 6:
        result = vehiSetDriveState(character, ((int32_t)(words ? words[2] : 0)), u32AsFloat(words ? words[3] : 0));
        break;
    case 7:
        result = vehiGetDriveState(character);
        break;
    case 8:
        result = vehiSetCenterConstraint(character, ((int32_t)(words ? words[2] : 0)));
        break;
    case 9:
        if (g_vehicleStayMountedOnStop)
            result = 0;
        break;
    case 10:
        if (g_vehicleMountAnimationActive)
            result = 0;
        break;
    }
    if (context && context->stack)
        context->stack->accumulator = ((uint32_t)(result));
}
#endif
