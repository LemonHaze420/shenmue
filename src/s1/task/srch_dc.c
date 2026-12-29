#include "shenmue_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_DEMO
#include "s1/task/srch_dc.h"
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/player_control_dc.h"
#include "s1/input_dc.h"
#include "s1/ui_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/came_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/model_loader_dc.h"

uint32_t g_searchLockOnFlags = 0;
float g_searchTargetDistance = 0.0f;
const SearchEntry *g_searchEntries = nullptr;
int32_t g_searchCandidateYawConeWidth = 0;
float g_maxCharacterSearchExtent = 0.0f;
float g_fallbackSearchExtent = 0.0f;
int32_t g_searchAnyInputPressedLatched = 0;
int32_t g_searchAPressedLatched = 0;
int32_t g_currentSearchState = 0;
int32_t g_searchCurrentIdentifier = -1;
int32_t g_searchPendingSelectedIdentifier = 0;
int16_t g_searchSelectedEntryType = 0;
int32_t g_searchLockCameraPhase = 0;
int8_t g_searchPreviousHelpToken = 0;
uint8_t g_searchPreviousHelpButton = 0;
uint8_t g_searchLockInputLatches[4] = {0};
Vector3 g_searchCameraReferenceTarget = SHEN_ZERO;
uint32_t g_searchCameraReferenceYaw = 0;
uint32_t g_searchShakePhases[3] = {0};
int16_t g_searchRetargetDelay = 0;
uint16_t g_searchCameraWritesEnabled = 0;
float g_searchDistanceParameter = 0.0f;
float g_searchSmoothingFactor = 0.0f;
int32_t g_searchSavedAuthorState = 0;
int32_t g_searchPreviousGameState = 0;
Vector3 g_searchCameraEye = SHEN_ZERO;
Vector3 g_searchCameraTarget = SHEN_ZERO;

SearchModelInspectionWork g_searchModelInspectionWork = SHEN_ZERO;

void SRCH_ReleaseInspectionModel() {
    SearchModelInspectionWork *work = &(g_searchModelInspectionWork);
    PAKF_ReleaseCharacterModel(work->owner);
    work->rotation.x = 0;
    work->rotation.y = 0;
    work->rotation.z = 0;
    work->position.x = 0.0f;
    work->position.y = 0.0f;
    work->position.z = 0.0f;
    work->model = nullptr;
    work->owner = nullptr;
}

void SRCH_ShutdownInspection() {
    SearchModelInspectionWork *work = &(g_searchModelInspectionWork);
    if (!work->model)
        return;
    SRCH_ReleaseInspectionModel();
    work->state = 6;
    UI_GetDefaultHelp(0);
    UI_GetDefaultHelp(1);
    CAME_SetTargetPosition(&work->savedTarget);
    CAME_SetEyePosition(&work->savedEye);
    CAME_SetFieldOfView(work->savedFieldOfView);
    CAME_SetBaseFieldOfView(work->savedBaseFieldOfView);
    SetNewAuthorGameState(work->savedAuthorState);
    ApplyPendingGameState(work->savedPendingState);
    work->state = 0;
    {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo) {
        CHAR_SetMotionFlags(control->ryo, 3, work->savedMotionVisible);
        CHAR_SetShadowVisible(control->ryo, work->savedShadowVisible);
    }
    UI_SetDefaultHelp(18, 0);
    UI_SICNSetState(15, 1);

}
}

void SRCH_SetPrimaryCharacterSearchExtent(float value) {
    g_maxCharacterSearchExtent = value;
}

void SRCH_SetFallbackCharacterSearchExtent(float value) {
    g_fallbackSearchExtent = value;
}

int32_t SRCH_FindCandidate(const Vector3 *eye, Vector3 *target, int32_t desiredYaw, uint32_t cameraYaw, int32_t initial, const uint8_t * unused) {
    float yawCone;
    float directionCone;
    float narrowCone;
    float bestDistance;
    float nearbyDistance;
    Vector3 projectedTarget;
    int32_t selectedIndex;
    int32_t index;
    Vector3 selected;
    selected = *target;
    if (!g_searchEntries)
        return -1;
    Matrix4x4_Push(nullptr);
    yawCone = njCos(g_searchCandidateYawConeWidth / 2);
    directionCone = njCos(0x2aaa);
    narrowCone = njCos(0x888);

    if (initial) {
        bestDistance = 9999999.0f;
        UpdateWorldToScreenMatrix();
    } else {
        Matrix4x4 view;
        bestDistance = 1.0f;
        nearbyDistance = 1.0f;

        CAME_CopyViewMatrix(&view);
        LoadMatrix(&view);
        Matrix4x4_TransformPoint(&(*target), &(projectedTarget));
    }
    selectedIndex = -1;
    for (index = 0; !(g_searchEntries[index].flags & 1U); ++index) {
        Vector3 position;
        float extent;
        Vector3 direction;
        uint32_t yaw;
        float distance;
        int32_t yawDelta;
        int32_t entryCone;
        int32_t entryYaw;
        float facing;
        const SearchEntry *const entry = g_searchEntries + index;

        if (entry->attachmentType == -1) {
            position = entry->position;
            extent = g_fallbackSearchExtent;
        } else {
            const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            Character *const character = CHID_Find(control->scenarioTask, entry->name);
            if (character) {
                CHAR_GetPosition(character, &position);
                position.x += entry->position.x;
                position.y += entry->position.y;
                position.z += entry->position.z;
            } else {
                {
    struct Vector3 initialValue0 = {0};
    initialValue0.x = -99999.99f;
    initialValue0.y = -99999.99f;
    initialValue0.z = -99999.99f;
    position = initialValue0;
}
            }
            extent = g_maxCharacterSearchExtent;
        }
        {
    struct Vector3 initialValue1 = {0};
    initialValue1.x = position.x - eye->x;
    initialValue1.y = position.y - eye->y;
    initialValue1.z = position.z - eye->z;
    direction = initialValue1;
}
        yaw = Shenmue_Atan2Fixed(direction.x, direction.z) & 0xffffU;
        distance = direction.y * direction.y;
        {
    float fmaValue0 = distance;
    float fmaValue1 = direction.x;
    float fmaValue2 = direction.z;
    fmaValue0 = SHEN_FMA(fmaValue1, fmaValue1, fmaValue0);
    fmaValue0 = SHEN_FMA(fmaValue2, fmaValue2, fmaValue0);
    distance = fmaValue0;
}
        if (!(extent * extent > distance) || !(njCos(((int32_t)(yaw - cameraYaw))) > yawCone))
            continue;
        yawDelta = 0;
        entryCone = 0x8000;
        entryYaw = ((int32_t)(yaw));
        if ((entry->flags & 2U) && entry->useYaw) {
            entryYaw = entry->yaw;
            yawDelta = ((int32_t)(yaw)) - entryYaw;
            entryCone = ((int16_t)(entry->useYaw)) / 2;
        }
        facing = njCos(yawDelta);
        if (!(facing > njCos(entryCone)))
            continue;
        if (initial) {
            float score;
            Vector2 projected;
            ProjectWorldPointToScreen(&position, &projected);
            projected.x -= 320.0f;
            projected.y -= 240.0f;
            if (!(projected.x > -160.0f && projected.x < 160.0f && projected.y > -120.0f && projected.y < 120.0f))
                continue;
            score = projected.y * projected.y;
            score = __builtin_fmaf(projected.x, projected.x, score);
            if (bestDistance > score) {
                bestDistance = score;
                selected = position;
                selectedIndex = index;
            }
        } else {
            Vector3 delta;
            float score;
            uint32_t inputDelta;
            float alignment;
            Vector3 projected;
            Matrix4x4_TransformPoint(&(position), &(projected));
            {
    struct Vector3 initialValue2 = {0};
    initialValue2.x = projected.x - projectedTarget.x;
    initialValue2.y = projected.y - projectedTarget.y;
    initialValue2.z = projected.z - projectedTarget.z;
    delta = initialValue2;
}
            score = delta.y * delta.y;
            {
    float fmaValue0 = score;
    float fmaValue1 = delta.x;
    float fmaValue2 = delta.z;
    fmaValue0 = SHEN_FMA(fmaValue1, fmaValue1, fmaValue0);
    fmaValue0 = SHEN_FMA(fmaValue2, fmaValue2, fmaValue0);
    score = fmaValue0;
}
            if (!(score > 0.0009999999f && bestDistance > score))
                continue;
            inputDelta = (Shenmue_Atan2Fixed(delta.x, delta.y) - ((uint32_t)(desiredYaw))) & 0xffffU;
            njSin(-entryYaw);
            njCos(-entryYaw);
            alignment = njCos(((int32_t)(inputDelta)));
            if (!(alignment > directionCone))
                continue;
            if (alignment > narrowCone) {
                bestDistance = score;
                directionCone = narrowCone;
            } else if (nearbyDistance > score) {
                nearbyDistance = score;
            } else {
                score = -1.0f;
            }
            if (score > 0.0f) {
                selected = position;
                selectedIndex = index;
            }
        }
    }
    Matrix4x4_Pop(1);
    *target = selected;
    return selectedIndex;
}

void SRCH_ComputeSearchCameraPose(Vector3 *eye, Vector3 *target) {
    float distance;
    int32_t yaw;
    float cosine;
    float z;
    float blend;
    int32_t axis;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    mtwkGetCharaBonePosition(control->ryo, 0x2f, eye);
    distance = 2.1999998f;
    yaw = -((int32_t)(g_searchCameraReferenceYaw));
    eye->x = (&g_searchCameraReferenceTarget)->x - distance * njSin(yaw);
    eye->y += 0.14999999f;
    cosine = njCos(yaw);
    z = (&g_searchCameraReferenceTarget)->z;
    z = __builtin_fmaf(cosine, distance, z);
    eye->z = z;
    blend = 0.35f;
    for (axis = 0; axis < 3; ++axis) {
        const float delta = (&eye->x)[axis] - (&g_searchCameraReferenceTarget.x)[axis];
        float value = (&g_searchCameraReferenceTarget.x)[axis];
        value = __builtin_fmaf(blend, delta, value);
        (&eye->x)[axis] = value;
    }
    *target = g_searchCameraReferenceTarget;
}

int32_t SRCH_GetCameraEyeAndTarget(Vector3 *eye, Vector3 *target) {
    g_searchShakePhases[0] = 0;
    g_searchShakePhases[1] = 0;
    g_searchShakePhases[2] = 0;
    if (g_currentSearchState == 3) {
        SRCH_ComputeSearchCameraPose(eye, target);
        return 1;
    }
    eye->z = 0.0f;
    eye->y = 0.0f;
    eye->x = 0.0f;
    target->z = 0.0f;
    target->y = 0.0f;
    target->x = 0.0f;
    return 0;
}

void srchUpdate() {
    MapControlData *control;
    int16_t stickX;
    int16_t stickY;
    int16_t trigger;
    uint16_t held;
    uint16_t pressed;
    int32_t magnitudeX;
    int32_t magnitudeY;
    int32_t desiredYaw;
    uint8_t mask[32];
    if (!g_currentSearchState) {
        g_searchRetargetDelay = 0;
        g_searchCurrentIdentifier = -1;
        g_currentSearchState = 1;
        g_searchCameraWritesEnabled = 0;
    }
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    {
Character *const ryo = control->ryo;
    if (!ryo)
        return;
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    {
const InputSlot *const input = PADC_GetInput(((PadCaptureEntry *)(control->padCaptureEntry)));
    stickX = 0;
    stickY = 0;
    trigger = 0;
    held = 0;
    pressed = 0;
    if (input) {
        stickX = ((int16_t)(input->leftStickX - 128));
        stickY = ((int16_t)(128 - input->leftStickY));
        trigger = input->triggers[0];
        held = input->held;
        pressed = input->pressedPriority;
    }
    magnitudeX = stickX < 0 ? -stickX : stickX;
    magnitudeY = stickY < 0 ? -stickY : stickY;
    desiredYaw = -1;
    if (magnitudeX > 10 || magnitudeY > 10)
        desiredYaw = Shenmue_Atan2Fixed(((float)(stickX)), ((float)(stickY)));
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(ryo));

    CopyAndClearCollisionMaskBit(mask, MAPCTRL_GetCollisionMask(), 9);
    switch (g_currentSearchState) {
    case 1:
        if (g_searchRetargetDelay > 0) {
            --g_searchRetargetDelay;
        } else if (ryo->renderOpacity < 0.01f && trigger > 192 && !(((uint32_t)(desiredYaw)) & 0xffff0000U)) {
            CAME_GetEyePosition(&g_searchCameraEye);
            CAME_GetTargetPosition(&g_searchCameraTarget);
            g_searchCameraReferenceTarget = g_searchCameraTarget;
            g_searchCameraReferenceYaw =
                Shenmue_Atan2Fixed(g_searchCameraReferenceTarget.x - g_searchCameraEye.x, g_searchCameraReferenceTarget.z - g_searchCameraEye.z);
            g_searchCurrentIdentifier = SRCH_FindCandidate(&g_searchCameraEye, &g_searchCameraReferenceTarget, -1, g_searchCameraReferenceYaw, 1, mask);
            if (g_searchCurrentIdentifier >= 0) {
                g_searchCurrentIdentifier = -1 - g_searchCurrentIdentifier;
                g_currentSearchState = 2;
                g_searchPreviousGameState = CAME_GetPendingGameState();
                g_searchSavedAuthorState = !g_searchPreviousGameState ? CAME_GetAuthorGameState() : 0;
                ApplyPendingGameState(0);
                SetNewAuthorGameState(9);
                g_searchCameraWritesEnabled = 1;
                g_searchShakePhases[2] = 0;
                g_searchShakePhases[1] = 0;
                g_searchShakePhases[0] = 0;
                g_searchPreviousHelpToken = ((int8_t)(UI_GetDefaultHelp(1)));
                g_searchPreviousHelpButton = ((uint8_t)(UI_GetDefaultHelp(0)));
                UI_SetDefaultHelp(1, 0);
            }
        }
        break;
    case 2: {
        g_searchRetargetDelay = 0;
        g_currentSearchState = 3;
        {
const SearchEntry *const entry = g_searchEntries + (-1 - g_searchCurrentIdentifier);
        if (!(entry->flags & 2U) || !entry->useYaw) {
            CAME_GetEyePosition(&g_searchCameraEye);
            g_searchCameraReferenceYaw =
                Shenmue_Atan2Fixed(g_searchCameraReferenceTarget.x - g_searchCameraEye.x, g_searchCameraReferenceTarget.z - g_searchCameraEye.z);
        } else {
            g_searchCameraReferenceYaw = ((uint32_t)(entry->yaw));
        }
        g_searchSmoothingFactor = 0.0f;
        g_searchDistanceParameter = 20.0f;
        CHAR_SetWorldYaw(ryo, ((int32_t)(g_searchCameraReferenceYaw)));
        break;

}
}
    case 3: {
        float blend;
        Vector3 current;
        int32_t axis;
        if (g_searchDistanceParameter < 7.5f) {
            g_searchSmoothingFactor -= 0.06999999f;
            if (g_searchSmoothingFactor < 0.099999994f)
                g_searchSmoothingFactor = 0.099999994f;
        } else {
            g_searchSmoothingFactor += 0.06999999f;
            if (g_searchSmoothingFactor > 1.0f)
                g_searchSmoothingFactor = 1.0f;
        }
        g_searchDistanceParameter -= g_searchSmoothingFactor;
        if (g_searchDistanceParameter < 0.0f)
            g_searchDistanceParameter = 0.0f;
        SRCH_ComputeSearchCameraPose(&g_searchCameraEye, &g_searchCameraTarget);
        blend = 2.0f / (g_searchDistanceParameter + 2.0f);

        CAME_GetEyePosition(&current);
        for (axis = 0; axis < 3; ++axis) {
            const float delta = (&g_searchCameraEye.x)[axis] - (&current.x)[axis];
            float value = (&current.x)[axis];
            value = __builtin_fmaf(blend, delta, value);
            (&g_searchCameraEye.x)[axis] = value;
        }
        CAME_GetTargetPosition(&current);
        { int32_t axis = 0;
for (; axis < 3; ++axis) {
            const float delta = (&g_searchCameraTarget.x)[axis] - (&current.x)[axis];
            float value = (&current.x)[axis];
            value = __builtin_fmaf(blend, delta, value);
            (&g_searchCameraTarget.x)[axis] = value;
        }
}
        if (g_searchDistanceParameter > 0.0f)
            desiredYaw = -1;
        if (g_searchDistanceParameter < 6.5999994f && g_searchCurrentIdentifier < 0)
            g_searchCurrentIdentifier = -1 - g_searchCurrentIdentifier;
        switch (pressed & 0xf000U) {
        case 0x1000:
            desiredYaw = 0x8000;
            break;
        case 0x2000:
            desiredYaw = 0;
            break;
        case 0x4000:
            desiredYaw = 0x4000;
            break;
        case 0x5000:
            desiredYaw = 0x6000;
            break;
        case 0x6000:
            desiredYaw = 0x2000;
            break;
        case 0x8000:
            desiredYaw = 0xc000;
            break;
        case 0x9000:
            desiredYaw = 0xa000;
            break;
        case 0xa000:
            desiredYaw = 0xe000;
            break;
        }
        if (!(((uint32_t)(desiredYaw)) & 0xffff0000U)) {
            const int32_t candidate = SRCH_FindCandidate(&g_searchCameraEye, &g_searchCameraReferenceTarget, desiredYaw, g_searchCameraReferenceYaw, 0, mask);
            if (candidate >= 0) {
                g_searchCurrentIdentifier = -1 - candidate;
                g_currentSearchState = 2;
            }
        }
        if (g_searchDistanceParameter <= 0.0f) {
            if ((magnitudeX > 100 || magnitudeY > 100) && trigger < 10) {
                const int16_t previous = g_searchRetargetDelay;
                g_searchRetargetDelay = ((int16_t)(g_searchRetargetDelay + 1));
                if (previous > 5)
                    held |= 0x200U;
            } else {
                g_searchRetargetDelay = 0;
            }
        }
        if ((held & 0x200U) && trigger < 192)
            g_currentSearchState = 5;
        break;
    }
    case 4:
        g_searchSmoothingFactor = 0.0f;
        g_searchDistanceParameter = 15.0f;
        g_searchRetargetDelay = 0;
        if (g_searchCurrentIdentifier >= 0)
            g_searchCurrentIdentifier = -1 - g_searchCurrentIdentifier;
        g_currentSearchState = 3;
        break;
    case 5:
        CAME_SetConversationInactive(0);
        ApplyPendingGameState(g_searchPreviousGameState);
        SetNewAuthorGameState(g_searchSavedAuthorState);
        UI_SetDefaultHelp(g_searchPreviousHelpToken, g_searchPreviousHelpButton);
        g_searchCameraWritesEnabled = 0;
        g_searchRetargetDelay = 15;
        g_searchCurrentIdentifier = -1;
        g_currentSearchState = 1;
        break;
    default:
        g_currentSearchState = 0;
        break;
    }
    if (g_searchCameraWritesEnabled) {
        Vector3 eye;
        float shake;
        float wave;
        float value;
        g_searchShakePhases[1] += 0x222;
        g_searchShakePhases[2] += 0x16c;
        g_searchShakePhases[0] = (g_searchShakePhases[0] + 0x2d8U) & 0xffffU;

        shake = 0.005f;
        wave = njSin(((int32_t)(g_searchShakePhases[0])));
        value = g_searchCameraEye.x;
        value = __builtin_fmaf(shake, wave, value);
        eye.x = value;
        g_searchShakePhases[1] &= 0xffffU;
        wave = njSin(((int32_t)(g_searchShakePhases[1])));
        value = g_searchCameraEye.y;
        value = __builtin_fmaf(shake, wave, value);
        eye.y = value;
        g_searchShakePhases[2] &= 0xffffU;
        wave = njSin(((int32_t)(g_searchShakePhases[2])));
        value = g_searchCameraEye.z;
        value = __builtin_fmaf(shake, wave, value);
        eye.z = value;
        CAME_SetEyePosition(&eye);
        CAME_SetTargetPosition(&g_searchCameraTarget);
    }

}

}
}

void SRCH_ReadLockedCameraInput(int32_t *yaw, int32_t *pitch) {
    int8_t x;
    int8_t y;
    int32_t deltaX;
    int32_t deltaY;
    int32_t remainingX;
    int32_t remainingY;
    int32_t magnitudeX;
    int32_t magnitudeY;
    int32_t stepX;
    int32_t stepY;
    int32_t vertical;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    const InputSlot *const input = PADC_GetInput(((PadCaptureEntry *)(control->padCaptureEntry)));
    if (!input)
        return;
    x = ((int8_t)(input->leftStickX - 128));
    y = ((int8_t)(input->leftStickY - 128));
    deltaX = x - ((int8_t)(g_searchLockInputLatches[0]));
    deltaY = y - ((int8_t)(g_searchLockInputLatches[1]));
    if (!input->leftStickX || !input->leftStickY || deltaX * deltaX + deltaY * deltaY > 144) {
        g_searchLockInputLatches[0] = ((uint8_t)(x));
        g_searchLockInputLatches[1] = ((uint8_t)(y));
    }
    remainingX = ((int8_t)(g_searchLockInputLatches[0])) - ((int8_t)(g_searchLockInputLatches[2]));
    remainingY = ((int8_t)(g_searchLockInputLatches[1])) - ((int8_t)(g_searchLockInputLatches[3]));
    magnitudeX = remainingX < 0 ? -remainingX : remainingX;
    magnitudeY = remainingY < 0 ? -remainingY : remainingY;
    stepX = magnitudeX < 4 && remainingX ? (remainingX < 1 ? -1 : 1) : remainingX / 4;
    stepY = magnitudeY < 4 && remainingY ? (remainingY < 1 ? -1 : 1) : remainingY / 4;
    g_searchLockInputLatches[2] = ((uint8_t)(g_searchLockInputLatches[2] + stepX));
    g_searchLockInputLatches[3] = ((uint8_t)(g_searchLockInputLatches[3] + stepY));
    *yaw = -((int8_t)(g_searchLockInputLatches[2])) * 64;
    vertical = ((int8_t)(g_searchLockInputLatches[3])) * 64;
    *pitch = -(vertical * CAME_GetVerticalInputSign());
}

void SRCH_UpdateLockedCameraInput() {
    int32_t pitch = 0;
    int32_t yaw = 0;
    if (g_searchSelectedEntryFlags & 0x10U) {
        Vector3 eye;
        SRCH_ReadLockedCameraInput(&yaw, &pitch);
        g_searchLockEyeYaw = ((int16_t)(g_searchLockEyeYaw + yaw / 20));
        g_searchLockEyePitch = ((int16_t)(g_searchLockEyePitch + pitch / 20));

        SRCH_PolarToPosition(g_searchTargetDistance + g_searchLockEyeDistance, g_searchLockEyeYaw, g_searchLockEyePitch, &eye);
        CAME_SetEyePosition(&eye);
    }
}

void srchUpdateForCurrentDetected() {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    const InputSlot *const input = PADC_GetInput(((PadCaptureEntry *)(control->padCaptureEntry)));
    if (input) {
        if (input->pressedPriority & 0x400U)
            g_searchAPressedLatched = 1;
        if (input->pressedPriority & 0xf6c6U)
            g_searchAnyInputPressedLatched = 1;
    }
}

int32_t SRCH_CanSelectTarget(int32_t scripted) {
    const int32_t state = CAME_GetAuthorGameState();
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;
    if (!scripted) {
        if (state != 0 && state != 17 && state != 9)
            return 0;
    } else if (state != 17 || !ShouldRun()) {
        return 0;
    }
    return ryo != nullptr;
}

void SRCH_ReleaseLockOnCamera() {
    volatile uint8_t *const flags = ((volatile uint8_t *)(&g_searchLockOnFlags)) + 3;
    if (*flags & 0x80U) {
        *flags = ((uint8_t)(*flags & 0x7fU));
        *flags = ((uint8_t)(*flags & 0x7fU));
        *flags = ((uint8_t)(*flags & 0xbfU));
        *flags = ((uint8_t)(*flags & 0xdfU));
        if (g_currentSearchState == 2 || g_currentSearchState == 3 || g_currentSearchState == 4 || g_currentSearchState == 5)
            UI_SetDefaultHelp(g_searchPreviousHelpToken, g_searchPreviousHelpButton);
        g_currentSearchState = 0;
        g_searchCurrentIdentifier = -1;
    }
    g_searchAPressedLatched = 0;
    g_searchAnyInputPressedLatched = 0;
}

int32_t SRCH_ExecuteCommand(int32_t command) {
    int32_t result = -1;
    if (command == 2) {
        if (g_currentSearchState == 2 || g_currentSearchState == 3 || g_currentSearchState == 4 || g_currentSearchState == 5)
            UI_SetDefaultHelp(g_searchPreviousHelpToken, g_searchPreviousHelpButton);
        g_currentSearchState = 0;
        g_searchCurrentIdentifier = -1;
        g_searchAnyInputPressedLatched = 0;
        g_searchAPressedLatched = 0;
        result = 0;
    } else if (command == 3) {
        result = g_searchCurrentIdentifier;
        if (result < 0 && (g_currentSearchState == 2 || g_currentSearchState == 3 || g_currentSearchState == 4))
            result = -1 - g_searchCurrentIdentifier;
    } else {
        int32_t selected;
        srchUpdateForCurrentDetected();
        selected = g_searchPendingSelectedIdentifier;
        if (!(g_searchLockOnFlags & 0x80000000U)) {
            srchUpdate();
            if ((command == 1 || g_searchAPressedLatched) && SRCH_CanSelectTarget(0) && srchUpdateLockOnCamTargetPosRot()) {
                const int32_t target = g_searchPendingSelectedIdentifier;
                g_searchAnyInputPressedLatched = 0;
                g_searchAPressedLatched = 0;
                if (!g_searchSelectedEntryType && (g_searchSelectedEntryFlags & 4U)) {
                    srchComputeCameraForLockOnObject();
                } else {
                    g_searchPendingSelectedIdentifier = -1;
                    result = target;
                }
            }
        } else if (!g_searchLockCameraPhase) {
            if (srchUpdateLockOnCam())
                ++g_searchLockCameraPhase;
        } else if (g_searchLockCameraPhase == 1) {
            g_searchLockOnFlags |= 0x40000000U;
            g_searchPendingSelectedIdentifier = -1;
            g_searchLockCameraPhase = 2;
            result = selected;
        } else if (g_searchLockCameraPhase == 2) {
            SRCH_UpdateLockedCameraInput();
            if (g_searchAnyInputPressedLatched)
                ++g_searchLockCameraPhase;
        } else if (g_searchLockCameraPhase == 3) {
            g_currentSearchState = 4;
            g_searchLockOnFlags &= 0x1fffffffU;
            g_searchAnyInputPressedLatched = 0;
            g_searchAPressedLatched = 0;
        }
    }
    return result;
}

void SRCH_InitEx(SHEN_CONST SearchEntry *entries) {
    g_searchLockOnFlags &= ~0x80000000U;
    g_searchLockOnFlags &= ~0x40000000U;
    g_searchLockOnFlags &= ~0x20000000U;
    g_searchEntries = entries;
    g_searchPendingSelectedIdentifier = -1;
    g_searchCandidateYawConeWidth = 0x6aaa;
    g_maxCharacterSearchExtent = 2.5f;
    g_fallbackSearchExtent = 2.5f;
    g_searchTargetDistance = 0.59999996f;
    g_searchAnyInputPressedLatched = 0;
    g_searchAPressedLatched = 0;
    g_currentSearchState = 0;
    g_searchCurrentIdentifier = -1;
}

#if SHENMUE_IS_DEMO
void SRCH_SetSearchTargetDistance(float value) {
    g_searchTargetDistance = value;
}
#endif

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/srch_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/came_dc.h"
#include "s1/motion_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include <mathf.h>
#if SHENMUE_IS_DEMO
uint16_t g_searchSelectedEntryFlags = 0;
Vector3 g_searchLockTargetPosition = SHEN_ZERO;
int32_t g_searchTargetYaw = 0;
int32_t g_searchTargetPitch = 0;
#else
SearchLockSelection g_searchLockSelection = SHEN_ZERO;
#endif
Vector3 g_searchCameraAnchor = SHEN_ZERO;
int32_t g_searchCameraAnchorYaw = 0;
int32_t g_searchCameraAnchorPitch = 0;
int32_t g_searchLockEyeYaw = 0;
int32_t g_searchLockEyePitch = 0;
float g_searchLockEyeDistance = 0.0f;
float g_searchLockEyeVelocity = 0.0f;
int32_t g_searchLockTargetYaw = 0;
int32_t g_searchLockTargetPitch = 0;
float g_searchLockTargetDistance = 0.0f;
float g_searchLockTargetVelocity = 0.0f;

#if SHENMUE_IS_S1
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/input_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/ui_state_retail_dc.h"

#if defined(SHENMUE_S1_SHC)

#pragma inline(SRCH_ClearLockOnFlags)
static void SRCH_ClearLockOnFlags() {
    ((SearchLockFlagBits *)&g_searchLockOnFlags)->active = 0;
    ((SearchLockFlagBits *)&g_searchLockOnFlags)->selected = 0;
    ((SearchLockFlagBits *)&g_searchLockOnFlags)->bit29 = 0;
}
#endif

void SRCH_InitEx(SHEN_CONST SearchEntry *entries) {
#if defined(SHENMUE_S1_SHC)
    SRCH_ClearLockOnFlags();
#else
    volatile uint8_t *const flags = ((volatile uint8_t *)(&g_searchLockOnFlags)) + 3;
    *flags = ((uint8_t)(*flags & 0x7fU));
    *flags = ((uint8_t)(*flags & 0xbfU));
    *flags = ((uint8_t)(*flags & 0xdfU));
#endif
    g_searchEntries = entries;
    g_searchEntrySelectorFilter = -1;
    g_searchLockSelection.pendingSelectedIdentifier = -1;
    g_searchCandidateYawConeWidth = 0x6aaa;
    g_maxCharacterSearchExtent = 2.5f;
    g_fallbackSearchExtent = 2.5f;
    g_searchTargetDistance = 0.59999997f;
    g_searchAnyInputPressedLatched = 0;
    g_searchAPressedLatched = 0;
    g_currentSearchState = 0;
#if SHENMUE_SRCH_TRACK_FOCUS
    g_searchCurrentIdentifier = -1;
#endif
    g_searchCandidateId = -1;
    g_searchPendingExplicitMapInfoId = 0;
    g_searchAccumulatedOffset = g_searchCameraTransitionActive = 0;
    g_searchTemporaryFocusedCharacter = 0;
#if SHENMUE_SRCH_TRACK_FOCUS
    {
        const int32_t phase = 0;
        g_searchFocusedAction = nullptr;
        g_searchFocusPhase = phase;
        SetScenarioFlagOrStat(15, 7, phase);
    }
#endif
}

void SRCH_SetPendingSelectedIdentifier(int32_t identifier) {
#if defined(SHENMUE_S1_SHC)

    g_searchEntrySelectorFilter = identifier;
#else
    g_searchLockSelection.pendingSelectedIdentifier = identifier;
#endif
}

void SRCH_SetPendingExplicitMapInfoId(int32_t identifier) {
    g_searchPendingExplicitMapInfoId = identifier;
}

#if defined(SHENMUE_S1_SHC)
void SRCH_SetCandidateYawConeWidth(float value) {
    g_searchCandidateYawConeWidth = (int16_t)value;
}
#endif

void SRCH_SetPrimaryCharacterSearchExtent(float value) {
    g_maxCharacterSearchExtent = value;
}

void SRCH_SetFallbackCharacterSearchExtent(float value) {
    g_fallbackSearchExtent = value;
}

void SRCH_SetTargetDistance(float value) {
    g_searchTargetDistance = value;
}

void SRCH_ReleaseLockOnCamera() {
#if defined(SHENMUE_S1_SHC)
    SearchLockFlagBits *const flags = ((SearchLockFlagBits *)&g_searchLockOnFlags);
    if (flags->active) {
        flags->active = 0;
        SRCH_ClearLockOnFlags();
#else
    volatile uint8_t *const flags = ((volatile uint8_t *)(&g_searchLockOnFlags)) + 3;
    if (*flags & 0x80U) {
        *flags = ((uint8_t)(*flags & 0x7fU));
        *flags = ((uint8_t)(*flags & 0x7fU));
        *flags = ((uint8_t)(*flags & 0xbfU));
        *flags = ((uint8_t)(*flags & 0xdfU));
#endif
        SRCH_ExecuteCommand(2);
    }
    g_searchAnyInputPressedLatched = 0;
    g_searchAPressedLatched = 0;
}

#if defined(SHENMUE_S1_SHC)
int32_t SRCH_GetPendingSelectedTarget(Vector3 *position) {
    *position = g_searchLockSelection.lockTargetPosition;
    return g_searchLockSelection.pendingSelectedIdentifier;
}
#endif

int32_t SRCH_ExecuteCommand(int32_t command) {
    int32_t result = -1;
    if (command == 2) {
        switch (g_currentSearchState) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            UI_SetDefaultHelp(g_searchPreviousHelpToken, g_searchPreviousHelpButton);
            break;
        }
        g_currentSearchState = 0;
        g_searchCandidateId = -1;
        g_searchTemporaryFocusedCharacter = 0;
        g_searchAPressedLatched = g_searchAnyInputPressedLatched = 0;
        return 0;
    }
    if (command == 3) {
        int32_t candidate = g_searchCandidateId;
        if (candidate < 0) {
            switch (g_currentSearchState) {
            case 2:
            case 3:
            case 5:
                candidate = -1 - candidate;
                break;
            default:
                candidate = -1;
                break;
            }
        }
        return candidate;
    }
    if (command == 6)
        return g_searchTemporaryFocusedCharacter;
    if (command != -1 && command != 1)
        return 0;

    g_searchTickCount = ((int32_t)(((uint32_t)(g_searchTickCount)) + 1U));
    if (command == 1)
        g_searchUpdatesThisFrame = ((int32_t)(((uint32_t)(g_searchUpdatesThisFrame)) + 1U));
    if (!(((const int8_t *)(&g_searchLockOnFlags))[3] & 0x80)) {
        if (g_searchTickCount > 1) {
            if (command == 1) {
                if (g_searchUpdatesThisFrame > 1) {
                    command = 0;
                    result = g_searchCachedFocused;
                }
            } else if (((int32_t)(((uint32_t)(g_searchTickCount)) - g_searchUpdatesThisFrame)) > 1) {
                command = 0;
                result = g_searchCachedUpdateResult;
            }
        } else {
            switch (g_currentSearchState) {
            case 2:
            case 3:
            case 5:
                srchUpdateForCurrentDetected();
                break;
            default:
                g_searchAPressedLatched = g_searchAnyInputPressedLatched = 0;
                break;
            }
            srchUpdate();
        }
        if (command) {
            if ((command == 1 || g_searchAPressedLatched) && SRCH_CanSelectTarget(0) && srchUpdateLockOnCamTargetPosRot()) {
                if (command != 1) {
                    PlayerStatsPages *const pages = &g_playerStats.pages;
                    g_searchAPressedLatched = g_searchAnyInputPressedLatched = 0;
                    if (!++pages->searchSelectCount)
                        --pages->searchSelectCount;
                }
                if (g_searchLockSelection.selectedEntryType != 1 && g_searchLockSelection.selectedEntryType != -2) {
                    result = g_searchLockSelection.pendingSelectedIdentifier;
                    g_searchLockSelection.pendingSelectedIdentifier = -1;
                } else {
                    srchComputeCameraForLockOnObject();
                }
            }
            if (command == 1)
                g_searchCachedFocused = result;
            else
                g_searchCachedUpdateResult = result;
        }
    } else if (g_searchTickCount > 1) {
        result = g_searchCachedResult;
    } else {
        srchUpdateForCurrentDetected();
        switch (g_searchLockCameraPhase) {
        case 0:
            if (srchUpdateLockOnCam())
                ++g_searchLockCameraPhase;
            break;
        case 1: {
#if defined(SHENMUE_S1_SHC)
            ((uint8_t *)&g_searchLockOnFlags)[3] |= 0x40U;
#else
            volatile uint8_t *const flags = ((volatile uint8_t *)(&g_searchLockOnFlags)) + 3;
            *flags = ((uint8_t)(*flags | 0x40U));
#endif
            result = g_searchLockSelection.pendingSelectedIdentifier;
            g_searchLockSelection.pendingSelectedIdentifier = -1;
            ++g_searchLockCameraPhase;
            break;
        }
        case 2:
            if (g_searchAnyInputPressedLatched)
                ++g_searchLockCameraPhase;
            break;
        case 3: {
#if defined(SHENMUE_S1_SHC)
            ((uint8_t *)&g_searchLockOnFlags)[3] &= 0x7fU;
            g_currentSearchState = 5;
            SRCH_ClearLockOnFlags();
#else
            volatile uint8_t *const flags = ((volatile uint8_t *)(&g_searchLockOnFlags)) + 3;
            *flags = ((uint8_t)(*flags & 0x7fU));
            g_currentSearchState = 5;
            *flags = ((uint8_t)(*flags & 0x7fU));
            *flags = ((uint8_t)(*flags & 0xbfU));
            *flags = ((uint8_t)(*flags & 0xdfU));
#endif
            g_searchAPressedLatched = g_searchAnyInputPressedLatched = 0;
            break;
        }
        }
        g_searchCachedResult = result;
    }
    return result;
}

void srchComputeCameraForLockOnObject() {
    Vector3 direction;
    Vector3 eye;
    Vector3 target;
    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    g_searchCameraAnchorYaw = g_searchLockSelection.targetYaw;
    g_searchCameraAnchorPitch = g_searchLockSelection.targetPitch;
    g_searchCameraAnchor = g_searchLockSelection.lockTargetPosition;
    (&direction)->x = (&g_searchCameraAnchor)->x - (&target)->x;
    (&direction)->y = (&g_searchCameraAnchor)->y - (&target)->y;
    (&direction)->z = (&g_searchCameraAnchor)->z - (&target)->z;
    g_searchLockTargetDistance = SRCH_VectorToAngles(&direction, &g_searchLockTargetYaw, &g_searchLockTargetPitch);
    g_searchLockTargetYaw = ((int16_t)(g_searchLockTargetYaw - g_searchCameraAnchorYaw));
    g_searchLockTargetPitch = ((int16_t)(g_searchLockTargetPitch - g_searchCameraAnchorPitch));
    (&direction)->x = (&g_searchCameraAnchor)->x - (&eye)->x;
    (&direction)->y = (&g_searchCameraAnchor)->y - (&eye)->y;
    (&direction)->z = (&g_searchCameraAnchor)->z - (&eye)->z;
    g_searchLockEyeDistance = SRCH_VectorToAngles(&direction, &g_searchLockEyeYaw, &g_searchLockEyePitch);
    g_searchLockEyeDistance = !(0.0f > g_searchLockEyeDistance - g_searchTargetDistance) ? g_searchLockEyeDistance - g_searchTargetDistance : 0.0f;
    g_searchLockEyeYaw = ((int16_t)(g_searchLockEyeYaw - g_searchCameraAnchorYaw));
    g_searchLockEyePitch = ((int16_t)(g_searchLockEyePitch - g_searchCameraAnchorPitch));
    ((uint8_t *)(&g_searchLockOnFlags))[3] |= 0x80U;
    g_searchLockTargetVelocity = 0.0f;
    g_searchLockEyeVelocity = 0.0f;
    g_searchLockCameraPhase = 0;
}
#else
void srchComputeCameraForLockOnObject() {
    Vector3 direction;
    float distance;
    Vector3 eye;
    Vector3 target;
    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    g_searchCameraAnchorYaw = g_searchTargetYaw;
    g_searchCameraAnchorPitch = g_searchTargetPitch;
    g_searchCameraAnchor = g_searchLockTargetPosition;
    direction.x = g_searchLockTargetPosition.x - target.x;
    direction.y = g_searchLockTargetPosition.y - target.y;
    direction.z = g_searchLockTargetPosition.z - target.z;
    g_searchLockTargetDistance = SRCH_VectorToAngles(&direction, &g_searchLockTargetYaw, &g_searchLockTargetPitch);
    g_searchLockTargetYaw = ((int16_t)(g_searchLockTargetYaw - g_searchCameraAnchorYaw));
    g_searchLockTargetPitch = ((int16_t)(g_searchLockTargetPitch - g_searchCameraAnchorPitch));
    direction.x = g_searchCameraAnchor.x - eye.x;
    direction.y = g_searchCameraAnchor.y - eye.y;
    direction.z = g_searchCameraAnchor.z - eye.z;
    distance = SRCH_VectorToAngles(&direction, &g_searchLockEyeYaw, &g_searchLockEyePitch) - g_searchTargetDistance;
    g_searchLockEyeDistance = distance < 0.0f ? 0.0f : distance;
    g_searchLockEyeYaw = ((int16_t)(g_searchLockEyeYaw - g_searchCameraAnchorYaw));
    g_searchLockEyePitch = ((int16_t)(g_searchLockEyePitch - g_searchCameraAnchorPitch));
    g_searchLockOnFlags |= 0x80000000U;
    g_searchLockInputLatches[1] = 0;
    g_searchLockInputLatches[0] = 0;
    g_searchLockInputLatches[3] = 0;
    g_searchLockInputLatches[2] = 0;
    g_searchLockTargetVelocity = 0.0f;
    g_searchLockCameraPhase = 0;
    g_searchLockEyeVelocity = g_searchLockTargetVelocity;
}
#endif

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/srch_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/player_control_dc.h"
#include "s1/input_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
Character *g_searchLockTargetCharacter = nullptr;
int32_t g_searchBlockedByCycleObject = 0;
SHEN_ARRAY(Vector3, 6, g_searchCharacterCameraHistory) = SHEN_ZERO;
int16_t g_searchRetargetDelay = 0;
int16_t g_searchStateFlag = 0;
float g_searchDistanceParameter = 0.0f;
float g_searchSmoothingFactor = 0.0f;
uint16_t g_searchDirectionInputLatched = 0;
uint16_t g_searchLastProcessedDirectionInput = 0;
int32_t g_searchPreviousGameState = 0;
int32_t g_searchSavedAuthorState = 0;

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/collision_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/initialization_dc.h"
#include <string.h>
#include "common/matrix_stack_dc.h"
#include "s1/hlib_dc.h"
#include "s1/timing_dc.h"
#include "s1/motion_information_dc.h"
#include "s1/task/mbst_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/char_retail_dc.h"

#define SHENMUE_SRCH_STATE(name) name

#undef SHENMUE_SRCH_STATE

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_DEMO
int32_t srchUpdateLockOnCamTargetPosRot() {
    int32_t identifier;
    const SearchEntry *entry;
    g_searchPendingSelectedIdentifier = -1;
    identifier = g_searchCurrentIdentifier;
    if (identifier < 0)
        return 0;
    entry = g_searchEntries + identifier;
    g_searchPendingSelectedIdentifier = ((int32_t)(entry->name));
    g_searchSelectedEntryFlags = entry->flags;
    if (entry->attachmentType == -1) {
        g_searchSelectedEntryType = 0;
        g_searchLockTargetPosition = entry->position;
    } else {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        Character *const character = CHID_Find(control->scenarioTask, entry->name);
        if (!character)
            return 0;
        g_searchSelectedEntryType = entry->attachmentType;
        CHAR_GetPosition(character, &g_searchLockTargetPosition);
        g_searchLockTargetPosition.x += entry->position.x;
        g_searchLockTargetPosition.y += entry->position.y;
        g_searchLockTargetPosition.z += entry->position.z;
    }
    if (!(g_searchSelectedEntryFlags & 8U)) {
        Vector3 eye;
        Vector3 direction;
        CAME_GetEyePosition(&eye);
        direction.x = g_searchLockTargetPosition.x - eye.x;
        direction.y = g_searchLockTargetPosition.y - eye.y;
        direction.z = g_searchLockTargetPosition.z - eye.z;
        SRCH_VectorToAngles(&direction, &g_searchTargetYaw, &g_searchTargetPitch);
    } else {
        g_searchTargetYaw = -entry->yaw;
        g_searchTargetPitch = 0;
    }
    return 1;
}
#endif

int32_t srchUpdateLockOnCam() {
    Vector3 eye;
    Vector3 target;
#if SHENMUE_IS_S1
    int32_t complete;
    complete = 0;
    if (g_searchLockEyeDistance < 0.02f)
        complete = 1;
    SRCH_DecayCameraDistance(&g_searchLockEyeDistance, &g_searchLockEyeVelocity, 0.125f, 0.099999995f);
    SRCH_DecayCameraDistance(&g_searchLockTargetDistance, &g_searchLockTargetVelocity, 0.125f, 0.099999995f);
#else
    const bool complete = 0.02f > g_searchLockEyeDistance;
    constexpr float coefficient = 0.099999995f;
    constexpr float weight = 0.125f;
    SRCH_DecayCameraDistance(&g_searchLockEyeDistance, &g_searchLockEyeVelocity, coefficient, weight);
    SRCH_DecayCameraDistance(&g_searchLockTargetDistance, &g_searchLockTargetVelocity, coefficient, weight);
#endif
    g_searchLockEyeYaw = ((int16_t)(g_searchLockEyeYaw + -g_searchLockEyeYaw / 20));
    g_searchLockEyePitch = ((int16_t)(g_searchLockEyePitch + -g_searchLockEyePitch / 20));
    g_searchLockTargetYaw = ((int16_t)(g_searchLockTargetYaw + -g_searchLockTargetYaw / 20));
    g_searchLockTargetPitch = ((int16_t)(g_searchLockTargetPitch + -g_searchLockTargetPitch / 20));
    SRCH_PolarToPosition(g_searchTargetDistance + g_searchLockEyeDistance, g_searchLockEyeYaw, g_searchLockEyePitch, &eye);
    SRCH_PolarToPosition(g_searchLockTargetDistance, g_searchLockTargetYaw, g_searchLockTargetPitch, &target);
    CAME_SetEyePosition(&eye);
    CAME_SetTargetPosition(&target);
    return complete;
}

#if SHENMUE_IS_S1
int32_t srchUpdateLockOnCamTargetPosRot() {
    SearchLockSelection *const selection = &g_searchLockSelection;
    int32_t identifier;
    const SearchEntry *entry;
    Vector3 direction;
    Vector3 eye;
    selection->pendingSelectedIdentifier = -1;
    identifier = g_searchCandidateId;
    if (identifier < 0)
        return 0;
    entry = g_searchEntries + identifier;
    selection->pendingSelectedIdentifier = ((int32_t)(entry->name));
    selection->selectedEntryFlags = ((uint8_t)(entry->flags));
    selection->selectedEntryType = entry->attachmentType;
    if (entry->attachmentType < 0) {
        selection->lockTargetPosition = entry->position;
    } else {
        Character *const character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, entry->name);
        if (!character)
            return 0;
        CHAR_GetPosition(character, &selection->lockTargetPosition);
        selection->lockTargetPosition.x += entry->position.x;
        selection->lockTargetPosition.y += entry->position.y;
        selection->lockTargetPosition.z += entry->position.z;
    }
    CAME_GetEyePosition(&eye);
    direction.x = selection->lockTargetPosition.x - eye.x;
    direction.y = selection->lockTargetPosition.y - eye.y;
    direction.z = selection->lockTargetPosition.z - eye.z;
    SRCH_VectorToAngles(&direction, &selection->targetYaw, &selection->targetPitch);
    return 1;
}

void srchUpdateForCurrentDetected() {
    const InputSlot *const input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    if (input) {
        if (input->pressedPriority & 0x400U)
            g_searchAPressedLatched = 1;
        if (input->pressedPriority & 0xf6c6U)
            g_searchAnyInputPressedLatched = 1;
    }
}
#endif

float SRCH_VectorToAngles(const Vector3 *direction, int32_t *yaw, int32_t *pitch) {
    const float length = njScalor(direction);
    if (length > 0.001f) {
#if SHENMUE_IS_S1
        *yaw = -((int16_t)(Shenmue_Atan2Fixed(direction->x, -direction->z)));
#else
        *yaw = -((int16_t)(ArcTan2Fixed(direction->x, -direction->z)));
#endif
        *pitch = ((int16_t)(ArcSinFixed(direction->y / length)));
    } else {
        *yaw = 0;
        *pitch = 0;
    }
    return length;
}

void SRCH_DecayCameraDistance(float *distance, float *velocity, float coefficient, float weight) {
    float current;
    float previous;
    float step;
    current = *distance;
    previous = *velocity;
    if (0.01f > current)
        return;
    step = coefficient * current;
    if (step - previous > 0.0f)
        step = SHEN_FMA(previous, 1.0f - weight, weight * step);
    if (0.01f > step)
        step = 0.01f;
    if (step > current)
        step = current;
    if (step > 0.299999983f)
        step = 0.299999983f;
    *distance = *distance - step;
    *velocity = step;
}

#if SHENMUE_IS_S1
int32_t SRCH_CanSelectTarget(int32_t scripted) {
    int32_t state;
    int32_t token;
    state = CAME_GetAuthorGameState();
    token = HLib_GetTaskDataForTask(g_mapControlTask)->taskToken;
    if (!scripted) {
        if (state == 0 || state == 17 || state == 9) {
            if (token)
                return 1;
        }
    } else if (state == 17 && ShouldRun() && token) {
        return 1;
    }
    return 0;
}
#endif

void SRCH_PolarToPosition(float distance, int32_t yaw, int32_t pitch, Vector3 *position) {
    position->x = 0.0f;
    position->y = 0.0f;
    position->z = distance;
    UnitCurrentMatrix();
    Matrix4x4_preTranslate(g_searchCameraAnchor.x, g_searchCameraAnchor.y, g_searchCameraAnchor.z);
    Matrix4x4_RotateAroundY_Wrapper(((int16_t)(yaw + g_searchCameraAnchorYaw)));
    Matrix4x4_RotateAroundX_Wrapper(((int16_t)(pitch + g_searchCameraAnchorPitch)));
    Matrix4x4_TransformPoint(position, position);
    Matrix4x4_Pop(1);
}

#endif
#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#define SHENMUE_SRCH_STATE(name) name

int16_t AbsAngle16(int32_t angle) {
    const uint16_t value = ((uint16_t)(angle));
    return ((int16_t)(value <= 0x8000U ? value : -((int16_t)(value))));
}

int32_t srchGetTransformedEntityPosition(Vector3 *position, const Vector3 *origin) {
    int32_t result = -1;
    const SearchEntry *entry = g_searchEntries;
    const MapControlData *control;
    Character *character;
    int32_t index;
    if (!entry || !g_searchPendingExplicitMapInfoId)
        return result;
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    character = CHID_Find(control->scenarioTask, g_searchPendingExplicitMapInfoId);
    if (character && !CHAR_IsActive(character))
        character = nullptr;
    for (index = 0; ((int16_t)(entry->flags)) >= 0; ++entry, ++index) {
        if (g_searchEntrySelectorFilter >= 0 && g_searchEntrySelectorFilter != ((uint8_t)(entry->flags)))
            continue;
        if (entry->name != g_searchPendingExplicitMapInfoId)
            continue;
        if (entry->attachmentType < 0) {
            (*position) = entry->position;
            result = index;
            break;
        }
        if (!character)
            continue;
        CHAR_GetPosition(character, position);
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(position->x, position->y, position->z);
        if (entry->useYaw) {
            Vector3i euler;
            CHAR_GetWorldRotation(character, &euler);
            Matrix4x4_SetViewMatrixFromEuler(euler.x, euler.y, euler.z);
        } else {
            position->x -= origin->x;
            position->z -= origin->z;
            Matrix4x4_RotateAroundY_Wrapper(ArcTan2Fixed(position->x, position->z) & 0xffffU);
        }
        Matrix4x4_preTranslate(entry->position.x, entry->position.y, entry->position.z);
        GetTranslation(position);
        Matrix4x4_Pop(1);
        result = index;
        break;
    }
    g_searchPendingExplicitMapInfoId = 0;
    return result;
}

int32_t FindCandidateInWorldOrScreen(const Vector3 *cameraPoint, Vector3 *position, const Vector3 *yawReference, const Vector3 *origin, int16_t searchCenterYaw,
    int16_t cameraYaw, bool screenSpace) {
    int32_t result;
    const SearchEntry *entry = g_searchEntries;
    float coneDot;
    float outerDot;
    float innerDot;
    float maxDistance;
    float secondaryDistance;
    Vector3 candidate;
    Vector3 viewPosition;
    Vector3 viewCandidate;
    Vector2 screen;
    int32_t euler[3];
    Matrix4x4 view;
    volatile float yawX;
    float yawZ;
    volatile float turnX;
    volatile float turnZ;
    int32_t index;
    result = -1;
    if (!entry)
        return -1;
    Matrix4x4_Push(nullptr);
    coneDot = CosFixed(g_searchCandidateYawConeWidth / 2);
    outerDot = CosFixed(0x2aaa);
    innerDot = CosFixed(0x888);
    if (screenSpace) {
        maxDistance = 9999999.0f;
        UpdateWorldToScreenMatrix(640.0f, 480.0f);
    } else {
        maxDistance = 1.0f;
        secondaryDistance = 1.0f;
        CAME_CopyViewMatrix(&view);
        LoadMatrix(&view);
        Matrix4x4_TransformPoint(position, &viewPosition);
    }
    for (index = 0; ((int16_t)(entry->flags)) >= 0; ++entry, ++index) {
        float extent;
        uint16_t candidateYaw;
        float x;
        float y;
        float z;
        float distance;
        float directionDot;
        if (g_searchEntrySelectorFilter >= 0 && g_searchEntrySelectorFilter != ((uint8_t)(entry->flags)))
            continue;
        if (entry->attachmentType < 0) {
            candidate = entry->position;
            extent = g_fallbackSearchExtent;
        } else {
            Character *const character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, entry->name);
            if (!character || !CHAR_IsActive(character) || !CHAR_HasMotionFlags(character, 0) || CHAR_GetOpacity(character) < 0.01f)
                continue;
            CHAR_GetPosition(character, &candidate);
            extent = g_maxCharacterSearchExtent;
            Matrix4x4_Push(nullptr);
            UnitCurrentMatrix();
            Matrix4x4_preTranslate(candidate.x, candidate.y, candidate.z);
            if (entry->useYaw) {
                CHAR_GetWorldRotation(character, ((Vector3i *)(&euler[0])));
                Matrix4x4_SetViewMatrixFromEuler(euler[0], euler[1], euler[2]);
            } else {
                turnX = candidate.x - origin->x;
                turnZ = candidate.z - origin->z;
                Matrix4x4_RotateAroundY_Wrapper(ArcTan2Fixed(turnX, turnZ) & 0xffffU);
            }
            Matrix4x4_preTranslate(entry->position.x, entry->position.y, entry->position.z);
            GetTranslation(&candidate);
            Matrix4x4_Pop(1);
        }
        if (candidate.y < origin->y || candidate.y > origin->y + 2.5f)
            continue;
        yawX = yawReference->x - candidate.x;
        yawZ = yawReference->z - candidate.z;
        candidateYaw = ArcTan2Fixed(yawX, yawZ) & 0xffffU;
        if (coneDot > CosFixed(candidateYaw - cameraYaw))
            continue;
        if (entry->useYaw) {
            if (CosFixed(candidateYaw - entry->yaw) < CosFixed(((int16_t)(entry->useYaw)) / 2))
                continue;
        }
        x = candidate.x - cameraPoint->x;
        y = candidate.y - cameraPoint->y;
        z = candidate.z - cameraPoint->z;
        distance = SHEN_FMA(z, z, SHEN_FMA(x, x, y * y));
        if (screenSpace && distance > extent * extent)
            continue;
        if (screenSpace) {
            ProjectWorldPointToScreen(&candidate, &screen);
            screen.x -= 320.0f;
            screen.y -= 240.0f;
            if (screen.x > -180.0f && screen.x < 180.0f && screen.y > -140.0f && screen.y < 140.0f) {
                distance = SHEN_FMA(screen.x, screen.x, screen.y * screen.y);
                if (maxDistance > distance) {
                    maxDistance = distance;
                    (*position) = candidate;
                    result = index;
                }
            }
        } else {
            Matrix4x4_TransformPoint(&candidate, &viewCandidate);
            distance = SHEN_FMA(viewPosition.z - viewCandidate.z, viewPosition.z - viewCandidate.z,
                SHEN_FMA(viewPosition.x - viewCandidate.x, viewPosition.x - viewCandidate.x,
                    (viewPosition.y - viewCandidate.y) * (viewPosition.y - viewCandidate.y)));
            if (distance > 0.0009999999f && maxDistance > distance) {
                directionDot = CosFixed((ArcTan2Fixed(viewPosition.x - viewCandidate.x, viewPosition.y - viewCandidate.y) - searchCenterYaw) & 0xffffU);
                if (directionDot > outerDot) {
                    if (directionDot > innerDot) {
                        maxDistance = distance;
                        outerDot = innerDot;
                    } else if (secondaryDistance > distance) {
                        secondaryDistance = distance;
                    } else {
                        distance = -1.0f;
                    }
                    if (distance > 0.0f) {
                        (*position) = candidate;
                        result = index;
                    }
                }
            }
        }
    }
    Matrix4x4_Pop(1);
    return result;
}

bool IsOutsideViewCone(const Vector3 *destination, const Vector3 *source) {
    float x;
    float z;
    float scalar;
    Vector3 point;
    x = destination->x - source->x;
    z = destination->z - source->z;
    scalar = 0.1499999911f / SHEN_SQRT(SHEN_FMA(x, x, z * z));
    z *= scalar;
    x *= scalar;
    point.x = source->x - z;
    point.y = source->y;
    point.z = source->z + x;
    if (coneCheck(destination, &point))
        return true;
    point.x = source->x + z;
    point.z = source->z - x;
    if (coneCheck(destination, &point))
        return true;
    return false;
}

uint32_t srchFindClosestCharacterToScreenCenter(Vector3 *worldStart, const Vector3 *destination) {
    int32_t maxDistance;
    int32_t distance;
    const uint32_t *characters;
    uint32_t name;
    Character *character;
    Vector2 screen;
    g_searchTemporaryFocusedCharacter = 0;
    if ((characters = SCEN_GetSearchCharacters()) != nullptr) {
        maxDistance = 99999999;
        Matrix4x4_Push(nullptr);
        UpdateWorldToScreenMatrix(640.0f, 480.0f);
        while ((name = *characters++) != 0) {
            if ((character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name)) != nullptr) {
                mtwkGetCharaBonePosition(character, 0x2f, worldStart);
                worldStart->y += 0.049999998f;
                if (IsOutsideViewCone(destination, worldStart))
                    continue;
                ProjectWorldPointToScreen(worldStart, &screen);
                screen.x -= 320.0f;
                screen.y -= 240.0f;
                if (!(screen.x > -180.0f && screen.x < 180.0f && screen.y > -140.0f && screen.y < 140.0f))
                    continue;
                distance = (int32_t)SHEN_FMA(screen.x, screen.x, screen.y * screen.y);
                if (distance >= maxDistance)
                    continue;
                maxDistance = distance;
                g_searchTemporaryFocusedCharacter = name;
            }
        }
        Matrix4x4_Pop(1);
    }
    return g_searchTemporaryFocusedCharacter;
}

void srchFindClosestPointOnMapWithinAngle(int32_t center) {
    float coneMinDot;
    float coneMaxDot;
    const uint32_t *characters;
    uint32_t closest;
    uint32_t name;
    float overallDistance;
    float coneDistance;
    Character *character;
    Matrix4x4 m;
    Vector3 viewHead;
    Vector3 viewCurrent;
    Vector3 head;
    float deltaX;
    float deltaZ;
    float distance;
    float dot;
    coneMinDot = CosFixed(0x471c);
    coneMaxDot = CosFixed(0xe38);
    closest = 0;
    characters = SCEN_GetSearchCharacters();
    if (characters) {
        overallDistance = 99999999.0f;
        coneDistance = 99999999.0f;
        Matrix4x4_Push(nullptr);
        CAME_CopyViewMatrix(&m);
        LoadMatrix(&m);
        Matrix4x4_TransformPoint(&g_searchCharacterCameraHistory[0], &viewCurrent);
        while ((name = *characters++) != 0) {
            if (name == g_searchTemporaryFocusedCharacter)
                continue;
            if (!(character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name)))
                continue;
            mtwkGetCharaBonePosition(character, 0x2f, &head);
            head.y += 0.049999998f;
            Matrix4x4_TransformPoint(&head, &viewHead);
            deltaX = viewCurrent.x - viewHead.x;
            deltaZ = viewCurrent.z - viewHead.z;
            distance = SHEN_FMA(deltaX, deltaX, deltaZ * deltaZ);
            if (!(overallDistance > distance))
                continue;
            if (center & 0xffff0000) {
                overallDistance = distance;
                closest = name;
                continue;
            }
            dot = CosFixed((ArcTan2Fixed(deltaX, -deltaZ) - center) & 0xffff);
            if (!(dot > coneMinDot))
                continue;
            if (dot > coneMaxDot) {
                overallDistance = distance;
                coneMinDot = coneMaxDot;
            } else if (coneDistance > distance) {
                coneDistance = distance;
            } else {
                distance = -1.0f;
            }
            if (distance > 0.0f)
                closest = name;
        }
        Matrix4x4_Pop(1);
    }
    if (closest)
        g_searchTemporaryFocusedCharacter = closest;
}

void srchResolveFocusedTarget() {
    const uint32_t *characters;
    uint32_t name;
    if ((characters = SCEN_GetSearchCharacters()) != nullptr) {
        while ((name = *characters++) != 0) {
            if (name == g_searchTemporaryFocusedCharacter) {
                if (CHID_Find(((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->scenarioTask, name))
                    return;
                break;
            }
        }
    }
    g_searchTemporaryFocusedCharacter = 0;
    srchFindClosestPointOnMapWithinAngle(-1);
}

uint32_t SRCH_GetEntryYaw(int32_t index, const Vector3 *position, const Vector3 *origin) {
    uint32_t yaw;
    if (g_searchEntries[index].useYaw)
        yaw = g_searchEntries[index].yaw;
    else
        yaw = Shenmue_Atan2Fixed(origin->x - position->x, origin->z - position->z) & 0xffff;
    return yaw;
}

#undef SHENMUE_SRCH_STATE
#endif
#if SHENMUE_IS_S1

#include "s1/task/cycle_shutter_retail_dc.h"
#include "s1/model_loader_dc.h"

bool GetDistanceBetweenEntities(Character *character, const SearchBlockingQuery *query) {
    Vector3 position;
    float along;
    float distanceSquared;
    float perpendicularSquared;
    CHAR_GetPosition(character, &position);
    position.x -= query->start.x;
    position.z -= query->start.y;
    along = SHEN_FMA(query->direction.x, position.x, query->direction.y * position.z) / query->lengthSquared;
    distanceSquared = SHEN_FMA(position.x, position.x, position.z * position.z);
    position.x -= query->direction.x * along;
    position.z -= query->direction.y * along;
    perpendicularSquared = SHEN_FMA(position.x, position.x, position.z * position.z);
    return along > 0.099999994f && query->lengthSquared > distanceSquared && perpendicularSquared < 0.59999996f && g_searchLockTargetCharacter != character;
}

bool COLS_SearchSegmentHitsCycleCharacter(Character *character, const SearchBlockingQuery *query) {
    const Mt5Object *model;
    float offsetX;
    float offsetZ;
    float blockerT;
    Vector3i entityEuler;
    Vector3 entityPosition;
    Vector3 sideA;
    Vector3 sideB;
    float denominator;
    float subjectT;
    Task *const scenario = ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->scenarioTask;
    const uint32_t cycleId = SCEN_PromoteCharacterIndexNode(scenario, character);
    uint32_t identifier;
#if defined(SHENMUE_S1_SHC)
    Vector3i *const angles = &entityEuler;
    const int32_t *const angleX = &angles->x;
    const int32_t *const angleY = &angles->y;
    const int32_t *const angleZ = &angles->z;
    void *const *modelSlot = &character->model;
    const float *const startX = &query->start.x;
    const float *const startZ = &query->start.y;
    const float *const directionX = &query->direction.x;
    const float *const directionZ = &query->direction.y;
#else
    const Vector2 *start = &query->start;
    const Vector2 *direction = &query->direction;
#endif
    int32_t index;
    for (index = 0; (identifier = GetShutterNameByIndex(index)) != 0; ++index) {
        const Vector3 *position;
        const Vector3i *rotation;
        if (identifier != cycleId)
            continue;

        CHAR_GetPosition(character, &entityPosition);
#if defined(SHENMUE_S1_SHC)
        CHAR_GetWorldRotation(character, angles);
        model = (const Mt5Object *)*modelSlot;
#else
        CHAR_GetWorldRotation(character, &entityEuler);
        model = (const Mt5Object *)character->model;
#endif
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(entityPosition.x, entityPosition.y, entityPosition.z);
#if defined(SHENMUE_S1_SHC)
        Matrix4x4_SetViewMatrixFromEuler(*angleX, *angleY, *angleZ);
#else
        Matrix4x4_SetViewMatrixFromEuler(entityEuler.x, entityEuler.y, entityEuler.z);
#endif
        position = &model->position;
        Matrix4x4_preTranslate(position->x, position->y, position->z);
        rotation = &model->rotation;
        Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
        Matrix4x4_Push(nullptr);
        Matrix4x4_preTranslate(2.5f, 0.0f, 0.0f);
        GetTranslation(&sideA);
        Matrix4x4_Pop(1);
        Matrix4x4_preTranslate(-2.5f, 0.0f, 0.0f);
        GetTranslation(&sideB);
        Matrix4x4_Pop(1);

        sideB.x -= sideA.x;
        sideB.z -= sideA.z;
#if defined(SHENMUE_S1_SHC)
        offsetX = sideA.x - *startX;
        offsetZ = sideA.z - *startZ;
        denominator = sideB.x * (*directionZ) - sideB.z * (*directionX);
#else
        offsetX = sideA.x - start->x;
        offsetZ = sideA.z - start->y;
        denominator = direction->y * sideB.x - direction->x * sideB.z;
#endif
        if (denominator > 0.000001f || denominator < -0.000001f) {
#if defined(SHENMUE_S1_SHC)
            blockerT = (*directionX * offsetZ - *directionZ * offsetX) / denominator;
#else
            blockerT = (direction->x * offsetZ - direction->y * offsetX) / denominator;
#endif
            if (blockerT < 1.0f && blockerT > 0.0f) {
#if defined(SHENMUE_S1_SHC)
                if (*directionX > 0.000001f || *directionX < -0.000001f)
                    subjectT = SHEN_FMA(blockerT, sideB.x, offsetX) / *directionX;
                else if (*directionZ > 0.000001f || *directionZ < -0.000001f)
                    subjectT = SHEN_FMA(blockerT, sideB.z, offsetZ) / *directionZ;
#else
                if (direction->x > 0.000001f || direction->x < -0.000001f)
                    subjectT = SHEN_FMA(sideB.x, blockerT, offsetX) / direction->x;
                else if (direction->y > 0.000001f || direction->y < -0.000001f)
                    subjectT = SHEN_FMA(sideB.z, blockerT, offsetZ) / direction->y;
#endif
                else
                    subjectT = -1.0f;
                if (subjectT < 1.0f && subjectT > 0.0f)
                    return true;
            }
        }
        return false;
    }
    return false;
}

int32_t srchCheckBlockingRyo(Character *character, int32_t parameter) {
    if (character == ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo || !CHAR_IsActive(character))
        return 1;
    if (MOTM_HasComponent(character)) {
        if (GetDistanceBetweenEntities(character, (const SearchBlockingQuery *)parameter))
            return 0;
    } else if (COLS_SearchSegmentHitsCycleCharacter(character, (const SearchBlockingQuery *)parameter)) {
#if SHENMUE_SRCH_TRACK_FOCUS
        g_searchBlockedByCycleObject = 1;
#endif
        return 0;
    }
    return 1;
}

bool srchCheckCanLockon(int32_t id, const Vector3 *cameraPosition, const Vector3 *target) {
    SearchBlockingQuery query;
    SearchBlockingQuery *blocking;
#if SHENMUE_SRCH_TRACK_FOCUS
    g_searchBlockedByCycleObject = 0;
#endif
    if (g_areaId == SHEN_NAME4('Y', 'D', 'B', '1'))
        return false;
    if (g_areaId == SHEN_NAME4('D', 'C', 'B', 'N'))
        return false;
    if (id < 0) {
        switch (g_currentSearchState) {
        case 2:
        case 3:
        case 5:
            id = -1 - id;
            break;
        }
    }
    if (id >= 0 && g_searchEntries && g_searchEntries[id].attachmentType >= 0)
        g_searchLockTargetCharacter =
            CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_searchEntries[id].name);
    else
        g_searchLockTargetCharacter = nullptr;
    blocking = &query;
    blocking->direction.x = target->x - (blocking->start.x = cameraPosition->x);
    blocking->direction.y = target->z - (blocking->start.y = cameraPosition->z);
    blocking->lengthSquared = SHEN_FMA(blocking->direction.x, blocking->direction.x, blocking->direction.y * blocking->direction.y);
    if (!ForEachCewpEntityApplyCallback(((int32_t)(((uintptr_t)(blocking)))), srchCheckBlockingRyo, 0))
        return true;
    return false;
}

void SRCH_ComputeSearchCameraPose(Vector3 *eye, Vector3 *fullEye, const Vector3 *target, int32_t yaw, int32_t identifier) {
    Character *ryo;
    float distance;
    float blend;
    if (identifier < 0) {
        switch (g_currentSearchState) {
        case 2:
        case 3:
        case 5:
            identifier = -1 - identifier;
            break;
        }
    }

    if (identifier >= 0 && g_searchEntries && ((int16_t)g_searchEntries[identifier].flags & 0x100)) {
        distance = 1.09999991f;
        blend = 0.35f;
    } else {
        distance = 2.19999982f;
        blend = 0.25f;
    }
    if (g_searchCameraTransitionActive)
        blend += 0.00312499985f * g_searchAccumulatedOffset;
    ryo = ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo;
    if (!ryo)
        *fullEye = *target;
    else
        mtwkGetCharaBonePosition(ryo, 0x2f, fullEye);
#if defined(SHENMUE_S1_SHC)
    fullEye->x = target->x - distance * SinFixed(-yaw);
    fullEye->y += 0.149999992f;
    fullEye->z = target->z + distance * CosFixed(-yaw);
#else
    yaw = (int32_t)(0U - (uint32_t)yaw);
    fullEye->x = target->x - distance * njSin(yaw);
    fullEye->y += 0.14999999f;
    fullEye->z = SHEN_FMA(njCos(yaw), distance, target->z);
#endif
    eye->x = SHEN_FMA(blend, fullEye->x - target->x, target->x);
    eye->y = SHEN_FMA(blend, fullEye->y - target->y, target->y);
    eye->z = SHEN_FMA(blend, fullEye->z - target->z, target->z);
}

int32_t SRCH_GetCameraEyeAndTarget(Vector3 *eye, Vector3 *target) {
    g_searchCameraOffsets[2] = 0;
    g_searchCameraOffsets[1] = 0;
    g_searchCameraOffsets[0] = 0;
    switch (g_currentSearchState) {
    case 2:
    case 3: {
        Vector3 fullEye;
        *target = g_searchScriptTarget;
        SRCH_ComputeSearchCameraPose(eye, &fullEye, target, ((int32_t)(g_searchScriptTargetYaw)), g_searchCandidateId);
        return 1;
    }
    }
    eye->z = 0.0f;
    eye->y = 0.0f;
    eye->x = 0.0f;
    target->z = 0.0f;
    target->y = 0.0f;
    target->x = 0.0f;
    return 0;
}

#endif
#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#define SHENMUE_SRCH_STATE(name) name

void srchUpdate() {
    int16_t stickX;
    int16_t stickY;
    int16_t primaryTrigger;
    uint32_t held;
    uint16_t lowTrigger;
    uint32_t pressed;
    uint16_t highTrigger;
    int32_t desiredYaw;
    const InputSlot *pad;
    Character *ryo;
    Vector3 ryoPosition;
    Vector3 cameraPosition;
    Vector3 position;
    Vector3 ryoHead;
    Vector3 eye;
    Vector3 target;
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_PASSPORT) || defined(SHENMUE_TARGET_S1_DC_EU))
    float initialDistance;
    float smoothingStep;
#define SRCH_INITIAL_DISTANCE initialDistance
#define SRCH_SMOOTHING_STEP smoothingStep
#define SRCH_NEAR_DISTANCE (initialDistance * 0.35f)
#define SRCH_MIN_SMOOTHING 0.1f
#else
#define SRCH_INITIAL_DISTANCE 15.0f
#define SRCH_SMOOTHING_STEP 0.069999993f
#define SRCH_NEAR_DISTANCE 5.2499995f
#define SRCH_MIN_SMOOTHING 0.099999994f
#endif
    if (!g_currentSearchState) {
        g_searchRetargetDelay = 30;
        g_searchCandidateId = -1;
        g_currentSearchState = ((int32_t)(SHENMUE_SRCH_STATE(IdleAwaitingTarget)));
        g_searchCameraTransitionActive = 0;
        g_searchAccumulatedOffset = 0.0f;
        g_searchTemporaryFocusedCharacter = 0;
        g_searchStateFlag = 0;
    }
    if (!(ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo))
        return;
    mtwkGetCharaBonePosition(ryo, 0x2f, &ryoHead);
    ryoHead.y += 0.14999999f;
    CHAR_GetPosition(ryo, &ryoPosition);
    if (!shenGetPlayerGameState())
        return;
    if ((uint8_t)(GetNotebookHelpOverrideActive()))
        return;
    if (!(pad = PADC_GetInput(MAPCTRL_GetPadCaptureEntry()))) {
        primaryTrigger = 0;
        pressed = 0;
        held = 0;
        lowTrigger = 0;
        stickX = 0;
        stickY = 0;
        highTrigger = 0;
    } else {
        stickX = ((int16_t)(pad->leftStickX - 128));
        stickY = ((int16_t)(128 - pad->leftStickY));
        primaryTrigger = GetDefaultTriggerLayout() ? pad->triggers[1] : pad->triggers[0];
        held = pad->held;
        pressed = pad->pressedPriority;
        highTrigger = pad->triggers[1];
        if (((int16_t)(highTrigger)) > 240)
            highTrigger = 240;
        lowTrigger = pad->triggers[0];
        if (((int16_t)(lowTrigger)) > 240)
            lowTrigger = 240;
    }
    if ((stickX < 0 ? -stickX : stickX) > 10 || (stickY < 0 ? -stickY : stickY) > 10)
        desiredYaw = ArcTan2Fixed(-((float)(stickX)), -((float)(stickY))) & 0xffff;
    else if (primaryTrigger > 192 && (held & 0x200U) && (held & 0xf000U))
        desiredYaw = 0;
    else
        desiredYaw = -1;
    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
#if SHENMUE_SRCH_TRACK_FOCUS
    g_searchCurrentIdentifier = -1;
    g_searchFocusStickX = stickX;
    g_searchFocusStickY = stickY;
    g_searchFocusTrigger = ((int16_t)(primaryTrigger));
    g_searchFocusReferencePosition = ryoPosition;
    g_searchFocusEye = eye;
    g_searchFocusTarget = target;
#endif
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_PASSPORT) || defined(SHENMUE_TARGET_S1_DC_EU))
    initialDistance = 15.0f;
    smoothingStep = 0.07f;
#endif
    switch (((SearchState)(g_currentSearchState))) {
    case SHENMUE_SRCH_STATE(IdleAwaitingTarget): {
        Vector3 lockAt;
        Vector3 candidateCamera;
        int32_t current;
        if (g_searchRetargetDelay > 0)
            --g_searchRetargetDelay;
        if ((!ShouldRun() || ryo->renderOpacity > 0.29999998f || primaryTrigger < 192 || CAME_GetAuthorGameState()) && g_searchRetargetDelay <= 0)
            g_searchRetargetDelay = 1;
        current = srchGetTransformedEntityPosition(&position, &ryoPosition);
        if (current < 0 && g_searchRetargetDelay <= 0 && !SCNF_GetConversationBusyFlags()) {
            position = target;
            current = FindCandidateInWorldOrScreen(&eye, &position, &eye, &ryoPosition, -1, ((int16_t)(ArcTan2Fixed(eye.x - target.x, eye.z - target.z))), true);
        }
#if SHENMUE_SRCH_TRACK_FOCUS
        g_searchCurrentIdentifier = current;
#endif
        if (current >= 0) {
            const uint32_t rotationY = SRCH_GetEntryYaw(current, &position, &ryoPosition);
            SRCH_ComputeSearchCameraPose(&lockAt, &candidateCamera, &position, rotationY, current);
            if (!srchCheckCanLockon(current, &candidateCamera, &position)) {
                g_currentSearchState = ((int32_t)(SHENMUE_SRCH_STATE(PendingScriptedLockOn)));
                g_searchCandidateId = -1 - current;
                g_searchScriptTarget = position;
                g_searchScriptTargetYaw = rotationY;
            }
#if SHENMUE_SRCH_TRACK_FOCUS
            else if (g_searchBlockedByCycleObject) {
                g_searchCurrentIdentifier = -1;
            }
#endif
        }
        if (((SearchState)(g_currentSearchState)) == SHENMUE_SRCH_STATE(IdleAwaitingTarget) && g_searchRetargetDelay <= 0 &&
            srchFindClosestCharacterToScreenCenter(&position, &ryoHead)) {
            int16_t sampleIndex;
            g_currentSearchState = ((int32_t)(SHENMUE_SRCH_STATE(AutoCharacterLockOn)));
            g_searchDistanceParameter = SRCH_INITIAL_DISTANCE;
            for (sampleIndex = 0; sampleIndex < 6; ++sampleIndex)
                g_searchCharacterCameraHistory[sampleIndex] = position;
            g_searchSmoothingFactor = 0.0f;
        }
        if (((SearchState)(g_currentSearchState)) != SHENMUE_SRCH_STATE(IdleAwaitingTarget)) {
            g_searchAnyInputPressedLatched = 0;
            g_searchAPressedLatched = 0;
            g_searchDirectionInputLatched = 0;
            g_searchLastProcessedDirectionInput = 0;
            g_searchPreviousGameState = CAME_GetPendingGameState();
            if (!g_searchPreviousGameState)
                g_searchSavedAuthorState = CAME_GetAuthorGameState();
            else
                g_searchSavedAuthorState = 0;
            ApplyPendingGameState(0);
            SetNewAuthorGameState(9);
            g_searchStateFlag = 1;
            g_searchCameraOffsets[2] = 0;
            g_searchCameraOffsets[1] = 0;
            g_searchCameraOffsets[0] = 0;
            g_searchPreviousHelpToken = ((int8_t)(UI_GetDefaultHelp(1)));
            g_searchPreviousHelpButton = ((uint8_t)(UI_GetDefaultHelp(0)));
            if (((SearchState)(g_currentSearchState)) == SHENMUE_SRCH_STATE(PendingScriptedLockOn))
                UI_SetDefaultHelp(1, 0);
            ryoHoldSearchInput();
            if (g_playerStats.pages.searchEnterCount != UINT16_MAX)
                ++g_playerStats.pages.searchEnterCount;
        }
        break;
    }
    case SHENMUE_SRCH_STATE(PendingScriptedLockOn):
        g_currentSearchState = ((int32_t)(SHENMUE_SRCH_STATE(ScriptedLockOnActive)));
        g_searchDistanceParameter = SRCH_INITIAL_DISTANCE;
        g_searchSmoothingFactor = 0.0f;
        ryoHoldSearchInput();
        UI_SetDefaultHelp(1, 0);
        CHAR_SetWorldYaw(ryo, ((int32_t)(g_searchScriptTargetYaw)));
#if SHENMUE_SRCH_TRACK_FOCUS
        g_searchCurrentIdentifier = g_searchCandidateId;
        if (g_searchCurrentIdentifier < 0)
            g_searchCurrentIdentifier = -1 - g_searchCurrentIdentifier;
#endif
        break;
    case SHENMUE_SRCH_STATE(ScriptedLockOnActive): {
        Vector3 lockAt;
        float blend;
        float opacity;
        uint16_t direction;
        int32_t next;
        ryoHoldSearchInput();
        UI_SetDefaultHelp(1, 0);
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_PASSPORT) || defined(SHENMUE_TARGET_S1_DC_EU))
        if (g_framePresentationPermission == 1)
            return;
#endif
        if (g_searchDistanceParameter < SRCH_NEAR_DISTANCE) {
            g_searchSmoothingFactor -= SRCH_SMOOTHING_STEP;
            if (g_searchSmoothingFactor < SRCH_MIN_SMOOTHING)
                g_searchSmoothingFactor = SRCH_MIN_SMOOTHING;
            if (g_searchCameraTransitionActive) {
                float step = ((float)(((int16_t)(highTrigger)) - ((int16_t)(lowTrigger)))) / 8.0f;
                step -= g_searchAccumulatedOffset;
                if (step > 3.0f || step < -3.0f) {
                    step *= 0.033329998f;
                } else {
                    if (step > SRCH_MIN_SMOOTHING)
                        step = SRCH_MIN_SMOOTHING;
                    if (step < -SRCH_MIN_SMOOTHING)
                        step = -SRCH_MIN_SMOOTHING;
                }
                g_searchAccumulatedOffset += step;
            } else {
                if (((int16_t)(highTrigger)) < 10 && ((int16_t)(lowTrigger)) < 10)
                    g_searchCameraTransitionActive = 1;
                g_searchAccumulatedOffset = 0.0f;
            }
        } else {
            g_searchSmoothingFactor += SRCH_SMOOTHING_STEP;
            if (g_searchSmoothingFactor > 1.0f)
                g_searchSmoothingFactor = 1.0f;
            if (g_searchAccumulatedOffset > 3.0f)
                g_searchAccumulatedOffset -= 3.0f;
            else if (g_searchAccumulatedOffset < -3.0f)
                g_searchAccumulatedOffset += 3.0f;
            else
                g_searchAccumulatedOffset = 0.0f;
        }
        g_searchDistanceParameter -= g_searchSmoothingFactor;
        if (g_searchDistanceParameter < 1e-05f)
            g_searchDistanceParameter = 0.0f;
        SRCH_ComputeSearchCameraPose(&lockAt, &cameraPosition, &g_searchScriptTarget, ((int32_t)(g_searchScriptTargetYaw)), g_searchCandidateId);
        blend = 2.0f / (g_searchDistanceParameter + 2.0f);
        eye.x += blend * (lockAt.x - eye.x);
        eye.y += blend * (lockAt.y - eye.y);
        eye.z += blend * (lockAt.z - eye.z);
        target.x += blend * (g_searchScriptTarget.x - target.x);
        target.y += blend * (g_searchScriptTarget.y - target.y);
        target.z += blend * (g_searchScriptTarget.z - target.z);
        if ((opacity = ryo->renderOpacity) > 0.0009999999f) {
            opacity -= opacity * blend;
            if (opacity < 0.0009999999f)
                opacity = 0.0f;
            ryo->renderOpacity = opacity;
        }
        if (g_searchDistanceParameter > 0.0f)
            desiredYaw = -1;
        if (g_searchDistanceParameter < 2.9999998f && g_searchCandidateId < 0)
            g_searchCandidateId = -1 - g_searchCandidateId;
        direction = pressed & 0xf000U;
        if (!direction)
            direction = g_searchDirectionInputLatched;
        if (direction != g_searchLastProcessedDirectionInput && direction && g_searchDistanceParameter > 0.0f) {
            g_searchDirectionInputLatched = direction;
            direction = 0;
        }
        if (direction) {
            g_searchDirectionInputLatched = 0;
            g_searchLastProcessedDirectionInput = direction;
        }
        switch (direction) {
        case 0x1000U:
            desiredYaw = 0x8000;
            break;
        case 0x2000U:
            desiredYaw = 0;
            break;
        case 0x4000U:
            desiredYaw = 0x4000;
            break;
        case 0x8000U:
            desiredYaw = 0xc000;
            break;
        }
        position = g_searchScriptTarget;
        next = srchGetTransformedEntityPosition(&position, &ryoPosition);
        if (next < 0 && !(desiredYaw & 0xffff0000))
            next = FindCandidateInWorldOrScreen(&eye, &position, &cameraPosition, &ryoPosition, ((int16_t)(desiredYaw)), ((int16_t)(g_searchScriptTargetYaw)), false);
        if (next >= 0) {
            Vector3 nextCameraPosition;
            const uint32_t rotationY = SRCH_GetEntryYaw(next, &position, &ryoPosition);
            SRCH_ComputeSearchCameraPose(&lockAt, &nextCameraPosition, &position, rotationY, next);
            if (!srchCheckCanLockon(next, &nextCameraPosition, &position)) {
                g_searchCandidateId = -1 - next;
                g_currentSearchState = ((int32_t)(SHENMUE_SRCH_STATE(PendingScriptedLockOn)));
                g_searchScriptTarget = position;
                g_searchScriptTargetYaw = rotationY;
            }
        }
#if SHENMUE_SRCH_TRACK_FOCUS
        g_searchCurrentIdentifier = g_searchCandidateId;
        if (g_searchCurrentIdentifier < 0)
            g_searchCurrentIdentifier = -1 - g_searchCurrentIdentifier;
#endif
        if (((pressed & 0x200U) && primaryTrigger < 192) ||
            (g_searchDistanceParameter <= 0.0f && srchCheckCanLockon(g_searchCandidateId, &cameraPosition, &g_searchScriptTarget)))
            g_currentSearchState = ((int32_t)(SHENMUE_SRCH_STATE(ExitAndRestoreState)));
        if (CAME_GetAuthorGameState() != 9) {
            g_currentSearchState = 0;
            g_searchCandidateId = -1;
            g_searchAnyInputPressedLatched = 0;
            g_searchAPressedLatched = 0;
            g_searchStateFlag = 0;
        }
        break;
    }
    case SHENMUE_SRCH_STATE(AutoCharacterLockOn): {
        uint32_t previousFocused;
        Character *character;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        g_searchCurrentIdentifier = 0x5a5a5a5a;
#elif SHENMUE_SRCH_TRACK_FOCUS
        g_searchCurrentIdentifier = 99999;
#endif
        ryoHoldSearchInput();
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_PASSPORT) || defined(SHENMUE_TARGET_S1_DC_EU))
        if (g_framePresentationPermission == 1)
            return;
#endif
        if (!(g_searchDistanceParameter >= SRCH_NEAR_DISTANCE)) {
            g_searchSmoothingFactor -= SRCH_SMOOTHING_STEP;
            if (g_searchSmoothingFactor < SRCH_MIN_SMOOTHING)
                g_searchSmoothingFactor = SRCH_MIN_SMOOTHING;
        } else {
            g_searchSmoothingFactor += SRCH_SMOOTHING_STEP;
            if (g_searchSmoothingFactor > 1.0f)
                g_searchSmoothingFactor = 1.0f;
        }
        g_searchDistanceParameter -= g_searchSmoothingFactor;
        if (g_searchDistanceParameter < 1e-05f)
            g_searchDistanceParameter = 0.0f;
        previousFocused = g_searchTemporaryFocusedCharacter;
        if (pressed & 0xf000U) {
            switch (held & 0xf000U) {
            case 0x1000U:
                desiredYaw = 0x8000;
                break;
            case 0x2000U:
                desiredYaw = 0;
                break;
            case 0x4000U:
                desiredYaw = 0x4000;
                break;
            case 0x5000U:
                desiredYaw = 0x6000;
                break;
            case 0x6000U:
                desiredYaw = 0x2000;
                break;
            case 0x9000U:
                desiredYaw = 0xa000;
                break;
            case 0x8000U:
                desiredYaw = 0xc000;
                break;
            case 0xa000U:
                desiredYaw = 0xe000;
                break;
            }
        }
        if ((desiredYaw & 0xffff0000) || g_searchDistanceParameter > 0.0f)
            srchResolveFocusedTarget();
        else
            srchFindClosestPointOnMapWithinAngle(desiredYaw);
        character = nullptr;
        if (g_searchTemporaryFocusedCharacter != previousFocused)
            g_searchDistanceParameter = SRCH_INITIAL_DISTANCE;
        if (g_searchTemporaryFocusedCharacter)
            character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_searchTemporaryFocusedCharacter);
        if (!character || ((pressed & 0x200U) && primaryTrigger < 192)) {
            g_currentSearchState = ((int32_t)(SHENMUE_SRCH_STATE(ExitAndRestoreState)));
        } else {
            Vector3 average;
            Vector3 head;
            float deltaX;
            float deltaZ;
            float distance;
            float weight;
            float pull;
            int32_t policy;
            int32_t sampleIndex;
            const uint32_t *list;
            int32_t listCount;
            float lengthSquared;
            float blend;
            float opacity;
            mtwkGetCharaBonePosition(character, 0x2f, &head);
            head.y += 0.049999998f;
            deltaX = head.x - ryoPosition.x;
            deltaZ = head.z - ryoPosition.z;
            CHAR_GetPosition(character, &average);
            distance = SHEN_SQRT(deltaX * deltaX + deltaZ * deltaZ) -
                       SHEN_SQRT((average.x - ryoPosition.x) * (average.x - ryoPosition.x) + (average.z - ryoPosition.z) * (average.z - ryoPosition.z));
            if (distance < 0.0f)
                distance = 0.0f;
            if (GetCycleFlagForSpecificChara(g_searchTemporaryFocusedCharacter))
                policy = 2;
            else
                policy = CONV_FindCyclePolicy(g_searchTemporaryFocusedCharacter);
            switch (policy) {
            case 0:
                weight = 0.333333f;
                pull = 0.25f;
                sampleIndex = 1;
                distance += 0.54999996f;
                break;
            case 1:
                weight = 0.2f;
                pull = 0.4f;
                sampleIndex = 3;
                distance += 0.7f;
                break;
            default:
                sampleIndex = 5;
                weight = 0.14285699f;
                pull = 0.54999996f;
                distance += 0.9f;
                break;
            }
#if defined(SHENMUE_S1_SHC)
            average = head;
#else
            average.x = head.x;
            average.z = head.z;
#endif
            for (; sampleIndex >= 0; --sampleIndex) {
                average.x += g_searchCharacterCameraHistory[sampleIndex].x;
                average.z += g_searchCharacterCameraHistory[sampleIndex].z;
            }
#if defined(SHENMUE_S1_SHC)
            average.y += g_searchCharacterCameraHistory[0].y;
#else
            average.y = head.y + g_searchCharacterCameraHistory[0].y;
#endif
            for (sampleIndex = 5; sampleIndex > 0; --sampleIndex) {
                average.y += g_searchCharacterCameraHistory[sampleIndex].y;
                g_searchCharacterCameraHistory[sampleIndex] = g_searchCharacterCameraHistory[sampleIndex - 1];
            }
            g_searchCharacterCameraHistory[0] = head;
            average.x *= weight;
            average.y *= 0.14285699f;
            average.z *= weight;
            list = SCEN_GetSearchCharacters();
            listCount = 0;
            if (list) {
                while (*list++)
                    ++listCount;
            }
            if (listCount > 1) {
                pull = 0.79999996f;
                distance = 0.0f;
            }
            head.x = (ryoHead.x - average.x) * pull;
            head.y = (ryoHead.y - average.y) * pull;
            head.z = (ryoHead.z - average.z) * pull;
            lengthSquared = head.x * head.x + head.z * head.z;
            if (lengthSquared < distance * distance) {
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_PASSPORT) || defined(SHENMUE_TARGET_S1_DC_EU))
                float scale = distance;
                scale /= SHEN_SQRT(lengthSquared);
#else
                const float scale = distance / SHEN_SQRT(lengthSquared);
#endif
                head.x *= scale;
                head.y *= scale;
                head.z *= scale;
            }
            head.x += average.x;
            head.y += average.y;
            head.z += average.z;
            blend = 2.0f / (g_searchDistanceParameter + 2.0f);
            eye.x += blend * (head.x - eye.x);
            eye.y += blend * (head.y - eye.y);
            eye.z += blend * (head.z - eye.z);
            target.x += blend * (average.x - target.x);
            target.y += blend * (average.y - target.y);
            target.z += blend * (average.z - target.z);
            CHAR_SetWorldYaw(ryo, ArcTan2Fixed(eye.x - target.x, eye.z - target.z) & 0xffff);
            if ((opacity = ryo->renderOpacity) > 0.0009999999f) {
                opacity -= opacity * blend;
                if (opacity < 0.0009999999f)
                    opacity = 0.0f;
                ryo->renderOpacity = opacity;
            }
            if (IsOutsideViewCone(&ryoHead, &average))
                g_searchTemporaryFocusedCharacter = 0;
        }
        if (CAME_GetAuthorGameState() != 9) {
            g_currentSearchState = 0;
            g_searchTemporaryFocusedCharacter = 0;
            g_searchAnyInputPressedLatched = 0;
            g_searchAPressedLatched = 0;
            g_searchStateFlag = 0;
        }
        break;
    }
    case SHENMUE_SRCH_STATE(RecenterAndFlipToScript):
        g_searchDistanceParameter = SRCH_INITIAL_DISTANCE;
        if (g_searchCandidateId >= 0)
            g_searchCandidateId = -1 - g_searchCandidateId;
        g_currentSearchState = ((int32_t)(SHENMUE_SRCH_STATE(ScriptedLockOnActive)));
        g_searchSmoothingFactor = 0.0f;
        break;
    case SHENMUE_SRCH_STATE(ExitAndRestoreState):
        CAME_SetConversationInactive(0);
        ApplyPendingGameState(g_searchPreviousGameState);
        SetNewAuthorGameState(g_searchSavedAuthorState);
        UI_SetDefaultHelp(g_searchPreviousHelpToken, g_searchPreviousHelpButton);
        g_searchStateFlag = 0;
        g_searchCameraTransitionActive = 0;
        g_searchRetargetDelay = 10;
        g_searchCandidateId = -1;
        g_currentSearchState = ((int32_t)(SHENMUE_SRCH_STATE(IdleAwaitingTarget)));
        g_searchAccumulatedOffset = 0.0f;
        g_searchTemporaryFocusedCharacter = 0;
        break;
    default:
        g_currentSearchState = 0;
        break;
    }
    if (g_searchStateFlag) {
#if defined(SHENMUE_S1_SHC)
        g_searchCameraOffsets[0] += 728;
        g_searchCameraOffsets[1] += 546;
        g_searchCameraOffsets[2] += 364;
        eye.x = SinFixed(g_searchCameraOffsets[0] &= 0xffff) * 0.005f + eye.x;
        eye.y = SinFixed(g_searchCameraOffsets[1] &= 0xffff) * 0.005f + eye.y;
        eye.z = SinFixed(g_searchCameraOffsets[2] &= 0xffff) * 0.005f + eye.z;
#else
        g_searchCameraOffsets[0] = ((uint16_t)(g_searchCameraOffsets[0] + 728));
        g_searchCameraOffsets[1] = ((uint16_t)(g_searchCameraOffsets[1] + 546));
        g_searchCameraOffsets[2] = ((uint16_t)(g_searchCameraOffsets[2] + 364));
        eye.x = SinFixed(g_searchCameraOffsets[0]) * 0.005f + eye.x;
        eye.y = SinFixed(g_searchCameraOffsets[1]) * 0.005f + eye.y;
        eye.z = SinFixed(g_searchCameraOffsets[2]) * 0.005f + eye.z;
#endif
        CAME_SetEyePosition(&eye);
        CAME_SetTargetPosition(&target);
    }
}
#undef SRCH_INITIAL_DISTANCE
#undef SRCH_SMOOTHING_STEP
#undef SRCH_NEAR_DISTANCE
#undef SRCH_MIN_SMOOTHING

#undef SHENMUE_SRCH_STATE

#if SHENMUE_SRCH_TRACK_FOCUS
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#define SEARCH_AREA_JABE ((shen_name)(SHEN_NAME4('J', 'A', 'B', 'E')))
int32_t SRCH_GetScriptedFocusIdentifier() {
    int32_t identifier;
    switch (g_areaId) {
    case SHEN_NAME_VALUE(SEARCH_AREA_JABE):
    case SHEN_NAME_VALUE(SEARCH_AREA_DCBN):
    case SHEN_NAME_VALUE(SEARCH_AREA_MKYU):
        if (!(identifier = GetScenarioFlagOrStat(15, 7)))
            identifier = -1;
        break;
    default:
        identifier = -1;
        break;
    }
    return identifier;
}
#endif

int32_t SRCH_FindWorldFocusTarget(const Vector3 *position, const Vector3 *eye, const Vector3 *target) {
    int32_t index = -1;
    int32_t current;
    const uint32_t cameraYaw = Shenmue_Atan2Fixed(eye->x - target->x, eye->z - target->z) & 0xffffU;
    const float coneLimit = 0.25881898f;
    const float range = 49.0f;
    float maxExtent = 9999999.0f;
    UpdateWorldToScreenMatrix();
    for (current = 0; kSearchScreenConstraints[current].value >= 0; ++current) {
        Vector3 world;
        Vector2 screen;
        float deltaX;
        float deltaZ;
        float distance;
        uint32_t direction;
        world.x = kSearchScreenConstraints[current].x;
        if (kSearchScreenConstraints[current].value == 2000)
            world.y = 3.4499998f;
        else
            world.y = 1.8f;
        world.z = kSearchScreenConstraints[current].z;
        deltaX = position->x - world.x;
        deltaZ = position->z - world.z;
        distance = deltaX * deltaX + deltaZ * deltaZ;
        if (distance > range)
            continue;
        direction = Shenmue_Atan2Fixed(deltaX, deltaZ) & 0xffffU;
        if (CosFixed(((int32_t)(direction - cameraYaw))) < coneLimit)
            continue;
        if (CosFixed(((int32_t)(direction - kSearchScreenConstraints[current].angle))) < coneLimit)
            continue;
        ProjectWorldPointToScreen(&world, &screen);
        if (kSearchScreenConstraints[current].value == 2000) {
            screen.y -= 240.0f;
            if (screen.y < -140.0f || screen.y > 140.0f)
                screen.x = -100.0f;
        }
        screen.x -= 320.0f;
        if (screen.x > -180.0f && screen.x < 180.0f) {
            const float squared = screen.x * screen.x;
            if (squared < maxExtent) {
                maxExtent = squared;
                index = current;
            }
        }
    }
    if (index >= 0)
        index = kSearchScreenConstraints[index].value;
    return index;
}
#endif

#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
const SearchScreenConstraint kSearchScreenConstraints[] = {{-6.79999971f, -16.5000000f, 32768, 2000}, {14.5000000f, 21.5000000f, 48969, 4000},
    {-10.5000000f, 23.3999996f, 17294, 4001}, {13.7999992f, 2.00000000f, 1820, 4002}, {13.5999994f, 1.59999990f, 50062, 4002},
    {38.2999992f, 8.89999962f, 43890, 5000}, {28.0999985f, 13.6999998f, 10868, 5001}, {35.3999977f, 16.0999985f, 44309, 5002},
    {12.2999992f, 31.8999996f, 32622, 5003}, {15.5000000f, 48.5000000f, 7955, 5004}, {15.3999996f, 48.0999985f, 23993, 5004},
    {-34.5999985f, 39.0000000f, 983, 5005}, {-73.2999954f, 63.0000000f, 32312, 5006}, {-96.3999939f, 64.0000000f, 4751, 5007},
    {6.19999981f, 26.8999996f, 65171, 5008}, {2.29999995f, 31.3999996f, 32403, 5009}, {-9.00000000f, 27.0999985f, 345, 5010},
    {-51.7999992f, 41.1999969f, 6590, 5011}, {-51.7999992f, 48.3999977f, 38447, 5012}, {-91.5999985f, 62.2999992f, 2439, 5013},
    {-70.2999954f, 77.8999939f, 15674, 5014}, {-72.1999969f, 80.0999985f, 200, 5014}, {-67.0999985f, 91.1999969f, 32058, 5015},
    {-31.0999985f, 73.3999939f, 65135, 5016}, {-14.3999996f, 30.0000000f, 7645, 5017}, {-95.8999939f, 66.8999939f, 37428, 5018},
    {-54.1999969f, 82.0999985f, 4496, 5019}, {-117.299995f, 84.0999985f, 42070, 5020}, {-40.3999977f, 75.2999954f, 2821, 5021},
    {22.3999996f, 32.8999977f, 31839, 5022}, {-123.099998f, 84.0000000f, 9393, 5023}, {-123.299995f, 94.6999969f, 18149, 5024},
    {-111.299995f, 102.399994f, 27980, 5025}, {-97.5999985f, 85.3999939f, 4132, 5026}, {-114.899994f, 101.000000f, 27889, 5027},
    {-64.1999969f, 68.7999954f, 49388, 5028}, {19.8999996f, 49.1999969f, 49388, 5029}, {-64.0000000f, 71.5000000f, 49261, 5030},
    {22.8999996f, 23.2999992f, 11122, 5031}, {-18.7999992f, 33.1999969f, 7136, 5032}, {-17.0000000f, 38.1999969f, 39667, 5033},
    {-40.0999985f, 45.7999992f, 31675, 5034}, {-58.0999985f, 45.0999985f, 6353, 5035}, {-67.5000000f, 53.0999985f, 12925, 5036},
    {-111.399994f, 69.3999939f, 4205, 5037}, {-125.899994f, 65.0999985f, 25886, 5038}, {-124.099998f, 88.6999969f, 18786, 5039},
    {-105.599998f, 93.2999954f, 9357, 5040}, {-19.0000000f, 72.5999985f, 64971, 5041}, {5.19999981f, 84.5999985f, 58636, 5042},
    {-103.899994f, 98.5000000f, 42088, 5043}, {-51.0000000f, 86.2999954f, 37865, 5044}, {-31.6999989f, 82.1999969f, 31493, 5045},
    {-5.00000000f, 77.5999985f, 60912, 5046}, {44.1999969f, 87.0999985f, 23993, 5047}, {-1.39999998f, 89.6999969f, 25759, 5048},
    {2.19999981f, 103.699997f, 41870, 6000}, {-17.5999985f, 80.0000000f, 24576, 6001}, {-24.3999996f, 73.6999969f, 24576, 6001},
    {-86.5999985f, 56.5000000f, 57344, 6002}, {-83.5999985f, 60.0000000f, 57344, 6002}, {-82.6999969f, 68.5000000f, 57344, 6003},
    {0.00000000f, 0.00000000f, 0, -1}};
#endif

#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
void convUpdateAnchorSmoothing() {
    constexpr float horizontalThreshold = 0.29999998f;
    constexpr float stopThreshold = 0.01f;
    const float verticalScale = convShouldComputeBetweenTwoEntities() ? 0.79999995f : 0.29999998f;
    Vector3 offsetB;
    Vector3 offsetA;
    Vector3 anchorB;
    Vector3 anchorA;
    float ease;
    mtwkGetCharaBonePosition(g_Conv.anchorEntityB, kMotnHeadBase, &anchorB);
    mtwkGetCharaBonePosition(g_Conv.anchorEntityA, kMotnHeadBase, &anchorA);
    MatrixStack_WorldToYawFrame(&anchorB, &anchorA, &g_Conv.smoothedAnchorB, &offsetB);
    if (!g_Conv.anchorBSmoothingActive) {
        if (SHEN_FABS(offsetB.x) > horizontalThreshold || SHEN_FABS(offsetB.y) > verticalScale * horizontalThreshold || SHEN_FABS(offsetB.z) > horizontalThreshold) {
            g_Conv.anchorBSmoothingActive = 1;
            g_Conv.anchorBSmoothingStartFrame = g_Conv.activeCueBlendFrame;
        }
    } else if (SHEN_FABS(offsetB.x) < stopThreshold && SHEN_FABS(offsetB.y) < stopThreshold && SHEN_FABS(offsetB.z) < stopThreshold) {
        g_Conv.anchorBSmoothingActive = 0;
    }
    if (g_Conv.anchorBSmoothingActive == 1)
        ++g_Conv.anchorBSmoothingProgressFrames;
    else
        g_Conv.anchorBSmoothingProgressFrames = 0;
    ease = ConversationSmoothingEase(g_Conv.anchorBSmoothingProgressFrames, g_Conv.activeCueDurationFrames30Hz - g_Conv.anchorBSmoothingStartFrame);
    mtwkGetCharaBonePosition(g_Conv.anchorEntityB, kMotnHeadBase, &offsetB);
    Vector3_CalculatePartialVectorSubtraction(&g_Conv.smoothedAnchorB, &g_Conv.smoothedAnchorB, &offsetB, ease);

    mtwkGetCharaBonePosition(g_Conv.anchorEntityA, kMotnHeadBase, &anchorA);
    mtwkGetCharaBonePosition(g_Conv.anchorEntityB, kMotnHeadBase, &anchorB);
    MatrixStack_WorldToYawFrame(&anchorA, &anchorB, &g_Conv.smoothedAnchorA, &offsetA);
    if (!g_Conv.anchorASmoothingActive) {
        if (SHEN_FABS(offsetA.x) > horizontalThreshold || SHEN_FABS(offsetA.y) > verticalScale * horizontalThreshold || SHEN_FABS(offsetA.z) > horizontalThreshold) {
            g_Conv.anchorASmoothingActive = 1;
            g_Conv.anchorASmoothingStartFrame = g_Conv.activeCueBlendFrame;
        }
    } else if (SHEN_FABS(offsetA.x) < stopThreshold && SHEN_FABS(offsetA.y) < stopThreshold && SHEN_FABS(offsetA.z) < stopThreshold) {
        g_Conv.anchorASmoothingActive = 0;
    }
    if (!g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex])
        g_Conv.anchorASmoothingActive = 0;
    if (g_Conv.anchorASmoothingActive == 1)
        ++g_Conv.anchorASmoothingProgressFrames;
    else
        g_Conv.anchorASmoothingProgressFrames = 0;
    ease = ConversationSmoothingEase(g_Conv.anchorASmoothingProgressFrames, g_Conv.activeCueDurationFrames30Hz - g_Conv.anchorASmoothingStartFrame);
    mtwkGetCharaBonePosition(g_Conv.anchorEntityA, kMotnHeadBase, &offsetA);
    Vector3_CalculatePartialVectorSubtraction(&g_Conv.smoothedAnchorA, &g_Conv.smoothedAnchorA, &offsetA, ease);
}
#endif
