#if defined(SHENMUE_EVENT_OVERLAY)

#include "s2/areas/area_entities.hpp"

void areaClearAreaEntities(void)
{
    shen_name package[3];
    int i;
    if (g_actNumber == 1)
        return;
    if (FTBL.EV_GetShenmueFlag(49)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM) || defined(SHENMUE_AREA_ENTITIES_EARLY_FLAGS)
        || FTBL.EV_GetShenmueFlag(322)
#else
        || (FTBL.EV_GetShenmueFlag(483) && (FTBL.EV_GetPlayerFlag(11, 821) & FTBL.EV_GetPlayerFlag(11, 822) & FTBL.EV_GetPlayerFlag(11, 823)) == 0)
#endif
        || FTBL.EV_GetShenmueFlag(270)) {
        package[0] = AREA_ENTITY_PACKAGE;
        package[1] = g_currentMap;
        package[2] = 0;
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.EV_ResetFreeTalkFlags();
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)package, 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        FTBL.CreateEventCharacter(3, 0, AREA_ENTITY_BASE);
        for (i = 0; i < 22; i++) {
            if (areaEntityPlacements[i].area == g_currentMap)
                PlaceAreaEntityGroup(i);
        }
        FTBL.SetScenarioCharacterKillMode(AREA_ENTITY_BASE, 1);
        FTBL.EV_NPC_NewLoadSw_0(1);
    }
}

void PlaceAreaEntityGroup(int placementIndex)
{
    Vector3i rotation;
    int characterIndex;
    rotation.x = 0;
    rotation.y = areaEntityPlacements[placementIndex].yaw;
    rotation.z = 0;
    FTBL.EV_AT_SetPos(AREA_ENTITY_BASE, 0x38000000, &areaEntityPlacements[placementIndex].position);
    FTBL.EV_AT_SetAngY_0(AREA_ENTITY_BASE, 0x38000000, &rotation, 0);
    for (characterIndex = 0; characterIndex < 4; characterIndex++)
        PlaceAreaEntity(placementIndex, characterIndex);
}

void PlaceAreaEntity(int placementIndex, int characterIndex)
{
    Vector3 position;
    Vector3i rotation;
    shen_name character;
    int selector;
    character = areaEntityPlacements[placementIndex].character + (characterIndex << 24);
    if (placementIndex > 15)
        placementIndex -= 16;
    selector = (FTBL.EV_GetPlayerFlag(15, placementIndex + 16) >> (characterIndex * 2)) & 3;
    position.x = areaEntityOffsets[selector].x + characterIndex * 0.1f;
    position.y = 0.75f;
    position.z = areaEntityOffsets[selector].z;
    rotation.x = rotation.z = 0;
    rotation.y = 40960;
    FTBL.AT_SetLocalBaseChara(character, AREA_ENTITY_BASE);
    FTBL.EV_AT_SetPos(character, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(character, 0x38000000, &rotation, 0);
    FTBL.AT_SetLocalBaseChara(character, 0xffffffffU);
}

const Vector3 areaEntityOffsets[3] = {{-0.15f, 0.75f, 0.3f}, {-0.15f, 0.75f, 0.4f}, {-0.15f, 0.75f, 0.5f}};
AreaEntityPlacement areaEntityPlacements[22] = {
#include "area_entity_placements.inc"
};
#else
#include "s2/areas/area_entities.hpp"
#include "s2/area_event.hpp"
#include "s2/character.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_runtime.hpp"
#include "s2/map_control.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/scene_data.hpp"

#include <cstring>

namespace shenmue::s2 {

void PlaceAreaEntity(std::int32_t placementIndex, std::int32_t characterIndex) {
    const std::int16_t flagIndex = static_cast<std::int16_t>((placementIndex < 16 ? placementIndex : placementIndex - 16) + 16);
    const AreaEntityPlacement &placement = AREA_ENTITY_PLACEMENTS[placementIndex];
    const shen_name character{placement.character.name + (static_cast<std::uint32_t>(characterIndex) << 24)};
    const std::int32_t flags = static_cast<std::int32_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Stat, flagIndex));
    const std::int32_t selector = (flags >> (2 * characterIndex)) & 3;
    const std::byte *const offset = reinterpret_cast<const std::byte *>(&AREA_ENTITY_POSITION_IMAGE) + selector * sizeof(Vector3);
    float x;
    float z;
    std::memcpy(&x, offset, sizeof(x));
    std::memcpy(&z, offset + offsetof(Vector3, z), sizeof(z));
    const Vector3 position{.x = characterIndex * 0.1f + x, .y = 0.75f, .z = z};
    const Vector3i rotation{.x = 0, .y = 40960, .z = 0};
    AT_SetLocalBaseChara(character, AREA_ENTITY_BASE);
    EV_AT_SetPos(character, EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(character, EventTransformFlags::AllAxes, rotation, nullptr);
    AT_SetLocalBaseChara(character, EVENT_CHARACTER_INVALID);
}

void PlaceAreaEntityGroup(std::int32_t placementIndex) {
    const AreaEntityPlacement &placement = AREA_ENTITY_PLACEMENTS[placementIndex];
    const Vector3i rotation{.x = 0, .y = placement.yaw, .z = 0};
    EV_AT_SetPos(AREA_ENTITY_BASE, EventTransformFlags::AllAxes, placement.position);
    EV_AT_SetAngY(AREA_ENTITY_BASE, EventTransformFlags::AllAxes, rotation, nullptr);
    for (std::int32_t characterIndex = 0; characterIndex < 4; ++characterIndex)
        PlaceAreaEntity(placementIndex, characterIndex);
}

void areaClearAreaEntities() {
    if (g_actNumber == 1)
        return;
    bool enabled = EV_GetShenmueFlag(0x31) != 0;
    if (!enabled && EV_GetShenmueFlag(0x1e3)) {
        std::int64_t flags = EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 823);
        flags &= EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 822);
        flags &= EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 821);
        enabled = flags == 0;
    }
    if (!enabled && !EV_GetShenmueFlag(0x10e))
        return;
    char packageName[12]{};
    std::memcpy(packageName, &AREA_ENTITY_PACKAGE.name, sizeof(AREA_ENTITY_PACKAGE.name));
    std::memcpy(packageName + 4, &g_currentMap.name, sizeof(g_currentMap.name));
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    const char *const directory = Filepath_Gen(FilepathGenMode::SceneDirectory);
    EV_pakUtils(
        PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(directory), reinterpret_cast<std::uintptr_t>(packageName));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, AREA_ENTITY_BASE);
    for (std::int32_t index = 0; index < 22; ++index) {
        if (AREA_ENTITY_PLACEMENTS[index].area.name == g_currentMap.name)
            PlaceAreaEntityGroup(index);
    }
    SetCharaKill(AREA_ENTITY_BASE, 1);
    EV_NPC_NewLoadSw(1);
}

} // namespace shenmue::s2
#endif
