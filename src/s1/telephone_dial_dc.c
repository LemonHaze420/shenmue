#include "shenmue_dc.h"

#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/came_dc.h"
#include "s1/task/scnt_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <string.h>
#if SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#endif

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
            strcat(display, SHENMUE_IS_S1 ? "\xa1\xa1" : "  ");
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
    strcat(display, "\n");
    if (!work->pauseCountdown) {
        SCNT_ForceSubtitleDisplay(work->scenarioTask);
        SCNT_ShowNativeSubtitle(work->scenarioTask, 1, display, 1);
    } else {
        SCNT_ForceSubtitleDisplay(work->scenarioTask);
        SCNT_ShowSubtitleText(work->scenarioTask, 1, display, 1);
    }
}

#endif

void TELM_GetDialFollowPosition(TelephoneWork *work, Vector3 *output, const Vector3 *input, int32_t yaw) {
    Matrix4x4 matrix;
    Vector3i rotation;
    Vector3 position;
    uint32_t angle;
    Mt5Object *const parent = shenGetNodeByChildIdx(work->hmdl, 1)->parent;
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);

    MT5_GetNodeMatrix(&matrix, work->hmdl, parent);
    njTranslate(nullptr, input->x, input->y, input->z);

    GetTranslation(&position);
    angle = ((uint32_t)(yaw + 0x4444));
    position.x = SHEN_FMA(0.032999997f, njCos(((int32_t)(angle))), position.x);
    position.z = SHEN_FMA(0.032999997f, njSin(((int32_t)(angle))), position.z);

    Matrix4x4_ExtractEulerAngles(&matrix, &rotation);
    MATRIX_CALL(RotateAroundX_Wrapper)(((uint16_t)(rotation.x)));
    MATRIX_TRANSFORM_POINT(position, *output);
    MATRIX_CALL(Pop)(1);
}

#if SHENMUE_IS_S1

void TELM_EnterDialSelection() {
}

void TELM_LeaveDialSelection() {
}

#endif

#endif

