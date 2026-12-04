#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/tglb_effects.hpp"
#else
#include "s2/tglb_effects.hpp"

#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/debug.hpp"
#include "s2/fight_stage.hpp"
#include "s2/flag.hpp"
#include "s2/motion_work.hpp"
#include "s2/particle_effects.hpp"
#include "s2/tglb_event.hpp"

namespace shenmue::s2 {

HLib::Task *togyuSmokeTask{};
HLib::Task *togyuBattleVoiceTask{};
std::int32_t togyuVictorySmokeId{};
std::int32_t togyuMotionVoiceIndex{};

#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_SMOKE)
void TogyuSmokeControlCallback(void *data) {
    TglbSmokeWork *work = data;
    TglbWork *event = work->event;
    switch (work->mode) {
    case 0:
        EnsureTogyuSmoke(event);
        break;
    case 1: {
        FTBL.SetStationarySmokeAlpha(event->smokeId, 16);
        FTBL.ResumeParticleEffect(0, event->smokeId);
        break;
    }
    }
    ++work->mode;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void TogyuSmokeControlCallback(void *taskData) {
    TogyuSmokeControlWork &work = *static_cast<TogyuSmokeControlWork *>(taskData);
    TogyuEventWork &event = *work.event;
    if (work.mode == 0) {
        if (event.smokeId == -1)
            event.smokeId = CreateTogyuSmoke();
    } else if (work.mode == 1) {
        SetStationarySmokeAlpha(static_cast<std::uint32_t>(event.smokeId), 16);
        ResumeParticleEffect(0, static_cast<std::uint32_t>(event.smokeId));
    }
    ++work.mode;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_SMOKE)
unsigned int CreateTogyuSmoke(void) {
    Vector3 position = {248, 244, 134};
    Vector3 volume = {2, .1f, 1.5f};
    Vector3 velocity = {.3f, .01f, 0};
    Vector3 variance = {0, .005f, 0};
    unsigned int effect = FTBL.CreateSmokeEffect(&position, &volume, 100, .001f, 0, 3);
    FTBL.SetSmokeEffectFadeFactor(effect, 16);
    FTBL.SetSmokeEffectFalloff(effect, 96);
    FTBL.SetParticleEffectColour(0, effect, 0, 223, 234, 202);
    FTBL.SetParticleEffectInitialScale(0, effect, .9f);
    FTBL.SetParticleEffectSize(0, effect, 1, 1);
    FTBL.SetParticleEffectBirthRate(0, effect, .03f);
    FTBL.SetParticleEffectVelocity(0, effect, &velocity, &variance);
    FTBL.SetSmokeEffectSpread(effect, 55.86399841308594f, 1.058823585510254f);
    FTBL.SetSmokeEffectRadialMotion(effect, .772549033164978f, .46666666865348816f);
    return effect;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
std::int32_t CreateTogyuSmoke() {
    const std::uint32_t effect = static_cast<std::uint32_t>(
        CreateSmokeEffect(togyuSmokePosition, togyuSmokeVolume, togyuSmokeCount, togyuSmokeInitialBirthRate, togyuSmokeFlags, togyuSmokeProfile));
    SetSmokeEffectFadeFactor(effect, togyuSmokeFadeFactor);
    SetSmokeEffectFalloff(effect, togyuSmokeFalloff);
    SetParticleEffectColour(0, effect, 0, 223, 234, 202);
    SetParticleEffectInitialScale(0, effect, togyuSmokeInitialScale);
    SetParticleEffectSize(0, effect, togyuSmokeSize, togyuSmokeSize);
    SetParticleEffectBirthRate(0, effect, togyuSmokeBirthRate);
    SetParticleEffectVelocity(0, effect, togyuSmokeVelocity, togyuSmokeVelocityVariance);
    SetSmokeEffectSpread(effect, togyuSmokeSpreadFalloff, togyuSmokeSpreadOpacity);
    SetSmokeEffectRadialMotion(effect, togyuSmokeRadialVelocity, togyuSmokeRadialDecay);
    return static_cast<std::int32_t>(effect);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_SMOKE)
void EnsureTogyuSmoke(TglbWork *work) {
    if (work->smokeId == -1)
        work->smokeId = CreateTogyuSmoke();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_SMOKE)
void SuspendTogyuSmoke(TglbWork *work) {
    if (work->smokeId != -1) {
        FTBL.SuspendParticleEffect(0, work->smokeId);
        FTBL.DebugLogToFileRemoved("Stop! SMOKE\n");
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void SuspendTogyuSmoke(TogyuEventWork *event, float) {
    if (event->smokeId != -1) {
        SuspendParticleEffect(0, static_cast<std::uint32_t>(event->smokeId));
        EV_debug_log("TGLB\\eTGLB_et_tgy_battle.c", 1851, "Stop! SMOKE\n");
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_SMOKE)
void UpdateTogyuSmoke(TglbWork *work) {
    unsigned int effect = work->smokeId;
    if (effect != 0xffffffffu) {
        Vector3 position = {248, 244, 134};
        Vector3 volume = {2, .1f, 1.5f};
        Vector3 velocity = {.3f, .01f, 0};
        Vector3 variance = {0, .005f, 0};
        FTBL.SetParticleEffectPosition(0, effect, &position, &volume);
        FTBL.SetSmokeEffectFadeFactor(effect, 16);
        FTBL.SetSmokeEffectFalloff(effect, 96);
        FTBL.SetParticleEffectColour(0, effect, 0, 223, 234, 202);
        FTBL.SetParticleEffectInitialScale(0, effect, .9f);
        FTBL.SetParticleEffectSize(0, effect, 1, 1);
        FTBL.SetParticleEffectBirthRate(0, effect, .03f);
        FTBL.SetParticleEffectVelocity(0, effect, &velocity, &variance);
        FTBL.SetSmokeEffectSpread(effect, 55.86399841308594f, 1.058823585510254f);
        FTBL.SetSmokeEffectRadialMotion(effect, .772549033164978f, .46666666865348816f);
        FTBL.ResumeParticleEffect(0, work->smokeId);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void UpdateTogyuSmoke(TogyuEventWork *event) {
    const std::uint32_t effect = static_cast<std::uint32_t>(event->smokeId);
    if (effect != invalidEffect) {
        SetParticleEffectPosition(0, effect, &togyuSmokePosition, &togyuSmokeVolume);
        SetSmokeEffectFadeFactor(effect, togyuSmokeFadeFactor);
        SetSmokeEffectFalloff(effect, togyuSmokeFalloff);
        SetParticleEffectColour(0, effect, 0, 223, 234, 202);
        SetParticleEffectInitialScale(0, effect, togyuSmokeInitialScale);
        SetParticleEffectSize(0, effect, togyuSmokeSize, togyuSmokeSize);
        SetParticleEffectBirthRate(0, effect, togyuSmokeBirthRate);
        SetParticleEffectVelocity(0, effect, togyuSmokeVelocity, togyuSmokeVelocityVariance);
        SetSmokeEffectSpread(effect, togyuSmokeSpreadFalloff, togyuSmokeSpreadOpacity);
        SetSmokeEffectRadialMotion(effect, togyuSmokeRadialVelocity, togyuSmokeRadialDecay);
        ResumeParticleEffect(0, static_cast<std::uint32_t>(event->smokeId));
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_SMOKE)
void FreeTogyuSmoke(TglbWork *work) {
    if (work->smokeId != -1) {
        FTBL.SuspendParticleEffect(0, work->smokeId);
        FTBL.FreeParticleEffect(0, work->smokeId);
        work->smokeId = -1;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_SMOKE)
unsigned int CreateTogyuVictorySmoke(void) {
    Vector3 position = {258.02f, 244.01f, 135.59f};
    Vector3 volume = {0, 0, 0};
    return FTBL.CreateSmokeEffect(&position, &volume, 100, .001f, 0, 3);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
std::int32_t CreateTogyuVictorySmoke() {
    return static_cast<std::int32_t>(
        CreateSmokeEffect(victorySmokePosition, victorySmokeVolume, togyuSmokeCount, togyuSmokeInitialBirthRate, togyuSmokeFlags, togyuSmokeProfile));
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_SMOKE)
unsigned int ConfigureTogyuVictorySmoke(void) {
    FTBL.SetSmokeEffectFadeFactor(togyuVictorySmokeId, 64);
    FTBL.SetSmokeEffectFalloff(togyuVictorySmokeId, 80);
    FTBL.SetParticleEffectColour(0, togyuVictorySmokeId, 0, 192, 192, 192);
    FTBL.SetParticleEffectInitialScale(0, togyuVictorySmokeId, .9f);
    FTBL.SetParticleEffectSize(0, togyuVictorySmokeId, .7f, .7f);
    FTBL.SetParticleEffectBirthRate(0, togyuVictorySmokeId, .9f);
    FTBL.SetParticleEffectVelocity(0, togyuVictorySmokeId, &tglbVictoryVelocity, &tglbVictoryVariance);
    FTBL.SetSmokeEffectSpread(togyuVictorySmokeId, .20999999344348907f, .800000011920929f);
    return togyuVictorySmokeId;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
std::int32_t ConfigureTogyuVictorySmoke() {
    SetSmokeEffectFadeFactor(static_cast<std::uint32_t>(togyuVictorySmokeId), victorySmokeFadeFactor);
    SetSmokeEffectFalloff(static_cast<std::uint32_t>(togyuVictorySmokeId), victorySmokeFalloff);
    SetParticleEffectColour(0, static_cast<std::uint32_t>(togyuVictorySmokeId), 0, 192, 192, 192);
    SetParticleEffectInitialScale(0, static_cast<std::uint32_t>(togyuVictorySmokeId), togyuSmokeInitialScale);
    SetParticleEffectSize(0, static_cast<std::uint32_t>(togyuVictorySmokeId), victorySmokeSize, victorySmokeSize);
    SetParticleEffectBirthRate(0, static_cast<std::uint32_t>(togyuVictorySmokeId), victorySmokeBirthRate);
    SetParticleEffectVelocity(0, static_cast<std::uint32_t>(togyuVictorySmokeId), victorySmokeRiseVelocity, victorySmokeVelocityVariance);
    SetSmokeEffectSpread(static_cast<std::uint32_t>(togyuVictorySmokeId), victorySmokeSpreadFalloff, victorySmokeSpreadOpacity);
    return togyuVictorySmokeId;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_SMOKE)
void FreeTogyuVictorySmoke(void *data) {
    if (togyuVictorySmokeId != -1) {
        FTBL.SuspendParticleEffect(0, togyuVictorySmokeId);
        FTBL.FreeParticleEffect(0, togyuVictorySmokeId);
        togyuVictorySmokeId = -1;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_VOICE)
void TogyuBattleVoiceControlCallback(void *data) {
    TglbBattleVoiceWork *work = data;
    short group0[4] = {216, 217, 218, 219};
    short group1[4] = {220, 221, 222, 223};
    short group2[4] = {224, 225, 226, 227};
    short low0[3] = {228, 229, 230};
    short low1[3] = {231, 232, 233};
    short low2[3] = {234, 235, 236};
    short line = 0;
    int health;
    switch (work->phase) {
    case 0:
        if (FTBL.cvsHasValidConverseData(0))
            return;
        health = FTBL.btlGetCharaFlag(1, FTBL.ctrlGetCharaByName(TGLB_TGY), 0);
        if (health > 30) {
            switch (work->group) {
            case 0:
                line = group0[FTBL.shenGetRandomInt32(4)];
                ++work->group;
                break;
            case 1:
                line = group1[FTBL.shenGetRandomInt32(4)];
                ++work->group;
                break;
            case 2:
                line = group2[FTBL.shenGetRandomInt32(4)];
                work->group = 0;
                break;
            }
        } else {
            switch (work->group) {
            case 0:
                line = low0[FTBL.shenGetRandomInt32(3)];
                ++work->group;
                break;
            case 1:
                line = low1[FTBL.shenGetRandomInt32(3)];
                ++work->group;
                break;
            case 2:
                line = low2[FTBL.shenGetRandomInt32(3)];
                work->group = 0;
                break;
            }
        }
        FTBL.SetCameraDialogueTransition(10, line);
        FTBL.HLib_SetupTaskDelay(10);
        work->phase = 1;
        break;
    case 1:
        if (FTBL.cvsHasValidConverseData(0))
            return;
        work->frames = 150;
        work->phase = 2;
        break;
    case 2:
        if (--work->frames == 0)
            work->phase = 0;
        break;
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void TogyuBattleVoiceControlCallback(void *taskData) {
    TogyuBattleVoiceWork &work = *static_cast<TogyuBattleVoiceWork *>(taskData);
    if (work.phase == 0) {
        if (cvsHasValidConverseData())
            return;
        Character *const character = ctrlGetScenarioChara(TOGYU_NAME);
        const std::int32_t healthPercent = static_cast<std::int32_t>(GetFightCharacterFlag(1, character, 0.0f));
        std::uint16_t cue = 0;
        if (work.cueGroup >= 0 && work.cueGroup <= 2) {
            const std::int32_t choice = shenGetRandomInt32(healthPercent <= 30 ? 3 : 4);
            cue = healthPercent <= 30 ? togyuLowHealthVoiceCues[work.cueGroup][choice] : togyuBattleVoiceCues[work.cueGroup][choice];
            if (work.cueGroup == 2)
                work.cueGroup = 0;
            else
                ++work.cueGroup;
        }
        QueueBattleDialogue(10, static_cast<std::int16_t>(cue));
        HLib::SetupTaskDelay(togyuBattleVoiceAdmissionDelay);
        work.phase = 1;
    } else if (work.phase == 1) {
        if (!cvsHasValidConverseData()) {
            work.waitFrames = togyuBattleVoiceDelay;
            work.phase = 2;
        }
    } else if (work.phase == 2 && work.waitFrames-- == 1) {
        work.phase = 0;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_VOICE)
HLibTask *QueueTogyuBattleVoiceControl(void) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(TogyuBattleVoiceControlCallback, 6, 11, sizeof(TglbBattleVoiceWork), TGLB_TASK);
    TglbBattleVoiceWork *work = FTBL.HLib_GetTaskParameter(task);
    int id;
    work->phase = 0;
    work->group = 0;
    FTBL.HLib_SetupTimedTask(task, 150);
    id = ((TglbAllocateBattleDialogue)FTBL.AllocateVCDS_4)(10, 0xffff, TGLB_TGY, TGLB_RYO, 1, 100, 1);
    FTBL.AssignNextTaskInQueueByDepth(id, (int (*)(void *))SelectTogyuHitVoice);
    togyuMotionVoiceIndex = 0;
    id = FTBL.AllocateVCDS_16(9, 0xffff, TGLB_TGY, 0, 2071, 1, 100, 1);
    FTBL.AssignNextTaskInQueueByDepth(id, SelectTogyuMotionVoice);
    id = FTBL.AllocateVCDS_16(9, 0xffff, TGLB_TGY, 0, 2072, 1, 100, 1);
    FTBL.AssignNextTaskInQueueByDepth(id, SelectTogyuMotionVoice);
    return task;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
HLib::Task *QueueTogyuBattleVoiceControl() {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(TogyuBattleVoiceControlCallback, 6, 0x0b, sizeof(TogyuBattleVoiceWork), togyuBattleVoiceTaskToken);
    TogyuBattleVoiceWork &work = *static_cast<TogyuBattleVoiceWork *>(HLib::GetTaskParameter(task));
    work.phase = 0;
    work.cueGroup = 0;
    HLib::SetupTimedTask(task, togyuBattleVoiceDelay);
    std::uint32_t id = AllocateBattleDialogue(10, -1, TOGYU_NAME, togyuCharacterNames[0], 1, 100.0f, 1);
    AssignBattleDialogueCallback(id, SelectTogyuHitVoice);
    togyuMotionVoiceIndex = 0;
    id = AllocateMotionBattleDialogue(9, -1, TOGYU_NAME, shen_name{}, 2071, 1, 100.0f, 1);
    AssignBattleDialogueCallback(id, SelectTogyuMotionVoice);
    id = AllocateMotionBattleDialogue(9, -1, TOGYU_NAME, shen_name{}, 2072, 1, 100.0f, 1);
    AssignBattleDialogueCallback(id, SelectTogyuMotionVoice);
    return task;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_VOICE)
int SelectTogyuHitVoice(unsigned short *index) {
    short first[3] = {238, 239, 240};
    short second[3] = {241, 243, 244};
    short third[3] = {245, 247, 248};
    int result = 0;
    switch (*index) {
    case 0:
        result = first[0];
        ++*index;
        break;
    case 1:
        result = second[0];
        ++*index;
        break;
    case 2:
        result = third[0];
        ++*index;
        break;
    case 3:
        result = first[1];
        ++*index;
        break;
    case 4:
        result = second[1];
        ++*index;
        break;
    case 5:
        result = third[1];
        ++*index;
        break;
    case 6:
        result = first[2];
        ++*index;
        break;
    case 7:
        result = second[2];
        ++*index;
        break;
    case 8:
        result = third[2];
        *index = 0;
        break;
    }
    return result;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
std::int64_t SelectTogyuHitVoice(void *callbackArgument) {
    std::int16_t &index = *static_cast<std::int16_t *>(callbackArgument);
    if (index >= 0 && index <= 7)
        return togyuHitVoiceCues[index++];
    if (index == 8) {
        index = 0;
        return togyuHitVoiceCues[8];
    }
    return 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_VOICE)
int SelectTogyuMotionVoice(void *data) {
    short cues[3] = {237, 242, 246};
    int result = 0;
    switch (togyuMotionVoiceIndex) {
    case 0:
        result = cues[0];
        ++togyuMotionVoiceIndex;
        break;
    case 1:
        result = cues[1];
        ++togyuMotionVoiceIndex;
        break;
    case 2:
        result = cues[2];
        togyuMotionVoiceIndex = 0;
        break;
    }
    return result;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
std::int64_t SelectTogyuMotionVoice(void *) {
    if (togyuMotionVoiceIndex == 0) {
        togyuMotionVoiceIndex = 1;
        return togyuMotionVoiceCues[0];
    }
    if (togyuMotionVoiceIndex == 1) {
        togyuMotionVoiceIndex = 2;
        return togyuMotionVoiceCues[1];
    }
    if (togyuMotionVoiceIndex == 2) {
        togyuMotionVoiceIndex = 0;
        return togyuMotionVoiceCues[2];
    }
    return 0;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
HLib::Task *QueueTogyuSmokeControl(TogyuEventWork *event) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(TogyuSmokeControlCallback, 6, 0x0b, sizeof(TogyuSmokeControlWork), togyuSmokeTaskToken);
    togyuSmokeTask = task;
    TogyuSmokeControlWork &work = *static_cast<TogyuSmokeControlWork *>(HLib::GetTaskParameter(task));
    work.event = event;
    work.mode = 0;
    return task;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_VOICE)
static void *tglbCurrentSound=0;
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
static HLibTask *tglbSmokeTask=0;
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)


} // namespace shenmue::s2

#endif
