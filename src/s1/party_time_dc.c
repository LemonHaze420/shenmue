#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_navigation_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#if SHENMUE_IS_DEMO
#include "common/types_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/face_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/mbst_dc.h"
#include "s1/matrix_stack_dc.h"
#include "s1/task/came_dc.h"
#include "s1/character_components_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/task/vf_fighting_style_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/cloth_model_dc.h"
#include "s1/osage_dc.h"
#include "s1/motion_primary_dc.h"
#include "s1/motion_tmnm_dc.h"
#include "platform/dc/matrix_dc.h"
#endif
#if SHENMUE_IS_S1
#include "common/types_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/face_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/mbst_dc.h"
#include "s1/matrix_stack_dc.h"
#include "s1/task/came_dc.h"
#include "s1/character_components_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/task/vf_fighting_style_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/cloth_model_dc.h"
#include "s1/osage_dc.h"
#include "s1/motion_primary_dc.h"
#include "s1/motion_tmnm_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/task/scen/retail_dc.h"
#include <string.h>
#endif

void PTTM_Allocate(Character *character) {
    PartyTimeWork *const work = ((PartyTimeWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_PTTM), sizeof(PartyTimeWork), PTTM_Callback)));
    work->state = 0;
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_PTTM), 0);
}

void PTTM_Callback(Character *character, void *payload) {
    if (((int8_t)(((PartyTimeWork *)(payload))->state)) == 1) {
    }
}

void Script_PTTMRelated(ScenarioContext *context, void *rawParams) {
    Character *const follower = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[1]);
    PartyTimeWork *const work = ((PartyTimeWork *)(GetHeapMemoryForMODL(follower, SHEN_NAME_VALUE(COMPONENT_PTTM))));
    if (*((const int32_t *)(rawParams)) == -1) {
        MOTI_SetPendingAnimation(MOTN_getMOTM(follower), 236);
        work->state = 0;
        return;
    }
    work->leader = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    work->follower = follower;
    work->mode = ((uint8_t)(((const uint32_t *)(rawParams))[2]));
    work->state = 1;
    MOTM_SetActive(follower, 0);
    CHAR_SetComponentActive(follower, SHEN_NAME_VALUE(COMPONENT_PTTM), 1);
}

#endif
