#include "common/types_dc.h"
#include "shenmue_dc.h"
#include "s1/task/vf_fighting_style_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/motion_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_manager_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/input_dc.h"
#include "s1/task/came_dc.h"
#include "s1/debug_print_dc.h"
#include "platform/dc/sdk_dc.h"
#include "common/math_dc.h"
#include <string.h>

int32_t SeparateFightCharacters(uint32_t first, uint32_t second) {
    Vector3 secondPosition;
    Vector3 firstPosition;
    Vector3 push;
    float distance;
    uint32_t yaw;
    GetFightPosition(first, &firstPosition);
    GetFightPosition(second, &secondPosition);
    distance = CalculatePlanarDistanceSquaredBetweenPoints(&secondPosition, &firstPosition);
    if (distance < 0.9f) {
        yaw = (ArcTan2Fixed(secondPosition.x - firstPosition.x, secondPosition.z - firstPosition.z) + 0x8000) & 0xffff;
        push.x = FightingStyle_NegativeSine(yaw) * (0.9f - distance);
        push.z = FightingStyle_NegativeCosine(yaw) * (0.9f - distance);
        secondPosition.x += push.x;
        secondPosition.z += push.z;
        SetFightPosition(second, &secondPosition);
        return 1;
    }
    return 0;
}

#endif
