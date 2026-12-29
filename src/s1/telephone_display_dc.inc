void TELM_UpdateDialDisplay(TelephoneWork *work) {
    int32_t cursor;
    int32_t index;
    char display[28];
    memset(display, 0, 15);
    strcat(display, "\xa1\xd6");
    cursor = 0;
    for (index = 0; index < 10; ++index) {
        if (work->dialedDigits[index]) {
            strcat(display, ((const char *)(kTelephoneDialGlyphs)) + ((int8_t)((work->dialedDigits[index] - '0') * 3)));
        } else if (!cursor && work->state == 12 && work->digitDisplaySideToggle) {
            strcat(display, ((const char *)(kTelephoneDialGlyphs)) + ((int8_t)((kTelephoneDialStrings[work->dialDigitIndex][0] - '0') * 3)));
            cursor = 1;
        } else {
            strcat(display, TELEPHONE_DIAL_BLANK);
        }
    }
    strcat(display, "\xa1\xd7");
    SCNT_DisableSubtitles(work->scenarioTask);
#if SHENMUE_IS_S1
    if (!work->pauseCountdown) {
        SCNT_ForceSubtitleDisplay(work->scenarioTask);
        SCNT_ShowNativeSubtitle(work->scenarioTask, 1, display, 1);
    }
#else
    SCNT_ShowNativeSubtitle(work->scenarioTask, 1, display, 1);
#endif
}

#if SHENMUE_IS_S1

void TELM_RequestDialDisplayRefresh(TelephoneWork *work) {
    char display[28];
    memset(display, 0, 15);
#if !defined(SHENMUE_S1_SHC) || (!defined(SHENMUE_TARGET_S1_DC_JP) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    strcat(display, "\n");
#endif
    if (!work->pauseCountdown) {
        SCNT_ForceSubtitleDisplay(work->scenarioTask);
        SCNT_ShowNativeSubtitle(work->scenarioTask, 1, display, 1);
#if !defined(SHENMUE_S1_SHC) || (!defined(SHENMUE_TARGET_S1_DC_JP) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    } else {
        SCNT_ForceSubtitleDisplay(work->scenarioTask);
        SCNT_ShowSubtitleText(work->scenarioTask, 1, display, 1);
#endif
    }
}

#endif
