#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/task/char_hand_dc.h"
#endif
#include "s1/task/sond_dc.h"
#if SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/scnt_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <string.h>
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/player_control_dc.h"
#endif
#include "s1/ui_dc.h"
#else
#include "s1/motion_registry_dc.h"
#endif

#if !MATCHING
void CAME_GetEyePosition(Vector3 *position);
void CAME_GetTargetPosition(Vector3 *position);
void navRequestSpecialControl(uint32_t request);
void ryoReleaseControlBlock();
void ryoBlockControl();
void SCNT_DisableSubtitles(Task *scenario);
void UI_SetDefaultHelp(int8_t token, uint8_t button);
#endif

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/telephone_hand_update_dc.inc"
#endif

#endif
