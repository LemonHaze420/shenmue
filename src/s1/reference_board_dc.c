#include "shenmue_dc.h"

#include "s1/reference_board_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/lighting_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/ctrl_dc.h"
#include "platform/dc/sdk_dc.h"

uint32_t g_refBoardActive = 0;
Vector4 g_refBoardDefaultColour = SHEN_ZERO;
Vector3 g_refBoardSavedDirection = SHEN_ZERO;
Vector4 g_refBoardSavedColour = SHEN_ZERO;

int32_t CONV_HasParticipant(Character *character) {
    int32_t index;
    for (index = 0; index < g_Conv.participantCount; ++index) {
        if (g_Conv.participantEntities[index] == character)
            return 1;
    }
    return 0;
}

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/scen_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/came_dc.h"
#include "s1/motion_dc.h"
#include "s1/lighting_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

uint32_t g_refBoardActive;
Vector4 g_refBoardDefaultColour;
int32_t g_refBoardDefaultType;
int32_t g_refBoardDefaultAngle;
Vector3 g_refBoardSavedDirection = SHEN_ZERO;
Vector4 g_refBoardSavedColour = SHEN_ZERO;

float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second);

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1)

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1)

int32_t CONV_HasParticipant(Character *character) {
    int32_t index;
    for (index = 0; index < ((int8_t)(g_Conv.participantCount)); ++index)
        if (g_Conv.participantEntities[index] == character)
            return 1;
    return 0;
}

#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#endif
