#if SHENMUE_IS_S1
void TMLT_SetTimeLeft(int32_t seconds) {
#else
void TMLT_SetTimeLeft(int16_t seconds) {
#endif
    g_tmlt_Active = 1;
    g_BeepIntervalFrames = 30;
    g_BeepFrameCounter = 30;
    if (seconds) {
#if SHENMUE_IS_S1
        if (seconds >= 86400)
            seconds = 86400;
#endif
        g_curr_time_left = seconds;
        g_FrameCounter30 = 0;
    }
}
