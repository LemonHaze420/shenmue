#include "s2/areas/area_rati.hpp"
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/author.hpp"
#include "s2/battle_qte.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/load_title.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"

#include <bit>

namespace shenmue::s2 {

HLib::Task *ratiTask{};
std::int32_t ratiMode{};
std::int32_t ratiQteFrames{};
DateTime ratiStartDate{};
std::int32_t ratiTitle{};
std::int32_t ratiQteStarted{};
const shen_name *ratiSequence{};

// @verified - p
void RatiInit() {
    ratiTask = nullptr;
    ratiMode = 0;
    ratiQteFrames = 0;
    ratiStartDate = {};
    ratiTitle = 0;
    ratiQteStarted = 0;
    ratiSequence = nullptr;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_AREA_RATI_ENTRY)
#if defined(SHENMUE_EVENT_OVERLAY)
// @verified - d
void RatiMain(int mode) {
    RatiSetup(mode);
    ratiTask = FTBL.HLib_EnqueueTaskWithoutParameter(RatiPlayImprisonmentCallback, 6, 11, RATI_TASK);
    FTBL.HLib_EnqueueTaskWithoutParameter(RatiTitleCallback, 6, 11, RATI_TITLE_TASK);
    Queue_EVT_UTL_LoadNPCChara_3(RATI_CHARACTERS, ratiTask);
}
#else
// @verified - p
void RatiMain(std::uintptr_t argument) {
    ratiMode = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(argument));
    ratiQteFrames = 16;
    ratiTitle = 0;
    ratiQteStarted = 0;
    ratiSequence = RATI_SEQUENCES + 5LL * ratiMode;
    SetPlayerControlEnabled(0);
    (void)mtwkRequestMotion(scenFindMotionwork(RATI_RYO), 0xf003, MotionRegion::LowerBody);
    shenGetCurrentDateTime(ratiStartDate);
    ratiTask = HLib::EnqueueTaskWithoutParameter(RatiPlayImprisonmentCallback, 6, 0x0b, static_cast<std::int32_t>(RATI_TASK.name));
    (void)HLib::EnqueueTaskWithoutParameter(RatiTitleCallback, 6, 0x0b, static_cast<std::int32_t>(RATI_TITLE_TASK.name));
    (void)Queue_EVT_UTL_LoadNPCChara_3(RATI_CHARACTERS, ratiTask);
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (!defined(SHENMUE_AREA_RATI_ENTRY) && !defined(SHENMUE_AREA_RATI_DATA))
#if defined(SHENMUE_EVENT_OVERLAY)
void RatiSetup(int mode) {
    ratiMode = mode;
    ratiQteStarted = 0;
    ratiQteFrames = 16;
    ratiTitle = 0;
    ratiSequence = RATI_SEQUENCES + 5 * mode;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RATI_RYO), 0xf003, 0);
    FTBL.GetCurrentDateTime((DateTime *)&ratiStartDate);
}
#endif

// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RatiPlayImprisonmentCallback(void *taskData)
#else
void RatiPlayImprisonmentCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    ratiQteStarted = 0;
    PrepareRatiCharacters();
    FTBL.EV_FreeAuthorPak(1, "0210");
    FTBL.EV_LoadCutsceneFromCurrentScene("0210A000");
    RatiNullsub0(3, RatiDormantSkip, 0, 0x7fffffff);
    RatiUnused0(3, 4);
    FTBL.HLib_SetCurrentTaskTo(RatiPlayAuthorCallback);
    if (*ratiSequence == RATI_AUT2)
        RatiSetDate(1);
    else
        RatiSetDate(0);
    FTBL.HLib_SetupTaskDelay(90);
#else
    ratiQteStarted = 0;
    PrepareRatiCharacters();
    (void)EV_FreeAuthorPak(1, "0210");
    (void)EV_LoadCutsceneFromCurrentScene("0210A000");
    HLib::SetCurrentTaskTo(RatiPlayAuthorCallback);
    if (ratiSequence->name == RATI_AUT2.name) {
        DateTime date = ratiStartDate;
        date.day = std::bit_cast<std::int8_t>(static_cast<std::uint8_t>(date.day + 1));
        date.hour = 12;
        date.minute = 0;
        SetCurrentDateTimeTo(date);
        ratiTitle = static_cast<std::int32_t>(RATI_TITLE_ONE_DAY.name);
    } else {
        ratiTitle = static_cast<std::int32_t>(RATI_TITLE_OPENING.name);
    }
    HLib::SetupTaskDelay(90);
    HLib::SetupTaskDelay(90);
#endif
}

// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RatiPlayAuthorCallback(void *taskData)
#else
void RatiPlayAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    ratiTitle = -1;
    FTBL.EV_authSceneCtrl((int)((*ratiSequence)));
    if (ratiMode == 0 && *ratiSequence == RATI_AUT4) {
        FTBL.EV_authSceneCtrl(-11);
        FTBL.HLib_SetCurrentTaskTo(RatiWaitQteCallback);
    } else
        FTBL.HLib_SetCurrentTaskTo(RatiWaitAuthorCallback);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#else
    ratiTitle = -1;
    (void)EV_authSceneCtrl(static_cast<AuthSceneCtrl>(ratiSequence->name));
    if (ratiMode != 0) {
        EV_SetAuthorActiveTo(1);
        HLib::SetCurrentTaskTo(RatiWaitAuthorCallback);
    } else if (ratiSequence->name == RATI_AUT4.name) {
        (void)EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
        HLib::SetCurrentTaskTo(RatiWaitQteCallback);
    } else {
        HLib::SetCurrentTaskTo(RatiWaitAuthorCallback);
    }
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
}

// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RatiWaitAuthorCallback(void *taskData)
#else
void RatiWaitAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (!FTBL.EV_authSceneCtrl(-1)) {
        if (*ratiSequence != RATI_AUT4)
            FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
        ++ratiSequence;
        if (*ratiSequence == RATI_INVALID)
            EndRatiEvent();
        else if (*ratiSequence != RATI_AUT5) {
            FTBL.HLib_SetCurrentTaskTo(RatiPlayAuthorCallback);
            if (*ratiSequence == RATI_AUT2)
                RatiSetDate(1);
            else
                RatiSetDate(2);
        } else
            FTBL.EV_authSceneCtrl(*ratiSequence);
    }
#else
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        return;
    if (ratiSequence->name != RATI_AUT4.name)
        SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
    ++ratiSequence;
    if (ratiSequence->name == RATI_INVALID.name) {
        (void)EndRatiEvent();
    } else if (ratiSequence->name == RATI_AUT5.name) {
        if (ratiMode != 0)
            EV_SetAuthorActiveTo(1);
        (void)EV_authSceneCtrl(static_cast<AuthSceneCtrl>(ratiSequence->name));
    } else {
        HLib::SetCurrentTaskTo(RatiPlayAuthorCallback);
        DateTime date = ratiStartDate;
        date.hour = 12;
        date.minute = 0;
        if (ratiSequence->name == RATI_AUT2.name) {
            date.day = std::bit_cast<std::int8_t>(static_cast<std::uint8_t>(date.day + 1));
            SetCurrentDateTimeTo(date);
            ratiTitle = static_cast<std::int32_t>(RATI_TITLE_ONE_DAY.name);
        } else {
            for (std::int32_t day = 0; day < 2; ++day) {
                date.day = std::bit_cast<std::int8_t>(static_cast<std::uint8_t>(date.day + 1));
                SetCurrentDateTimeTo(date);
            }
            ratiTitle = static_cast<std::int32_t>(RATI_TITLE_TWO_DAYS.name);
        }
        HLib::SetupTaskDelay(90);
    }
#endif
}

// @verified - p
void RatiWaitQteCallback(void *taskData) {
    RatiQteResult result;
    if (FTBL.EV_authSceneCtrl(-1))
        return;
    if (!ratiQteStarted) {
        FTBL.qteBattleUtil(8, 1, 6, ratiQteFrames, 0);
        FTBL.qteBattleUtil(9, 1024, 256, 0, 0);
        FTBL.qteBattleUtil(3, 0, 0, 0, 0);
        if (ratiQteFrames < 24)
            ratiQteFrames += 4;
        ratiQteStarted = 1;
        return;
    }
    result = FTBL.qteBattleUtil(4, 0, 0, 0, 0);
    if (result == 1) {
        FTBL.EV_authSceneCtrl(RATI_AUT5);
        FTBL.HLib_SetCurrentTaskTo(RatiWaitAuthorCallback);
    } else if (result == -1) {
        FTBL.EV_authSceneCtrl(RATI_AUT6);
        FTBL.HLib_SetCurrentTaskTo(RatiWaitFailureAuthorCallback);
    }
    FTBL.EV_authSceneCtrl(-10);
#if !defined(SHENMUE_EVENT_OVERLAY)
    if (ratiMode != 0)
        EV_SetAuthorActiveTo(1);
#endif
}

// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RatiWaitFailureAuthorCallback(void *taskData)
#else
void RatiWaitFailureAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_authSceneCtrl(-1))
        return;
    ratiQteStarted = 0;
    ratiSequence = RATI_SEQUENCES + 1;
    FTBL.HLib_SetCurrentTaskTo(RatiPlayAuthorCallback);
    RatiSetDate(2);
#else
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        return;
    ratiQteStarted = 0;
    ratiSequence = RATI_SEQUENCES + 1;
    HLib::SetCurrentTaskTo(RatiPlayAuthorCallback);
    DateTime date = ratiStartDate;
    date.hour = 12;
    date.minute = 0;
    for (std::int32_t day = 0; day < 2; ++day) {
        date.day = std::bit_cast<std::int8_t>(static_cast<std::uint8_t>(date.day + 1));
        SetCurrentDateTimeTo(date);
    }
    ratiTitle = static_cast<std::int32_t>(RATI_TITLE_TWO_DAYS.name);
    HLib::SetupTaskDelay(90);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void RatiSetDate(int days) {
    if (days > 0) {
        RatiDateTime date;
        int i;
        memcpy(&date, &ratiStartDate, 10);
        date.hour = 12;
        date.minute = 0;
        for (i = 0; i < days; ++i) {
            ++date.day;
            FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&date);
        }
    }
    ratiTitle = ratiTitles[days];
    FTBL.HLib_SetupTaskDelay(90);
}
#endif

// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void EndRatiEvent(void)
#else
HLib::Task *EndRatiEvent()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    ReleaseRatiCharacters();
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "RATI", 0, 0);
    FTBL.EV_FreeAuthorPak(0, "0210");
    FTBL.EV_stepSetFlags(0x138, 0);
    RatiNullsub1(3);
    FTBL.EV_HLKillOtherHierarchyTask(ratiTask);
    ratiTask = 0;
#else
    for (const shen_name *character = RATI_CHARACTERS + 1; character->name != RATI_INVALID.name; ++character) {
        if (!DoesScenarioCharacterExist(*character))
            continue;
        (void)EV_npcLockUnlock(*character);
        (void)EV_npcFree(*character);
    }
    (void)EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("RATI"), 0);
    (void)EV_FreeAuthorPak(0, "0210");
    EV_stepSetFlags(0, 0x138);
    EV_CleanupMapControlTask();
    HLib::Task *const result = HLib::HLKillOtherHierarchyTask(ratiTask);
    ratiTask = nullptr;
    return result;
#endif
}

// @verified - p
void PrepareRatiCharacters(void) {
#if defined(SHENMUE_EVENT_OVERLAY)
    float reflector[4] = {1.0f, 0.3f, 0.3f, 0.3f};
#endif
    FTBL.EV_EnableCharacterDisplay(RATI_RYO);
#if defined(SHENMUE_EVENT_OVERLAY)
    {
        register shen_name player __asm__("r9") = RATI_RYO;
        FTBL.EV_SetCharaControllerFlags(player, 2, 0);
        FTBL.EV_SetCharaControllerFlags(player, 3, 0);
    }
    SHENMUE_EVENT_BOUNDARY();
#else
    FTBL.EV_SetCharaControllerFlags(RATI_RYO, ApplyGravity, 0);
    FTBL.EV_SetCharaControllerFlags(RATI_RYO, UpdateHeight | ApplyGravity, 0);
#endif
    FTBL.EV_SetCharacterAlphaEnabled(RATI_RYO, 0);
    FTBL.SetRefBoardParamsForCharaById(RATI_RYO, 1);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetScenarioReflectorBoardValues(RATI_RYO, reflector);
    FTBL.SetScenarioReflectorBoardValues(RATI_REN, reflector);
    FTBL.SetScenarioReflectorBoardValues(RATI_CHR, reflector);
#else
    (void)FTBL.SetScenarioReflectorBoardValues(RATI_RYO, &RATI_REFLECTOR);
    (void)FTBL.SetScenarioReflectorBoardValues(RATI_REN, &RATI_REFLECTOR);
    (void)FTBL.SetScenarioReflectorBoardValues(RATI_CHR, &RATI_REFLECTOR);
#endif
    (void)FTBL.SetScenarioCharacterFlag40(RATI_RYO, 0);
    (void)FTBL.SetScenarioCharacterFlag40(RATI_REN, 0);
    (void)FTBL.EV_cuffsAttach(RATI_RYO, 1, RATI_REN, 0, 0.3f);
}

#if defined(SHENMUE_EVENT_OVERLAY)
void ReleaseRatiCharacters(void) {
    EVT_UTL_FreeNPCChara(RATI_RELEASE_CHARACTERS);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void RatiDormantSkip(void) {
    FTBL.EV_authSceneCtrl(-4);
    ratiTitle = -1;
    EndRatiEvent();
}
#endif

// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RatiTitleCallback(void *data)
#else
void RatiTitleCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (ratiTitle == -1) {
        FTBL.ST_LoadTitleFade();
        ratiTitle = 0;
    }
    if (ratiTitle) {
        FTBL.Queue_ST_LoadTitleFadeIn(ratiTitle);
        ratiTitle = 0;
    }
    if (!ratiTask)
        FTBL.HLib_DestroyCurrentTask();
#else
    if (ratiTitle == -1)
        ST_LoadTitleFade();
    else if (ratiTitle != 0)
        Queue_ST_LoadTitleFadeIn(shen_name{static_cast<std::uint32_t>(ratiTitle)});
    if (ratiTitle != 0)
        ratiTitle = 0;
    if (!ratiTask)
        (void)HLib::DestroyCurrentTask();
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_AREA_RATI_DATA)
void RatiNullsub0(int mode, void (*callback)(void), int flags, int limit) {
}
void RatiNullsub1(int mode) {
}
void RatiNullsub2(void) {
}
int RatiUnused0(int first, int second) {
    return 0;
}
int RatiUnused1(void) {
    return 0;
}
int RatiUnused2(void) {
    return 0;
}
int RatiUnused3(void) {
    return 0;
}
int RatiUnused4(void) {
    return 0;
}
const shen_name RATI_CHARACTERS[] = {RATI_REN, RATI_CHR, RATI_INVALID};
const shen_name RATI_RELEASE_CHARACTERS[] = {RATI_CHR, RATI_INVALID};
const shen_name RATI_SEQUENCES[] = {RATI_AUT0, RATI_AUT4, RATI_INVALID, RATI_INVALID, RATI_INVALID, RATI_AUT1, RATI_AUT2, RATI_AUT4, RATI_AUT5, RATI_INVALID,
    RATI_AUT2, RATI_AUT4, RATI_AUT5, RATI_INVALID, RATI_INVALID, RATI_AUT3, RATI_AUT2, RATI_AUT7, RATI_INVALID, RATI_INVALID, RATI_AUT2, RATI_AUT7,
    RATI_INVALID, RATI_INVALID, RATI_INVALID};
const shen_name ratiTitles[] = {RATI_TITLE_OPENING, RATI_TITLE_ONE_DAY, RATI_TITLE_TWO_DAYS};
HLibTask *ratiTask __attribute__((section(".bss")));
int ratiMode __attribute__((section(".bss"))), ratiQteStarted __attribute__((section(".bss"))), ratiQteFrames __attribute__((section(".bss")));
RatiDateTime ratiStartDate __attribute__((section(".bss")));
int ratiTitle __attribute__((section(".bss")));
const shen_name *ratiSequence __attribute__((section(".bss")));
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
const ScriptAreaDefinition ratiScriptDefinition{.areaId = AREA_RATI, .field04 = 0, .init = RatiInit, .main = RatiMain};

} // namespace shenmue::s2
#endif
