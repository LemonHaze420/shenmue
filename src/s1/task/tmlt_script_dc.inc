void Script_CtrlTimeLimit(ScenarioContext *context, void *rawParams) {
    switch (((const TMLTControlRequest *)(rawParams))->mode) {
    case TMLT_CONTROL_MODE(Init):
        InitTMLT(0);
        break;
    case TMLT_CONTROL_MODE(Update):
        TMLT_SetTimeLeft(((const TMLTControlRequest *)(rawParams))->seconds);
        break;
    case TMLT_CONTROL_MODE(Disable):
        TMLT_Disable();
        break;
    case TMLT_CONTROL_MODE(Destroy):
        FreeTMLT();
        break;
    case TMLT_CONTROL_MODE(GetTimeLeft):
        SCEN_WriteAccumulatorWord(context, TMLT_GetTimeLeft());
        break;
    case TMLT_CONTROL_MODE(InitAndReset):
        InitTMLT(1);
        break;
    }
}
