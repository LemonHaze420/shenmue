#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define CHY SHEN_NAME4('C', 'H', 'Y', '_')
#define DUMY SHEN_NAME4('D', 'U', 'M', 'Y')
#define WNT0 SHEN_NAME4('W', 'N', 'T', '0')
#define WN00 SHEN_NAME4('W', 'N', '0', '0')
typedef struct E0027TaskParameter {
    HLibTask *self;
    void *motion;
    short selection, state, fadeFrame, reserved0e;
    int *requestCommand;
} E0027TaskParameter;
typedef struct E0027LoopParameter {
    E0027TaskParameter *parent;
    short frame, reserved06;
    unsigned int smoke;
} E0027LoopParameter;
shen_name characters[] = {CHY, -1};
shen_name scenes[] = {SHEN_NAME4('A', 'T', '0', '1'), SHEN_NAME4('A', 'T', '0', '2'), SHEN_NAME4('A', 'T', '0', '3'),
                      SHEN_NAME4('A', 'T', '0', '4'), SHEN_NAME4('A', 'T', '0', '5'), SHEN_NAME4('A', 'T', '0', '6')};
void MainCallback(void *data);
void QueueLoop(E0027TaskParameter *parent);
void Loop0(void *data);
void Loop1(void *data);
void Loop2(void *data);
void Loop3(void *data);
void Loop4(void *data);
void Loop4Resume(void *data);
void Loop5(void *data);
void InitializeSmoke(E0027LoopParameter *child);
void AttachInitialDummy(void);
void ConfigureEnvironment(void);
void Cleanup(E0027TaskParameter *parent);
void SetupCharacters(void);
void RestoreCharacters(void);
void PrepareActor(shen_name name);
void RestoreActor(shen_name name);
void PrepareProp(shen_name name);
void RestoreProp(shen_name name);
#else
#include "s2/areas/area_0027.hpp"
#include "s2/author.hpp"
#include "s2/author_viewer_event.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_runtime.hpp"
#include "s2/extra_telop.hpp"
#include "s2/input.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_package.hpp"
#include "s2/particle_effects.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include <array>
#include <bit>
#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
void Main(std::uintptr_t argument);
void MainCallback(void *data);
void QueueLoop(E0027TaskParameter *parent);
void Loop0(void *data);
void Loop1(void *data);
void Loop2(void *data);
void Loop4(void *data);
void Loop4Resume(void *);
void Loop5(void *data);
void InitializeSmoke(E0027LoopParameter *child);
void AttachInitialDummy();
void ConfigureEnvironment();
void Cleanup(E0027TaskParameter *parent);
void SetupCharacters();
void RestoreCharacters();

constexpr shen_name chy{SHEN_NAME(CHY_)}, dummy{SHEN_NAME(DUMY)};
constexpr shen_name characters[]{chy, AREA_AUTHOR_INVALID};
constexpr shen_name props[]{SHEN_NAME(KAWA), SHEN_NAME(AHQB) | 0x1002050aU, SHEN_NAME(a203) | 0x20100U};
constexpr AuthSceneCtrl scenes[]{static_cast<AuthSceneCtrl>(SHEN_NAME(AT01)), static_cast<AuthSceneCtrl>(SHEN_NAME(AT02)),
                                 static_cast<AuthSceneCtrl>(SHEN_NAME(AT03)), static_cast<AuthSceneCtrl>(SHEN_NAME(AT04)),
                                 static_cast<AuthSceneCtrl>(SHEN_NAME(AT05)), static_cast<AuthSceneCtrl>(SHEN_NAME(AT06))};
constexpr const char *debugNames[]{"0027A000.c\n", "0027A001.c\n", "0027A005.c\n", "0027A006.c\n", "0027A020.c\n", "0027A030.c\n"};
bool IsGameplayMap() {
    return g_currentMap.name == SHEN_NAME(WNT0) || g_currentMap.name == SHEN_NAME(WN00);
}
void MainCallback(void *);
void Loop0(void *);
void Loop1(void *);
void Loop2(void *);
void Loop4(void *);
void Loop4Resume(void *);
void Loop5(void *);
// @verified - p
void InitNullsub() {}
void SetCharacters(bool restore) {
    for (shen_name name : {AREA_AUTHOR_RYO, chy}) {
        mtwkSetExtraFlag(scenFindMotionwork(name), 6, restore ? 0 : 2);
        EV_SetCharacterAlphaEnabled(name, restore);
    }
    for (shen_name name : props)
        EV_SetCharacterAlphaEnabled(name, restore);
    if (!restore) {
        SetScenarioCharacterRadius(AREA_AUTHOR_RYO, 10);
        SetScenarioCharacterRadius(chy, 10);
    }
}

void Plural(shen_name name, bool enabled) {
    SetPluralControlFor(ctrlGetScenarioChara(name), enabled ? 1 : 0);
}
void AttachDummyAt(const Vector3 &position) {
    ResetScenarioCharacterAttachment(dummy);
    const Vector3i rotation{};
    AttachScenarioCharacter(dummy, chy, 14, &position, &rotation);
}
void UpdateSmokePosition(E0027LoopParameter *child) {
    Vector3 position;
    EV_GetCharaPosition(dummy, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    const Vector3 volume{};
    SetParticleEffectPosition(0, child->smoke, &position, &volume);
}
void CompleteLoop(E0027LoopParameter *child) {
    child->parent->state = IsGameplayMap() ? 3 : 0;
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.HLib_DestroyCurrentTask();
}

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) Main(short *argument)
#else
void Main(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(MainCallback, 4, 11, sizeof(E0027TaskParameter), TASK_EVNT);
    E0027TaskParameter *parent = (E0027TaskParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *task = HLib::EnqueueTaskWithParameter(MainCallback, 4, 0x0b, 0x20, AREA_AUTHOR_TASK);
    auto *parent = static_cast<E0027TaskParameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap == WNT0 || g_currentMap == WN00) {
        parent->selection = *argument;
        parent->requestCommand = (int *)argument;
#else
    if (IsGameplayMap()) {
        parent->selection = *reinterpret_cast<const std::int16_t *>(argument);
#endif
        parent->state = 1;
#if !defined(SHENMUE_EVENT_OVERLAY)
        parent->requestCommand = reinterpret_cast<std::int32_t *>(argument);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        parent->motion = FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "0027A.MOT");
#else
        parent->motion = static_cast<std::uint32_t>(ReadMotiFromDirectory(g_actNumber, g_currentMap, "0027A.MOT"));
#endif
        parent->selection = 0;
        parent->state = 0;
        Queue_EVT_UTL_LoadNPCChara_3(characters, parent->self);
    }
    ConfigureEnvironment();
    if (parent->selection > 5)
        Cleanup(parent);
}
// @verified - p
void MainCallback(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0027TaskParameter *parent = (E0027TaskParameter *)data;
    switch (parent->state) {
    case 0: {
        unsigned int input = FTBL.EVT_GetControllerInput(0, 1);
#else
    auto *parent = static_cast<E0027TaskParameter *>(data);
    if (parent->state == 1)
        QueueLoop(parent);
    else if (parent->state == 3)
        Cleanup(parent);
    else if (!parent->state) {
        const std::int16_t input = static_cast<std::int16_t>(EVT_GetControllerInput(0, INPUT_PRESSED));
#endif
        if (input == 1024)
            parent->state = 1;
        else if (input == 64) {
            if (--parent->selection < 0)
                parent->selection = 5;
#if defined(SHENMUE_EVENT_OVERLAY)
        } else if (input == 128) {
            if (++parent->selection > 5)
                parent->selection = 0;
#else
        } else if (input == 128 && ++parent->selection > 5)
            parent->selection = 0;
        if (parent->selection >= 0 && parent->selection <= 5) {
            EV_set_debug_text_pos(2, 4);
            EV_debug_log_to_screen(debugNames[parent->selection]);
#endif
        }
#if defined(SHENMUE_EVENT_OVERLAY)
        switch (parent->selection) {
        case 0:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0027A000.c\n");
            break;
        case 1:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0027A001.c\n");
            break;
        case 2:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0027A005.c\n");
            break;
        case 3:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0027A006.c\n");
            break;
        case 4:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0027A020.c\n");
            break;
        case 5:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0027A030.c\n");
            break;
        }
        FTBL.SetDebugScreenTextPosition(2, 5);
        FTBL.DebugLogToScreen("seqdata%d.avb\n", parent->selection);
        break;
#else
        EV_set_debug_text_pos(2, 5);
        EV_debug_log_to_screen("seqdata%d.avb\n", parent->selection);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    case 1:
        QueueLoop(parent);
        break;
    case 3:
        Cleanup(parent);
        break;
    }
#endif
}
// @verified - p
void QueueLoop(E0027TaskParameter *parent)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTaskCallback callbacks[] = {Loop0, Loop1, Loop2, Loop3, Loop4, Loop5};
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(callbacks[parent->selection], 4, 11, sizeof(E0027LoopParameter), TASK_EVNT);
    E0027LoopParameter *child = (E0027LoopParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    constexpr HLib::TaskCallback callbacks[]{Loop0, Loop1, Loop2, Loop2, Loop4, Loop5};
    HLib::Task *task = HLib::EnqueueTaskWithParameter(callbacks[parent->selection], 4, 0x0b, 0x10, AREA_AUTHOR_TASK);
    auto *child = static_cast<E0027LoopParameter *>(HLib::GetTaskParameter(task));
#endif
    child->parent = parent;
    child->frame = 0;
    SetupCharacters();
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap == WNT0 || g_currentMap == WN00) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        switch (parent->selection) {
        case 0:
        case 1:
        case 2:
        case 3:
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            break;
        }
#else
        switch (parent->selection) {
        case 0:
        case 1:
            InitializeSmoke(child);
        case 2:
        case 3:
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        default:
#endif
        FTBL.EV_authSceneCtrl(scenes[parent->selection]);
        parent->fadeFrame = FTBL.EV_authSceneCtrl(-5) - 30;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    }
#endif
}
else {
    switch (parent->selection) {
    case 4:
    case 5:
        FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 0, 0, 0, 0);
        break;
    default:
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        break;
#else
    if (IsGameplayMap()) {
        if (parent->selection >= 0 && parent->selection <= 3) {
            if (parent->selection <= 1)
                InitializeSmoke(child);
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        }
        EV_authSceneCtrl(scenes[parent->selection]);
        parent->fadeFrame = static_cast<std::int16_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFramesRemaining) - 30);
    } else {
        FTBL.SetScreenFilmFade(static_cast<std::uint32_t>(parent->selection - 4) <= 1 ? 0 : 30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_LoadAudio("0027A000", 0);
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(parent->selection));
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_LoadAudio("0027A000", 0);
    FTBL.EV_authSceneCtrl(parent->selection);
}
parent->state = 2;
#else
    parent->state = 2;
#endif
}
// @verified - p
void Loop0(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0027LoopParameter *child = (E0027LoopParameter *)data;
    Vector3 position;
    Vector3 volume = {0.0f, 0.0f, 0.0f};
    Vector3i rotation = {0, 0, 0};
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RYO), 1);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(CHY), 1);
#endif
    child->frame = FTBL.EV_authSceneCtrl(-6);
#else
    auto *child = static_cast<E0027LoopParameter *>(data);
    Plural(AREA_AUTHOR_RYO, true);
    Plural(chy, true);
    child->frame = static_cast<std::int16_t>(FTBL.EV_authSceneCtrl(-6));
    if (!child->frame)
        AttachInitialDummy();
    else if (child->frame == 240)
        SetParticleEffectBirthRate(0, child->smoke, 0.07725490629673004f);
#endif
    switch (child->frame) {
#if defined(SHENMUE_EVENT_OVERLAY)
    case 0:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        InitializeSmoke(child);
#endif
        AttachInitialDummy();
#else
    case 490:
        AttachDummyAt({-0.067000002f, 0.23999999f, 0.33500001f});
#endif
        break;
#if defined(SHENMUE_EVENT_OVERLAY)
    case 240:
        FTBL.SetParticleEffectBirthRate(0, child->smoke, .07725490629673004f);
#else
    case 660:
        AttachDummyAt({-0.168f, 0.146f, -0.059999999f});
        break;
    case 990:
        AttachDummyAt({0.13600001f, -0.0020000001f, 0.050000001f});
        break;
    default:
        if (child->frame == child->parent->fadeFrame)
            ProcessAicaCommand(0xaa0, 30);
#endif
        break;
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    if (child->frame == 490) {
        FTBL.ResetScenarioCharacterAttachment(DUMY);
        position.x = -.06700000166893005f;
        position.y = .23999999463558197f;
        position.z = .33500000834465027f;
        FTBL.AttachScenarioCharacter(DUMY, CHY, 14, &position, &rotation);
    } else if (child->frame == 660) {
        FTBL.ResetScenarioCharacterAttachment(DUMY);
        position.x = -.1679999977350235f;
        position.y = .1459999978542328f;
        position.z = -.05999999865889549f;
        FTBL.AttachScenarioCharacter(DUMY, CHY, 14, &position, &rotation);
    } else if (child->frame == 990) {
        FTBL.ResetScenarioCharacterAttachment(DUMY);
        position.x = .13600000739097595f;
        position.y = -.0020000000949949026f;
        position.z = .05000000074505806f;
        FTBL.AttachScenarioCharacter(DUMY, CHY, 14, &position, &rotation);
    } else if (child->frame == child->parent->fadeFrame)
        FTBL.ProcessAicaCommand(0xaa0, 30);
    FTBL.GetCharaPosition(DUMY, -1, &position, 0x40000000);
    FTBL.SetParticleEffectPosition(0, child->smoke, &position, &volume);
#else
    UpdateSmokePosition(child);
#endif
    if (!FTBL.EV_authSceneCtrl(-1)) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.ResetScenarioCharacterAttachment(DUMY);
        FTBL.FreeParticleEffect(0, child->smoke);
#else
        ResetScenarioCharacterAttachment(dummy);
        FreeParticleEffect(0, child->smoke);
#endif
        RestoreCharacters();
#if defined(SHENMUE_EVENT_OVERLAY)
        if (g_currentMap == WNT0 || g_currentMap == WN00)
            child->parent->state = 3;
        else
            child->parent->state = 0;
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentTask();
#else
        CompleteLoop(child);
#endif
    }
}
// @verified - p
void Loop1(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0027LoopParameter *child = (E0027LoopParameter *)data;
    Vector3 position;
    Vector3 volume = {0.0f, 0.0f, 0.0f};
    Vector3i rotation = {0, 0, 0};
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(CHY), 1);
#endif
    child->frame = FTBL.EV_authSceneCtrl(-6);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if ((unsigned short)(child->frame - 200) < 96)
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RYO), 0);
    else
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RYO), 1);
#endif
    if (child->frame == 0) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        InitializeSmoke(child);
#endif
        FTBL.SetParticleEffectBirthRate(0, child->smoke, .0815686285495758f);
#else
    auto *child = static_cast<E0027LoopParameter *>(data);
    Plural(chy, true);
    child->frame = static_cast<std::int16_t>(FTBL.EV_authSceneCtrl(-6));
    Plural(AREA_AUTHOR_RYO, static_cast<std::uint32_t>(child->frame - 200) > 95);
    if (!child->frame) {
        SetParticleEffectBirthRate(0, child->smoke, 0.0815686285495758f);
#endif
        AttachInitialDummy();
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    if (child->frame == 210) {
        FTBL.ResetScenarioCharacterAttachment(DUMY);
        position.x = -.0010000000474974513f;
        position.y = .19900000095367432f;
        position.z = .33500000834465027f;
        FTBL.AttachScenarioCharacter(DUMY, CHY, 14, &position, &rotation);
    } else if (child->frame == 590) {
        FTBL.ResetScenarioCharacterAttachment(DUMY);
        position.x = .13600000739097595f;
        position.y = -.0020000000949949026f;
        position.z = .05000000074505806f;
        FTBL.AttachScenarioCharacter(DUMY, CHY, 14, &position, &rotation);
    } else if (child->frame == child->parent->fadeFrame)
        FTBL.ProcessAicaCommand(0xaa0, 30);
    FTBL.GetCharaPosition(DUMY, -1, &position, 0x40000000);
    FTBL.SetParticleEffectPosition(0, child->smoke, &position, &volume);
#else
    if (child->frame == 210)
        AttachDummyAt({-0.001f, 0.199f, 0.33500001f});
    else if (child->frame == 590)
        AttachDummyAt({0.13600001f, -0.0020000001f, 0.050000001f});
    else if (child->frame == child->parent->fadeFrame)
        ProcessAicaCommand(0xaa0, 30);
    UpdateSmokePosition(child);
#endif
    if (!FTBL.EV_authSceneCtrl(-1)) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.ResetScenarioCharacterAttachment(DUMY);
#else
        ResetScenarioCharacterAttachment(dummy);
#endif
        RestoreCharacters();
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.FreeParticleEffect(0, child->smoke);
        if (g_currentMap == WNT0 || g_currentMap == WN00)
            child->parent->state = 3;
        else
            child->parent->state = 0;
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentTask();
#else
        FreeParticleEffect(0, child->smoke);
        CompleteLoop(child);
#endif
    }
}
// @verified - p
void Loop2(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0027LoopParameter *child = (E0027LoopParameter *)data;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    child->frame = FTBL.EV_authSceneCtrl(-6);
    if (child->frame < 784) {
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RYO), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(CHY), 1);
        FTBL.SetLightEntryIndex(6, 0);
    } else {
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RYO), 0);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(CHY), 0);
        FTBL.SetLightEntryIndex(6, 1);
    }
#endif
    if (!FTBL.EV_authSceneCtrl(-1)) {
        if (g_currentMap == WNT0 || g_currentMap == WN00) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RYO), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(CHY), 0);
#endif
            child->parent->state = 3;
            FTBL.HLib_DestroyCurrentTask();
        } else {
            RestoreCharacters();
            child->parent->state = 0;
            FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_DestroyCurrentTask();
        }
#else
    auto *child = static_cast<E0027LoopParameter *>(data);
    child->frame = static_cast<std::int16_t>(FTBL.EV_authSceneCtrl(-6));
    const bool early = child->frame < 784;
    Plural(AREA_AUTHOR_RYO, early);
    Plural(chy, early);
    EV_SetIndexForLightEntry(6, early ? 0 : 1);
    if (FTBL.EV_authSceneCtrl(-1))
        return;
    if (IsGameplayMap()) {
        Plural(AREA_AUTHOR_RYO, false);
        Plural(chy, false);
        child->parent->state = 3;
        FTBL.HLib_DestroyCurrentTask();
    } else {
        RestoreCharacters();
        CompleteLoop(child);
#endif
    }
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Loop3(void *data) {
    E0027LoopParameter *child = (E0027LoopParameter *)data;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    child->frame = FTBL.EV_authSceneCtrl(-6);
    if (child->frame < 784) {
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RYO), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(CHY), 1);
        FTBL.SetLightEntryIndex(6, 0);
    } else {
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RYO), 0);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(CHY), 0);
        FTBL.SetLightEntryIndex(6, 1);
    }
#endif
    if (!FTBL.EV_authSceneCtrl(-1)) {
        if (g_currentMap == WNT0 || g_currentMap == WN00) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RYO), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(CHY), 0);
#endif
            child->parent->state = 3;
            FTBL.HLib_DestroyCurrentTask();
        } else {
            RestoreCharacters();
            child->parent->state = 0;
            FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_DestroyCurrentTask();
        }
    }
}
#endif
// @verified - p
void Loop4(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0027LoopParameter *child = (E0027LoopParameter *)data;
    child->frame = FTBL.EV_authSceneCtrl(-6);
#else
    auto *child = static_cast<E0027LoopParameter *>(data);
    child->frame = static_cast<std::int16_t>(FTBL.EV_authSceneCtrl(-6));
#endif
    if (child->frame == 359) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_authSceneCtrl(-2);
#else
        EV_authSceneCtrl(AuthSceneCtrl::SetAuthorStopped);
#endif
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.HLib_SetCurrentTaskTo(Loop4Resume);
        FTBL.HLib_SetupTaskDelay(30);
#else
        HLib::SetCurrentTaskTo(Loop4Resume);
        HLib::SetupTaskDelay(30);
#endif
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        RestoreCharacters();
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        if (g_currentMap == WNT0 || g_currentMap == WN00)
            child->parent->state = 3;
        else
            child->parent->state = 0;
        FTBL.HLib_DestroyCurrentTask();
#else
        CompleteLoop(child);
#endif
    }
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Loop4Resume(void *data)
#else
void Loop4Resume(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_authSceneCtrl(-3);
    FTBL.HLib_SetCurrentTaskTo(Loop4);
#else
    EV_authSceneCtrl(AuthSceneCtrl::ResetAuthorStopped);
    HLib::SetCurrentTaskTo(Loop4);
#endif
}
// @verified - p
void Loop5(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0027LoopParameter *child = (E0027LoopParameter *)data;
    child->frame = FTBL.EV_authSceneCtrl(-6);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if ((unsigned short)(child->frame - 847) < 244)
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(CHY), 1);
    else
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(CHY), 0);
    if (child->frame > 846)
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RYO), 1);
    else
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RYO), 0);
#endif
    switch (child->frame) {
    case 0:
        FTBL.QueueExtraTelop("胆", 99);
        break;
    case 1235:
#else
    auto *child = static_cast<E0027LoopParameter *>(data);
    child->frame = static_cast<std::int16_t>(FTBL.EV_authSceneCtrl(-6));
    Plural(chy, static_cast<std::uint32_t>(child->frame - 847) <= 243);
    Plural(AREA_AUTHOR_RYO, child->frame >= 847);
    if (!child->frame)
        QueueExtraTelop("\xe8\x83\x86", 99);
    else if (child->frame == 1235) {
#endif
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.ProcessAicaCommand(0xaa0, 30);
        break;
#else
        ProcessAicaCommand(0xaa0, 30);
#endif
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.QueueExtraTelop("胆", 1);
#else
        QueueExtraTelop("MM", 1);
#endif
        RestoreCharacters();
#if defined(SHENMUE_EVENT_OVERLAY)
        if (g_currentMap == WNT0 || g_currentMap == WN00)
            child->parent->state = 3;
        else
            child->parent->state = 0;
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentTask();
#else
        CompleteLoop(child);
#endif
    }
}
// @verified - p
void InitializeSmoke(E0027LoopParameter *child)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position = {221.2100067138672f, 105.54000091552734f, 176.97999572753906f};
    Vector3 volume = {0.0f, 0.0f, 0.0f};
    Vector3 velocity = {0.0f, .0031372548546642065f, 0.0f};
    float zero = 0.0f;
    Vector3 variance = {zero, zero, zero};
    child->smoke = FTBL.CreateSmokeEffect(&position, &volume, 250, .07999999821186066f, 0, 0);
    FTBL.SetSmokeEffectFadeFactor(child->smoke, 9);
    FTBL.SetSmokeEffectFalloff(child->smoke, 191);
    FTBL.SetParticleEffectColour(0, child->smoke, 0, 139, 153, 150);
    FTBL.SetParticleEffectInitialScale(0, child->smoke, 0.0f);
    FTBL.SetParticleEffectSize(0, child->smoke, .03921568766236305f, .0784313753247261f);
    FTBL.SetParticleEffectBirthRate(0, child->smoke, .024313727393746376f);
    FTBL.SetParticleEffectVelocity(0, child->smoke, &velocity, &variance);
    FTBL.ResumeParticleEffect(0, child->smoke);
#else
    child->smoke = static_cast<std::uint32_t>(
        CreateSmokeEffect({221.2100067138672f, 105.54000091552734f, 176.97999572753906f}, {}, 250, 0.07999999821186066f, shen_name{0}, 0));
    SetSmokeEffectFalloff(child->smoke, 9);
    SetSmokeEffectFadeFactor(child->smoke, 191);
    SetParticleEffectColour(0, child->smoke, 0, 139, 153, 150);
    SetParticleEffectInitialScale(0, child->smoke, 0);
    SetParticleEffectSize(0, child->smoke, 0.03921568766236305f, 0.0784313753247261f);
    SetParticleEffectBirthRate(0, child->smoke, 0.024313727393746376f);
    SetParticleEffectVelocity(0, child->smoke, {0, 0.0031372548546642065f, 0}, {});
    ResumeParticleEffect(0, child->smoke);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void AttachInitialDummy(void)
#else
void AttachInitialDummy()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position = {.13600000739097595f, -.0020000000949949026f, .05000000074505806f};
    Vector3i rotation = {0, 0, 0};
    FTBL.AttachScenarioCharacter(DUMY, CHY, 14, &position, &rotation);
#else
    const Vector3 position{0.13600000739097595f, -0.0020000000949949026f, 0.050000001f};
    const Vector3i rotation{};
    AttachScenarioCharacter(dummy, chy, 14, &position, &rotation);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void ConfigureEnvironment(void)
#else
void ConfigureEnvironment()
#endif
{
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap != WNT0 && g_currentMap != WN00) {
#else
    if (!IsGameplayMap()) {
#endif
        FTBL.EV_SetWeatherInstruction(12, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
#else
        EV_lightLoad(SHEN_NAME(0000));
#endif
        FTBL.PushGlobalLightingProgram();
        FTBL.EV_FreeAuthorPak(1, "0027");
#if !defined(SHENMUE_EVENT_OVERLAY)
        const CharacterMirrorPlane plane{{216, 104.5f, 174.649993896484375f}, {1, 0, 0}};
        const Vector3i rotation{};
        SetCharacterMirrorPlane(&plane, &rotation);
        SetMapModelWeatherLightingOverride(0, 1);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    {
        CharacterMirrorPlane plane;
        Vector3i rotation = {0, 0, 0};
        plane = (CharacterMirrorPlane){{216.0f, 104.5f, 174.64999389648438f}, {1.0f, 0.0f, 0.0f}};
        if (g_currentMap != WNT0 && g_currentMap != WN00) {
            FTBL.SetCharacterMirrorPlane(&plane, &rotation);
            FTBL.EV_SetMapModelAlternateTraversalEnabled(1, 0);
        }
    }
#endif
}
// @verified - p
void Cleanup(E0027TaskParameter *parent)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap == WNT0 || g_currentMap == WN00) {
#else
    EV_CleanupMapControlTask();
    if (IsGameplayMap()) {
#endif
        *parent->requestCommand = -1;
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.HLib_DestroyTask(parent->self);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RYO), 0);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(CHY), 0);
#endif
#else
        HLib::DestroyTask(parent->self);
        SetPluralControlFor(ctrlGetScenarioChara(AREA_AUTHOR_RYO), 0);
        SetPluralControlFor(ctrlGetScenarioChara(chy), 0);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        EVT_UTL_FreeNPCChara(characters);
#else
        for (const shen_name *name = characters; name->name != AREA_AUTHOR_INVALID.name; ++name)
            if (ctrlGetScenarioChara(*name)) {
                EV_npcLockUnlock(*name);
                EV_npcFree(*name);
            }
#endif
        FTBL.EV_FreeAuthorPak(0, "0027");
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DeleteMotion(parent->motion);
        FTBL.HLib_DestroyTask(parent->self);
        FTBL.EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
#else
        DeleteMotion(std::bit_cast<std::int32_t>(parent->motion));
        HLib::DestroyTask(parent->self);
        EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
#endif
    }
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupCharacters(void)
#else
void SetupCharacters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    PrepareActor(RYO);
    PrepareActor(CHY);
    PrepareProp(SHEN_NAME4('K', 'A', 'W', 'A'));
    PrepareProp(SHEN_NAME4('K', 'M', 'S', 'R'));
    PrepareProp(SHEN_NAME4('a', '3', '2', '3'));
    FTBL.SetScenarioCharacterRadius(RYO, 10.0f);
    FTBL.SetScenarioCharacterRadius(CHY, 10.0f);
#else
    SetCharacters(false);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreCharacters(void)
#else
void RestoreCharacters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    RestoreActor(RYO);
    RestoreActor(CHY);
    RestoreProp(SHEN_NAME4('K', 'A', 'W', 'A'));
    RestoreProp(SHEN_NAME4('K', 'M', 'S', 'R'));
    RestoreProp(SHEN_NAME4('a', '3', '2', '3'));
#else
    SetCharacters(true);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareActor(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreActor(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareProp(shen_name name) {
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreProp(shen_name name) {
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
const ScriptAreaDefinition area0027ScriptDefinition{.areaId = SHEN_NAME(0027), .field04 = 0, .init = InitNullsub, .main = Main};
} // namespace shenmue::s2::areas

#endif
