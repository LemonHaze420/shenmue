#include "shenmue_dc.h"
#include "s1/task/conv_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
#include "s1/task/came_dc.h"

void convCamInit() {
    g_conversationCameraEnabled = 0;
    g_conversationCameraFollowOverride = 0;
    g_conversationCameraControlState = 0;
    CONV_ResetCameraWork();
}

void convStartConversationCamera(const void *markers) {
    g_conversationCameraControlState = 0;
    CONV_BeginCameraWork(markers);
}

void convEndConversationCamera() {
    CONV_RestoreParticipants();
}

void convUpdateCameraPos() {
    CONV_UpdateCameraTimeline();
}

void CONV_ReservedCameraNoOp0() {
}

void CONV_ReservedCameraNoOp1() {
}

void CONV_SetCameraEnabled(int32_t mode) {
    if (mode)
        g_conversationCameraControlState = 1;
    g_conversationCameraEnabled = ((int8_t)(mode));
}

int32_t CONV_IsCameraEnabled() {
    return g_conversationCameraEnabled;
}

int8_t CONV_GetCameraControlState() {
    return g_conversationCameraControlState;
}

void convSetCueParticipantSign(int32_t sign) {
    g_conversationCueParticipantSign = sign;
}

int32_t convGetCueParticipantSign() {
    return g_conversationCueParticipantSign;
}

void CONV_ReservedCameraNoOp2() {
}

#endif
