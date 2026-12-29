#include "s2/areas/area_weg0.hpp"
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/field_collision.hpp"
#include "s2/sound_program.hpp"
#include "s2/areas/area_jukebox.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/qte_game_entry.hpp"
#include "s2/screen_film.hpp"
#include "s2/scene_data.hpp"
namespace shenmue::s2::areas {
namespace {
std::int16_t previousRegion{};
std::int32_t initialAudioPending{};
constexpr EventDartsPlacement dartPlacements[]{
    {0, {0, 16384, 0}, {203.10000610351562f, 100.80000305175781f, 97.0f}, SHEN_NAME(DAR1), SHEN_NAME(DAR2)},
    {1, {0, 16384, 0}, {203.10000610351562f, 100.80000305175781f, 95.0f}, SHEN_NAME(DAR2), SHEN_NAME(DAR2)},
    {1, {0, 16384, 0}, {203.10000610351562f, 100.80000305175781f, 97.0f}, SHEN_NAME(DAR1), SHEN_NAME(DAR1)},
    {0, {0, 49152, 0}, {210.8769989013672f, 100.80000305175781f, 94.0999984741211f}, SHEN_NAME(DAR3), SHEN_NAME(DAR3)},
};
constexpr EventDartsEnemy primaryEnemy{SHEN_NAME(XHO_), 4, 0, 0};
constexpr EventDartsEnemy alternateEnemy{SHEN_NAME(HLN_), 2, 0, 0};
constexpr shen_name dartVisibility[]{SHEN_NAME(DRT0), SHEN_NAME(DRT1), SHEN_NAME(DRT2), SHEN_NAME(TITL), SHEN_NAME(MIT1), SHEN_NAME(MIT2), SHEN_NAME(MIT3),
    SHEN_NAME(QTEM), SHEN_NAME(VM00), SHEN_NAME(NULL)};
constexpr shen_name jukeboxVisibility[]{SHEN_NAME(JBOX), SHEN_NAME(ST01), SHEN_NAME(ST02), SHEN_NAME(ST03), SHEN_NAME(ST04), SHEN_NAME(ST05), SHEN_NAME(ST06),
    SHEN_NAME(ST07), SHEN_NAME(ST08), SHEN_NAME(ST09), SHEN_NAME(ST10), SHEN_NAME(ST11), SHEN_NAME(ST12), SHEN_NAME(ST13), SHEN_NAME(ST14), SHEN_NAME(ST15),
    SHEN_NAME(ST16), SHEN_NAME(ST17), SHEN_NAME(ST18), SHEN_NAME(ST19), SHEN_NAME(ST20), SHEN_NAME(NULL)};

void DispatchKhin();
void UpdateVisibility();
std::int32_t GetPlayerRegion();
#else
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static unsigned short previousRegion;
static int initialAudioPending;
#endif
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameter) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.HLib_EnqueueTaskWithoutParameter(WEG0MainLoop, 4, 11, TASK_EVNT);
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    FTBL.AssignLightParams(1, 1);
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.AssignLightProgram(2);
    FTBL.AssignLightProgram(3);
    FTBL.AssignLightProgram(4);
    FTBL.AssignLightProgram(5);
    FTBL.AssignLightProgram(6);
    FTBL.SetupLightConfig();
    FTBL.CheckIsArgEquZero(1, 1);
    FTBL.HLib_EnqueueTaskWithoutParameter(EVT_JB_InitWk_Callback, 5, 11, TASK_EVNT);
#else
    previousRegion = 0;
    initialAudioPending = 1;
    FTBL.HLib_EnqueueTaskWithoutParameter(WEG0MainLoop, 4, 11, TASK_EVNT);
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    if (!FTBL.EV_GetPlayerFlag(11, 1014) || g_entryPoint == 20)
        FTBL.HLib_EnqueueTaskWithoutParameter(EVT_JB_InitWk_Callback, 5, 11, TASK_EVNT);
    if (FTBL.EV_GetPlayerFlag(11, 1014))
        FTBL.SetPlayerGameFlags(22, 1);
    FTBL.SetObjectFlagByIndex(7, 0);
#endif
    EVT_QteGameEnter();
    if (FTBL.EV_GetShenmueFlag(0x33b)) {
        EVT_SetEnemyDarts(dartPlacements, &primaryEnemy, 0);
        EVT_DartsEasySingle(dartPlacements + 1, 3);
        QueueConditionalNpcLoads(dartNpcLoads);
    } else if (FTBL.EV_GetShenmueFlag(0x396)) {
        EVT_SetEnemyDarts(dartPlacements, &alternateEnemy, 0);
        EVT_DartsEasySingle(dartPlacements + 1, 3);
        QueueConditionalNpcLoads(dartNpcLoads);
    } else {
        EVT_DartsEasySingle(dartPlacements + 1, 3);
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('D', 'A', 'R', 'T'), 0);
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.EV_GetShenmueFlag(0x39d)) {
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('r', 'o', 'u', 'p'));
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('r', 'o', 'p', 'e'), 0);
    } else {
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('r', 'o', 'u', 'p'));
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('r', 'o', 'p', 'e'), 1);
    }
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int night)
#else
void ApplyLighting()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    WEG0LoadAudio(night);
#else
    float reflection[4];
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.EV_SetWeatherInstruction(0xc, 0);
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.SetDefaultVS();
    FTBL.AssignLightParams(1, 1);
    if (FTBL.EV_GetPlayerFlag(11, 1015)) {
        FTBL.DebugLogToFileRemoved("===  DISC_4 ====\n");
        FTBL.SetMapFieldDepthSlotEnabled(0, 3);
        FTBL.SetMapFieldDepthSlotEnabled(0, 5);
    }
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.AssignLightProgram(2);
    FTBL.AssignLightProgram(3);
    FTBL.AssignLightProgram(4);
    FTBL.AssignLightProgram(5);
    FTBL.AssignLightProgram(6);
    FTBL.SetupLightConfig();
    FTBL.ApplyCharacterGeometryLighting(FTBL.ctrlGetCharaByName(SHEN_NAME4('D', 'R', 'T', '0')), 0);
    FTBL.ApplyCharacterGeometryLighting(FTBL.ctrlGetCharaByName(SHEN_NAME4('D', 'R', 'T', '1')), 0);
    FTBL.ApplyCharacterGeometryLighting(FTBL.ctrlGetCharaByName(SHEN_NAME4('D', 'R', 'T', '2')), 0);
    FTBL.ApplyCharacterGeometryLighting(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'I', 'T', 'L')), 0);
    reflection[0] = 1.0f;
    reflection[1] = 0.8f;
    reflection[2] = 0.8f;
    reflection[3] = 0.8f;
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '1'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '3'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '5'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '7'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '9'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '1'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '3'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '5'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '7'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '9'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '2'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '4'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '6'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '8'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '0'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '2'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '4'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '6'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '8'), reflection);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '2', '0'), reflection);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 1);
    WEG0LoadAudio(night);
#endif

#else

    EV_SetWeatherInstruction(0x780, 0);
    EV_SetWeatherInstruction(0x0c, 0);
    SetMapModelDataDefaultVertexShader();
    SetDefaultVS();
    EV_AssignLightParams(1, 1);
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1015)) {
        SetMapModelWeatherLightingOverride(3, 0);
        SetMapModelWeatherLightingOverride(5, 0);
    }
    EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    for (std::int32_t index = 2; index < 7; ++index)
        AssignLightProgram(index);
    SetupLightConfig();
    SetPluralControlFor(ctrlGetScenarioChara(SHEN_NAME(DRT0)), 0);
    SetPluralControlFor(ctrlGetScenarioChara(SHEN_NAME(DRT1)), 0);
    SetPluralControlFor(ctrlGetScenarioChara(SHEN_NAME(DRT2)), 0);
    SetPluralControlFor(ctrlGetScenarioChara(SHEN_NAME(TITL)), 0);
    const Vector4 reflection{1.0f, 0.800000011920929f, 0.800000011920929f, 0.800000011920929f};
    for (std::int32_t index = 1; index <= 19; index += 2) {
        const shen_name name{make_shen_name('S', 'T', static_cast<char>('0' + index / 10), static_cast<char>('0' + index % 10))};
        SetScenarioReflectorBoardValues(name, &reflection);
    }
    for (std::int32_t index = 2; index <= 20; index += 2) {
        const shen_name name{make_shen_name('S', 'T', static_cast<char>('0' + index / 10), static_cast<char>('0' + index % 10))};
        SetScenarioReflectorBoardValues(name, &reflection);
    }
    SetPluralControlFor(ctrlGetScenarioChara(SHEN_NAME(RYO_)), 1);

#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void WEG0LoadAudio(int night) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_LoadCutsceneFromCurrentScene("WEG0");
    if (!FTBL.EV_GetPlayerFlag(11, 1015))
        FTBL.EV_LoadAudio("WEG0_000", 0);
#endif
}
#endif

void WEG0MainLoop(void *data) {

    if (FTBL.ryoNotBusy())
        DispatchKhin();
#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    UpdateVisibility();
    if (FTBL.EV_GetShenmueFlag(0x39d)) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('r', 'o', 'u', 'p'));
#else
        DisableScenarioCharacterDisplay(SHEN_NAME(roup));
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('r', 'o', 'p', 'e'), 0);
#else
        ToggleFlagOnFieldEntity(SHEN_NAME(rope), 0);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('r', 'o', 'u', 'p'));
#else
        EnableScenarioCharacterDisplay(SHEN_NAME(roup));
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('r', 'o', 'p', 'e'), 1);
#else
        ToggleFlagOnFieldEntity(SHEN_NAME(rope), 1);
#endif
    }
#endif
}

void DispatchKhin() {
#if defined(SHENMUE_EVENT_OVERLAY)

    int work[2];
    work[0] = 0;
    work[1] = 32;
    if (!FTBL.shenGetMinutesUntilNextFrameMinute()
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        && FTBL.EV_GetPlayerFlag(11, 1809)
#endif
        && !FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "KHIN", 0, 0)) {
        FTBL.SetPlayerControlEnabled(0);
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.EV_ResetFreeTalkFlags();
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY), (int)"KHIN", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "KHIN", 0, 0);
        FTBL.ExecuteCurrAreaMainFunc("KHIN.EV3", work);
    }

#else

    std::uint64_t work = 0x2000000000ULL;
    if (!shenGetMinutesUntilNextFrameMinute() && EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1809) &&
        !EV_pakUtils(PakCategory::Package, PakPackageOp::IsLoaded, reinterpret_cast<std::uintptr_t>("KHIN"), 0)) {
        SetPlayerControlEnabled(0);
        EV_NPC_NewLoadSw(0);
        EV_ResetFreeTalkFlags();
        EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::PackDirectory)),
            reinterpret_cast<std::uintptr_t>("KHIN"));
        EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
        EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("KHIN"), 0);
        ExecuteAreaMainFunction("KHIN.EV3", reinterpret_cast<std::uintptr_t>(&work));
    }

#endif
}

#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void UpdateVisibility() {
#if defined(SHENMUE_EVENT_OVERLAY)

    Vector3 position;
    int region = GetPlayerRegion(&position);
    short flags, index;
    if (previousRegion == region)
        return;
    previousRegion = region;
    flags = 0;
    if (region == 1)
        flags |= 285;
    else if (region == 3) {
        flags |= 618;
        if (FTBL.EV_GetPlayerFlag(11, 1015) && initialAudioPending) {
            FTBL.EV_LoadAudio("WEG0_000", 0);
            initialAudioPending = 0;
        }
    } else if (region == 5)
        flags |= 136;
    else if (region == 2)
        flags |= 125;
    else if (region == 4)
        flags |= 622;
    else if (region == 6)
        flags |= 168;
    FTBL.SetObjectFlagByIndex(1, flags & 4);
    FTBL.SetObjectFlagByIndex(2, flags & 8);
    FTBL.SetObjectFlagByIndex(3, flags & 16);
    FTBL.SetObjectFlagByIndex(4, flags & 32);
    FTBL.SetObjectFlagByIndex(5, flags & 64);
    FTBL.SetObjectFlagByIndex(6, flags & 128);
    FTBL.SetMapFieldDepthSlotEnabled(flags & 256, 3);
    FTBL.SetMapFieldDepthSlotEnabled(flags & 512, 5);
    if (flags & 1) {
        FTBL.DebugLogToFileRemoved(" draw 1F-chara \n");
        for (index = 0; dartVisibility[index] != SHEN_NAME4('N', 'U', 'L', 'L'); index++)
            FTBL.EV_EnableCharacterDisplay(dartVisibility[index]);
    } else {
        FTBL.DebugLogToFileRemoved(" Hide 1F-chara \n");
        for (index = 0; dartVisibility[index] != SHEN_NAME4('N', 'U', 'L', 'L'); index++)
            FTBL.EV_DisableCharacterDisplay(dartVisibility[index]);
    }
    if (flags & 2) {
        FTBL.DebugLogToFileRemoved(" draw 2F-chara \n");
        for (index = 0; jukeboxVisibility[index] != SHEN_NAME4('N', 'U', 'L', 'L'); index++)
            FTBL.EV_EnableCharacterDisplay(jukeboxVisibility[index]);
    } else {
        FTBL.DebugLogToFileRemoved(" Hide 2F-chara \n");
        for (index = 0; jukeboxVisibility[index] != SHEN_NAME4('N', 'U', 'L', 'L'); index++)
            FTBL.EV_DisableCharacterDisplay(jukeboxVisibility[index]);
    }

#else

    const std::int32_t region = GetPlayerRegion();
    if (previousRegion == region)
        return;
    previousRegion = static_cast<std::int16_t>(region);
    std::int16_t flags = 0;
    switch (region) {
    case 1:
        flags = 285;
        break;
    case 3:
        flags = 618;
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1015) && initialAudioPending) {
            EV_LoadAudio("WEG0_000", 0);
            initialAudioPending = 0;
        }
        break;
    case 5:
        flags = 136;
        break;
    case 2:
        flags = 125;
        break;
    case 4:
        flags = 622;
        break;
    case 6:
        flags = 168;
        break;
    }
    for (std::int32_t index = 1; index <= 6; ++index)
        EV_SetObjectFlagByIndex(index, flags & (1 << (index + 1)));
    SetMapModelWeatherLightingOverride(3, flags & 0x100);
    SetMapModelWeatherLightingOverride(5, flags & 0x200);
    for (std::int16_t index = 0; dartVisibility[index].name != 0x4c4c554eU; ++index) {
        if (flags & 1)
            EnableScenarioCharacterDisplay(dartVisibility[index]);
        else
            DisableScenarioCharacterDisplay(dartVisibility[index]);
    }
    for (std::int16_t index = 0; jukeboxVisibility[index].name != 0x4c4c554eU; ++index) {
        if (flags & 2)
            EnableScenarioCharacterDisplay(jukeboxVisibility[index]);
        else
            DisableScenarioCharacterDisplay(jukeboxVisibility[index]);
    }

#endif
}

#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(SHENMUE_EVENT_OVERLAY)
int GetPlayerRegion(Vector3 *position)
#else
std::int32_t GetPlayerRegion()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    FTBL.GetCharaPosition(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, position, 0x40000000);
    if (position->x > 205.5f) {
        if (position->y <= 102.0f)
            return 1;
        if (position->y > 102.0f && position->y <= 106.8f)
            return 3;
        if (position->y > 106.8f)
            return 5;
    } else {
        if (position->y <= 102.0f)
            return 2;
        if (position->y > 102.0f && position->y <= 106.8f)
            return 4;
        if (position->y > 106.8f)
            return 6;
    }
    return 1;

#else

    Vector3 position;
    EV_GetCharaPosition(SHEN_NAME(RYO_), CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    if (position.x <= 205.0f) {
        if (position.y > 102.0f)
            return static_cast<double>(position.y) > 106.8 ? 6 : 4;
        return 2;
    }
    if (position.y <= 102.0f)
        return 1;
    return static_cast<double>(position.y) > 106.8 ? 5 : 3;

#endif
}

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void AreaWEG0Init() {
    previousRegion = 0;
    initialAudioPending = 0;
}
void AreaWEG0Main(std::uint32_t) {
    initialAudioPending = 1;
    previousRegion = 0;
    HLib::EnqueueTaskWithoutParameter(WEG0MainLoop, 4, 0x0b, static_cast<std::int32_t>(SHEN_NAME(EVNT)));
    EV_GetShenmueFlag(FLAG_NIGHT_TIME_ENFORCED);
    ApplyLighting();
    EV_LoadCutsceneFromCurrentScene("WEG0");
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1015))
        EV_LoadAudio("WEG0_000", 0);
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014) || g_entryPoint == 20)
        HLib::EnqueueTaskWithoutParameter(EVT_JB_InitWk_Callback, 5, 0x0b, static_cast<std::int32_t>(SHEN_NAME(EVNT)));
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014))
        SetPlayerGameFlags(PlayerGameFlagMode::Bit22, reinterpret_cast<void *>(1));
    EV_SetObjectFlagByIndex(7, 0);
    EVT_QteGameEnter();
    if (EV_GetShenmueFlag(0x33b)) {
        EVT_SetEnemyDarts(dartPlacements, &primaryEnemy);
        EVT_DartsEasySingle(3, dartPlacements + 1);
        QueueConditionalNpcLoads(areaWEG0DartsNpcLoads);
    } else if (EV_GetShenmueFlag(0x396)) {
        EVT_SetEnemyDarts(dartPlacements, &alternateEnemy);
        EVT_DartsEasySingle(3, dartPlacements + 1);
        QueueConditionalNpcLoads(areaWEG0DartsNpcLoads);
    } else {
        EVT_DartsEasySingle(3, dartPlacements + 1);
        ToggleFlagOnFieldEntity(SHEN_NAME(DART), 0);
    }
    const GlowParameters glow{5, 0.30000001192092896f, {0.30000001192092896f, 0.30000001192092896f, 0.30000001192092896f, 0.17000000178813934f}};
    SelectPostFxBank(1, 1);
    UploadGlowParams(glow);
}
void AreaWEG0Cleanup(std::int32_t, std::uint32_t) {
    ApplyLighting();
}
const GameplayAreaDefinition areaWEG0GameplayDefinition{SHEN_NAME(WEG0), 0, AreaWEG0Init, AreaWEG0Main, AreaWEG0Cleanup};
} // namespace shenmue::s2::areas
#endif
