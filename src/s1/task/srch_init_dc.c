#include "shenmue_dc.h"
#include "s1/task/srch_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

uint32_t g_searchLockOnFlags = 0;
const SearchEntry *g_searchEntries = nullptr;
int32_t g_searchCandidateYawConeWidth = 0;
float g_maxCharacterSearchExtent = 0.0f;
float g_fallbackSearchExtent = 0.0f;
float g_searchTargetDistance = 0.0f;
int32_t g_searchPendingExplicitMapInfoId = 0;
int32_t g_searchCameraTransitionActive = 0;
float g_searchAccumulatedOffset = 0.0f;
SearchFocusAction *g_searchFocusedAction = nullptr;
int32_t g_searchCurrentIdentifier = -1;
int32_t g_searchEntrySelectorFilter = -1;
int32_t g_searchFocusPhase = 0;
int16_t g_searchFocusHoldFrames = 0;
int16_t g_searchFocusStickX = 0;
int16_t g_searchFocusStickY = 0;
int16_t g_searchFocusTrigger = 0;
Vector3 g_searchFocusReferencePosition = SHEN_ZERO;
Vector3 g_searchFocusEye = SHEN_ZERO;
Vector3 g_searchFocusTarget = SHEN_ZERO;
int32_t g_currentSearchState = 0;
int32_t g_searchCandidateId = 0;
int32_t g_searchLockCameraPhase = 0;
int32_t g_searchAnyInputPressedLatched = 0;
int32_t g_searchAPressedLatched = 0;
int8_t g_searchPreviousHelpToken = 0;
uint8_t g_searchPreviousHelpButton = 0;
int32_t g_searchTemporaryFocusedCharacter = 0;
int32_t g_searchTickCount = 0;
int32_t g_searchUpdatesThisFrame = 0;
int32_t g_searchCachedResult = 0;
int32_t g_searchCachedFocused = 0;
int32_t g_searchCachedUpdateResult = 0;

#endif
