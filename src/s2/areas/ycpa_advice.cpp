#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/field_collision.hpp"
#include "s2/flag.hpp"
#include "s2/math.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
namespace shenmue::s2::areas {
namespace {
constexpr float adviceDirections[24]{180, 165, 195, 150, 210, 135, 225, 120, 240, 105, 255, 90, 270, 75, 285, 60, 300, 45, 315, 30, 330, 15, 345, 0};
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void IdleAdviceActor(shen_name character) {
    EventSetMotion cue{.cleanup = 0, .character = character, .animation = 0xf002, .frame = 0, .speed = 1, .flags = YCPA_MOTION_NO_BLEND, .delay = 0};
    EVT_AT_SetMot_Callback(&cue);
    (void)GetMotionFrameCount(0xf002);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void YcpaPrepareAdvice(void) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.npcLockUnlock(YCPA_REN);
#else
    Vector3 position;
    HLibTask *task;
#endif
    FTBL.npcLockUnlock(YCPA_YUA);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "YCPASUB", 0, 0);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.HLib_EnqueueTaskWithoutParameter(YcpaAdviceCallback, 4, 11, YCPA_TASK);
#else
    FTBL.CheckWarmStartNpcRoute(YCPA_REN);
    FTBL.ForceLoadNpc(YCPA_REN);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.EV_SetCharacterAlphaEnabled(YCPA_REN, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(YCPA_REN), 0, 3);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(YCPA_REN), 0, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(YCPA_REN), 3);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(YCPA_REN), 7, 0);
    FTBL.SetRefBoardParamsForCharaById(YCPA_REN, 1);
    FTBL.EV_SetCharaControllerFlags(YCPA_REN, 1, 1);
    FTBL.EV_SetCharaControllerFlags(YCPA_REN, 0, 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY), (unsigned int)"YCPAMAIN", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "YCPA", 0, 0);
    FTBL.EV_FreeAuthorPak(1, "0235");
    FTBL.CreateEventCharacter(3, 0, YCPA_BASE);
    FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('D', 'U', 'M', '_'));
    FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('Y', 'U', 'A', 'B'));
    FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('R', 'E', 'N', 'B'));
    FTBL.GetCharaPosition(YCPA_RYO, 0xffffffff, &position, 0x40000000);
    FTBL.npcSetAreaName(SHEN_NAME4('a', 'r', 'e', 'a'), &position, 5.0f, 1);
    task = FTBL.HLib_EnqueueTaskWithoutParameter(YcpaAdviceCallback, 4, 11, YCPA_TASK);
    FTBL.HLib_SetupTimedTask(task, 3);
#endif
    EventDebugRegister(3, YcpaEndAdviceCallback, 0, 100000);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaPrepareAdvice() {
    EV_npcLockUnlock(YCPA_YUA);
    EV_CheckWarmStartNpcRoute(YCPA_REN);
    EV_ForceLoadNpc(YCPA_REN);
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    EV_SetCharacterAlphaEnabled(YCPA_REN, false);
    mtwkUpdateWithPosition(scenFindMotionwork(YCPA_REN), nullptr, 3);
    mtwkUpdateWithPosition(scenFindMotionwork(YCPA_REN), nullptr, 0);
    mtwkSetRequestedRootMode(scenFindMotionwork(YCPA_REN), 3);
    mtwkSetFrameTime(scenFindMotionwork(YCPA_REN), 7, MotionRegion::LowerBody);
    EV_SetRefBoardParamsFor(YCPA_REN, 1);
    EV_SetCharaControllerFlags(YCPA_REN, UpdateHeight, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(YCPA_REN, 0, NpcCharacterControllerState::Disabled);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::PackDirectory)),
        reinterpret_cast<std::uintptr_t>("YCPAMAIN"));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("YCPA"), 0);
    EV_FreeAuthorPak(1, "0235");
    for (shen_name character : {YCPA_BASE, YCPA_RYOD, YCPA_YUAB, YCPA_RENB})
        CreateEventCharacter(CharacterCreationHighModel, nullptr, character);
    Vector3 center;
    EV_GetCharaPosition(YCPA_RYO, CHARACTER_TRANSLATION_ROOT, &center, EventTransformFlags::World);
    npcSetAreaName(SHEN_NAME(aera), &center, 5, 1);
    HLib::Task *const task = HLib::EnqueueTaskWithoutParameter(YcpaAdviceCallback, 4, 0x0b, static_cast<std::int32_t>(YCPA_TASK.name));
    HLib::SetupTimedTask(task, 3);
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY)
void YcpaAdviceCallback(void *unused) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.EV_GetShenmueFlag(794))
        QueueEventMessage("おい、近づきすぎだ！", 0, 60);
    else
        QueueEventMessage("ばか、近づきすぎだ！＆何度も言わせるな。", 0, 60);
#else
    Vector3 player, companion, intersection;
    Vector3i rotation;
    int delay = 0, index;
    FTBL.EV_ResetFreeTalkFlags();
    FTBL.GetCharaPosition(YCPA_RYO, 0xffffffff, &player, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(YCPA_RYO, &rotation, 0x40000000);
    FTBL.GetCharaPosition(YCPA_REN, 0xffffffff, &companion, 0x40000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(YCPA_RYO), 0, 3);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(YCPA_RYO), 0, 0);
    for (index = 0; index < 24; index++) {
        float directions[24] = {180, 165, 195, 150, 210, 135, 225, 120, 240, 105, 255, 90, 270, 75, 285, 60, 300, 45, 315, 30, 330, 15, 345, 0};
        float direction = directions[index];
        Vector3 corrected;
        Vector3 forward = {0, 0, 2};
        Vector3 offset = forward;
        rotation.x = 0;
        rotation.y = (int)((direction * 8192.0f) / 45.0f) & 0xffff;
        rotation.z = 0;
        FTBL.ApplyScenarioTranslationAndRotation(&player, &rotation, &offset);
        companion = offset;
        if (!FTBL.FindNearestRayIntersection(&intersection, &player, &companion) && !FTBL.FindNearestRayIntersection(&intersection, &companion, &player) &&
            !FTBL.RaycastInWorldGrid(&corrected, &companion, 0.5f))
            break;
    }
    EVT_AT_SetPos(YCPA_REN, 0xffffffff, companion.x, companion.y, companion.z, 0);
    EVT_AT_SetAngY(YCPA_REN, 0xffffffff, 0, 0);
    EVT_AT_SetAngY(YCPA_REN, 0xffffffff, (float)FTBL.InverseFixedAtan2(player.x - companion.x, player.z - companion.z) / 182.04445f, 0);
    YcpaSetCharacterMidpoint(YCPA_REN, YCPA_RYO);
    EVT_AT_SetAngY(SHEN_NAME4('D', 'U', 'M', '_'), YCPA_REN, 0, 0);
    EVT_AT_SetMot(YCPA_RYO, 0xf002, 0, 1, 0x40000000, 0);
    EVT_AT_SetMot(YCPA_REN, 0xf002, 0, 1, 0x40000000, 0);
    if (ycpaEvent == 30) {
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        EVT_AT_SetPos(YCPA_RENB, YCPA_REN, 0, 0, 0, 0);
        EVT_AT_SetAngY(YCPA_RENB, YCPA_REN, 0, 0);
        EVT_AT_SetPos(YCPA_BASE, YCPA_RYO, -4, 1.8f, -4, 0);
        EVT_AT_SetAngY(YCPA_BASE, YCPA_RYO, 0, 0);
        EVT_AT_SetPos(YCPA_YUAB, YCPA_RYO, 4, 1.8f, -4, 0);
        EVT_AT_SetAngY(YCPA_YUAB, YCPA_RYO, 0, 0);
        EVT_AT_SetPoint(YCPA_RYO, YCPA_BASE, -1, 1, 1, 1, 0, 0x20000000);
        EVT_AT_SetPoint(YCPA_RYO, YCPA_YUAB, -1, 1, 1, 45, 0, 0x20000000);
        EVT_AT_SetPoint(YCPA_RYO, YCPA_BASE, -1, 1, 1, 90, 0, 0x20000000);
        EVT_AT_SetPoint(YCPA_RYO, 0, 0, 3, 0, 120, 0, 0x10000000);
        EVT_AT_CharaDisp(YCPA_REN, 0, 1);
        EVT_AT_CharaDisp(YCPA_REN, 120, 0);
        EVT_AT_SetCam(9100, YCPA_RYO, YCPA_RYO, 0, 0, 1);
        EVT_AT_SetCam(9101, YCPA_REN, YCPA_REN, 0, 0, 120);
        EVT_AT_SetCam(9102, YCPA_RYO, YCPA_RYO, 0, 0, 240);
        switch (FTBL.shenGetRandomInt32(3)) {
        case 0:
            EVT_AT_SetVoice("0235A021", 60);
            EVT_AT_SetVoice("0235B034", 120);
            EVT_AT_SetVoice("0235A022", 240);
            delay = 320;
            break;
        case 1:
            EVT_AT_SetVoice("0235A030", 0);
            EVT_AT_SetVoice("0235A023", 60);
            EVT_AT_SetVoice("0235B035", 120);
            EVT_AT_SetVoice("0235A024", 240);
            delay = 320;
            break;
        case 2:
            EVT_AT_SetVoice("0235A025", 60);
            EVT_AT_SetVoice("0235B036", 120);
            EVT_AT_SetVoice("0235A026", 240);
            delay = 320;
            break;
        }
        EVT_AT_MenCtrl(60, 0, 0, 0, 0, 255, 0, 0, 0, delay - 60);
        FTBL.HLib_SetCurrentTaskTo(YcpaChangeAreaAfterAdvice);
    } else {
        if (FTBL.EV_GetShenmueFlag(0x319)) {
            EVT_AT_SetCam(9000, YCPA_REN, YCPA_REN, 0, 0, 1);
            FTBL.EV_stepSetFlags(0x319, 0);
            EVT_AT_SetVoice("0235B065", 0);
            delay = 100;
#endif
    FTBL.HLib_SetCurrentTaskTo(YcpaEndAdviceCallback);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.HLib_SetupTaskDelay(80);
#else
        } else {
            EVT_AT_SetCam(9000, YCPA_REN, YCPA_REN, 0, 0, 1);
            FTBL.EV_stepSetFlags(0x31a, 0);
            EVT_AT_SetVoice("0235B066", 0);
            delay = 100;
            FTBL.HLib_SetCurrentTaskTo(YcpaEndAdviceCallback);
#endif
}
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    }
    FTBL.HLib_SetupTaskDelay(delay);
}
#endif
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaAdviceCallback(void *) {
    EV_ResetFreeTalkFlags();
    Vector3 player, companion;
    Vector3i rotation;
    EV_GetCharaPosition(YCPA_RYO, CHARACTER_TRANSLATION_ROOT, &player, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(YCPA_RYO, &rotation, EventTransformFlags::World);
    EV_GetCharaPosition(YCPA_REN, CHARACTER_TRANSLATION_ROOT, &companion, EventTransformFlags::World);
    mtwkUpdateWithPosition(scenFindMotionwork(YCPA_RYO), nullptr, 3);
    mtwkUpdateWithPosition(scenFindMotionwork(YCPA_RYO), nullptr, 0);
    for (std::int32_t index = 0; index < 24; ++index) {
        Vector3 offset{.x = 0, .y = 0, .z = 2};
        rotation.x = 0;
        rotation.z = 0;
        rotation.y = static_cast<std::int32_t>((adviceDirections[index] * 8192.0f) / 45.0f);
        scenApplyTransRot(&player, &rotation, &offset);
        companion = offset;
        Vector3 intersection, corrected;
        if (!FindNearestRayIntersection(&intersection, &player, &companion) && !FindNearestRayIntersection(&intersection, &companion, &player) &&
            !RaycastInWorldGrid(corrected, companion, 0.5f))
            break;
    }
    EVT_AT_SetPos(YCPA_REN, YCPA_INVALID, companion, 0);
    EVT_AT_SetAngY(YCPA_REN, YCPA_INVALID, 0, 0);
    const std::int16_t angle = InverseFixedAtan2(player.x - companion.x, player.z - companion.z);
    EVT_AT_SetAngY(YCPA_REN, YCPA_INVALID, static_cast<float>(angle) / 182.0444488525390625f, 0);
    YcpaSetCharacterMidpoint(YCPA_REN, YCPA_RYO);
    EVT_AT_SetAngY(YCPA_RYOD, YCPA_REN, 0, 0);
    IdleAdviceActor(YCPA_RYO);
    IdleAdviceActor(YCPA_REN);
    if (ycpaEvent == 30) {
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        {
            EventSetPosition cue{.cleanup = 0, .character = YCPA_RENB, .parent = YCPA_REN, .position = {.x = 0.0f, .y = 0.0f, .z = 0.0f}, .delay = 0.0f};
            EVT_AT_SetPosRot(&cue);
        }
        {
            EventSetAngle cue{.cleanup = 0, .character = YCPA_RENB, .parent = YCPA_REN, .degrees = 0.0f, .delay = 0.0f};
            EVT_AT_SetAngY_Callback(&cue);
        }
        {
            EventSetPosition cue{.cleanup = 0, .character = YCPA_BASE, .parent = YCPA_RYO, .position = {.x = -4.0f, .y = 1.8f, .z = -4.0f}, .delay = 0.0f};
            EVT_AT_SetPosRot(&cue);
        }
        {
            EventSetAngle cue{.cleanup = 0, .character = YCPA_BASE, .parent = YCPA_RYO, .degrees = 0.0f, .delay = 0.0f};
            EVT_AT_SetAngY_Callback(&cue);
        }
        {
            EventSetPosition cue{.cleanup = 0, .character = YCPA_YUAB, .parent = YCPA_RYO, .position = {.x = 4.0f, .y = 1.8f, .z = -4.0f}, .delay = 0.0f};
            EVT_AT_SetPosRot(&cue);
        }
        {
            EventSetAngle cue{.cleanup = 0, .character = YCPA_YUAB, .parent = YCPA_RYO, .degrees = 0.0f, .delay = 0.0f};
            EVT_AT_SetAngY_Callback(&cue);
        }
        {
            EventSetPoint *const cue = static_cast<EventSetPoint *>(YcpaQueueRecord(EVT_AT_SetPoint_Callback, sizeof(EventSetPoint)));
            cue->character = YCPA_RYO;
            cue->target = YCPA_BASE;
            cue->targetBone = -1;
            cue->trackingMode = 1;
            cue->positionMode = 1;
            cue->duration = 0;
            cue->flags = YCPA_POINT_SINGLE_UPDATE;
            cue->frame = 0;
            cue->cleanup = 1;
            cue->delay = 1.0f;
        }
        {
            EventSetPoint *const cue = static_cast<EventSetPoint *>(YcpaQueueRecord(EVT_AT_SetPoint_Callback, sizeof(EventSetPoint)));
            cue->character = YCPA_RYO;
            cue->target = YCPA_YUAB;
            cue->targetBone = -1;
            cue->trackingMode = 1;
            cue->positionMode = 1;
            cue->duration = 0;
            cue->flags = YCPA_POINT_SINGLE_UPDATE;
            cue->frame = 0;
            cue->cleanup = 1;
            cue->delay = 45.0f;
        }
        {
            EventSetPoint *const cue = static_cast<EventSetPoint *>(YcpaQueueRecord(EVT_AT_SetPoint_Callback, sizeof(EventSetPoint)));
            cue->character = YCPA_RYO;
            cue->target = YCPA_BASE;
            cue->targetBone = -1;
            cue->trackingMode = 1;
            cue->positionMode = 1;
            cue->duration = 0;
            cue->flags = YCPA_POINT_SINGLE_UPDATE;
            cue->frame = 0;
            cue->cleanup = 1;
            cue->delay = 90.0f;
        }
        {
            EventSetPoint *const cue = static_cast<EventSetPoint *>(YcpaQueueRecord(EVT_AT_SetPoint_Callback, sizeof(EventSetPoint)));
            cue->character = YCPA_RYO;
            cue->target = shen_name{};
            cue->targetBone = 0;
            cue->trackingMode = 3;
            cue->positionMode = 0;
            cue->duration = 0;
            cue->flags = YCPA_POINT_STOP;
            cue->frame = 0;
            cue->cleanup = 1;
            cue->delay = 120.0f;
        }
        EV_DisableCharacterDisplay(YCPA_REN);
        {
            StepObjectDisplayWork *const cue = static_cast<StepObjectDisplayWork *>(YcpaQueueRecord(EVT_AT_ObjectDisp_Callback, sizeof(StepObjectDisplayWork)));
            cue->cleanup = 1;
            cue->character = YCPA_REN;
            cue->mode = 0;
            cue->delay = 120.0f;
        }
        {
            EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
            cue->cleanup = 1;
            cue->camera = 9100;
            cue->eye = YCPA_RYO;
            cue->target = YCPA_RYO;
            cue->context = 0;
            cue->reserved11[0] = std::byte{0};
            cue->reserved11[1] = std::byte{0};
            cue->reserved11[2] = std::byte{0};
            cue->angle = 0.0f;
            cue->delay = 1.0f;
        }
        {
            EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
            cue->cleanup = 1;
            cue->camera = 9101;
            cue->eye = YCPA_REN;
            cue->target = YCPA_REN;
            cue->context = 0;
            cue->reserved11[0] = std::byte{0};
            cue->reserved11[1] = std::byte{0};
            cue->reserved11[2] = std::byte{0};
            cue->angle = 0.0f;
            cue->delay = 120.0f;
        }
        {
            EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
            cue->cleanup = 1;
            cue->camera = 9102;
            cue->eye = YCPA_RYO;
            cue->target = YCPA_RYO;
            cue->context = 0;
            cue->reserved11[0] = std::byte{0};
            cue->reserved11[1] = std::byte{0};
            cue->reserved11[2] = std::byte{0};
            cue->angle = 0.0f;
            cue->delay = 240.0f;
        }
        const std::int32_t choice = shenGetRandomInt32(3);
        std::int32_t delay = 0;
        if (!choice) {
            EVT_AT_SetVoice("0235A021", 60); // @text EN: "Lost her?" | JA: "見失った…？"
            EVT_AT_SetVoice("0235B034", 120); // @text EN: "What?\nYou're so damn slow!" | JA: "なんだとぉ！\nトロくせえんだよ、てめぇ！"
            EVT_AT_SetVoice("0235A022", 240); // @text EN: "Sorry=@" | JA: "すまない…"
            delay = 320;
        } else if (choice == 1) {
            EVT_AT_SetVoice("0235A030", 0);
            EVT_AT_SetVoice("0235A023", 60); // @text EN: "Yuan's not here!" | JA: "…ユアンがいない！"
            EVT_AT_SetVoice("0235B035", 120); // @text EN: "What?\nDid you lose her?" | JA: "なんだとぉ？\nてめぇ見失ったのか？"
            EVT_AT_SetVoice("0235A024", 240); // @text EN: "Damn it." | JA: "くそっ…"
            delay = 320;
        } else if (choice == 2) {
            EVT_AT_SetVoice("0235A025", 60); // @text EN: "I can't find Yuan!" | JA: "…ユアンが見あたらない！"
            EVT_AT_SetVoice("0235B036", 120); // @text EN: "Fool!\nYou lost her." | JA: "…バカが！\n見失いやがったな…"
            EVT_AT_SetVoice("0235A026", 240); // @text EN: "Damn." | JA: "ちくしょう…"
            delay = 320;
        }
        YcpaFilm(60, 0, 0, 0, 0, 255, 0, 0, 0, delay - 60);
        HLib::SetCurrentTaskTo(YcpaChangeAreaAfterAdvice);
        HLib::SetupTaskDelay(delay);
        return;
    }
    if (EV_GetShenmueFlag(0x319)) {
        {
            EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
            cue->cleanup = 1;
            cue->camera = 9000;
            cue->eye = YCPA_REN;
            cue->target = YCPA_REN;
            cue->context = 0;
            cue->reserved11[0] = std::byte{0};
            cue->reserved11[1] = std::byte{0};
            cue->reserved11[2] = std::byte{0};
            cue->angle = 0.0f;
            cue->delay = 1.0f;
        }
        EV_stepSetFlags(0, 0x319);
        EVT_AT_SetVoice("0235B065", 0); // @text EN: "Hey! You're getting too close!\nStay back!" | JA: "おい！　近づきすぎだ！\n離れろっ！"
    } else {
        {
            EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
            cue->cleanup = 1;
            cue->camera = 9000;
            cue->eye = YCPA_REN;
            cue->target = YCPA_REN;
            cue->context = 0;
            cue->reserved11[0] = std::byte{0};
            cue->reserved11[1] = std::byte{0};
            cue->reserved11[2] = std::byte{0};
            cue->angle = 0.0f;
            cue->delay = 1.0f;
        }
        EV_stepSetFlags(0, 0x31a);
        EVT_AT_SetVoice("0235B066", 0); // @text EN: "You're getting too close!\nAre you that stupid?" | JA: "近づきすぎだよ！\nわかんねーのか！？"
    }
    HLib::SetCurrentTaskTo(YcpaEndAdviceCallback);
    HLib::SetupTaskDelay(100);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2::areas
#endif
