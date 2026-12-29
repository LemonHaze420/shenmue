#include "shenmue_dc.h"
#include "s1/character_components_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/sond_dc.h"
#include "common/math_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/player_control_dc.h"
#include <mathf.h>
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

int strcasecmp(const char *left, const char *right);
#define STEP_PARAMETER(name) name

#if SHENMUE_IS_S1

#if !defined(SHENMUE_S1_SHC)
SHEN_INLINE
#endif
const uint32_t kFootstepSoundCommands[18] = {0x804003abU, 0x0003abU, 0x0403abU, 0x0803abU, 0x0c03abU, 0x1003abU, 0x1403abU, 0x1803abU,
    0x801c03abU, 0x802003abU, 0x802403abU, 0x802803abU, 0x802c03abU, 0x803003abU, 0x803403abU, 0x3803abU, 0x3c03abU, 0x804003abU};

void Shenmue_ExecuteAicaCommand(uint32_t command, Character *character) {
    Vector3 position;
    uint32_t material;
    uint32_t sound;
    const StepWork *step;
    command &= 0x7fffffU;
    step = ((const StepWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_STEP))));
    if (!step || !step->enabled)
        return;

    MOTI_GetCurrentRootPosition(MOTN_getMOTM(character), &position);
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    material = COLS_GetSoundMaterialAt(position.x, position.z);
    if (!material)
        material = ((uint32_t)(((int8_t)(step->mode))));
    sound = kFootstepSoundCommands[material & 0xffffU];
    if (((int32_t)(sound)) < 0)
        sound &= 0x7fffffffU;
    if (command == 6U || command == 7U)
        shenExecuteAICACommand(sound + 0x30000U, 0, 0);
    else
        shenExecuteAICACommand(sound + ((RandomInt() % 3U) << 16), 0, 0);
}

#endif

void STEP_SetParameter(Character *character, StepParameter parameter, uint8_t value) {
    StepWork *const work = ((StepWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_STEP))));
    if (!work)
        return;
    switch (parameter) {
    case STEP_PARAMETER(Enabled):
        work->enabled = value;
        break;
    case STEP_PARAMETER(Mode):
        work->mode = value;
        break;
    }
}

void STEP_Allocate(Character *character, const char *surface, int32_t mode) {
    StepWork *const work = ((StepWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_STEP), sizeof(StepWork), nullptr)));
    if (!strcasecmp(surface, "SOFT"))
        work->surface = StepSoft;
    else if (!strcasecmp(surface, "NORMAL"))
        work->surface = StepNormal;
    else if (!strcasecmp(surface, "HARD"))
        work->surface = StepHard;
    work->mode = ((uint8_t)(mode));
    work->enabled = 1;
}

#if SHENMUE_IS_DEMO
void STEP_NoOp_1(void) {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void STEP_NoOp_0(void) {
}
#endif

#endif
