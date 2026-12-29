#include "shenmue_dc.h"
#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/padc_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#if SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/render_callbacks_dc.h"
#endif

#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
#define TELEPHONE_PAUSE_FRAMES 8
#else
#define TELEPHONE_PAUSE_FRAMES 11
#endif

static void TELM_UpdatePauseCountdown(void *data);
#endif

void TELM_Callback(Character *character, void *payload) {
    TelephoneWork *const work = ((TelephoneWork *)(payload));
    switch (work->active) {
    case -1:
    default:
        work->padInput = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
#if SHENMUE_IS_S1
        if (work->pauseCountdown == TELEPHONE_PAUSE_FRAMES && work->audioResetLatched && !(uint8_t)GetNotebookHelpOverrideActive()) {
#if defined(SHENMUE_S1_SHC)
            SOND_ExecuteAICACommand(0x605ab, 0, 0);
#else
            sondExecuteAICACommand(0x605ab, 0, 0);
#endif
            work->audioResetLatched = 1;
        }
#endif
        TELM_Main(character, work);
        break;
    case 0:
        break;
    }
    if (work->cleanup) {
        TELM_Cleanup(work);
        work->cleanup = 0;
    }
#if SHENMUE_IS_S1
    if (work->pauseCountdown)
        --work->pauseCountdown;
    SubmitRenderCallback(TELM_UpdatePauseCountdown, work);
#endif
}

#if SHENMUE_IS_S1
static void TELM_UpdatePauseCountdown(void *data) {
    if (data) {
#if TELEPHONE_PAUSE_FRAMES == 11
        if (!shenGetPlayerGameState() || (uint8_t)GetNotebookHelpOverrideActive())
            ((TelephoneWork *)data)->pauseCountdown = 10;
#endif
        if (PAUS_GetMenuPauseState())
            ((TelephoneWork *)data)->pauseCountdown = TELEPHONE_PAUSE_FRAMES;
    }
}
#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#pragma inline(TELM_ExtractPitch)
static int32_t *TELM_ExtractPitch(const Matrix4x4 *matrix, Vector3i *rotation) {
    Matrix4x4_ExtractEulerAngles(matrix, rotation);
    return &rotation->x;
}
#endif

void TELM_Allocate(Character *character, int32_t variant) {
    Matrix4x4 matrix;
    Vector3i angles;
#if SHENMUE_IS_S1
    Vector3i *euler;
    int32_t *pitch;
#endif
    Mt5Object *alternate;
    Mt5Object *receiver;
    Mt5Object *dial;
    Mt5Object *node;
    void *cord;
    TelephoneWork *const work = ((TelephoneWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_TELM), sizeof(TelephoneWork), TELM_Callback)));
    CHAR_SetFigurePoseCallback(character, TELM_Draw);
    SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_TELM), TELM_Destroy);
#if SHENMUE_IS_S1
    work->phoneVariant = variant;
    work->hmdl = ((Mt5Object *)(character->model));
    if (work->hmdl) {
        dial = shenGetNodeByChildIdx(work->hmdl, 1);
        receiver = shenGetNodeByChildIdx(work->hmdl, 0);
        node = shenGetNodeByChildIdx(work->hmdl, 3);
        if (work->phoneVariant)
            alternate = shenGetNodeByChildIdx(work->hmdl, 85);
        else
            alternate = nullptr;
    }
#else
    work->hmdl = ((Mt5Object *)(character->attachmentControl));
    dial = shenGetNodeByChildIdx(work->hmdl, 1);
    receiver = shenGetNodeByChildIdx(work->hmdl, 0);
    work->phoneVariant = variant;
#endif
    work->customReceiverPoseEnabled = 0;
    work->customReceiverOffset.x = 0.0f;
    work->customReceiverOffset.y = 0.0f;
    work->customReceiverOffset.z = 0.0f;
    work->customReceiverRotation.x = 0;
    work->customReceiverRotation.y = 0;
    work->customReceiverRotation.z = 0;
    cord = nullptr;
    work->receiverCordNode = shenGetNodeByChildIdx(work->hmdl, 252);
    if (work->receiverCordNode) {
        if (work->receiverCordNode->mesh) {
            cord = work->receiverCordNode->mesh;
            work->receiverCordNode->mesh = nullptr;
        }
    }
    work->handsetCordNode = shenGetNodeByChildIdx(work->hmdl, 253);
    if (work->handsetCordNode) {
        if (work->handsetCordNode->mesh) {
            cord = work->handsetCordNode->mesh;
            work->handsetCordNode->mesh = nullptr;
        }
    }
    TELM_InitializeCord(&work->phoneUi, cord, 30, 0.02f);
    work->currentPeerNode = nullptr;
    work->currentPeerMode = -1;
    work->initialDialYaw = dial->rotation.y;
    work->receiverBaseY = receiver->position.y;
    work->receiverLiftedY = work->receiverBaseY + 0.011247f;
    work->active = 0;
    work->motionFlag0Enabled = 1;
    work->internalFlag8 = 1;
    TELM_ClearPhoneBook(work);
    work->ownerNode = nullptr;
    work->cameraNode = nullptr;
    work->scriptContext = nullptr;
    work->scenarioTask = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask;
    work->padInput = nullptr;
    work->cleanup = 0;
    work->digitDisplaySideToggle = 1;
    work->digitDisplayBlinkCounter = 0;
#if !(SHENMUE_IS_S1)
    node = shenGetNodeByChildIdx(work->hmdl, 3);
#endif

    PushUnitMatrix();
    MT5_GetNodeMatrix(&matrix, work->hmdl, node);
    LoadMatrix(&matrix);
#if SHENMUE_IS_S1
    euler = &angles;
    Matrix4x4_ExtractEulerAngles(&matrix, euler);
#else
    Matrix4x4_ExtractEulerAngles(&matrix, &angles);
#endif
    if (work->phoneVariant == 0)
        Matrix4x4_preTranslate(0.058999997f, 0.021499999f, -0.0975f);
    else if (work->phoneVariant == 1)
        Matrix4x4_preTranslate(-0.058999997f, 0.021499999f, 0.0975f);
    else if (work->phoneVariant == 2)
        Matrix4x4_preTranslate(-0.080999993f, 0.0835f, -0.0145f);
#if SHENMUE_IS_S1
    Matrix4x4_RotateAroundZ_Wrapper(euler->z);
#if defined(SHENMUE_S1_SHC)
    pitch = &euler->x;
#else
    pitch = &angles.x;
#endif
    Matrix4x4_RotateAroundX_Wrapper(*pitch);
#else
    Matrix4x4_RotateAroundZ_Wrapper(angles.z);
    Matrix4x4_RotateAroundX_Wrapper(angles.x);
#endif
    GetTranslation(&work->ownerSplinePosition);
    Matrix4x4_Pop(1);
    work->savedOwnerRot.x = 0x4222;
    work->savedOwnerRot.y = 0xee38;
#if SHENMUE_IS_S1
    work->savedOwnerRot.z = *pitch + 0x38e;

    PushUnitMatrix();
    MT5_GetNodeMatrix(&matrix, work->hmdl, dial);
#if defined(SHENMUE_S1_SHC)
    pitch = TELM_ExtractPitch(&matrix, euler);
#else
    Matrix4x4_ExtractEulerAngles(&matrix, euler);
#endif
#else
    work->savedOwnerRot.z = angles.x + 0x38e;

    PushUnitMatrix();
    MT5_GetNodeMatrix(&matrix, work->hmdl, dial);
    Matrix4x4_ExtractEulerAngles(&matrix, &angles);
#endif
    LoadMatrix(&matrix);
    if (work->phoneVariant == 0)
        Matrix4x4_preTranslate(0.0376f, 0.0191999991f, 0.0525f);
    else if (work->phoneVariant == 1)
        Matrix4x4_preTranslate(0.0426f, -0.0078f, 0.0515999981f);
    else
        Matrix4x4_preTranslate(0.0125999991f, -0.0468f, 0.0905f);
    if (work->phoneVariant == 2)
        Matrix4x4_preTranslate(0.0029999998f, -0.00799999945f, -0.026999999f);
    else
        Matrix4x4_preTranslate(0.0019999999f, -0.00099999994f, -0.015999999f);
#if SHENMUE_IS_S1
    Matrix4x4_RotateAroundX_Wrapper(*pitch);
#else
    Matrix4x4_RotateAroundX_Wrapper(angles.x);
#endif
    GetTranslation(&work->numberDisplayPosition);
    Matrix4x4_Pop(1);

    PushUnitMatrix();
    MT5_GetNodeMatrix(&matrix, work->hmdl, dial);
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    pitch = TELM_ExtractPitch(&matrix, euler);
#elif SHENMUE_IS_S1
    Matrix4x4_ExtractEulerAngles(&matrix, euler);
#else
    Matrix4x4_ExtractEulerAngles(&matrix, &angles);
#endif
    LoadMatrix(&matrix);
    if (work->phoneVariant == 0)
        Matrix4x4_preTranslate(0.0376f, 0.0191999991f, 0.0525f);
    else if (work->phoneVariant == 1)
        Matrix4x4_preTranslate(0.0426f, -0.0078f, 0.0515999981f);
    else
        Matrix4x4_preTranslate(0.0125999991f, -0.0468f, 0.0905f);
    if (work->phoneVariant == 2)
        Matrix4x4_preTranslate(0.0f, -0.022f, -0.015f);
    else
        Matrix4x4_preTranslate(-0.0029999998f, -0.00799999945f, -0.0239999984f);
#if SHENMUE_IS_S1
    Matrix4x4_RotateAroundX_Wrapper(*pitch);
#else
    Matrix4x4_RotateAroundX_Wrapper(angles.x);
#endif
    GetTranslation(&work->digitPopupPosition);
    Matrix4x4_Pop(1);

    PushUnitMatrix();
    MT5_GetNodeMatrix(&matrix, work->hmdl, dial);
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    pitch = TELM_ExtractPitch(&matrix, euler);
#elif SHENMUE_IS_S1
    Matrix4x4_ExtractEulerAngles(&matrix, euler);
#else
    Matrix4x4_ExtractEulerAngles(&matrix, &angles);
#endif
    LoadMatrix(&matrix);
    if (work->phoneVariant == 0)
        Matrix4x4_preTranslate(0.0376f, 0.0191999991f, 0.0525f);
    else if (work->phoneVariant == 1)
        Matrix4x4_preTranslate(0.0426f, -0.0078f, 0.0515999981f);
    else
        Matrix4x4_preTranslate(0.0125999991f, -0.0468f, 0.0905f);
#if SHENMUE_IS_S1
    Matrix4x4_RotateAroundX_Wrapper(*pitch);
    GetTranslation(&work->dialFollowPosition);
    Matrix4x4_Pop(1);
    work->savedCameraRot.x = 0x5556 - *pitch;
#else
    Matrix4x4_RotateAroundX_Wrapper(angles.x);
    GetTranslation(&work->dialFollowPosition);
    Matrix4x4_Pop(1);
    work->savedCameraRot.x = 0x5556 - angles.x;
#endif
    work->savedCameraRot.y = 0xf555;
    work->savedCameraRot.z = 0x8000;

    PushUnitMatrix();
    MT5_GetNodeMatrix(&matrix, work->hmdl, receiver);
    LoadMatrix(&matrix);
    if (work->phoneVariant == 0)
        Matrix4x4_preTranslate(-0.098f, 0.113999993f, -0.175f);
    else
        Matrix4x4_preTranslate(0.098f, 0.113999993f, 0.175f);
#if SHENMUE_IS_S1
    Matrix4x4_RotateAroundX_Wrapper(*pitch);
    GetTranslation(&work->dialHomePosition);
    Matrix4x4_Pop(1);
    if (work->phoneVariant
        && alternate
    ) {
        PushUnitMatrix();
        MT5_GetNodeMatrix(&matrix, work->hmdl, alternate);
#if defined(SHENMUE_S1_SHC)
        pitch = TELM_ExtractPitch(&matrix, euler);
#else
        Matrix4x4_ExtractEulerAngles(&matrix, euler);
#endif
        LoadMatrix(&matrix);
        Matrix4x4_preTranslate(0.0779999942f, 0.084f, 0.13299999f);
        Matrix4x4_RotateAroundX_Wrapper(*pitch);
        GetTranslation(&work->alternateReceiverPosition);
        Matrix4x4_Pop(1);
    } else {
        work->alternateReceiverPosition.x = 0.0f;
        work->alternateReceiverPosition.y = 0.0f;
        work->alternateReceiverPosition.z = 0.0f;
    }
    work->pauseCountdown = 0;
#else
    Matrix4x4_RotateAroundX_Wrapper(angles.x);
    GetTranslation(&work->dialHomePosition);
    Matrix4x4_Pop(1);
    if (work->phoneVariant)
        alternate = shenGetNodeByChildIdx(work->hmdl, 85);
    if (work->phoneVariant
    ) {
        PushUnitMatrix();
        MT5_GetNodeMatrix(&matrix, work->hmdl, alternate);
        Matrix4x4_ExtractEulerAngles(&matrix, &angles);
        LoadMatrix(&matrix);
        Matrix4x4_preTranslate(0.0779999942f, 0.084f, 0.13299999f);
        Matrix4x4_RotateAroundX_Wrapper(angles.x);
        GetTranslation(&work->alternateReceiverPosition);
        Matrix4x4_Pop(1);
    } else {
        work->alternateReceiverPosition.x = 0.0f;
        work->alternateReceiverPosition.y = 0.0f;
        work->alternateReceiverPosition.z = 0.0f;
    }
#endif
}

#endif
