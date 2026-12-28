#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/character_dc.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/character_state_flags_dc.hpp"
#endif
#include "s2/fight.hpp"
#include "s2/face_controller_dc.hpp"
#include "s2/face_eye_control_dc.hpp"
#include "s2/lighting_dc.hpp"
#include "s2/math.hpp"
#include "s2/air_dc.hpp"
#include "s2/particle_effects.hpp"
#include "s2/fog_dc.hpp"
#include "s2/motion_node_dc.hpp"
#include "s2/camera_dc.hpp"
#include "s2/motion_work_dc.hpp"
#include "s2/motion_ground_dc.hpp"
#include "s2/legacy_sprite_dc.hpp"
#include "s2/door_state_dc.hpp"
#include "s2/door_control_dc.hpp"
#include "s2/event_film_dc.hpp"
#include "s2/event_character_dc.hpp"
#include "s2/field_query_dc.hpp"
#include "s2/area_jump_dc.hpp"
#include "s2/help_icon_dc.hpp"
#include "s2/ui_state_dc.hpp"
#include "s2/scenario_dc.hpp"
#include "s2/load_title.hpp"
#include "s2/author_load_dc.hpp"
#include "s2/event_overlay.hpp"
#include "s2/qron_dc.hpp"
#include "s2/camera_sequence_dc.hpp"
#include "s2/file_loader_dc.hpp"
#include "s2/map_control_dc.hpp"
#include "s2/map_info.hpp"
#include "s2/pak_dc.hpp"
#include "s2/screen_film_dc.hpp"
#include "s2/sound_table_dc.hpp"
#include "s2/sound_program.hpp"
#include "s2/conversation_dc.hpp"
#include "s2/conversation_playback_dc.hpp"
#include "s2/time_hud_dc.hpp"
#include "s2/weather_instruction_dc.hpp"
#include "s2/weather.hpp"
#include "s2/scene_state_dc.hpp"
#include "s2/search_runtime_dc.hpp"
#include "s2/window.hpp"
#include "s2/world_render.hpp"

namespace shenmue {
namespace s2 {
void AddWeatherInstructionFlags(std::uint32_t flags);
void RemoveWeatherInstructionFlags(std::uint32_t flags);
} // namespace s2
} // namespace shenmue

extern "C" {

#if SHENMUE_IS_DC && SHENMUE_IS_S2
__attribute__((renesas)) std::uint8_t *shenmue_s2_event_figpAssignModeFor(std::uint32_t name, std::uint8_t mode) {
    const shenmue::s2::MapControlData *const control =
        reinterpret_cast<const shenmue::s2::MapControlData *>(shenmue::s2::HLib::GetTaskParameter(shenmue::s2::g_mapControlTask));
    return shenmue::s2::figpAssignModeForCharacter(shenmue::s2::scenFindChara(control->scenarioTask, shenmue::shen_name(name)), mode);
}
void __attribute__((renesas)) shenmue_s2_event_figpSetFlagsBlendForBlur(std::uint32_t name, std::uint8_t scale, std::uint8_t direction) {
    const shenmue::s2::MapControlData *const control =
        reinterpret_cast<const shenmue::s2::MapControlData *>(shenmue::s2::HLib::GetTaskParameter(shenmue::s2::g_mapControlTask));
    shenmue::s2::figpAssignMotScaleAndDirFor(shenmue::s2::scenFindChara(control->scenarioTask, shenmue::shen_name(name)), scale, direction);
}
__attribute__((renesas)) shenmue::s2::FigurePoseControlPrefix *shenmue_s2_event_figpSetFlagModesFor(
    std::uint32_t name, std::uint8_t bitIndex, std::uint8_t enabled) {
    const shenmue::s2::MapControlData *const control =
        reinterpret_cast<const shenmue::s2::MapControlData *>(shenmue::s2::HLib::GetTaskParameter(shenmue::s2::g_mapControlTask));
    return shenmue::s2::EV_figpAssignFlagsFor(shenmue::s2::scenFindChara(control->scenarioTask, shenmue::shen_name(name)), bitIndex, enabled);
}

std::uint32_t __attribute__((renesas)) shenmue_s2_event_adfsSetCameraIdxForChara(std::uint32_t target, std::uint32_t source) {
    return shenmue::s2::RegisterConversationSpeakerAlias(shenmue::shen_name(target), shenmue::shen_name(source), 0);
}

#if !SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
std::uint32_t __attribute__((renesas)) shenmue_s2_event_AnimateMoneyAmount(std::int32_t initial, std::int32_t target, std::int32_t modeIndex) {
    return shenmue::s2::AnimateMoneyAmount(initial, target, modeIndex);
}
#endif

#endif

void __attribute__((renesas)) shenmue_s2_event_SetPersistentHelpIconState(std::uint32_t visible, std::uint32_t selected, std::int32_t merge) {
    if (merge) {
        shenmue::s2::CheckHelpIcon(visible, selected, shenmue::s2::CheckHelpIconOp_Add);
    } else {
        shenmue::s2::CheckHelpIcon(visible, selected, shenmue::s2::CheckHelpIconOp_Set);
    }
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void __attribute__((renesas)) shenmue_s2_event_SetButtonHelpIcon(std::uint16_t button, std::int32_t, std::int32_t, std::uint16_t state) {
    if (button == 0x100)
        button = 4;
    shenmue::s2::CheckHelpIcon(state == 1 ? button : 0, 0, shenmue::s2::CheckHelpIconOp_Set);
}

std::int32_t __attribute__((renesas)) shenmue_s2_event_GetButtonHelpIconResult() {
    return 0;
}
#endif

#if !SHENMUE_S2_GCC295
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void __attribute__((renesas)) shenmue_s2_event_SetMoneyRelatedUIElement(std::int16_t maximum, std::uint16_t duration, std::int16_t step) {
    shenmue::s2::SetMoneyRelatedUIElement(maximum, duration, step);
}
#endif

void __attribute__((renesas)) shenmue_s2_event_SetMoneyRelatedUIElementAlternative(std::int16_t maximum, std::uint16_t duration, std::int16_t step) {
    shenmue::s2::SetMoneyRelatedUIElement(maximum, duration, step);
}

void __attribute__((renesas)) shenmue_s2_event_SetMoneyRelatedUIElement_0(std::int32_t maximum, std::int16_t duration, std::int32_t step, std::uint32_t flags) {
    shenmue::s2::SetMoneyRelatedUIElement_0(maximum, duration, step, flags);
}
#endif

std::uint32_t *__attribute__((renesas)) shenmue_s2_event_FindChunkInCurrentMapInfo(const char name[4]) {
    return reinterpret_cast<std::uint32_t *>(reinterpret_cast<std::uintptr_t>(shenmue::s2::FindNativeChunk(name, shenmue::s2::GetCurrentMapInfo())) + 4);
}

std::uint32_t __attribute__((renesas)) shenmue_s2_event_EV_GetScreenFilmIsNotShowing() {
    __typeof__(reinterpret_cast<const shenmue::s2::MapControlData *>(shenmue::s2::HLib::GetTaskParameter(shenmue::s2::g_mapControlTask))) const control =
        reinterpret_cast<const shenmue::s2::MapControlData *>(shenmue::s2::HLib::GetTaskParameter(shenmue::s2::g_mapControlTask));
    return shenmue::s2::IsScreenFilmNotShowing(control->filmTask);
}

std::int32_t __attribute__((renesas)) shenmue_s2_event_BeginPrimarySampleExecution(std::uint32_t disabled) {
    return shenmue::s2::StartSampleProgram(disabled, shenmue::s2::SelectSampleProgram(shenmue::s2::g_samplePrograms));
}

std::int32_t __attribute__((renesas)) shenmue_s2_event_BeginSecondarySampleExecution(std::uint32_t disabled) {
    return shenmue::s2::StartSampleProgram(disabled, shenmue::s2::SelectSampleProgram(shenmue::s2::g_secondarySamplePrograms));
}

void __attribute__((renesas)) shenmue_s2_event_SetWeatherInstruction(std::uint32_t mask, std::int32_t enabled) {
    if (enabled)
        shenmue::s2::AddWeatherInstructionFlags(mask);
    else
        shenmue::s2::RemoveWeatherInstructionFlags(mask);
}

std::uint32_t __attribute__((renesas)) shenmue_s2_event_EV_LoadAudio(const char *name, std::uint32_t sceneIndex) {
    return shenmue::s2::LoadSoundProgram(name, sceneIndex, shenmue::s2::g_actNumber);
}

std::uint32_t __attribute__((renesas)) shenmue_s2_event_LoadSoundProgramWithoutSelectedRecord(const char *name, std::uint32_t sceneIndex) {
    const std::uint32_t result = shenmue::s2::LoadSoundProgram(name, sceneIndex, shenmue::s2::g_actNumber);
    shenmue::s2::ResetSelectedSoundProgram();
    return result;
}

}

#endif
