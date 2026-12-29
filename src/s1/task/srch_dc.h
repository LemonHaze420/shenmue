#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SRCH_HPP)
#define SHENMUE_S1_TASK_SRCH_HPP

#include "shenmue_dc.h"

#include "common/math_dc.h"

#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
#define SHENMUE_SRCH_TRACK_FOCUS 1
#else
#define SHENMUE_SRCH_TRACK_FOCUS 0
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct SearchModelInspectionWork {
    int32_t state;
    uint32_t retained04;
    Vector3 position;
    Vector3i rotation;
    Mt5Object *model;
    PackModel *owner;
    uint16_t retained28[2];
    Vector3 savedEye;
    Vector3 savedTarget;
    int32_t savedFieldOfView;
    int32_t savedBaseFieldOfView;
    int32_t savedAuthorState;
    int32_t savedPendingState;
    int32_t savedMotionVisible;
    int32_t savedShadowVisible;
};

extern SearchModelInspectionWork g_searchModelInspectionWork;
void SRCH_ReleaseInspectionModel();
void SRCH_ShutdownInspection();
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#endif

struct SearchEntry {
    uint16_t flags;
    int16_t attachmentType;
    uint32_t name;
    int16_t yaw;
    uint16_t useYaw;
    Vector3 position;
    SHEN_BYTE retained18[8];
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
extern uint32_t g_searchLockOnFlags;
extern float g_searchTargetDistance;
void SRCH_SetSearchTargetDistance(float value);
extern const SearchEntry *g_searchEntries;
extern int32_t g_searchCandidateYawConeWidth;
extern float g_maxCharacterSearchExtent;
extern float g_fallbackSearchExtent;
void SRCH_SetPrimaryCharacterSearchExtent(float value);
void SRCH_SetFallbackCharacterSearchExtent(float value);
extern int32_t g_searchAnyInputPressedLatched;
extern int32_t g_searchAPressedLatched;
extern int32_t g_currentSearchState;
extern int32_t g_searchCurrentIdentifier;
extern int32_t g_searchPendingSelectedIdentifier;
extern uint16_t g_searchSelectedEntryFlags;
extern int16_t g_searchSelectedEntryType;
extern int32_t g_searchLockCameraPhase;
extern int8_t g_searchPreviousHelpToken;
extern uint8_t g_searchPreviousHelpButton;
extern Vector3 g_searchLockTargetPosition;
extern int32_t g_searchTargetYaw;
extern int32_t g_searchTargetPitch;
extern Vector3 g_searchCameraAnchor;
extern int32_t g_searchCameraAnchorYaw;
extern int32_t g_searchCameraAnchorPitch;
extern int32_t g_searchLockEyeYaw;
extern int32_t g_searchLockEyePitch;
extern float g_searchLockEyeDistance;
extern float g_searchLockEyeVelocity;
extern int32_t g_searchLockTargetYaw;
extern int32_t g_searchLockTargetPitch;
extern float g_searchLockTargetDistance;
extern float g_searchLockTargetVelocity;
extern uint8_t g_searchLockInputLatches[4];
extern Vector3 g_searchCameraReferenceTarget;
extern uint32_t g_searchCameraReferenceYaw;
extern uint32_t g_searchShakePhases[3];
extern int16_t g_searchRetargetDelay;
extern uint16_t g_searchCameraWritesEnabled;
extern float g_searchDistanceParameter;
extern float g_searchSmoothingFactor;
extern int32_t g_searchSavedAuthorState;
extern int32_t g_searchPreviousGameState;
extern Vector3 g_searchCameraEye;
extern Vector3 g_searchCameraTarget;
int32_t SRCH_FindCandidate(const Vector3 *eye, Vector3 *target, int32_t desiredYaw, uint32_t cameraYaw, int32_t initial, const uint8_t *mask);
void SRCH_ComputeSearchCameraPose(Vector3 *eye, Vector3 *target);
int32_t SRCH_GetCameraEyeAndTarget(Vector3 *eye, Vector3 *target);
void SRCH_DecayCameraDistance(float *distance, float *velocity, float coefficient, float weight);
void SRCH_PolarToPosition(float distance, int32_t yaw, int32_t pitch, Vector3 *position);
void SRCH_ReadLockedCameraInput(int32_t *yaw, int32_t *pitch);
float SRCH_VectorToAngles(const Vector3 *direction, int32_t *yaw, int32_t *pitch);
int32_t SRCH_ExecuteCommand(int32_t command);
void SRCH_ReleaseLockOnCamera();
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
struct SearchFocusAction {
    int32_t characterId;
    const char *text;
};

#define SEARCH_AREA_DCBN ((shen_name)(SHEN_NAME4('D', 'C', 'B', 'N')))
#define SEARCH_AREA_MKYU ((shen_name)(SHEN_NAME4('M', 'K', 'Y', 'U')))
extern const SearchEntry *g_searchEntries;
extern int32_t g_searchCandidateYawConeWidth;
extern float g_maxCharacterSearchExtent;
extern float g_fallbackSearchExtent;
extern int32_t g_searchPendingExplicitMapInfoId;
extern int32_t g_searchCameraTransitionActive;
extern float g_searchAccumulatedOffset;
extern SearchFocusAction *g_searchFocusedAction;
extern int32_t g_searchCurrentIdentifier;
extern int32_t g_searchEntrySelectorFilter;
extern int32_t g_searchFocusPhase;
extern int16_t g_searchFocusHoldFrames;
extern int16_t g_searchFocusStickX;
extern int16_t g_searchFocusStickY;
extern int16_t g_searchFocusTrigger;
extern Vector3 g_searchFocusReferencePosition;
extern Vector3 g_searchFocusEye;
extern Vector3 g_searchFocusTarget;
extern Vector3 g_searchScriptTarget;
extern uint32_t g_searchScriptTargetYaw;
extern uint32_t g_searchCameraOffsets[3];
void SRCH_ComputeSearchCameraPose(Vector3 *eye, Vector3 *fullEye, const Vector3 *target, int32_t yaw, int32_t identifier);
int32_t SRCH_GetCameraEyeAndTarget(Vector3 *eye, Vector3 *target);
int32_t SRCH_GetScriptedFocusIdentifier();
int32_t SRCH_FindWorldFocusTarget(const Vector3 *position, const Vector3 *eye, const Vector3 *target);
SearchFocusAction *SRCH_FindFocusAction(int32_t characterId);
extern uint32_t g_searchLockOnFlags;
extern int32_t g_currentSearchState;
extern int32_t g_searchCandidateId;
typedef struct SearchLockSelection {
    uint16_t selectedEntryFlags;
    int16_t selectedEntryType;
    int32_t pendingSelectedIdentifier;
    Vector3 lockTargetPosition;
    int32_t targetYaw;
    int32_t targetPitch;
} SearchLockSelection;
extern SearchLockSelection g_searchLockSelection;
extern int32_t g_searchLockCameraPhase;
extern int32_t g_searchAnyInputPressedLatched;
extern int32_t g_searchAPressedLatched;
extern int8_t g_searchPreviousHelpToken;
extern uint8_t g_searchPreviousHelpButton;
extern int32_t g_searchTemporaryFocusedCharacter;
extern int32_t g_searchTickCount;
extern int32_t g_searchUpdatesThisFrame;
extern int32_t g_searchCachedResult;
extern int32_t g_searchCachedFocused;
extern int32_t g_searchCachedUpdateResult;
extern float g_searchTargetDistance;
void SRCH_SetPrimaryCharacterSearchExtent(float value);
void SRCH_SetFallbackCharacterSearchExtent(float value);
void SRCH_SetTargetDistance(float value);
#if defined(SHENMUE_S1_SHC)
void SRCH_SetCandidateYawConeWidth(float value);
int32_t SRCH_GetPendingSelectedTarget(Vector3 *position);
#endif
void SRCH_InitEx(SHEN_CONST SearchEntry *entries);
void SRCH_Init();
void SRCH_Callback(TaskData *data);
void SRCH_UpdateFocusedItem();
#endif

void srchUpdateForCurrentDetected();
int32_t SRCH_CanSelectTarget(int32_t scripted);
void srchUpdate();
int32_t srchUpdateLockOnCamTargetPosRot();
void srchComputeCameraForLockOnObject();
int32_t srchUpdateLockOnCam();

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void SRCH_UpdateLockedCameraInput();
void SRCH_InitEx(SHEN_CONST SearchEntry *entries);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
void SRCH_SetPendingSelectedIdentifier(int32_t identifier);
void SRCH_SetPendingExplicitMapInfoId(int32_t identifier);
void SRCH_ReleaseLockOnCamera();
int32_t SRCH_ExecuteCommand(int32_t command);
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
extern Vector3 g_searchCameraAnchor;
extern int32_t g_searchCameraAnchorYaw;
extern int32_t g_searchCameraAnchorPitch;
extern int32_t g_searchLockEyeYaw;
extern int32_t g_searchLockEyePitch;
extern float g_searchLockEyeDistance;
extern float g_searchLockEyeVelocity;
extern int32_t g_searchLockTargetYaw;
extern int32_t g_searchLockTargetPitch;
extern float g_searchLockTargetDistance;
extern float g_searchLockTargetVelocity;

void SRCH_DecayCameraDistance(float *distance, float *velocity, float coefficient, float weight);
void SRCH_PolarToPosition(float distance, int32_t yaw, int32_t pitch, Vector3 *position);
float SRCH_VectorToAngles(const Vector3 *direction, int32_t *yaw, int32_t *pitch);

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
enum SHEN_ENUM_CLASS SearchState SHEN_ENUM_BASE(int32_t) {
    Inactive = 0,
    IdleAwaitingTarget = 1,
    PendingScriptedLockOn = 2,
    ScriptedLockOnActive = 3,
    AutoCharacterLockOn = 4,
    RecenterAndFlipToScript = 5,
    ExitAndRestoreState = 6
};

struct SearchBlockingQuery {
    float lengthSquared;
    Vector2 start;
    Vector2 direction;
};

struct SearchScreenConstraint {
    float x;
    float z;
    uint32_t angle;
    int32_t value;
};

extern const SearchScreenConstraint kSearchScreenConstraints[63];

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
bool IsOutsideViewCone(const Vector3 *destination, const Vector3 *source);
uint32_t srchFindClosestCharacterToScreenCenter(Vector3 *worldStart, const Vector3 *destination);
int32_t srchGetTransformedEntityPosition(Vector3 *position, const Vector3 *origin);
bool srchCheckCanLockon(int32_t id, const Vector3 *cameraPosition, const Vector3 *target);
void srchFindClosestPointOnMapWithinAngle(int32_t center);
void srchResolveFocusedTarget();
int32_t FindCandidateInWorldOrScreen(const Vector3 *cameraPoint, Vector3 *position, const Vector3 *yawReference, const Vector3 *origin, int16_t searchCenterYaw,
    int16_t cameraYaw, bool screenSpace);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
typedef struct SearchLockFlagBits {
    uint32_t active : 1;
    uint32_t selected : 1;
    uint32_t bit29 : 1;
    uint32_t low : 29;
} SearchLockFlagBits;
#endif

#endif
