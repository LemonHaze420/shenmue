#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_elevator.hpp"
#else
#include "s2/areas/area_elevator.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/map_control.hpp"
#include "s2/matrix_stack.hpp"
#include "s2/model_component.hpp"
#include <bit>
#include "s2/area_names.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2 {
#endif
#include "elevator_qa00.inc"
#if defined(SHENMUE_EVENT_OVERLAY)
#include "elevator_qc00.inc"
#include "elevator_qd00.inc"
#include "elevator_qe00.inc"
#include "elevator_qf00.inc"
#else
#include "elevator_qd00.inc"
#include "elevator_qf00.inc"
#include "elevator_qc00.inc"
#include "elevator_qe00.inc"
#endif
#include "elevator_qjbt.inc"
#if defined(SHENMUE_EVENT_OVERLAY)
AreaElevatorBinding *g_areaElevatorBindings = 0;
#else
AreaElevatorBinding *g_areaElevatorBindings{};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void ElevatorStuff(void)
#else
void ElevatorStuff()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    AreaElevatorBinding *row;
    int i;
    switch (g_currentMap) {
    case SHEN_NAME4('Q', 'A', '0', '0'):
#else
    if (g_currentMap.name == SHEN_NAME(QA00))
#endif
        g_areaElevatorBindings = areaElevatorsQA00;
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    case SHEN_NAME4('Q', 'C', '0', '0'):
#else
    else if (g_currentMap.name == SHEN_NAME(QC00))
#endif
        g_areaElevatorBindings = areaElevatorsQC00;
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    case SHEN_NAME4('Q', 'D', '0', '0'):
#else
    else if (g_currentMap.name == SHEN_NAME(QD00))
#endif
        g_areaElevatorBindings = areaElevatorsQD00;
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    case SHEN_NAME4('Q', 'E', '0', '0'):
#else
    else if (g_currentMap == AREA_QE00)
#endif
        g_areaElevatorBindings = areaElevatorsQE00;
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    case SHEN_NAME4('Q', 'F', '0', '0'):
    case SHEN_NAME4('Q', 'F', '0', '2'):
#else
    else if (g_currentMap.name == SHEN_NAME(QF00) || g_currentMap.name == SHEN_NAME(QF02))
#endif
        g_areaElevatorBindings = areaElevatorsQF00;
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    case SHEN_NAME4('Q', 'J', 'B', 'T'):
#else
    else if (g_currentMap == AREA_QJBT)
#endif
        g_areaElevatorBindings = areaElevatorsQJBT;
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    default:
        g_areaElevatorBindings = 0;
#else
    else {
        g_areaElevatorBindings = nullptr;
#endif
        return;
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    for (row = g_areaElevatorBindings; row->active; row++)
        for (i = 0; i < 4; i++) {
            row->characters[i] = FTBL.CreateEventCharacter(3, "XX515NTG", 0);
            if (row->characters[i])
                FTBL.EV_EnableCharacterDisplay(row->characters[i]);
#else
    for (auto *row = g_areaElevatorBindings; row->active; ++row) {
        for (auto &character : row->characters) {
            character = CreateEventCharacter(CharacterCreationHighModel, reinterpret_cast<const std::byte *>("XX515NTG"), {});
            if (character.name)
                EnableScenarioCharacterDisplay(character);
#endif
        }
#if !defined(SHENMUE_EVENT_OVERLAY)
}
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
int IsAreaElevatorFloorEnabled(int floor, unsigned int *masks) {
    int index = (floor + 15) / 16;
    int bit = (floor + 15) % 16;
    if (masks[index] & (1 << bit))
        return 1;
    else
        return 0;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateAreaElevatorBindings(const Vector3 *floorPosition, int floor)
#else
    Vector3 *UpdateAreaElevatorBindings(const Vector3 *floorPosition, std::uint32_t floor)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    AreaElevatorBinding *row;
#else
        Vector3 *result = reinterpret_cast<Vector3 *>(static_cast<std::uintptr_t>(floor));
#endif
    if (!g_areaElevatorBindings)
#if defined(SHENMUE_EVENT_OVERLAY)
        return;
    for (row = g_areaElevatorBindings; row->active; row++) {
        Vector3 positions[4] = {{.8f, 4.2f, 0}, {-.8f, 4.2f, 0}, {.8f, .6f, 0}, {-.8f, .6f, 0}};
        Vector3i rotations[4] = {{0, 32768, 0}, {32768, 0, 0}, {0, 32768, 0}, {32768, 0, 0}};
        Vector3i partRotations[4] = {{0, 0, 0}, {32768, 32768, 0}, {0, 0, 0}, {32768, 32768, 0}};
        int glyphOffsets[4] = {2, 1, 1, 0};
        Vector3 hidden = {0, -1000, 0}, shown = {0, 0, 0};
        int i, part;
        for (i = 0; i < 4; i++) {
            if (!row->characters[i])
#else
            return result;
        const std::int32_t firstFloor = std::bit_cast<std::int32_t>(floor + 15U);
        const std::int32_t secondFloor = std::bit_cast<std::int32_t>(floor + 14U);
        for (auto *row = g_areaElevatorBindings; row->active; ++row) {
            result = &row->position;
            Vector3 positions[]{{0.8f, 4.2f, 0.0f}, {-0.8f, 4.2f, 0.0f}, {0.8f, 0.6f, 0.0f}, {-0.8f, 0.6f, 0.0f}};
            Vector3i rotations[]{{0, 32768, 0}, {32768, 0, 0}, {0, 32768, 0}, {32768, 0, 0}};
            Vector3i partRotations[]{{0, 0, 0}, {32768, 32768, 0}, {0, 0, 0}, {32768, 32768, 0}};
            std::int32_t glyphOffsets[]{2, 1, 1, 0};
            for (std::int32_t index = 0; index != 4; ++index) {
                const shen_name character = row->characters[index];
                if (!character.name)
#endif
                continue;
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.ApplyScenarioTranslationAndRotation(&row->position, &row->rotation, &positions[i]);
            positions[i].y += floorPosition->y;
            FTBL.EV_AT_SetPos(row->characters[i], 0x38000000, &positions[i]);
            rotations[i].x += row->rotation.x;
            rotations[i].y += row->rotation.y;
            rotations[i].y += row->rotation.z;
            FTBL.EV_AT_SetAngY_0(row->characters[i], 0x38000000, &rotations[i], 0);
            glyphOffsets[i] += floor + 151;
            if (glyphOffsets[i] > 192)
                glyphOffsets[i] = 192;
            if (glyphOffsets[i] <= 152)
                switch (glyphOffsets[i]) {
                case 152:
                    glyphOffsets[i] = 194;
#else
                scenApplyTransRot(&row->position, &row->rotation, &positions[index]);
                positions[index].y += floorPosition->y;
                EV_AT_SetPos(character, EventTransformFlags::AllAxes, positions[index]);
                rotations[index].x += row->rotation.x;
                rotations[index].y += row->rotation.y + row->rotation.z;
                EV_AT_SetAngY(character, EventTransformFlags::AllAxes, rotations[index]);
                std::int32_t selected = std::bit_cast<std::int32_t>(floor + static_cast<std::uint32_t>(glyphOffsets[index]) + 151U);
                if (selected > 192)
                    selected = 192;
                else if (selected <= 152) {
                    switch (selected) {
                    case 148:
                        selected = 198;
                        break;
                    case 149:
                        selected = 197;
                        break;
                    case 150:
                        selected = 196;
#endif
                    break;
                case 151:
#if defined(SHENMUE_EVENT_OVERLAY)
                    glyphOffsets[i] = 195;
#else
                        selected = 195;
#endif
                    break;
#if defined(SHENMUE_EVENT_OVERLAY)
                case 150:
                    glyphOffsets[i] = 196;
                    break;
                case 149:
                    glyphOffsets[i] = 197;
                    break;
                case 148:
                    glyphOffsets[i] = 198;
#else
                    case 152:
                        selected = 194;
#endif
                    break;
                default:
#if defined(SHENMUE_EVENT_OVERLAY)
                    glyphOffsets[i] = 152;
#else
                        selected = 152;
#endif
                    break;
                }
#if defined(SHENMUE_EVENT_OVERLAY)
            for (part = 152; part <= 198; part++) {
#else
                }
                Vector3 shown{}, hidden{0.0f, -1000.0f, 0.0f};
                for (std::int32_t part = 152; part <= 198; ++part) {
#endif
                if (part == 193)
                    continue;
#if defined(SHENMUE_EVENT_OVERLAY)
                if (part == glyphOffsets[i])
                    FTBL.scenApplyPosOrRotToChildId(row->characters[i], part, &shown, &partRotations[i], 0);
                else
                    FTBL.scenApplyPosOrRotToChildId(row->characters[i], part, &hidden, 0, 0);
#else
                    const bool selectedPart = part == selected;
                    EV_scenApplyPosOrRotToPartOf(character, part, selectedPart ? &shown : &hidden, selectedPart ? &partRotations[index] : nullptr,
                                                 EventCharacterPartTransformMode::Absolute);
#endif
            }
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(row->characters[i]), 1);
            if (i < 2) {
                if (IsAreaElevatorFloorEnabled(floor, row->floorMasks))
                    FTBL.EV_EnableCharacterDisplay(row->characters[i]);
                else
                    FTBL.EV_DisableCharacterDisplay(row->characters[i]);
            } else {
                if (IsAreaElevatorFloorEnabled(floor - 1, row->floorMasks))
                    FTBL.EV_EnableCharacterDisplay(row->characters[i]);
                else
                    FTBL.EV_DisableCharacterDisplay(row->characters[i]);
            }
#else
                SetPluralControlFor(ctrlGetCharaByName(character), 1);
                const std::int32_t displayFloor = index < 2 ? firstFloor : secondFloor;
                const std::uint32_t mask = row->floorMasks[displayFloor / 16];
                if ((mask >> (static_cast<std::uint32_t>(displayFloor % 16) & 31U)) & 1U)
                    EnableScenarioCharacterDisplay(character);
                else
                    DisableScenarioCharacterDisplay(character);
#endif
        }
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    return result;
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2
#endif
