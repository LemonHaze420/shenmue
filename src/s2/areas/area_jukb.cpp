#include "s2/areas/area_jukb.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/camera.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_gameplay_queued.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/face.hpp"
#include "s2/flag.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/hlib.hpp"
#include "s2/input.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include <array>
#include <bit>

namespace shenmue::s2::areas {
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
static const short jukbParts[49] = {153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177,
                                    178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201};
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(SHENMUE_EVENT_OVERLAY)
static const unsigned int musicSelections[8][10] = {
#else
constexpr std::uint32_t musicSelections[8][10]{
#endif
#include "jukb_music.inc"
};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
static int handCommand[57] = {1456,  2548, 60438, 0,     63716, 62989, 2912, 545,   3640, 726,   182,   906, 0,     65175, 56811, 0,     274,   58065, 0,
                              182,   182,  0,     0,     56796, 0,     0,    47878, 0,    0,     50427, 0,   0,     0,     0,     0,     48970, 0,     0,
                              47332, 0,    0,     51155, 0,     0,     0,    0,     0,    46058, 0,     0,   47150, 0,     64444, 52611, 0,     0,     64990};
#else
constexpr float moveSteps[8]{.003f, .004f, .006f, .006f, .006f, .004f, .002f, .001f};
std::int32_t handCommand[57]{1456,  2547, 60438, 0,     63716, 62988, 2912, 544,   3639, 725,   182,   906, 0,     65175, 56811, 0,     274,   58064, 0,
                             182,   182,  0,     0,     56795, 0,     0,    47878, 0,    0,     50426, 0,   0,     0,     0,     0,     48969, 0,     0,
                             47331, 0,    0,     51155, 0,     0,     0,    0,     0,    46057, 0,     0,   47150, 0,     64445, 52610, 0,     0,     64990};
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
const char *RecordBank() {
    return g_currentMap.name == JUKB_AKS1.name ? "0107AKS1.sbt" : g_currentMap.name == JUKB_QTB3.name ? "0107QTB3.sbt" : "01070000.sbt";
}
void RotatePart(std::uint16_t part, Vector3i rotation) {
    EV_scenApplyPosOrRotToPartOf(JUKB_BOX, part, nullptr, &rotation, EventCharacterPartTransformMode::Relative);
}
void ScalePart(std::uint16_t part, float scale) {
    Vector3 value{scale, scale, scale};
    EV_scenApplyPosOrRotToPartOf(JUKB_BOX, part, &value, nullptr, EventCharacterPartTransformMode::Set);
}
void SetTargetPosition(shen_name name, const Vector3 &value) {
    EV_AT_SetPos(name, EventTransformFlags::AllAxes, value);
}
void ReadPosition(shen_name name, Vector3 &position, std::uint32_t flags = 0x40000000U) {
    EV_GetCharaPosition(name, CHARACTER_TRANSLATION_ROOT, &position, flags);
}
void EyeAndMotionTarget(shen_name name) {
    Vector3 position;
    ReadPosition(name, position);
    mtwkUpdateWithPosition(scenFindMotionwork(JUKB_PLAYER), &position, 1);
    SetEyeToChara(ctrlGetScenarioChara(JUKB_PLAYER), &position, 0, 2);
}
void QueueSelection(JukbTaskData &work, std::uint32_t input) {
    if (input == 0x8000 && work.selection < 9) {
        work.rightPhase = 1;
        ++work.selection;
    }
    if (input == 0x4000 && work.selection != 0) {
        work.leftPhase = 1;
        --work.selection;
    }
}
} // namespace

// @verified - p
void AreaJUKBInit() {
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaJUKBMain(unsigned int *parameter) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(JUKBCheckCallback, 5, 11, sizeof(JukbTaskData), JUKB_TASK);
    JukbTaskData *work = FTBL.HLib_GetTaskParameter(task);
    register int zero __asm__("r10");
    Vector3 scale, position;
    Vector3i rotation;
    work->self = task;
    zero = 0;
    work->mainState = zero;
    work->dialogue = (void *)zero;
    work->jukeboxIndex = *parameter;
    FTBL.DebugLogToFileRemoved("======== JUKEBOX Start [num = %d] ========\n", work->jukeboxIndex);
    FTBL.EV_DisableCharacterDisplay(JUKB_FINGER);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_DisableCharacterDisplay(JUKB_PLAYER);
#endif
    FTBL.CreateEventCharacter(3, 0, JUKB_TARGET6);
    FTBL.CreateEventCharacter(3, 0, JUKB_TARGET7);
    FTBL.CreateEventCharacter(3, 0, JUKB_TARGET8);
    FTBL.CreateEventCharacter(3, 0, JUKB_TARGET9);
    scale.x = .1f;
    scale.y = .1f;
    scale.z = .1f;
    FTBL.mtwkSetMotionworkScale3(JUKB_FINGER, &scale);
    FTBL.AT_SetLocalBaseChara(JUKB_FINGER, JUKB_BOX);
    FTBL.AT_SetLocalBaseChara(JUKB_TARGET1, JUKB_BOX);
    FTBL.AT_SetLocalBaseChara(JUKB_TARGET2, JUKB_BOX);
    FTBL.AT_SetLocalBaseChara(JUKB_TARGET3, JUKB_BOX);
    FTBL.AT_SetLocalBaseChara(JUKB_TARGET4, JUKB_BOX);
    FTBL.AT_SetLocalBaseChara(JUKB_TARGET5, JUKB_BOX);
    FTBL.AT_SetLocalBaseChara(JUKB_TARGET6, JUKB_BOX);
    FTBL.AT_SetLocalBaseChara(JUKB_TARGET7, JUKB_BOX);
    FTBL.AT_SetLocalBaseChara(JUKB_TARGET8, JUKB_TARGET2);
    FTBL.AT_SetLocalBaseChara(JUKB_TARGET9, JUKB_TARGET2);
    rotation.x = zero;
    rotation.y = zero;
    rotation.z = zero;
    FTBL.EV_AT_SetAngY_0(JUKB_TARGET1, 0x38000000, &rotation, 0);
    rotation.x = zero;
    rotation.y = zero;
    rotation.z = zero;
    FTBL.EV_AT_SetAngY_0(JUKB_TARGET2, 0x38000000, &rotation, 0);
    rotation.x = zero;
    rotation.y = zero;
    rotation.z = zero;
    FTBL.EV_AT_SetAngY_0(JUKB_TARGET3, 0x38000000, &rotation, 0);
    rotation.x = zero;
    rotation.y = zero;
    rotation.z = zero;
    FTBL.EV_AT_SetAngY_0(JUKB_TARGET4, 0x38000000, &rotation, 0);
    rotation.x = 20751;
    rotation.y = 60622;
    rotation.z = 32047;
    FTBL.EV_AT_SetAngY_0(JUKB_FINGER, 0x38000000, &rotation, 0);
    position.x = -.367f;
    position.y = 1.036f;
    position.z = .788f;
    FTBL.EV_AT_SetPos(JUKB_FINGER, 0x38000000, &position);
    position.x = -.3352f;
    position.y = 1.1834f;
    position.z = .3142f;
    FTBL.EV_AT_SetPos(JUKB_TARGET1, 0x38000000, &position);
    position.x = -.471f;
    position.y = .96f;
    position.z = .63f;
    FTBL.EV_AT_SetPos(JUKB_TARGET2, 0x38000000, &position);
    position.x = -.1753f;
    position.y = .9668f;
    position.z = .5819f;
    FTBL.EV_AT_SetPos(JUKB_TARGET3, 0x38000000, &position);
    position.x = -.5777f;
    position.y = 1.4386f;
    position.z = 1.0913f;
    FTBL.EV_AT_SetPos(JUKB_TARGET4, 0x38000000, &position);
    position.x = -.34f;
    position.y = 0;
    position.z = 1.1f;
    FTBL.EV_AT_SetPos(JUKB_TARGET5, 0x38000000, &position);
    position.x = .026f;
    position.y = 1.019f;
    position.z = 1.054f;
    FTBL.EV_AT_SetPos(JUKB_TARGET7, 0x38000000, &position);
    position.x = .1234f;
    position.y = .3659f;
    position.z = .1774f;
    FTBL.EV_AT_SetPos(JUKB_TARGET8, 0x38000000, &position);

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EventSetUpHelpIcon_0(7, 0);
#endif
    do {
        FTBL.EV_SetCharaControllerFlags(JUKB_PLAYER, 2, 0);
        FTBL.EV_SetCharaControllerFlags(JUKB_PLAYER, 3, 0);
    } while (0);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "JUKB", 0, 0);
    FTBL.EV_FreeAuthorPak(1, "0107");
    FTBL.EV_SetNewSceneIndex();
    FTBL.MapModelSlotCacheUtil(2);
    FTBL.SetAllMapFieldDepthSlotsEnabled(0);
}
#else
void AreaJUKBMain(std::uintptr_t parameter) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(JUKBCheckCallback, 5, 0x0b, sizeof(JukbTaskData), JUKB_TASK);
    JukbTaskData *const work = static_cast<JukbTaskData *>(HLib::GetTaskParameter(task));
    work->self = task;
    work->mainState = 0;
    work->dialogue = nullptr;
    work->jukeboxIndex = *reinterpret_cast<const std::uint32_t *>(parameter);
    EV_DisableCharacterDisplay(JUKB_FINGER);
    for (std::int32_t i = 5; i != 9; ++i)
        CreateEventCharacter(CharacterCreationHighModel, nullptr, JUKB_TARGETS[i]);
    const Vector3 fingerScale{.1f, .1f, .1f};
    mtwkSetMotionworkScale3(JUKB_FINGER, &fingerScale);
    AT_SetLocalBaseChara(JUKB_FINGER, JUKB_BOX);
    for (std::int32_t i = 0; i != 7; ++i)
        AT_SetLocalBaseChara(JUKB_TARGETS[i], JUKB_BOX);
    AT_SetLocalBaseChara(JUKB_TARGETS[7], JUKB_TARGETS[1]);
    AT_SetLocalBaseChara(JUKB_TARGETS[8], JUKB_TARGETS[1]);
    for (std::int32_t i = 0; i != 4; ++i)
        EV_AT_SetAngY(JUKB_TARGETS[i], EventTransformFlags::AllAxes, Vector3i{0, 0, 0});
    EV_AT_SetAngY(JUKB_FINGER, EventTransformFlags::AllAxes, Vector3i{20751, 60622, 32047});
    SetTargetPosition(JUKB_FINGER, {-.36700001f, 1.036f, .78799999f});
    SetTargetPosition(JUKB_TARGETS[0], {-.33520001f, 1.1834f, .31420001f});
    SetTargetPosition(JUKB_TARGETS[1], {-.47099999f, .95999998f, .63f});
    SetTargetPosition(JUKB_TARGETS[2], {-.1753f, .96679997f, .5819f});
    SetTargetPosition(JUKB_TARGETS[3], {-.57770002f, 1.4385999f, 1.0913f});
    SetTargetPosition(JUKB_TARGETS[4], {-.34f, 0, 1.1f});
    SetTargetPosition(JUKB_TARGETS[6], {.026000001f, 1.0190001f, 1.054f});
    SetTargetPosition(JUKB_TARGETS[7], {.1234f, .36590001f, .17739999f});
    EV_SetCharaControllerFlags(JUKB_PLAYER, ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(JUKB_PLAYER, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    SetPlayerControlEnabled(0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("JUKB"), 0);
    EV_FreeAuthorPak(1, "0107");
    EV_SetNewSceneIndex();
    camCtrlCacheUtil(2);
    SetAllMapFieldDepthSlotsEnabled(0);
}
#endif
// @verified - p
void JUKBCheckCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    JukbTaskData *work = data;
    if (!FTBL.shenGetMinutesUntilNextFrameMinute()) {
        if ((int)FTBL.GetRandomNumberInRange(2.0f) == 0)
            work->dialogue = FTBL.EV_PlayDialogue("0107A009");
        else
            work->dialogue = FTBL.EV_PlayDialogue("0107A011");
        FTBL.HLib_SetCurrentTaskTo(JUKBExitCallback);
    } else {
        FTBL.HLib_SetCurrentTaskTo(JUKBMainCallback);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_MenCtrl(8, 0, 0, 0, 0, 255, 0, 0, 0, 0);
#endif
    }
#else

    JukbTaskData &work = *static_cast<JukbTaskData *>(data);
    if (shenGetMinutesUntilNextFrameMinute())
        HLib::SetCurrentTaskTo(JUKBMainCallback);
    else {
        work.dialogue = EV_PlayDialogue(GetRandomNumberInRange(2.0f) == 0 ? "0107A009" : "0107A011");
        HLib::SetCurrentTaskTo(JUKBExitCallback);
    }
#endif
}
// @verified - p
void JUKBMainCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    JukbTaskData *work = data;
    Vector3 position;
    Vector3i rotation;
    float reflector[4];
    const char *voice;
    switch (work->mainState) {
    case 0:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.GetCharaPosition(JUKB_TARGET5, JUKB_INVALID, &position, 0x40000000);
        FTBL.EV_AT_SetPos(JUKB_PLAYER, 0x78000000, &position);
#else
        FTBL.EV_EventSetUpHelpIcon_0(7, 0);
#endif
        do {
            FTBL.HLib_SetupTaskDelay(8);
        } while (0);
        ++work->mainState;
        break;
    case 1:
        FTBL.GetCharaPosition(JUKB_TARGET5, JUKB_INVALID, &position, 0x40000000);
        FTBL.EV_AT_SetPos(JUKB_PLAYER, 0x78000000, &position);
        FTBL.GetScenarioCharacterEulerAngles(JUKB_BOX, &rotation, 0);
        FTBL.EV_AT_SetAngY_0(JUKB_PLAYER, 0x38000000, &rotation, 0);
        SetEventAbortFlags(3, 4);
        FTBL.EVS_LoopCamera(1200, JUKB_TARGET1, JUKB_TARGET1);
        reflector[0] = 1;
        reflector[1] = 1;
        reflector[2] = 1;
        reflector[3] = 1;
        FTBL.SetScenarioReflectorBoardValues(JUKB_PLAYER, reflector);
        FTBL.SetRefBoardParamsForCharaById(JUKB_PLAYER, 1);
        FTBL.SetRefBoardParamsForCharaById(JUKB_PLAYER, 1);
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(JUKB_PLAYER));
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(JUKB_PLAYER), 1, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(JUKB_PLAYER), 1, 1, 0);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(JUKB_PLAYER), 0, handCommand, 0);
        rotation.x = 20024;
        rotation.y = 12743;
        rotation.z = 0;
        position.x = .129f;
        position.y = .027f;
        position.z = -.07f;
        Queue_EVT_AT_Cling(JUKB_COIN, JUKB_PLAYER, 14, &position, &rotation, 0, 0);
        FTBL.EV_EnableCharacterDisplay(JUKB_PLAYER);
        SHENMUE_EVENT_USE(JUKB_PLAYER);
        ++work->mainState;
        break;
    case 3:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_MenCtrl(24, 255, 0, 0, 0, 0, 0, 0, 0, 0);
        switch ((unsigned char)(int)FTBL.GetRandomNumberInRange(2.0f)) {
        case 0:
            work->dialogue = FTBL.EV_PlayDialogue("0107A001");
            break;
        default:
            work->dialogue = FTBL.EV_PlayDialogue("0107A002");
            break;
        }
#else
        if (1) {
            EVT_AT_MenCtrl(24, 255, 0, 0, 0, 0, 0, 0, 0, 0);
            FTBL.GetCharaPosition(JUKB_TARGET5, JUKB_INVALID, &position, 0x40000000);
            FTBL.EV_AT_SetPos(JUKB_PLAYER, 0x78000000, &position);
        }
        if ((unsigned char)(int)FTBL.GetRandomNumberInRange(2.0f) == 0)
            work->dialogue = FTBL.EV_PlayDialogue("0107A017");
        else
            work->dialogue = FTBL.EV_PlayDialogue("0107A022");
#endif
        FTBL.GetCharaPosition(JUKB_TARGET3, JUKB_INVALID, &position, 0x40000000);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(JUKB_PLAYER), &position, 1);
        FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(JUKB_PLAYER), &position, 0, 2);
        break;
    case 70: {
        int choice = (int)FTBL.GetRandomNumberInRange(3.0f);
        switch (choice) {
        case 0:
            work->dialogue = FTBL.EV_PlayDialogue("0107A003");
            break;
        case 1:
            work->dialogue = FTBL.EV_PlayDialogue("0107A004");
            break;
        default:
            work->dialogue = FTBL.EV_PlayDialogue("0107A005");
            break;
        }
        break;
    }
    case 110:
        FTBL.HLib_SetCurrentTaskTo(JUKBWaitAnswerCallback);
        break;
    }
    if (work->mainState > 1)
        ++work->mainState;
#else

    JukbTaskData &work = *static_cast<JukbTaskData *>(data);
    switch (work.mainState) {
    case 0:
        EV_EventSetUpHelpIcon_0(7, 0);
        HLib::SetupTaskDelay(8);
        ++work.mainState;
        break;
    case 1: {
        Vector3 position;
        ReadPosition(JUKB_TARGETS[4], position);
        EV_AT_SetPos(JUKB_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
        Vector3i rotation;
        GetScenarioCharacterEulerAngles(JUKB_BOX, &rotation, EventTransformFlags::Local);
        EV_AT_SetAngY(JUKB_PLAYER, EventTransformFlags::AllAxes, rotation);
        EVS_LoopCamera(1200, JUKB_TARGETS[0], JUKB_TARGETS[0]);
        SetReflectorBoardValues(ctrlGetScenarioChara(JUKB_PLAYER), Vector4{1, 1, 1, 1});
        EV_SetRefBoardParamsFor(JUKB_PLAYER, 1);
        EV_SetRefBoardParamsFor(JUKB_PLAYER, 1);
        SetLowQualityHands(ctrlGetScenarioChara(JUKB_PLAYER));
        SetHighModelXYZ(ctrlGetScenarioChara(JUKB_PLAYER), 1, 0, 0);
        SetHighModelXYZ(ctrlGetScenarioChara(JUKB_PLAYER), 1, 1, 0);
        ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(JUKB_PLAYER), 0, reinterpret_cast<std::byte *>(handCommand), 0);
        EventCling cling{0, JUKB_COIN, JUKB_PLAYER, 14, {std::bit_cast<float>(0x3e041893U), std::bit_cast<float>(0x3cdd2f1bU), -.07f}, {20024, 12743, 0}, 0, 0};
        EVT_AT_Cling(&cling);
        EV_EnableCharacterDisplay(JUKB_PLAYER);
        ++work.mainState;
        break;
    }
    case 3: {
        EventFilmControl fade{0, 24, 255, 0, 0, 0, 0, 0, 0, 0, 0};
        EVT_AT_MenCtrl_Callback(&fade);
        Vector3 position;
        ReadPosition(JUKB_TARGETS[4], position);
        EV_AT_SetPos(JUKB_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
        work.dialogue = EV_PlayDialogue(static_cast<std::int32_t>(GetRandomNumberInRange(2.0f)) == 0 ? "0107A017" : "0107A022");
        EyeAndMotionTarget(JUKB_TARGETS[2]);
        break;
    }
    case 70: {
        const std::int32_t choice = static_cast<std::int32_t>(GetRandomNumberInRange(3.0f));
        work.dialogue = EV_PlayDialogue(choice == 0 ? "0107A003" : choice == 1 ? "0107A004" : "0107A005");
        break;
    }
    case 110:
        HLib::SetCurrentTaskTo(JUKBWaitAnswerCallback);
        break;
    default:
        break;
    }
    if (work.mainState > 1)
        ++work.mainState;
#endif
}
// @verified - p
void JUKBWaitAnswerCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    short choices[4];
    choices[0] = -1;
    choices[3] = -1;
    choices[1] = JUKB_ACCEPT_CHOICE;
    choices[2] = JUKB_CANCEL_CHOICE;
    FTBL.SetupControlSpeakAndUI(choices, 200, 0, 2);
    FTBL.HLib_SetCurrentTaskTo(JUKBWaitAnswerLoopCallback);
#else

    std::int16_t choices[4]{-1, 36, 23, -1};
    SetupControlSpeakAndUI(choices, 200, 0, 2);
    HLib::SetCurrentTaskTo(JUKBWaitAnswerLoopCallback);
#endif
}
// @verified - p
void JUKBWaitAnswerLoopCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    JukbTaskData *work = data;
    int choice;
    const char *voice;

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!FTBL.GetShouldRenderIcons(2)) {
#else
    if (FTBL.GetShouldRenderIcons(2))
        return;
#endif

        if (FTBL.shenGetCtrlSpeakIconFlag() == JUKB_ACCEPT_CHOICE) {
            if (FTBL.GetPlayerStat(2) < 5) {
                choice = (int)FTBL.GetRandomNumberInRange(JUKB_NO_MONEY_CHOICES);
                switch (choice) {
                case 0:
                    work->dialogue = FTBL.EV_PlayDialogue("0107A006");
                    break;
                case 1:
                    work->dialogue = FTBL.EV_PlayDialogue("0107A007");
                    break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                case 2:
                    work->dialogue = FTBL.EV_PlayDialogue("0107A036");
                    break;
#endif
                default:
                    work->dialogue = FTBL.EV_PlayDialogue("0107A008");
                    break;
                }
                FTBL.HLib_SetCurrentTaskTo(JUKBExitCallback);
                FTBL.HLib_SetupTaskDelay(100);
            } else {
                FTBL.HLib_SetCurrentTaskTo(JUKBUseMoneyCallback);
                if (!FTBL.EV_GetPlayerFlag(11, 470)) {
                    switch (g_currentMap) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                    case JUKB_AKS1:
                        FTBL.EV_LoadCutsceneFromCurrentScene("0107AKS1.smp");
                        break;
                    case JUKB_QTB3:
                        FTBL.EV_LoadCutsceneFromCurrentScene("0107QTB3.smp");
                        break;
#endif
                    default:
                        FTBL.EV_LoadCutsceneFromCurrentScene("01070000.smp");
                        break;
                    }
                }
                work->frame = 0;
            }
        } else {
            choice = (int)FTBL.GetRandomNumberInRange(3.0f);
            switch (choice) {
            case 0:
                work->dialogue = FTBL.EV_PlayDialogue("0107A009");
                break;
            case 1:
                work->dialogue = FTBL.EV_PlayDialogue("0107A010");
                break;
            default:
                work->dialogue = FTBL.EV_PlayDialogue("0107A011");
                break;
            }
            FTBL.HLib_SetCurrentTaskTo(JUKBExitCallback);
            FTBL.HLib_SetupTaskDelay(JUKB_DECLINE_DELAY);
        }

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    }
#endif
#else

    JukbTaskData &work = *static_cast<JukbTaskData *>(data);
    if (GetShouldRenderIcons(RenderIconSlot::ActionSelector))
        return;
    if (shenGetCtrlSpeakIconFlag() == 36) {
        if (GetPlayerStat(PlayerStatsId::Cash) < 5) {
            const std::int32_t choice = static_cast<std::int32_t>(GetRandomNumberInRange(4.0f));
            work.dialogue = EV_PlayDialogue(choice == 0 ? "0107A006" : choice == 1 ? "0107A007" : choice == 2 ? "0107A036" : "0107A008");
            HLib::SetCurrentTaskTo(JUKBExitCallback);
            HLib::SetupTaskDelay(100);
            return;
        }
        HLib::SetCurrentTaskTo(JUKBUseMoneyCallback);
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 470) == 0)
            EV_LoadCutsceneFromCurrentScene(g_currentMap.name == JUKB_AKS1.name   ? "0107AKS1.smp"
                                            : g_currentMap.name == JUKB_QTB3.name ? "0107QTB3.smp"
                                                                                  : "01070000.smp");
        work.frame = 0;
        return;
    }
    const std::int32_t choice = static_cast<std::int32_t>(GetRandomNumberInRange(3.0f));
    work.dialogue = EV_PlayDialogue(choice == 0 ? "0107A009" : choice == 1 ? "0107A010" : "0107A011");
    HLib::SetCurrentTaskTo(JUKBExitCallback);
    HLib::SetupTaskDelay(50);
#endif
}
// @verified - p
void JUKBUseMoneyCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    JukbTaskData *work = data;
    Vector3 position;
    switch (work->frame) {
    case 0:
        FTBL.EVS_LoopCamera(1205, JUKB_TARGET4, JUKB_TARGET4);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(JUKB_PLAYER), 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(JUKB_PLAYER), 0x1801, 0);
        EVT_AT_SetSound(0x5c9, 30);
        if (!FTBL.EV_GetPlayerFlag(11, 470))
            FTBL.ProcessAicaCommand(0xaa0, 30);
        break;
    case 10:
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(JUKB_PLAYER), 0, 0);
        FTBL.GetCharaPosition(JUKB_TARGET7, JUKB_INVALID, &position, 0x40000000);
        FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(JUKB_PLAYER), &position, 0, 2);
        break;
    case 50:
        FTBL.GetCharaPosition(JUKB_TARGET3, JUKB_INVALID, &position, 0x40000000);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(JUKB_PLAYER), &position, 1);
        FTBL.GetCharaPosition(JUKB_TARGET3, JUKB_INVALID, &position, 0x40000000);
        FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(JUKB_PLAYER), &position, 0, 2);
        FTBL.SetCharacterFaceSecondaryParameters(FTBL.ctrlGetCharaByName(JUKB_PLAYER), 0, 0, 0);
        break;
    case 100:
        EVT_AT_StartMoneyCount(-5, 10);
        FTBL.Loop3DSoundEffect(0x163);
        FTBL.GetCharaPosition(JUKB_TARGET1, JUKB_INVALID, &position, 0x40000000);
        FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(JUKB_PLAYER), &position, 0, 2);
        FTBL.GetCharaPosition(JUKB_TARGET1, JUKB_INVALID, &position, 0x40000000);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(JUKB_PLAYER), &position, 1);
        break;

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 180:
        if ((int)FTBL.GetRandomNumberInRange(2.0f) == 0)
            work->dialogue = FTBL.EV_PlayDialogue("0107A024");
        else
            work->dialogue = FTBL.EV_PlayDialogue("0107A025");
        break;
#endif

    case 200:
        FTBL.HLib_SetCurrentTaskTo(JUKBSelectInitCallback);
        work->selectFrame = 0;
        break;
    }
    ++work->frame;
#else

    JukbTaskData &work = *static_cast<JukbTaskData *>(data);
    switch (work.frame) {
    case 0:
        EVS_LoopCamera(1205, JUKB_TARGETS[3], JUKB_TARGETS[3]);
        mtwkSetRequestedRootMode(scenFindMotionwork(JUKB_PLAYER), 0);
        mtwkRequestMotion(scenFindMotionwork(JUKB_PLAYER), 0x1801, MotionRegion::LowerBody);
        EVT_AT_SetSound(0x5c9, 30);
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 470) == 0)
            ProcessAicaCommand(0xaa0, 30);
        break;
    case 10: {
        mtwkUpdateWithPosition(scenFindMotionwork(JUKB_PLAYER), nullptr, 0);
        Vector3 position;
        ReadPosition(JUKB_TARGETS[6], position);
        SetEyeToChara(ctrlGetScenarioChara(JUKB_PLAYER), &position, 0, 2);
        break;
    }
    case 50:
        EyeAndMotionTarget(JUKB_TARGETS[2]);
        (void)scenFindMotionwork(JUKB_PLAYER);
        break;
    case 100: {
        PATI_StartMoneyCount(0xfffffffbU, 10);
        Loop3DSoundEffect(0x163);
        Vector3 position;
        ReadPosition(JUKB_TARGETS[0], position);
        SetEyeToChara(ctrlGetScenarioChara(JUKB_PLAYER), &position, 0, 2);
        ReadPosition(JUKB_TARGETS[0], position);
        mtwkUpdateWithPosition(scenFindMotionwork(JUKB_PLAYER), &position, 1);
        break;
    }
    case 180:
        work.dialogue = EV_PlayDialogue(GetRandomNumberInRange(2.0f) == 0 ? "0107A024" : "0107A025");
        break;
    case 200:
        HLib::SetCurrentTaskTo(JUKBSelectInitCallback);
        work.selectFrame = 0;
        break;
    default:
        break;
    }
    ++work.frame;
#endif
}
// @verified - p
void JUKBSelectInitCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    JukbTaskData *work = data;
    Vector3 fingerPosition, cameraPosition, eyePosition;
    Vector3i rotation;
    FTBL.EV_EnableCharacterDisplay(JUKB_FINGER);
    FTBL.EV_DisableCharacterDisplay(JUKB_PLAYER);
    FTBL.EVS_LoopCamera(1210, JUKB_TARGET2, JUKB_TARGET2);
    work->leftPhase = 0;
    work->rightPhase = 0;
    work->buttonPhase = 0;
    work->selection = 2;
    work->selected = 0;
    if (g_currentMap == JUKB_ARA0 || g_currentMap == JUKB_AKT0 || g_currentMap == JUKB_QTB3 || g_currentMap == JUKB_QCFE) {
        fingerPosition.x = -.623f;
        cameraPosition.x = -.727f;
        eyePosition.x = -.4384f;
        eyePosition.y = 1.0973f;
        eyePosition.z = .4022f;
    }
    if (g_currentMap == JUKB_WECF || g_currentMap == JUKB_QB00 || g_currentMap == JUKB_QCAE || g_currentMap == JUKB_ARC0) {
        fingerPosition.x = -.43100002f;
        cameraPosition.x = -.53499997f;
        eyePosition.x = -.3434f;
        eyePosition.y = 1.0973f;
        eyePosition.z = .4022f;
    }
    if (g_currentMap == JUKB_AKS1 || g_currentMap == JUKB_WES1 || g_currentMap == JUKB_WEG0 || g_currentMap == JUKB_QA22) {
        fingerPosition.x = -.367f;
        cameraPosition.x = -.471f;
        eyePosition.x = -.3414f;
        eyePosition.y = 1.0973f;
        eyePosition.z = .2961f;
    }
    FTBL.EV_AT_SetPos(JUKB_TARGET6, 0x38000000, &eyePosition);
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(JUKB_TARGET6, 0x38000000, &rotation, 0);
    fingerPosition.y = 1.036f;
    fingerPosition.z = .788f;
    FTBL.EV_AT_SetPos(JUKB_FINGER, 0x38000000, &fingerPosition);
    cameraPosition.y = .96f;
    cameraPosition.z = .63f;
    FTBL.EV_AT_SetPos(JUKB_TARGET2, 0x38000000, &cameraPosition);
    fingerPosition.x = -.5777f;
    fingerPosition.y = 1.4386f;
    fingerPosition.z = 1.0913f;
    FTBL.EV_AT_SetPos(JUKB_TARGET4, 0x38000000, &fingerPosition);
    FTBL.HLib_SetCurrentTaskTo(JUKBSelectLoopCallback);
#else

    JukbTaskData &work = *static_cast<JukbTaskData *>(data);
    EV_EnableCharacterDisplay(JUKB_FINGER);
    EV_DisableCharacterDisplay(JUKB_PLAYER);
    EVS_LoopCamera(1210, JUKB_TARGETS[1], JUKB_TARGETS[1]);
    work.selection = 2;
    work.selected = 0;
    work.leftPhase = 0;
    work.rightPhase = 0;
    work.buttonPhase = 0;
    Vector3 fingerPosition, cameraPosition, eyePosition;
    if (g_currentMap.name == JUKB_ARA0.name || g_currentMap.name == JUKB_AKT0.name || g_currentMap.name == JUKB_QTB3.name ||
        g_currentMap.name == JUKB_QCFE.name) {
        fingerPosition.x = -.62300003f;
        cameraPosition.x = -.727f;
        eyePosition = {-.4384f, 1.0973001f, .40220001f};
    }
    if (g_currentMap.name == JUKB_WECF.name || g_currentMap.name == JUKB_QB00.name || g_currentMap.name == JUKB_QCAE.name ||
        g_currentMap.name == JUKB_ARC0.name) {
        fingerPosition.x = -.43100002f;
        cameraPosition.x = -.53499997f;
        eyePosition = {-.3434f, 1.0973001f, .40220001f};
    }
    if (g_currentMap.name == JUKB_AKS1.name || g_currentMap.name == JUKB_WES1.name || g_currentMap.name == JUKB_WEG0.name ||
        g_currentMap.name == JUKB_QA22.name) {
        fingerPosition.x = -.36700001f;
        cameraPosition.x = -.47099999f;
        eyePosition = {-.3414f, 1.0973001f, .29609999f};
    }
    SetTargetPosition(JUKB_TARGETS[5], eyePosition);
    EV_AT_SetAngY(JUKB_TARGETS[5], EventTransformFlags::AllAxes, Vector3i{0, 0, 0});
    fingerPosition.y = 1.036f;
    fingerPosition.z = .78799999f;
    SetTargetPosition(JUKB_FINGER, fingerPosition);
    cameraPosition.y = .95999998f;
    cameraPosition.z = .63f;
    SetTargetPosition(JUKB_TARGETS[1], cameraPosition);
    SetTargetPosition(JUKB_TARGETS[3], {-.57770002f, 1.4385999f, 1.0913f});
    HLib::SetCurrentTaskTo(JUKBSelectLoopCallback);
#endif
}
// @verified - p
void JUKBSelectLoopCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    JukbTaskData *work = data;
    Vector3 position, finger, target;
    short parts[40] = {162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181,
                       182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201};
    float moveSteps[8] = {.003f, .004f, .006f, .006f, .006f, .004f, .002f, .001f};
    int stickX, stickY;
    float moveX, moveZ;
    stickX = FTBL.GetCurrentControlInput(5);
    stickY = FTBL.GetCurrentControlInput(6);
    FTBL.GetBattleDataConfig(0, JUKB_INPUT);
    ++work->selectFrame;
    if (work->selectFrame == 30) {
        FTBL.camCtrlSetState(9);
        position.x = .1234f;
        position.y = .3659f;
        position.z = .1774f;
        FTBL.EV_AT_SetPos(JUKB_TARGET8, 0x38000000, &position);
        position.x = 0;
        position.y = -.0015f;
        position.z = -.0255f;
        FTBL.EV_AT_SetPos(JUKB_TARGET9, 0x38000000, &position);
        FTBL.camCtrlSetPerspective(0x1555);
        if (FTBL.GetCurrentControlInput(0) == 0x8000U && work->selection < 9) {
            ++work->selection;
            work->rightPhase = 1;
        }
        if (FTBL.GetCurrentControlInput(0) == 0x4000U && work->selection != 0) {
            --work->selection;
            work->leftPhase = 1;
        }
    }
    if (work->selectFrame > 30) {
        stickX -= 128;
        stickY -= 128;
        FTBL.GetCharaPosition(JUKB_TARGET8, JUKB_INVALID, &position, 0);
        position.x -= .1234f;
        position.z -= .1774f;
        {
            float x = (float)stickX, y;
            moveX = x / 1280.0f;
            y = (float)stickY / 1280.0f;
            moveX += y;
            position.x += (moveX - position.x) / 10.0f;
            moveZ = -x / 1280.0f + y;
            position.z += (moveZ - position.z) / 10.0f;
        }
        position.x += .1234f;
        position.z += .1774f;
        FTBL.EV_AT_SetPos(JUKB_TARGET8, 0x38000000, &position);
        FTBL.GetCharaPosition(JUKB_TARGET9, JUKB_INVALID, &position, 0);
        position.x -= 0.0f;
        position.z -= -.0255f;
        position.x += (moveX - position.x) / 10.0f;
        position.z += (moveZ - position.z) / 10.0f;
        position.x += 0.0f;
        position.z += -.0255f;
        FTBL.EV_AT_SetPos(JUKB_TARGET9, 0x38000000, &position);
        FTBL.GetCharaPosition(JUKB_TARGET8, JUKB_INVALID, &position, 0x40000000);
        FTBL.camCtrlSetNextPosition(&position);
        FTBL.GetCharaPosition(JUKB_TARGET9, JUKB_INVALID, &position, 0x40000000);
        FTBL.camCtrlSetTargetPosition(&position);
        if (!work->leftPhase && !work->rightPhase && !work->buttonPhase) {
            if (FTBL.GetBattleDataConfig(1, JUKB_INPUT) && FTBL.GetBattleDataConfig(2, JUKB_INPUT))
                work->buttonPhase = 1;
            else {
                if (FTBL.GetCurrentControlInput(7) == 0x8000U && work->selection < 9) {
                    ++work->selection;
                    work->rightPhase = 1;
                }
                if (FTBL.GetCurrentControlInput(7) == 0x4000U && work->selection != 0) {
                    --work->selection;
                    work->leftPhase = 1;
                }
            }
        }
    }
    if (work->rightPhase) {
        FTBL.GetCharaPosition(JUKB_FINGER, JUKB_INVALID, &finger, 0);
        FTBL.GetCharaPosition(JUKB_TARGET2, JUKB_INVALID, &target, 0);
        finger.x += moveSteps[work->rightPhase - 1];
        target.x += moveSteps[work->rightPhase - 1];
        FTBL.EV_AT_SetPos(JUKB_FINGER, 0x38000000, &finger);
        FTBL.EV_AT_SetPos(JUKB_TARGET2, 0x38000000, &target);
        if (++work->rightPhase > 8) {
            work->rightPhase = 0;
            if (FTBL.GetCurrentControlInput(0) == 0x8000U && work->selection < 9) {
                ++work->selection;
                work->rightPhase = 1;
            }
        }
    }
    if (work->leftPhase) {
        FTBL.GetCharaPosition(JUKB_FINGER, JUKB_INVALID, &finger, 0);
        FTBL.GetCharaPosition(JUKB_TARGET2, JUKB_INVALID, &target, 0);
        finger.x -= moveSteps[work->leftPhase - 1];
        target.x -= moveSteps[work->leftPhase - 1];
        FTBL.EV_AT_SetPos(JUKB_FINGER, 0x38000000, &finger);
        FTBL.EV_AT_SetPos(JUKB_TARGET2, 0x38000000, &target);
        if (++work->leftPhase > 8) {
            work->leftPhase = 0;
            if (FTBL.GetCurrentControlInput(0) == 0x4000U && work->selection != 0) {
                --work->selection;
                work->leftPhase = 1;
            }
        }
    }
    if (work->buttonPhase) {
        FTBL.GetCharaPosition(JUKB_FINGER, JUKB_INVALID, &finger, 0);

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (work->buttonPhase == 1) {
            switch ((int)FTBL.GetRandomNumberInRange(4.0f)) {
            case 0:
                work->dialogue = FTBL.EV_PlayDialogue("0107A027");
                break;
            case 1:
                work->dialogue = FTBL.EV_PlayDialogue("0107A028");
                break;
            case 2:
                work->dialogue = FTBL.EV_PlayDialogue("0107A029");
                break;
            default:
                work->dialogue = FTBL.EV_PlayDialogue("0107A030");
                break;
            }
        }
#endif
        if (work->buttonPhase == 8) {
            FTBL.Loop3DSoundEffect(0x15f);
            target.x = 0;
            target.y = 0;
            target.z = 0;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, parts[work->selection], &target, 0, 3);
        }
        if (work->buttonPhase == 11) {
            target.x = 1;
            target.y = 1;
            target.z = 1;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, parts[work->selection], &target, 0, 3);
        }
        if (work->buttonPhase < 9) {
            finger.y -= .0018f;
            finger.z -= .0009f;
            target.x = 0;
            target.y = -.0018f;
            target.z = -.0014f;
        } else {
            finger.y += .0018f;
            finger.z += .0009f;
            target.x = 0;
            target.y = .0018f;
            target.z = .0014f;
        }
        FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, parts[work->selection], &target, 0, 1);
        FTBL.EV_AT_SetPos(JUKB_FINGER, 0x38000000, &finger);
        if (++work->buttonPhase > 16) {
            work->buttonPhase = 0;
            work->selected = 1;
            work->animationFrame = 1;
        }
    }
    if (!FTBL.shenGetMinutesUntilNextFrameMinute()) {
        if ((int)FTBL.GetRandomNumberInRange(2.0f) == 0)
            work->dialogue = FTBL.EV_PlayDialogue("0107A009");
        else
            work->dialogue = FTBL.EV_PlayDialogue("0107A011");
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.camCtrlSetState(0);
#endif
        FTBL.HLib_SetCurrentTaskTo(JUKBExitCallback);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.HLib_SetupTaskDelay(45);
#endif
        work->timedOut = 1;
    }
    if (work->selected) {
        FTBL.CheckHelpIcon(0, 0, 0);
        FTBL.EV_DisableCharacterDisplay(JUKB_FINGER);
        FTBL.EV_EnableCharacterDisplay(JUKB_PLAYER);

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        switch (g_currentMap) {
        case JUKB_AKS1:
            FTBL.LoadSoundProgramWithoutSelectedRecord("0107AKS1.sbt", musicSelections[work->jukeboxIndex][work->selection]);
            break;
        case JUKB_QTB3:
            FTBL.LoadSoundProgramWithoutSelectedRecord("0107QTB3.sbt", musicSelections[work->jukeboxIndex][work->selection]);
            break;
        default:
            FTBL.LoadSoundProgramWithoutSelectedRecord("01070000.sbt", musicSelections[work->jukeboxIndex][work->selection]);
            break;
        }
#endif
        if (FTBL.EV_GetPlayerFlag(11, 470)) {
            FTBL.HLib_SetCurrentTaskTo(JUKBStopRecordCallback);
            FTBL.EVS_LoopCamera(1219, JUKB_TARGET6, JUKB_TARGET6);
        } else {
            FTBL.HLib_SetCurrentTaskTo(JUKBOpenMechanismCallback);
            FTBL.EVS_LoopCamera(1220, JUKB_TARGET6, JUKB_TARGET6);
        }
    }
#else

    using enum CameraState;
    JukbTaskData &work = *static_cast<JukbTaskData *>(data);
    const std::int32_t stickX = GetCurrentControlInput(INPUT_RIGHT_X), stickY = GetCurrentControlInput(INPUT_RIGHT_Y);
    GetBattleDataConfig(0, JUKB_INPUT);
    ++work.selectFrame;
    if (work.selectFrame == 30) {
        camCtrlSetState(Event);
        SetTargetPosition(JUKB_TARGETS[7], {std::bit_cast<float>(0x3dfcb924U), std::bit_cast<float>(0x3ebb573fU), .17739999f});
        SetTargetPosition(JUKB_TARGETS[8], {0, -.0015f, -.0255f});
        camCtrlSetPerspective(0x1555);
        QueueSelection(work, GetCurrentControlInput(INPUT_HELD));
    }
    if (work.selectFrame > 30) {
        Vector3 position;
        ReadPosition(JUKB_TARGETS[7], position, 0);
        const float leftX = static_cast<float>(stickX - 128), leftY = static_cast<float>(stickY - 128) / 1280.0f;
        const float moveX = leftX / 1280.0f + leftY, moveZ = leftX / -1280.0f + leftY;
        position.x = ((position.x - .1234f) + ((moveX - (position.x - .1234f)) / 10.0f)) + .1234f;
        position.z = ((position.z - .17739999f) + ((moveZ - (position.z - .17739999f)) / 10.0f)) + .17739999f;
        SetTargetPosition(JUKB_TARGETS[7], position);
        ReadPosition(JUKB_TARGETS[8], position, 0);
        position.x = ((position.x + 0.0f) + ((moveX - (position.x + 0.0f)) / 10.0f)) + 0.0f;
        position.z = ((position.z + .0255f) + ((moveZ - (position.z + .0255f)) / 10.0f)) - .0255f;
        SetTargetPosition(JUKB_TARGETS[8], position);
        ReadPosition(JUKB_TARGETS[7], position);
        camCtrlSetNextPosition(position);
        ReadPosition(JUKB_TARGETS[8], position);
        camCtrlSetTargetPosition(position);
        if (work.leftPhase == 0 && work.rightPhase == 0 && work.buttonPhase == 0) {
            if (GetBattleDataConfig(1, JUKB_INPUT) && GetBattleDataConfig(2, JUKB_INPUT))
                work.buttonPhase = 1;
            else
                QueueSelection(work, GetCurrentControlInput(INPUT_NEW_PRESSES));
        }
    }
    if (work.rightPhase) {
        Vector3 finger, target;
        ReadPosition(JUKB_FINGER, finger, 0);
        ReadPosition(JUKB_TARGETS[1], target, 0);
        const float step = moveSteps[work.rightPhase - 1];
        finger.x += step;
        target.x += step;
        SetTargetPosition(JUKB_FINGER, finger);
        SetTargetPosition(JUKB_TARGETS[1], target);
        if (++work.rightPhase > 8) {
            work.rightPhase = 0;
            if (GetCurrentControlInput(INPUT_HELD) == 0x8000)
                QueueSelection(work, 0x8000);
        }
    }
    if (work.leftPhase) {
        Vector3 finger, target;
        ReadPosition(JUKB_FINGER, finger, 0);
        ReadPosition(JUKB_TARGETS[1], target, 0);
        const float step = moveSteps[work.leftPhase - 1];
        finger.x -= step;
        target.x -= step;
        SetTargetPosition(JUKB_FINGER, finger);
        SetTargetPosition(JUKB_TARGETS[1], target);
        if (++work.leftPhase > 8) {
            work.leftPhase = 0;
            if (GetCurrentControlInput(INPUT_HELD) == 0x4000)
                QueueSelection(work, 0x4000);
        }
    }
    if (work.buttonPhase) {
        Vector3 finger;
        ReadPosition(JUKB_FINGER, finger, 0);
        if (work.buttonPhase == 1) {
            const std::int32_t choice = static_cast<std::int32_t>(GetRandomNumberInRange(4.0f));
            work.dialogue = EV_PlayDialogue(choice == 0 ? "0107A027" : choice == 1 ? "0107A028" : choice == 2 ? "0107A029" : "0107A030");
        }
        const std::uint16_t part = static_cast<std::uint16_t>(162 + work.selection);
        if (work.buttonPhase == 8) {
            Loop3DSoundEffect(0x15f);
            ScalePart(part, 0);
        }
        if (work.buttonPhase == 11)
            ScalePart(part, 1);
        Vector3 delta{0, work.buttonPhase < 9 ? -.0018f : .0018f, work.buttonPhase < 9 ? -.0014f : .0014f};
        finger.y += delta.y;
        finger.z += work.buttonPhase < 9 ? -.00089999998f : .00089999998f;
        EV_scenApplyPosOrRotToPartOf(JUKB_BOX, part, &delta, nullptr, EventCharacterPartTransformMode::Relative);
        SetTargetPosition(JUKB_FINGER, finger);
        if (++work.buttonPhase > 16) {
            work.buttonPhase = 0;
            work.selected = 1;
            work.animationFrame = 1;
        }
    }
    if (!shenGetMinutesUntilNextFrameMinute()) {
        work.dialogue = EV_PlayDialogue(GetRandomNumberInRange(2.0f) == 0 ? "0107A009" : "0107A011");
        HLib::SetCurrentTaskTo(JUKBExitCallback);
        HLib::SetupTaskDelay(45);
        work.timedOut = 1;
    }
    if (work.selected) {
        CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
        EV_DisableCharacterDisplay(JUKB_FINGER);
        EV_EnableCharacterDisplay(JUKB_PLAYER);
        LoadSoundProgramWithoutSelectedRecord(RecordBank(), musicSelections[work.jukeboxIndex][work.selection]);
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 470)) {
            HLib::SetCurrentTaskTo(JUKBStopRecordCallback);
            EVS_LoopCamera(1219, JUKB_TARGETS[5], JUKB_TARGETS[5]);
        } else {
            HLib::SetCurrentTaskTo(JUKBOpenMechanismCallback);
            EVS_LoopCamera(1220, JUKB_TARGETS[5], JUKB_TARGETS[5]);
        }
    }
#endif
}
// @verified - p
void JUKBOpenMechanismCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    JukbTaskData *work = data;
    Vector3 scale;
    Vector3i rotation;
    if (work->animationFrame == 1)
        FTBL.Loop3DSoundEffect(0x160);
    if (work->animationFrame) {
        rotation.x = -364;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 153, 0, &rotation, 1);
        if (work->animationFrame - 11U < 45) {
            rotation.x = 0;
            rotation.y = 0;
            rotation.z = 364;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 154, 0, &rotation, 1);
        }
        if (++work->animationFrame > 90) {
            work->animationFrame = 1;
            scale.x = 0;
            scale.y = 0;
            scale.z = 0;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 155, &scale, 0, 3);
            scale.x = 1;
            scale.y = 1;
            scale.z = 1;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 161, &scale, 0, 3);
            FTBL.HLib_SetCurrentTaskTo(JUKBChangeRecordCallback);
            FTBL.Loop3DSoundEffect(0x167);
        }
    }
#else

    JukbTaskData &work = *static_cast<JukbTaskData *>(data);
    if (work.animationFrame == 1)
        Loop3DSoundEffect(0x160);
    if (work.animationFrame != 0) {
        RotatePart(0x99, {-364, 0, 0});
        if (work.animationFrame - 11U <= 44)
            RotatePart(0x9a, {0, 0, 364});
        if (++work.animationFrame > 90) {
            work.animationFrame = 1;
            ScalePart(0x9b, 0);
            ScalePart(0xa1, 1);
            HLib::SetCurrentTaskTo(JUKBChangeRecordCallback);
            Loop3DSoundEffect(0x167);
        }
    }
#endif
}
// @verified - p
void JUKBChangeRecordCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    JukbTaskData *work = data;
    Vector3 scale;
    Vector3i rotation = {0, 0, -182};
    FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 159, 0, &rotation, 1);
    FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 160, 0, &rotation, 1);
    FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 161, 0, &rotation, 1);
    if (++work->animationFrame > 33) {
        work->animationFrame = 1;
        scale.x = 1;
        scale.y = 1;
        scale.z = 1;
        FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 155, &scale, 0, 3);
        scale.x = 0;
        scale.y = 0;
        scale.z = 0;
        FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 160, &scale, 0, 3);
        FTBL.HLib_SetCurrentTaskTo(JUKBCloseMechanismCallback);
        FTBL.Loop3DSoundEffect(0x168);
    }
#else

    JukbTaskData &work = *static_cast<JukbTaskData *>(data);
    RotatePart(0x9f, {0, 0, -182});
    RotatePart(0xa0, {0, 0, -182});
    RotatePart(0xa1, {0, 0, -182});
    if (++work.animationFrame > 33) {
        work.animationFrame = 1;
        ScalePart(0x9b, 1);
        ScalePart(0xa0, 0);
        HLib::SetCurrentTaskTo(JUKBCloseMechanismCallback);
        Loop3DSoundEffect(0x168);
    }
#endif
}
// @verified - p
void JUKBCloseMechanismCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    JukbTaskData *work = data;
    Vector3i rotation;
    if (work->animationFrame == 10)
        FTBL.Loop3DSoundEffect(0x165);
    if (work->animationFrame == 20)
        FTBL.Loop3DSoundEffect(0x160);
    if (work->animationFrame > 20) {
        rotation.x = 364;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 153, 0, &rotation, 1);
        if (work->animationFrame - 56U < 45) {
            rotation.x = 0;
            rotation.y = 0;
            rotation.z = -364;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 154, 0, &rotation, 1);
        }
    }
    if (++work->animationFrame > 110) {
        FTBL.Loop3DSoundEffect(0x164);
        work->animationFrame = 1;
        FTBL.HLib_SetCurrentTaskTo(JUKBStartRecordCallback);
    }
#else

    JukbTaskData &work = *static_cast<JukbTaskData *>(data);
    if (work.animationFrame == 10)
        Loop3DSoundEffect(0x165);
    if (work.animationFrame == 20)
        Loop3DSoundEffect(0x160);
    if (work.animationFrame > 20) {
        RotatePart(0x99, {364, 0, 0});
        if (work.animationFrame - 56U <= 44)
            RotatePart(0x9a, {0, 0, -364});
    }
    if (++work.animationFrame > 110) {
        Loop3DSoundEffect(0x164);
        work.animationFrame = 1;
        HLib::SetCurrentTaskTo(JUKBStartRecordCallback);
    }
#endif
}
// @verified - p
void JUKBStartRecordCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    JukbTaskData *work = data;
    Vector3i rotation;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int selections[8][20] = {
#include "jukb_music.inc"
    };
#endif

    if (work->animationFrame > 21) {
        if (work->animationFrame < 60) {
            rotation.x = -1601;
            rotation.y = 0;
            rotation.z = 0;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 155, 0, &rotation, 1);
            rotation.x = 0;
            rotation.y = -1601;
            rotation.z = 0;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 157, 0, &rotation, 1);
        }
        if (work->animationFrame < 37) {
            rotation.x = 0;
            rotation.y = -182;
            rotation.z = 0;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 156, 0, &rotation, 1);
        } else {
            if (work->animationFrame < 47)
                goto animationDone;
            if (work->animationFrame > 59)
                goto animationDone;
            rotation.x = 18;
            rotation.y = 0;
            rotation.z = 0;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 156, 0, &rotation, 1);
        }
    } else if (work->animationFrame > 11) {
        rotation.x = -(unsigned short)(int)((float)(work->animationFrame - 12U) * .88f * 8192.0f / 45.0f);
        rotation.y = 0;
        rotation.z = 0;
        FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 155, 0, &rotation, 1);
        rotation.x = 0;
        rotation.y = -(unsigned short)(int)((float)(work->animationFrame - 12U) * .88f * 8192.0f / 45.0f);
        rotation.z = 0;
        FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 157, 0, &rotation, 1);
    }
animationDone:
    if (work->animationFrame == 60) {
        FTBL.EV_SetPlayerFlag(12, 470, 1);
        FTBL.Loop3DSoundEffect(0x161);
    }
    if (work->animationFrame == 70)
        FTBL.Loop3DSoundEffect(0x162);
    if (work->animationFrame == 80) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_LoadAudio("01070000.sbt", selections[work->jukeboxIndex][work->selection]);
#else
        switch (g_currentMap) {
        case JUKB_AKS1:
            FTBL.EV_LoadAudio("0107AKS1.sbt", musicSelections[work->jukeboxIndex][work->selection]);
            break;
        case JUKB_QTB3:
            FTBL.EV_LoadAudio("0107QTB3.sbt", musicSelections[work->jukeboxIndex][work->selection]);
            break;
        default:
            FTBL.EV_LoadAudio("01070000.sbt", musicSelections[work->jukeboxIndex][work->selection]);
            break;
        }
#endif
        FTBL.EVS_LoopCamera(1230, JUKB_TARGET1, JUKB_TARGET1);
    }
    if (work->animationFrame == 260)
        FTBL.HLib_SetCurrentTaskTo(JUKBExitCallback);
    ++work->animationFrame;
#else

    JukbTaskData &work = *static_cast<JukbTaskData *>(data);
    if (work.animationFrame >= 12 && work.animationFrame <= 21) {
        const std::int32_t angle = -static_cast<std::int32_t>((work.animationFrame - 12U) * .88 * 8192.0 / 45.0);
        RotatePart(0x9b, {angle, 0, 0});
        RotatePart(0x9d, {0, angle, 0});
    } else if (work.animationFrame > 21) {
        if (work.animationFrame < 60) {
            RotatePart(0x9b, {-1601, 0, 0});
            RotatePart(0x9d, {0, -1601, 0});
        }
        if (work.animationFrame < 37)
            RotatePart(0x9c, {0, -182, 0});
        else if (work.animationFrame - 47U <= 12)
            RotatePart(0x9c, {18, 0, 0});
    }
    if (work.animationFrame == 60) {
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 470, 1);
        Loop3DSoundEffect(0x161);
    }
    if (work.animationFrame == 70)
        Loop3DSoundEffect(0x162);
    if (work.animationFrame == 80) {
        EV_LoadAudio(RecordBank(), musicSelections[work.jukeboxIndex][work.selection]);
        EVS_LoopCamera(1230, JUKB_TARGETS[0], JUKB_TARGETS[0]);
    }
    if (work.animationFrame == 260)
        HLib::SetCurrentTaskTo(JUKBExitCallback);
    ++work.animationFrame;
#endif
}
// @verified - p
void JUKBStopRecordCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    JukbTaskData *work = data;
    Vector3 scale;
    Vector3i rotation;
    if (work->animationFrame > 21) {
        if (work->animationFrame < 35) {
            rotation.x = -18;
            rotation.y = 0;
            rotation.z = 0;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 156, 0, &rotation, 1);
        } else if (work->animationFrame < 50) {
            rotation.x = 0;
            rotation.y = 182;
            rotation.z = 0;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 156, 0, &rotation, 1);
        } else if (work->animationFrame < 70) {
            rotation.x = -(unsigned short)(int)((float)(70U - work->animationFrame) * .44f * 8192.0f / 45.0f);
            rotation.y = 0;
            rotation.z = 0;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 155, 0, &rotation, 1);
            rotation.x = 0;
            rotation.y = -(unsigned short)(int)((float)(70U - work->animationFrame) * .44f * 8192.0f / 45.0f);
            rotation.z = 0;
            FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 157, 0, &rotation, 1);
        } else if (work->animationFrame >= 90) {
            if (work->animationFrame < 180) {
                rotation.x = -364;
                rotation.y = 0;
                rotation.z = 0;
                FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 153, 0, &rotation, 1);
                if (work->animationFrame - 101U < 45) {
                    rotation.x = 0;
                    rotation.y = 0;
                    rotation.z = 364;
                    FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 154, 0, &rotation, 1);
                }
            } else {
                work->animationFrame = 1;
                scale.x = 0;
                scale.y = 0;
                scale.z = 0;
                FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 155, &scale, 0, 3);
                scale.x = 1;
                scale.y = 1;
                scale.z = 1;
                FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 161, &scale, 0, 3);
                FTBL.HLib_SetCurrentTaskTo(JUKBChangeRecordCallback);
                FTBL.Loop3DSoundEffect(0x167);
            }
        }
    }
    if (work->animationFrame == 88)
        FTBL.Loop3DSoundEffect(0x166);
    if (work->animationFrame == 90)
        FTBL.Loop3DSoundEffect(0x160);
    if (work->animationFrame == 50) {
        FTBL.EV_SetPlayerFlag(12, 470, 0);
        FTBL.EVS_LoopCamera(1220, JUKB_TARGET6, JUKB_TARGET6);
    }
    if (work->animationFrame == 20)
        FTBL.ProcessAicaCommand(0x1200a0, 0);
    ++work->animationFrame;
#else

    JukbTaskData &work = *static_cast<JukbTaskData *>(data);
    if (work.animationFrame > 21) {
        if (work.animationFrame < 35)
            RotatePart(0x9c, {-18, 0, 0});
        else if (work.animationFrame < 50)
            RotatePart(0x9c, {0, 182, 0});
        else if (work.animationFrame < 70) {
            const std::int32_t angle = -static_cast<std::int32_t>((70U - work.animationFrame) * .44 * 8192.0 / 45.0);
            RotatePart(0x9b, {angle, 0, 0});
            RotatePart(0x9d, {0, angle, 0});
        } else if (work.animationFrame >= 90) {
            if (work.animationFrame >= 180) {
                work.animationFrame = 1;
                ScalePart(0x9b, 0);
                ScalePart(0xa1, 1);
                HLib::SetCurrentTaskTo(JUKBChangeRecordCallback);
                Loop3DSoundEffect(0x167);
            } else {
                RotatePart(0x99, {-364, 0, 0});
                if (work.animationFrame - 101U <= 44)
                    RotatePart(0x9a, {0, 0, 364});
            }
        }
    }
    if (work.animationFrame == 88)
        Loop3DSoundEffect(0x166);
    if (work.animationFrame == 90)
        Loop3DSoundEffect(0x160);
    if (work.animationFrame == 50) {
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 470, 0);
        EVS_LoopCamera(1220, JUKB_TARGETS[5], JUKB_TARGETS[5]);
    }
    if (work.animationFrame == 20)
        ProcessAicaCommand(0x1200a0, 0);
    ++work.animationFrame;
#endif
}
// @verified - p
void JUKBExitCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    JukbTaskData *work = data;
    Vector3 scale;
    Vector3i rotation;
    register int enabled __asm__("r10");

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
#endif
    Queue_EVT_AT_Cling(JUKB_COIN, 0, 0, 0, 0, 0, enabled = 1);
    FTBL.EV_DisableCharacterDisplay(JUKB_COIN);
    FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(JUKB_PLAYER), 0, 16, 0);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(JUKB_PLAYER));
    do {
        FTBL.EV_SetCharaControllerFlags(JUKB_PLAYER, 2, enabled);
        FTBL.EV_SetCharaControllerFlags(JUKB_PLAYER, 3, enabled);
    } while (0);
    FTBL.SetScenarioCharacterKillMode(JUKB_TARGET6, 1);
    FTBL.SetScenarioCharacterKillMode(JUKB_TARGET7, 1);
    FTBL.SetScenarioCharacterKillMode(JUKB_TARGET8, 1);
    FTBL.SetScenarioCharacterKillMode(JUKB_TARGET9, 1);
    FTBL.EV_DisableCharacterDisplay(JUKB_FINGER);
    FTBL.EV_EnableCharacterDisplay(JUKB_PLAYER);
    FTBL.SetAllMapFieldDepthSlotsEnabled(1);
    FTBL.MapModelSlotCacheUtil(3);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.camCtrlSetState(0);
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = 0;
    FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 159, 0, &rotation, 0);
    FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 160, 0, &rotation, 0);
    FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 161, 0, &rotation, 0);
    scale.x = 0;
    scale.y = 0;
    scale.z = 0;
    FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 161, &scale, 0, 3);
    scale.x = 1;
    scale.y = 1;
    scale.z = 1;
    FTBL.scenApplyPosOrRotToChildId(JUKB_BOX, 160, &scale, 0, 3);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(JUKB_PLAYER), 0, 0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.EV_FreeAuthorPak(0, "0107");
    CancelEventAbort(3);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "JBEV", 0, 0);
    FTBL.EV_HLKillOtherHierarchyTask(work->self);
#else

    using enum CameraState;
    JukbTaskData &work = *static_cast<JukbTaskData *>(data);
    EV_EventSetUpHelpIcon_0(0, 0);
    EventCling cling{0, JUKB_COIN, {}, 0, {}, {}, 1, 0};
    EVT_AT_Cling(&cling);
    EV_DisableCharacterDisplay(JUKB_COIN);
    SetEyeToChara(ctrlGetScenarioChara(JUKB_PLAYER), nullptr, 16, 0);
    hndlSetFlags(ctrlGetScenarioChara(JUKB_PLAYER));
    EV_SetCharaControllerFlags(JUKB_PLAYER, ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(JUKB_PLAYER, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
    for (std::int32_t i = 5; i != 9; ++i)
        SetCharaKill(JUKB_TARGETS[i], 1);
    EV_DisableCharacterDisplay(JUKB_FINGER);
    EV_EnableCharacterDisplay(JUKB_PLAYER);
    SetAllMapFieldDepthSlotsEnabled(1);
    camCtrlCacheUtil(3);
    EV_NPC_NewLoadSw(1);
    camCtrlSetState(Init);
    Vector3i zeroRotation{0, 0, 0};
    EV_scenApplyPosOrRotToPartOf(JUKB_BOX, 0x9f, nullptr, &zeroRotation, EventCharacterPartTransformMode::Absolute);
    EV_scenApplyPosOrRotToPartOf(JUKB_BOX, 0xa0, nullptr, &zeroRotation, EventCharacterPartTransformMode::Absolute);
    EV_scenApplyPosOrRotToPartOf(JUKB_BOX, 0xa1, nullptr, &zeroRotation, EventCharacterPartTransformMode::Absolute);
    ScalePart(0xa1, 0);
    ScalePart(0xa0, 1);
    mtwkUpdateWithPosition(scenFindMotionwork(JUKB_PLAYER), nullptr, 0);
    SetPlayerControlEnabled(1);
    EV_FreeAuthorPak(0, "0107");
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("JBEV"), 0);
    CleanupMapControlCharacters();
    EV_HLKillOtherHierarchyTask(work.self);
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
const ScriptAreaDefinition areaJUKBScriptDefinition{.areaId = AREA_JUKB, .field04 = 0, .init = AreaJUKBInit, .main = AreaJUKBMain};
} // namespace shenmue::s2::areas

#endif
