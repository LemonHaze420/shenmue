#include "s2/areas/area_chaw.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_api_pc.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/help.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/model_component.hpp"
#include "s2/model_image.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include <cstring>
namespace shenmue::s2 {
AreaEntityPlacement chawPlacements[22];
DateTime chawTargetDate;
shen_name chawAuthor, chawMapProp, chawAmbushCharacters[2]{shen_name{}, CHAW_INVALID};
std::uint32_t chawPrize, chawSmoke;

void AreaCHAWInit() {
    chawPreviousHand = {};
    chawAuthor = {};
    chawMapProp = {};
    chawPrize = 0;
    chawLectureErrors = 0;
    chawSmoke = 0;
    chawSerifDelay = 0;
    chawTargetDate = {};
    std::memcpy(chawPlacements, AREA_ENTITY_PLACEMENTS, sizeof(chawPlacements));
}

#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_AREA_CHAW_PART == 0
const float CHAW_HAND_X[3][4] = {{0.01f, 0.09f, 0.17f, 0.24f}, {0.01f, 0.09f, 0.17f, 0.24f}, {0.01f, 0.09f, 0.17f, 0.24f}};
const float CHAW_HAND_Y = 0.9f;
const float CHAW_HAND_Z[3][4] = {{0.39f, 0.41f, 0.43f, 0.44f}, {0.49f, 0.51f, 0.53f, 0.54f}, {0.59f, 0.61f, 0.63f, 0.64f}};
const int CHAW_HAND_YAW[3][4] = {{40960, 39685, 37865, 36408}, {41870, 40049, 38229, 36408}, {44600, 41870, 39139, 36408}};
const Vector3 chawCupPositions[3] = {{-0.15f, 0.75f, 0.3f}, {-0.15f, 0.75f, 0.4f}, {-0.15f, 0.75f, 0.5f}};
const float CHAW_HAND_BLEND[13] = {0.0f, 0.1305f, 0.2588f, 0.3827f, 0.5f, 0.6088f, 0.7071f, 0.7934f, 0.866f, 0.9239f, 0.9659f, 0.9914f, 1.0f};
const ChawModelProfile CHAW_MODELS[22] = {{"CWJN2K2G", "CWJN2T6G", 0x0, 0.58f}, {"CWJN2O2G", "CWJN2T6G", 0x0, 0.58f},
    {"CWJN2G2G", "CWJN2T3G", 0x34534e57, 0.58f}, {"CWJN2E2G", "CWJN2T2G", 0x30434e57, 0.58f}, {"CWJN2Y2G", "CWJN2T3G", 0x35534e57, 0.58f},
    {"CWJN2O2G", "CWJN2T5G", 0x0, 0.58f}, {"CWJN2Y2G", "CWJN2T5G", 0x0, 0.58f}, {"CWJN2B2G", "CWJN2T3G", 0x0, 0.58f}, {"CWJN2Q2G", "CWJN2T4G", 0x0, 0.58f},
    {"CWJN2Q2G", "CWJN2T2G", 0x33535457, 0.58f}, {"CWJN2D2G", "CWJN2T5G", 0x0, 0.58f}, {"CWJN2B2G", "CWJN2T3G", 0x0, 0.58f},
    {"CWJN2K2G", "CWJN2T3G", 0x0, 0.58f}, {"CWJN2P2G", "CWJN2T3G", 0x0, 0.58f}, {"CWJN2D2G", "CWJN2T2G", CHAW_AKS0_LIGHTING, 0.58f},
    {"CWJN2COG", "CWJN2T5G", 0x0, 0.58f}, {"CWJN2B2G", "CWJN2T3G", 0x0, 0.58f}, {"CWJN2B2G", "CWJN2T4G", 0x0, 0.58f}, {"CWJN2COG", "CWJN2T5G", 0x0, 0.58f},
    {"CWJN2B2G", "CWJN2T5G", 0x0, 0.58f}, {"CWJN2B2G", "CWJN2T5G", 0x0, 0.58f}, {"CWJN2R2G", "CWJN2T1G", 0x30303030, 0.58f}};
AreaEntityPlacement chawPlacements[22] = {{0x30305357, {61.6f, 100.1f, 181.55f}, 49152, 0, 0, 808482659},
    {0x30305357, {35.95f, 100.1f, 176.6f}, 24576, 0, 0, 808548195}, {0x30304e57, {218.5f, 104.5f, 212.56f}, 57344, 1, 0, 808613731},
    {0x30304e57, {212.5f, 104.5f, 197.65f}, 40960, 0, 0, 808679267}, {0x30304e57, {264.9f, 104.5f, 204.5f}, 49152, 0, 0, 808744803},
    {0x30304e57, {190.35f, 104.6f, 224.0f}, 32768, 0, 2, 808810339}, {0x30304e57, {204.3f, 104.6f, 207.8f}, 24576, 0, 2, 808875875},
    {0x30304e57, {235.55f, 104.5f, 202.2f}, 32768, 0, 0, 808941411}, {0x30304e57, {220.32f, 104.6f, 206.96f}, 40960, 0, 0, 809006947},
    {0x30305457, {264.35f, 115.3f, 330.3f}, 16384, 0, 0, 809072483}, {0x30305257, {178.6f, 102.25f, 192.3f}, 60074, 0, 1, 809596771},
    {0x32305241, {257.42f, 101.0f, 398.32f}, 64807, 0, 0, 809662307}, {0x33305241, {303.42f, 100.15f, 478.38f}, 0, 0, 0, 809727843},
    {0x32305241, {244.8f, 1e+02f, 425.1f}, 32768, 0, 1, 809793379}, {0x30534b41, {268.7f, 1e+02f, 260.7f}, 32768, 0, 0, 809858915},
    {0x31534b41, {269.2f, 106.075f, 262.75f}, 32768, 0, 0, 809924451}, {0x30303351, {264.9f, 100.09f, 195.8f}, 55887, 0, 0, 809989987},
    {0x30303351, {249.97f, 100.09f, 197.15f}, 0, 0, 0, 810055523}, {0x30303151, {188.75f, 1e+02f, 80.4f}, 15109, 0, 1, 810121059},
    {0x30303351, {262.2f, 1e+02f, 161.75f}, 58254, 0, 0, 810186595}, {0x30303151, {176.2f, 1e+02f, 191.43f}, 57963, 0, 0, 810252131},
    {0x30414b57, {57.7f, 103.373f, 312.0f}, 24576, 0, 0, 808464432}};
char CHAW_AUDIO_BANKS[4][16] = {"0038E000", "0038E000", "0038E000", "0228A000"};
int CHAW_PLACEMENT_FLAGS[22] = {
    1472, 1473, 1474, 1476, 1475, 1490, 1489, 1487, 1488, 1471, 1481, 1477, 1478, 1479, 1480, 1491, 1482, 1483, 1484, 1485, 1486, -1};
shen_name chawToshokenCharacters[2] = {0x5f4f4843, 0xffffffffU};
shen_name chawLectureCharacters[2] = {0x5f4b454b, 0xffffffffU};
shen_name chawAmbushCharacters[2] = {0, 0xffffffffU};
shen_name chawHyakusiCharacters[2] = {0x5f4e434c, 0xffffffffU};
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
shen_name chawKunCharacters[3] = {0x5f4e554b, 0x5f4c4445, 0xffffffffU};
#endif
Vector3 chawBaseOffset = {0.0f, 1e+01f, 0.0f};
Vector3 chawCupZero = {0.0f, 0.0f, 0.0f};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
Vector3 chawToshokenCupZero = {0, 0, 0};
#endif
Vector3 chawYamiutiExit = {213.85f, 104.5f, 209.2f};
Vector3i chawYamiutiRotation = {0, 64322, 0};
Vector3 chawHyakusiExit = {263.3f, 100.09f, 195.6f};
Vector3i chawHyakusiRotation = {0, 0, 0};
Vector3 chawLectureTablePosition = {0.008f, 0.0f, 0.15f};
Vector3i chawLectureTableRotation = {0, 0, 0};
int CHAW_LECTURE_SIGNS[3][4] = {{1, 1, 1, 1}, {0, 1, 1, 1}, {0, 1, 2, 1}};
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int chawLectureErrors = 0;
#endif
Vector3 chawSmokeVelocity = {0, 0, 0};
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCHAWMain(int argument) {
    const char *directory;
    HLibTask *task;
    ChawEventWork *state;
    int alternate = 0;
    if (argument >= 22) {
        alternate = 1;
        argument -= 22;
    }
    FTBL.SetPlayerControlEnabled(0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(CHAW_RYO), 0xf003, 0);
    if (g_currentMap == 0x57414843) {
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.EV_ResetFreeTalkFlags();
        directory = FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, directory, ("CHAWAN"), 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    }
    if (argument == 21) {
        directory = FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, directory, ("LECTURE"), 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        task = FTBL.HLib_EnqueueTaskWithParameter(ChawPreLectureCallback, 4, 11, sizeof(ChawEventWork), 0x77616863);
        Queue_EVT_UTL_LoadNPCChara_3((shen_name *)(chawLectureCharacters), task);
    } else {
        task = FTBL.HLib_EnqueueTaskWithParameter(ChawStartCallback, 4, 11, sizeof(ChawEventWork), 0x77616863);
    }
    state = FTBL.HLib_GetTaskParameter(task);
    state->task = task;
    state->entry = argument;
    state->alternate = alternate;
    ChawInitialize(state);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EventDebugRegister(3, ChawAbortCallback, state, 0x7fffffff);
#endif
}
#else
void AreaCHAWMain(std::uintptr_t argument) {
    std::int32_t entry = static_cast<std::int32_t>(argument), alternate = 0;
    if (entry >= 22) {
        alternate = 1;
        entry -= 22;
    }
    SetPlayerControlEnabled(0);
    mtwkRequestMotion(scenFindMotionwork(CHAW_RYO), 0xf003, MotionRegion::LowerBody);
    if (g_currentMap.name == CHAW_AREA.name) {
        EV_NPC_NewLoadSw(0);
        EV_ResetFreeTalkFlags();
        EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::PackDirectory)),
            reinterpret_cast<std::uintptr_t>("CHAWAN"));
        EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    }
    HLib::Task *task;
    if (entry == 21) {
        EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::SceneDirectory)),
            reinterpret_cast<std::uintptr_t>("LECTURE"));
        EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
        task = HLib::EnqueueTaskWithParameter(ChawPreLectureCallback, 4, 11, sizeof(ChawEventWork), CHAW_TASK);
        Queue_EVT_UTL_LoadNPCChara_3(CHAW_LECTURE_CHARACTERS, task);
    } else
        task = HLib::EnqueueTaskWithParameter(ChawStartCallback, 4, 11, sizeof(ChawEventWork), CHAW_TASK);
    ChawEventWork *work = static_cast<ChawEventWork *>(HLib::GetTaskParameter(task));
    work->task = task;
    work->entry = entry;
    work->alternate = alternate;
    ChawInitialize(work);
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 2
#if defined(SHENMUE_EVENT_OVERLAY)
void ChawLoadAuthorCups(ChawEventWork *work) {
    shen_name original;
    shen_name current;
    int cup;
    Vector3 position;
    FTBL.EV_AT_SetPos(0x45534142, 0x38000000, &chawPlacements[work->entry].position);
    cup = 0;
    FTBL.EV_DisableCharacterDisplay(0x65636166);
    do {
        current = work->cups[cup];
        original = chawPlacements[work->entry].character + cup * 0x1000000;
        if (FTBL.DoesScenarioCharacterExist(original) != 0) {
            FTBL.GetCharaPosition(current, 0xffffffff, &position, 0x40000000);
            FTBL.EV_AT_SetPos(original, 0x78000000, &position);
            FTBL.EV_DisableCharacterDisplay(current);
            FTBL.EV_EnableCharacterDisplay(original);
        }
        cup = cup + 1;
    } while (cup < 4);
}
#else
void ChawLoadAuthorCups(ChawEventWork *work) {
    EV_AT_SetPos(CHAW_BASE, EventTransformFlags::AllAxes, chawPlacements[work->entry].position);
    EV_DisableCharacterDisplay(CHAW_FACE);
    for (std::int32_t cup = 0; cup < 4; ++cup) {
        const shen_name original{chawPlacements[work->entry].character.name + (static_cast<std::uint32_t>(cup) << 24)};
        if (DoesScenarioCharacterExist(original)) {
            Vector3 position;
            EV_GetCharaPosition(work->cups[cup], CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
            EV_AT_SetPos(original, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
            EV_DisableCharacterDisplay(work->cups[cup]);
            EV_EnableCharacterDisplay(original);
        }
    }
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 3
#if defined(SHENMUE_EVENT_OVERLAY)
void ChawRestoreNightLighting(void) {
    DateTime date;
    FTBL.GetCurrentDateTime(&date);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (18 < date.hour) {
#else
    if ((18 < date.hour) || (g_currentMap == 0x30534b41)) {
#endif
        FTBL.EV_lightLoad(0x30303030);
        FTBL.PushGlobalLightingProgram();
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawRestoreLighting(ChawEventWork *work) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int slot;
#endif
    if (CHAW_MODELS[work->entry].lighting) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        ChawRestoreNightLighting();
#else
        int slot;
#endif
        FTBL.EV_lightLoad(CHAW_MODELS[work->entry].lighting);
        slot = 0;
        while (FTBL.HasMapModelReader(slot))
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            ++slot;
#else
            slot++;
#endif
        FTBL.AssignLightProgram(slot - 1);
    } else
        ChawRestoreNightLighting();
    FTBL.UpdateWeatherForMinute(1, 1, 1, 0.0f);
    FTBL.UpdateWeatherForMinute(2, 1, 1, 0.0f);
}
#else
void ChawRestoreLighting(ChawEventWork *work) {
    const shen_name light = CHAW_MODELS[work->entry].lighting;
    if (light.name) {
        EV_lightLoad(light);
        std::int32_t index = 0;
        while (HasMapModelReader(index))
            ++index;
        AssignLightProgram(static_cast<std::uint32_t>(index - 1));
    } else {
        DateTime date;
        shenGetCurrentDateTime(date);
        if (date.hour >= 19 || g_currentMap.name == SHEN_NAME(AKS0)) {
            EV_lightLoad(SHEN_NAME(0000));
            PushGlobalLightingProgram();
        }
    }
    EV_UpdateWeatherForMinute(1, 1, 1, 0);
    EV_UpdateWeatherForMinute(2, 1, 1, 0);
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 4
#if defined(SHENMUE_EVENT_OVERLAY)
void ChawInitialize(ChawEventWork *work) {
    int index;
    const char *audioName;
    shen_name character;
    Vector3 position;
    Vector3i rotation;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EventSetUpHelpIcon_0(67, 0);
#endif
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "CHAWAN", 0, 0);
    FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
    FTBL.EV_FreeAuthorPak(1, "0038");
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetLoadingBusy();
#endif
    FTBL.SetPlayerControlEnabled(0);
    do {
        FTBL.EV_SetCharaControllerFlags(CHAW_RYO, 2, 0);
        FTBL.EV_SetCharaControllerFlags(CHAW_RYO, 3, 0);
    } while (0);
    FTBL.SetRefBoardParamsForCharaById(CHAW_RYO, 1);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(CHAW_RYO), 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(CHAW_RYO), 0xf003, 0);
    if (FTBL.EV_GetShenmueFlag(0x247) != 0) {
        FTBL.EV_stepSetFlags(0x247, 1);
    }
    FTBL.CreateEventCharacter(3, 0, 0x45534142);
    if (g_currentMap == 0x57414843) {
        chawPlacements[work->entry].position.x = 0.0f;
        chawPlacements[work->entry].position.y = 0.0f;
        chawPlacements[work->entry].position.z = 0.0f;
    }
    rotation.x = 0;
    rotation.y = chawPlacements[work->entry].yaw;
    rotation.z = 0;
    FTBL.EV_AT_SetPos(0x45534142, 0x38000000, &chawPlacements[work->entry].position);
    FTBL.EV_AT_SetAngY_0(0x45534142, 0x38000000, &rotation, 0);
    FTBL.AT_SetLocalBaseChara(0x65636166, 0x45534142);
    FTBL.AT_SetLocalBaseChara(CHAW_RYO, 0x45534142);
    FTBL.AT_SetLocalBaseChara(0x31646e68, 0x45534142);
    position.x = -0.45f;
    position.y = 0.0f;
    position.z = 1.37f;
    rotation.y = 0;
    FTBL.EV_AT_SetPos(CHAW_RYO, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(CHAW_RYO, 0x38000000, &rotation, 0);
    position.x = CHAW_HAND_X[1][2];
    position.y = 0.86f;
    position.z = CHAW_HAND_Z[1][2];
    FTBL.EV_AT_SetPos(0x31646e68, 0x38000000, &position);
    rotation.x = 0xc000;
    rotation.y = 0xa000;
    FTBL.EV_AT_SetAngY_0(0x31646e68, 0x38000000, &rotation, 0);
    position.x = 0.1f;
    position.y = 0.1f;
    position.z = 0.1f;
    FTBL.mtwkSetMotionworkScale3(0x31646e68, &position);
    FTBL.EV_DisableCharacterDisplay(0x31646e68);
    position.x = 0.0f;
    position.y = 0.75f;
    position.z = 0.2f;
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = 0;
    FTBL.EV_AT_SetPos(0x65636166, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(0x65636166, 0x38000000, &rotation, 0);
    if (work->entry != 21) {
        FTBL.UnknownScenarioGeometryLightA(0x65636166, CHAW_MODELS[work->entry].faceModel, 0);
    }
    FTBL.SetScenarioCharacterTransparency(0x65636166, 0.58f);
    FTBL.EV_DisableCharacterDisplay(0x65636166);
    for (index = 0; index < 4; ++index) {
        character = index * 0x1000000 + 0x31616863;
        work->cups[index] = character;
        FTBL.CreateEventCharacter(3, CHAW_MODELS + work->entry, character);
        FTBL.AT_SetLocalBaseChara(character, 0x45534142);
        FTBL.EV_DisableCharacterDisplay(character);
        FTBL.EV_ToggleCharacterFlag(character);
        do {
            FTBL.EV_SetCharaControllerFlags(character, 2, 0);
            FTBL.EV_SetCharaControllerFlags(character, 3, 0);
        } while (0);
        ChawReadCupRow(work, index);
        ChawPlaceCup(work, index);
    }
    work->helpFlags = 0;
    work->pendingButtons = 0;
    work->lectureWord = 0;
    work->handMovement = 0;
    work->selectedCup = 2;
    work->row = work->cupRows[2];
    work->carriedCup = 2;
    work->lecturePhase = 0;
    work->started = 0;
    work->state = 0;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->advanceTime = 0;
#endif
    work->lectureLoaded = 0;
    work->cupMoved = 0;
    work->error = 0;
    work->reminders = 0;
    work->cameraOffset = chawPlacements[work->entry].field18 * 100;
    work->ticks = 0;
    work->wrongSign = 0;
    work->progression = 0;
    work->enabled = 1;
    chawSerifDelay = 0;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    chawPrize = 0;
#endif
    ChawSetHandTarget(work);
    FTBL.EV_SetNewSceneIndex();
    work->savedAudioScene = FTBL.GetSelectedSoundSceneIndex();
    index = 0;
    audioName = FTBL.GetCurrentBgm();
    do {
        do {
            work->savedBgm[index] = audioName[index];
            index = index + 1;
        } while (index < 15);
    } while (audioName[index] != 0);
    work->savedBgm[15] = 0;
    index = 0;
    audioName = FTBL.shenGetCurrentSbt();
    do {
        do {
            work->savedSbt[index] = audioName[index];
            index = index + 1;
        } while (index < 15);
    } while (audioName[index] != 0);
    work->savedSbt[15] = 0;
    FTBL.EV_LoadCutsceneFromCurrentScene(CHAW_AUDIO_BANKS[g_actNumber]);
}
#else
void ChawInitialize(ChawEventWork *work) {
    EV_EventSetUpHelpIcon_0(0x43, 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("CHAWAN"), 0);
    SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
    EV_FreeAuthorPak(1, "0038");
    nullsub();
    SetPlayerControlEnabled(0);
    EV_SetCharaControllerFlags(CHAW_RYO, 2, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(CHAW_RYO, 3, NpcCharacterControllerState::Disabled);
    EV_SetRefBoardParamsFor(CHAW_RYO, 1);
    mtwkSetRequestedRootMode(scenFindMotionwork(CHAW_RYO), 0);
    mtwkRequestMotion(scenFindMotionwork(CHAW_RYO), 0xf003, MotionRegion::LowerBody);
    if (EV_GetShenmueFlag(0x247))
        EV_stepSetFlags(1, 0x247);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, CHAW_BASE);
    AreaEntityPlacement &placement = chawPlacements[work->entry];
    if (g_currentMap.name == CHAW_AREA.name)
        placement.position = {};
    EV_AT_SetPos(CHAW_BASE, EventTransformFlags::AllAxes, placement.position);
    EV_AT_SetAngY(CHAW_BASE, EventTransformFlags::AllAxes, {0, placement.yaw, 0});
    AT_SetLocalBaseChara(CHAW_FACE, CHAW_BASE);
    AT_SetLocalBaseChara(CHAW_RYO, CHAW_BASE);
    AT_SetLocalBaseChara(CHAW_HAND, CHAW_BASE);
    EV_AT_SetPos(CHAW_RYO, EventTransformFlags::AllAxes, {-0.45f, 0, 1.37f});
    EV_AT_SetAngY(CHAW_RYO, EventTransformFlags::AllAxes, {});
    EV_AT_SetPos(CHAW_HAND, EventTransformFlags::AllAxes, {0.17f, 0.86f, 0.53f});
    EV_AT_SetAngY(CHAW_HAND, EventTransformFlags::AllAxes, {49152, 40960, 0});
    const Vector3 scale{0.1f, 0.1f, 0.1f};
    mtwkSetMotionworkScale3(CHAW_HAND, &scale);
    EV_DisableCharacterDisplay(CHAW_HAND);
    EV_AT_SetPos(CHAW_FACE, EventTransformFlags::AllAxes, {0, 0.75f, 0.2f});
    EV_AT_SetAngY(CHAW_FACE, EventTransformFlags::AllAxes, {});
    if (work->entry != 21)
        ReplaceScenarioImageModule(CHAW_FACE, CHAW_MODELS[work->entry].faceModel, 0);
    SetScenarioCharacterTransparency(CHAW_FACE, 0.58f);
    EV_DisableCharacterDisplay(CHAW_FACE);
    for (std::int32_t cup = 0; cup < 4; ++cup) {
        const shen_name name{CHAW_CUP_BASE.name + (static_cast<std::uint32_t>(cup) << 24)};
        work->cups[cup] = name;
        CreateEventCharacter(CharacterCreationHighModel, reinterpret_cast<const std::byte *>(CHAW_MODELS[work->entry].cupModel), name);
        AT_SetLocalBaseChara(name, CHAW_BASE);
        EV_DisableCharacterDisplay(name);
        EV_ToggleCharacterFlag(name);
        EV_SetCharaControllerFlags(name, 2, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(name, 3, NpcCharacterControllerState::Disabled);
        const std::int16_t flag = static_cast<std::int16_t>((work->entry >= 16 ? work->entry - 16 : work->entry) + 16);
        work->cupRows[cup] = work->entry == 21 ? 1 : static_cast<std::int32_t>((EV_GetPlayerFlag(PlayerFlagReadMode::Stat, flag) >> (2 * cup)) & 3);
        ChawPlaceCup(work, cup);
    }
    work->helpFlags = 0;
    work->pendingButtons = 0;
    work->lectureWord = 0;
    work->handMovement = 0;
    work->selectedCup = 2;
    work->row = work->cupRows[2];
    work->carriedCup = 2;
    work->lecturePhase = 0;
    work->started = 0;
    work->state = 0;
    work->advanceTime = 0;
    work->lectureLoaded = 0;
    work->cupMoved = 0;
    work->error = 0;
    work->reminders = 0;
    work->ticks = 0;
    work->wrongSign = 0;
    work->progression = 0;
    work->enabled = 1;
    work->cameraOffset = 100 * placement.field18;
    const std::int32_t cell = 4 * work->row + 2;
    work->handTarget = ChawGetHandTarget(cell);
    work->handYaw = ChawGetHandYaw(cell);
    chawSerifDelay = 0;
    chawPrize = 0;
    EV_SetNewSceneIndex();
    work->savedAudioScene = GetSelectedSoundSceneIndex();
    const char *bgm = GetCurrentBgm();
    for (std::int32_t i = 0; i < 15 || bgm[i]; ++i)
        work->savedBgm[i] = bgm[i];
    work->savedBgm[15] = 0;
    const char *sbt = shenGetCurrentSbt();
    for (std::int32_t i = 0; i < 15 || sbt[i]; ++i)
        work->savedSbt[i] = sbt[i];
    work->savedSbt[15] = 0;
    EV_LoadCutsceneFromCurrentScene(CHAW_AUDIO_BANKS[g_actNumber]);
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 5
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void ChawAbortCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    Vector3 position;

    position.x = -0.5;
    position.y = 0.0;
    position.z = 1.0;
    FTBL.EV_AT_SetPos(0x45534142, 0x38000000, &chawPlacements[work->entry].position);
    FTBL.EV_AT_SetPos(CHAW_RYO, 0x38000000, &position);
    ChawRestoreLighting(work);
    ChawCleanup(work, 1);
    return;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawQueueFadeOut(int delay) {
    HLibTask *task;
    task = FTBL.HLib_EnqueueTaskWithoutParameter(ChawFadeOutCallback, 6, 11, 0x544e5645);
    if (delay != 0) {
        FTBL.HLib_SetupTimedTask(task, delay);
    }
}
#endif

void ChawFadeOutCallback(void *data) {
    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.HLib_DestroyCurrentTask();
}

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawQueueFadeAudioOut(int delay) {
    HLibTask *task;
    task = FTBL.HLib_EnqueueTaskWithoutParameter(ChawFadeAudioOutCallback, 6, 11, 0x544e5645);
    if (delay != 0) {
        FTBL.HLib_SetupTimedTask(task, delay);
    }
}
#else
void ChawQueueFadeAudioOut(std::int32_t delay) {
    HLib::Task *task = HLib::EnqueueTaskWithoutParameter(ChawFadeAudioOutCallback, 6, 11, static_cast<std::int32_t>(CHAW_EVENT_TASK.name));
    if (delay)
        HLib::SetupTimedTask(task, delay);
}
#endif

void ChawFadeAudioOutCallback(void *data) {
    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.spmFadeOut(0);
    FTBL.HLib_DestroyCurrentTask();
}

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawQueueForwardTime(int minutes, int delay) {
    HLibTask *task;
    int *value;
    task = FTBL.HLib_EnqueueTaskWithParameter(ChawForwardTimeCallback, 6, 11, 4, 0x544e5645);
    value = FTBL.HLib_GetTaskParameter(task);
    *value = minutes;
    if (delay != 0) {
        FTBL.HLib_SetupTimedTask(task, delay);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawForwardTimeCallback(void *data) {
    int *minutes = (int *)data;
    DateTime date;
    int amount, hours;
    signed char *hour;
    FTBL.GetCurrentDateTime(&date);
    hour = &date.hour;
    amount = *minutes;
    hours = amount / 60;
    *hour += hours;
    date.minute += amount - hours * 60;
    FTBL.Shenmue_SetCurrentDateTimeTo(&date);
    FTBL.HLib_DestroyCurrentTask();
}
#else
void ChawForwardTimeCallback(void *data) {
    DateTime date;
    shenGetCurrentDateTime(date);
    const std::int32_t minutes = *static_cast<std::int32_t *>(data), hours = minutes / 60;
    date.hour += hours;
    date.minute += minutes - 60 * hours;
    SetCurrentDateTimeTo(date);
    HLib::DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawCreateAuthorCups(const char *model) {
    FTBL.CreateEventCharacter(3, model, 0x38353061);
    FTBL.CreateEventCharacter(3, model, 0x39353061);
    FTBL.CreateEventCharacter(3, model, 0x30363061);
    FTBL.CreateEventCharacter(3, model, 0x31363061);
    FTBL.EV_EnableCharacterDisplay(0x38353061);
    FTBL.EV_EnableCharacterDisplay(0x39353061);
    FTBL.EV_EnableCharacterDisplay(0x30363061);
    FTBL.EV_EnableCharacterDisplay(0x31363061);
    do {
        shen_name character = 0x38353061;
        FTBL.EV_SetCharaControllerFlags(character, 2, 0);
        FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    } while (0);
    do {
        shen_name character = 0x39353061;
        FTBL.EV_SetCharaControllerFlags(character, 2, 0);
        FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    } while (0);
    do {
        shen_name character = 0x30363061;
        FTBL.EV_SetCharaControllerFlags(character, 2, 0);
        FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    } while (0);
    do {
        shen_name character = 0x31363061;
        FTBL.EV_SetCharaControllerFlags(character, 2, 0);
        FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    } while (0);
}
#else
void ChawCreateAuthorCups(const char *model) {
    for (shen_name cup : CHAW_AUTHOR_CUPS)
        CreateEventCharacter(CharacterCreationHighModel, reinterpret_cast<const std::byte *>(model), cup);
    for (shen_name cup : CHAW_AUTHOR_CUPS)
        EV_EnableCharacterDisplay(cup);
    for (shen_name cup : CHAW_AUTHOR_CUPS) {
        EV_SetCharaControllerFlags(cup, 2, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(cup, 3, NpcCharacterControllerState::Disabled);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawFreeAuthorCups(void) {
    FTBL.SetScenarioCharacterKillMode(0x38353061, 1);
    FTBL.SetScenarioCharacterKillMode(0x39353061, 1);
    FTBL.SetScenarioCharacterKillMode(0x30363061, 1);
    FTBL.SetScenarioCharacterKillMode(0x31363061, 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawSetupAuthorCharacter(shen_name character) {
    float reflector[4];
    reflector[0] = 1.0f;
    reflector[1] = 0.3f;
    reflector[2] = 0.3f;
    reflector[3] = 0.3f;
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
    FTBL.SetScenarioReflectorBoardValues(character, reflector);
    FTBL.SetRefBoardParamsForCharaById(character, 1);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(character), 0, 8, 16);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(character), 1, 8, 16);
    FTBL.AT_SetLocalBaseChara(character, 0xffffffff);
}
#else
void ChawSetupAuthorCharacter(shen_name name) {
    const Vector4 reflector{1, 0.3f, 0.3f, 0.3f};
    EV_EnableCharacterDisplay(name);
    EV_SetCharaControllerFlags(name, 1, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(name, 3, NpcCharacterControllerState::Disabled);
    EV_SetCharacterAlphaEnabled(name, false);
    SetScenarioReflectorBoardValues(name, &reflector);
    EV_SetRefBoardParamsFor(name, 1);
    hmdlSetFlagsFor(ctrlGetScenarioChara(name), 0, 8, 16);
    hmdlSetFlagsFor(ctrlGetScenarioChara(name), 1, 8, 16);
    AT_SetLocalBaseChara(name, CHAW_INVALID);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawRestoreCharacter(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    do {
        FTBL.EV_SetCharaControllerFlags(character, 1, 1);
        FTBL.EV_SetCharaControllerFlags(character, 2, 1);
        FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    } while (0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
const ScriptAreaDefinition areaCHAWScriptDefinition{CHAW_AREA, 0, AreaCHAWInit, AreaCHAWMain};
} // namespace shenmue::s2
#endif
