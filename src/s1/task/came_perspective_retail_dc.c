#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/came_dc.h"
#include "platform/dc/sdk_dc.h"

int32_t isCameraInterpolationActive = 0;
int32_t cameraInterpStepsRemaining = 0;
Vector3 cameraDirectionUnitVector = SHEN_ZERO;
Vector3 cameraStartPosition = SHEN_ZERO;
int32_t initialHorizontalFov = 0;
float halfViewHeightWorld = 0.0f;
float totalViewHeightWorld = 0.0f;
float viewHeightIncrementPerStep = 0.0f;
float horizontalCamDistance = 0.0f;
int32_t initialPerspectiveFov = 0;
float initialCameraDistance = 0.0f;

void UpdateAuthorPerspectiveTransition() {
    float distance;
    int32_t fieldOfView;
    float movement;
    Vector3 eye;
    int32_t axis;
    if (cameraInterpStepsRemaining <= 0) {
        isCameraInterpolationActive = 0;
        return;
    }
    totalViewHeightWorld += viewHeightIncrementPerStep;
    distance = (totalViewHeightWorld * horizontalCamDistance) / (totalViewHeightWorld - halfViewHeightWorld);
    fieldOfView = ((int32_t)(ArcTan2Fixed(totalViewHeightWorld, distance))) * 2;
    movement = distance - horizontalCamDistance;
    eye = cameraStartPosition;
    for (axis = 0; axis < 3; ++axis)
        (&eye.x)[axis] = __builtin_fmaf(movement, (&cameraDirectionUnitVector.x)[axis], (&eye.x)[axis]);
    CAME_SetEyePosition(&eye);
    --cameraInterpStepsRemaining;
    CAME_SetFieldOfView(cameraInterpStepsRemaining ? fieldOfView : initialHorizontalFov);
}

void CAME_StartMovingPerspective(int32_t fieldOfView, int32_t frames) {
    Vector3 eye;
    register int32_t halfFieldOfView;
    Vector3 difference;
    register float startTangent;
    register float endTangent;
    initialHorizontalFov = fieldOfView;
    cameraInterpStepsRemaining = frames / 2;

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&cameraStartPosition);
    halfFieldOfView = CAME_GetFieldOfView() / 2;
    difference.x = eye.x - cameraStartPosition.x;
    difference.y = eye.y - cameraStartPosition.y;
    difference.z = eye.z - cameraStartPosition.z;
    horizontalCamDistance = Vector3_CalcMagnitude(&difference);
    if (!isPerspectiveTransitionActive) {
        halfViewHeightWorld = horizontalCamDistance * CalculateFixedTangent(halfFieldOfView);
        totalViewHeightWorld = halfViewHeightWorld * 2.0f;
    }
    isPerspectiveTransitionActive = 1;
    startTangent = CalculateFixedTangent(halfFieldOfView);
    endTangent = CalculateFixedTangent(initialHorizontalFov / 2);
    viewHeightIncrementPerStep = (horizontalCamDistance * (startTangent + endTangent) - totalViewHeightWorld) / ((float)(cameraInterpStepsRemaining));
}

#if SHENMUE_IS_S1
int32_t CAME_IsPerspectiveTransitionActive() {
    return isPerspectiveTransitionActive;
}
#endif

void camCtrlStartPerspective(int32_t fieldOfView, int32_t frames) {
    Vector3 eye;
    int32_t halfFieldOfView;
    float x;
    float z;
    float startTangent;
    float endTangent;
    initialHorizontalFov = fieldOfView;
    isCameraInterpolationActive = 1;
    cameraInterpStepsRemaining = frames / 2;

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&cameraStartPosition);
    halfFieldOfView = CAME_GetFieldOfView() / 2;
    x = eye.x - cameraStartPosition.x;
    z = eye.z - cameraStartPosition.z;
    horizontalCamDistance = CalculatePlanarMagnitude(x, z);
    cameraDirectionUnitVector.y = (eye.y - cameraStartPosition.y) / horizontalCamDistance;
    cameraDirectionUnitVector.x = x / horizontalCamDistance;
    cameraDirectionUnitVector.z = z / horizontalCamDistance;
    halfViewHeightWorld = horizontalCamDistance * CalculateFixedTangent(halfFieldOfView);
    totalViewHeightWorld = halfViewHeightWorld * 2.0f;
    startTangent = CalculateFixedTangent(halfFieldOfView);
    endTangent = CalculateFixedTangent(initialHorizontalFov / 2);
    viewHeightIncrementPerStep = (horizontalCamDistance * (startTangent + endTangent) - totalViewHeightWorld) / ((float)(cameraInterpStepsRemaining));
}

void CAME_UpdateMovingPerspectiveTransition() {
    Vector3 direction;
    float distance;
    int32_t fieldOfView;
    float movement;
    int32_t axis;
    Vector3 eye;
    Vector3 target;
    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    direction.x = eye.x - target.x;
    direction.y = eye.y - target.y;
    direction.z = eye.z - target.z;
    Vector3_NormalizeInPlace(&direction);
    if (cameraInterpStepsRemaining >= 0) {
        totalViewHeightWorld += viewHeightIncrementPerStep;
        --cameraInterpStepsRemaining;
    }
    distance = (totalViewHeightWorld * horizontalCamDistance) / (totalViewHeightWorld - halfViewHeightWorld);
    fieldOfView = ((int32_t)(ArcTan2Fixed(totalViewHeightWorld, distance))) * 2;
    movement = distance - horizontalCamDistance;
    eye = target;
    for (axis = 0; axis < 3; ++axis)
        (&eye.x)[axis] = __builtin_fmaf(movement, (&direction.x)[axis], (&eye.x)[axis]);
    CAME_SetEyePosition(&eye);
    CAME_SetFieldOfView(fieldOfView);
}

int32_t CAME_GetCameraInterpolationActive() {
    return isCameraInterpolationActive;
}

int32_t CAME_GetScriptedCameraState() {
    if (!isCameraInterpolationActive && !isScriptedCameraActive && !isPerspectiveTransitionActive)
        return 0;
    if (isPerspectiveTransitionActive && cameraInterpStepsRemaining < 1)
        return 3;
    if (!isScriptedCameraActive && !isPerspectiveTransitionActive)
        return 1;
    return 2;
}

#endif
