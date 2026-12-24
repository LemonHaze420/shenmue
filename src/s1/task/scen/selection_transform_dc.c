#include "shenmue_dc.h"
#include "s1/task/scen/selection_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_dc.h"
#define TRIAL_SELECTION_STAGE_VALUE(name) name

TrialSelectionStage g_trialSelectionStage = None;
Character *g_trialSelectionOwner = nullptr;
#if SHENMUE_IS_S1
MotionInformationWork *g_trialSelectionMotion = nullptr;
#else
MotionInformationPrefix *g_trialSelectionMotion = nullptr;
#endif
Character *g_trialSelectionHand = nullptr;
Character *g_trialSelectionRig = nullptr;
Mt5Object *g_trialSelectionRigRoot = nullptr;
Vector3 g_trialSelectionRigPosition = SHEN_ZERO;
Vector3i g_trialSelectionRigRotation = SHEN_ZERO;
int32_t g_trialSelectionSlot = 0;
int32_t g_trialSelectionPreviousSlot = 0;
int32_t g_trialSelectionRepeatLeft = 0;
int32_t g_trialSelectionRepeatRight = 0;
int32_t g_trialSelectionRepeatUp = 0;
int32_t g_trialSelectionRepeatDown = 0;
int32_t g_trialSelectionFrame = 0;
int32_t g_trialSelectionTransitionFrames = 0;
const float *g_trialSelectionTransitionCurve = nullptr;
Vector3 g_trialSelectionCameraEyes[12] = SHEN_ZERO;
Vector3 g_trialSelectionCameraTargets[12] = SHEN_ZERO;
Vector3 g_trialSelectionCameraEyeStep = SHEN_ZERO;
Vector3 g_trialSelectionCameraTargetStep = SHEN_ZERO;
Vector3 g_trialSelectionHandStep = SHEN_ZERO;
Vector3 g_trialSelectionPreviousHandPosition = SHEN_ZERO;

void BeginTrialSelectionRigTransform() {
    PushUnitMatrix();
    njTranslate(nullptr, g_trialSelectionRigPosition.x, g_trialSelectionRigPosition.y, g_trialSelectionRigPosition.z);
    njRotateX(nullptr, g_trialSelectionRigRotation.x);
    njRotateY(nullptr, g_trialSelectionRigRotation.y);
    njRotateZ(nullptr, g_trialSelectionRigRotation.z);
}

void BuildTrialSelectionCameraAnchors() {
    int32_t slotIndex;
    BeginTrialSelectionRigTransform();
#if SHENMUE_IS_S1
    g_trialSelectionRigRoot = ((Mt5Object *)(g_trialSelectionRig->model));
#else
    g_trialSelectionRigRoot = ((Mt5Object *)(g_trialSelectionRig->attachmentControl));
#endif
    for (slotIndex = 0; slotIndex < 8; ++slotIndex) {
        const int32_t slot = kTrialSelectionSlots[slotIndex];
        Mt5Object *node;
        node = shenGetNodeByChildIdx(g_trialSelectionRigRoot, slot + 172);
        Matrix4x4_Push(nullptr);
        njTranslate(nullptr, node->position.x, node->position.y + 0.125f, node->position.z);
        GetTranslation(&g_trialSelectionCameraTargets[slot]);
        njTranslate(nullptr, 0.0f, 0.0f, 0.315f);
        GetTranslation(&g_trialSelectionCameraEyes[slot]);
        Matrix4x4_Pop(1);
    }
    Matrix4x4_Pop(1);
}

void TranslateTrialSelectionToButton(int32_t slot) {
    Mt5Object *node = shenGetNodeByChildIdx(g_trialSelectionRigRoot, slot + 152);
    njTranslate(nullptr, node->position.x, node->position.y, node->position.z);
    node = shenGetNodeByChildIdx(g_trialSelectionRigRoot, 243);
    njTranslate(nullptr, node->position.x, node->position.y, node->position.z);
}

void Script_InitMOTMGlobalState(ScenarioContext *context, void *parameters) {
    g_trialSelectionOwner = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(parameters)));
    g_trialSelectionMotion = MOTN_getMOTM(g_trialSelectionOwner);
    g_trialSelectionRig = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(parameters))[1]);
    g_trialSelectionHand = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(parameters))[2]);
    CHAR_GetLocalPosition(g_trialSelectionRig, &g_trialSelectionRigPosition);
    CHAR_GetLocalRotation(g_trialSelectionRig, &g_trialSelectionRigRotation);
    BuildTrialSelectionCameraAnchors();
    g_trialSelectionSlot = 3;
    g_trialSelectionPreviousSlot = 3;
    g_trialSelectionFrame = 0;
    g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(Idle);
}

#endif
