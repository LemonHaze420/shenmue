#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/character_state_flags_dc.hpp"
#include "s2/event_character_model_dc.hpp"
#include "s2/event_character_state_dc.hpp"
#include "s2/map_control_dc.hpp"

namespace shenmue {
namespace s2 {

// @verified - d
void SetScenarioCharacterDrawControl(shen_name name, std::int32_t mode, std::int32_t argument) {
    Character *character;
    if (name) {
        const MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
        character = scenFindChara(control->scenarioTask, name);
    } else {
        character = 0;
    }
    switch (mode) {
    case 0:
        SetCharacterDrawControlEnabled(character, 0);
        break;
    case 1:
        SetCharacterDrawControlEnabled(character, 1);
        break;
    case 2:
        SetCharacterDrawControlEnabled(character, argument > 0);
        break;
    case 3:
    default:
        break;
    }
}

// @verified - d
void SetScenarioCharacterType(shen_name name, std::int32_t type) {
    MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    SetCharacterType(scenFindChara(control->scenarioTask, name), type);
}

} // namespace s2
} // namespace shenmue

#endif
