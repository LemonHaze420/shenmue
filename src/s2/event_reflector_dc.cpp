#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/event_character_state_dc.hpp"
#include "s2/map_control_dc.hpp"
#include "s2/map_visibility_dc.hpp"
#include "s2/reflector_board_dc.hpp"

namespace shenmue {
namespace s2 {

// @verified - d
ReflectorBoardWork *SetScenarioReflectorBoardValues(shen_name name, const Vector4 *values) {
    const MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    return SetReflectorBoardValues(scenFindChara(control->scenarioTask, name), values);
}

// @verified - d
void SetScenarioReflectorBoardMode(shen_name name, std::int32_t sector) {
    const MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    ResetReflectorBoardMode(scenFindChara(control->scenarioTask, name), sector);
}

// @verified - d
void EV_SetMapModelAlternateTraversalEnabled(std::uint32_t enabled, std::int32_t index) {
    SetMapModelAlternateTraversalEnabled(enabled, index);
}

void EV_SetCharacterMirrorPlane(const CharacterMirrorPlane *plane, const Vector3i *rotation) {
    SetCharacterMirrorPlane(plane, rotation);
}

} // namespace s2
} // namespace shenmue

#endif
