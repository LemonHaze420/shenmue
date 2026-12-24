#include "s2/pause.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/author_control_state_dc.hpp"
#include "s2/conversation_dc.hpp"
#include "s2/frame_dc.hpp"
#include "s2/input_dc.hpp"
#include "s2/particle_effects.hpp"
#include "s2/save_screen_state_dc.hpp"
#include "s2/scenario_talk_dc.hpp"
#include "s2/scene_state_dc.hpp"
#include "s2/sound_table_dc.hpp"
#include "s2/ui_state_dc.hpp"
#include "s2/weather_particles_dc.hpp"
#include "s2/hlib.hpp"
#include "s2/debug_screen_dc.hpp"
#include "s2/system_modules.hpp"
#include "platform/dc/sdk.hpp"
#include "s2/backup_dc.hpp"
#include "s2/file_loader_dc.hpp"
#include "s2/initialization_dc.hpp"
#if SHENMUE_TARGET_S2_DC_JP_1001 || SHENMUE_TARGET_S2_DC_US || SHENMUE_TARGET_S2_DC_EU
#include "s2/easy_option_state_dc.hpp"
#include "s2/item_selection_queries_dc.hpp"
#include "s2/moves_scroll.hpp"
#include "s2/screen_film.hpp"
#include "s2/speak_icon_state_dc.hpp"
#include "s2/time_hud_dc.hpp"
#endif
#define SHENMUE_FRAME_NULL 0
#define SHENMUE_FRAME_COUNT(value) (sizeof(value) / sizeof(value[0]))
#define SHENMUE_FRAME_DATA(value) value
#define SHENMUE_FRAME_MODULE(value) SystemModule_##value
#include "s2/magic_room_dc.hpp"
#include "s2/system_modules_dc.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/map_control_dc.hpp"
#include "s2/area_jump_dc.hpp"
#include "s2/character_model_dc.hpp"
#include "s2/date_time.hpp"
#include "s2/field_collision_dc.hpp"
#include "s2/lighting_dc.hpp"
#include "s2/math.hpp"
#include "s2/stream_audio_dc.hpp"
#include "platform/dc/matrix.hpp"
#include <cri_adxf.h>
#include <cstring>
#endif
#include "s2/scenario_flags_dc.hpp"
#include "s2/cold_archive_dc.hpp"
#include "s2/directory_cache.hpp"
#include "s2/event_overlay.hpp"
#include "s2/load_title_dc.hpp"
#include "s2/pak_dc.hpp"
#include "s2/player_state_dc.hpp"
#include "s2/player_config_dc.hpp"
#include "s2/inventory_dc.hpp"
#include "s2/calendar_dc.hpp"
#include "s2/arcade_rankings_dc.hpp"
#include "s2/texture_dc.hpp"
#include "platform/dc/weather_texture.hpp"
#include "s2/scene_data.hpp"
#include "s2/shadow_dc.hpp"
#include "s2/startup_assets_dc.hpp"
#include <cstdio>
#include "s2/arcade_modules_dc.hpp"
#include "s2/player_stats_dc.hpp"
#include "platform/dc/aica.hpp"
#include "platform/dc/aica_stream.hpp"
#include "platform/dc/ninja.hpp"
#include <sg_gd.h>
#if SHENMUE_S2_GCC295
#define SHENMUE_SYSTEM_MODULE(name) SystemModule_##name
#define SHENMUE_SYSTEM_MODULE_NULL 0
#else
#define SHENMUE_SYSTEM_MODULE(name) SystemModule::name
#define SHENMUE_SYSTEM_MODULE_NULL nullptr
#endif

namespace shenmue {
namespace s2 {

namespace HLib {

struct PreservedCallback {
    Task *task;
    TaskCallback callback;
    void *taskData;
};

static PreservedCallback preservedCallbacks[256] = {};
static std::int32_t preservedCallbackCount = 0;

} // namespace HLib

bool IsPauseInputAllowed();
void SetLoadingBusy();
void ReleaseConversationBuffersIfPlaybackDisabled(std::int32_t releaseBuffers);

HLib::Task *g_execPauseTask;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern std::int32_t g_loadTitleFadeInActive;
std::int32_t g_execPauseValue = 5;
#endif
#if defined(SHENMUE_TARGET_S2_DC_EU)
std::int32_t g_execPausePort0StartLatch = 0;
std::int32_t g_execPausePort2StartLatch = 0;
#endif

namespace {

#if defined(SHENMUE_TARGET_S2_DC_EU)
void ExecPause_Callback(void *) {
    std::int32_t port = 0;
    const std::uint32_t helpRequested = g_helpIconState;
    const std::uint32_t entryFlags = g_loadingFlag;
    g_helpIconState = 0;
    std::int32_t pauseReady = 0;
    do {
        if ((!g_loadTitleFadeInActive && !authGetLoaded() &&
                IsScreenFilmNotShowing(static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask))->filmTask)) ||
            g_loadTitleFadeInActive < 0 || !GetParentMenu() || UpdateSelectorMemo() || IsAnyItemSelectActive() || !IsCtrlSpeakIconInactive() ||
            (GetSleepActionIconFlags() & 1) || IsSaveAllowed() || IsEasyOptionActive() || IsWristwatchOpenable() || IsWazamakiInactive())
            pauseReady = 1;
    } while (0);
    if (pauseReady)
        --g_execPauseValue;
    else
        g_execPauseValue = 5;
    if (g_execPausePort0StartLatch < 0)
        g_execPausePort0StartLatch = 0;
    if (g_inputBuffer[port].pressedPriority & 0x800U)
        g_execPausePort0StartLatch = 1;
    if (g_execPausePort0StartLatch && g_renderCallbackState < 0)
        g_execPausePort0StartLatch = -1;
    if (g_execPausePort0StartLatch && g_renderCallbackState == 1)
        g_execPausePort0StartLatch = -1;
    if (g_execPausePort2StartLatch < 0)
        g_execPausePort2StartLatch = 0;
    if (g_inputBuffer[2].pressedPriority & 0x800U)
        g_execPausePort2StartLatch = 1;
    if (g_execPausePort2StartLatch && g_renderCallbackState < 0)
        g_execPausePort2StartLatch = -1;
    if (g_execPausePort2StartLatch && g_renderCallbackState == 1)
        g_execPausePort2StartLatch = -1;
    if (g_loadingFlag & 0x20eU) {
        const std::uint32_t entry = g_loadingFlag;
        if ((entry & 0x10U) == 0) {
            if (g_inputBuffer[0].held == 6)
                g_loadingFlag = entry | 0x10U;
        } else if (g_inputBuffer[0].pressedPriority & 0xf6c6U) {
            g_loadingFlag &= ~0x10U;
        }
        const std::uint32_t flags = g_loadingFlag;
        if ((flags & 0x400U) == 0 && ((flags & 0x820U) || g_execPausePort0StartLatch < 0 || helpRequested)) {
            const std::uint32_t resumedFlags = g_loadingFlag & ~0xe1eU;
            g_loadingFlag = resumedFlags;
            if (resumedFlags & 0x100U)
                goto replayCallbacks;
            goto resumeOwners;
        }
        goto replayCallbacks;
    }
    if ((g_execPauseValue < 0 && (g_loadingFlag & 0x20U) == 0 && g_execPausePort0StartLatch < 0) || helpRequested || (g_loadingFlag & 0x400U)) {
        const std::uint32_t pausedFlags = g_loadingFlag | 2U;
        g_loadingFlag = pausedFlags;
        if ((pausedFlags & 0x100U) == 0) {
            HLib::PauseTaskRangeExecution(3, 13);
            PauseScenarioLineClock(1);
            CacheCurrentParticleEffects(1);
            SetSoundPaused(1);
            ReleaseConversationBuffersIfPlaybackDisabled(1);
            SetRainAndRippleFlagsTo(1);
        }
    }
    if (g_loadingFlag & 2U)
        goto replayCallbacks;
    if (g_loadingFlag & 0x100U) {
        if (IsSaveAllowed())
            goto replayCallbacks;
        g_loadingFlag &= ~0x100U;
    resumeOwners:
        HLib::UnpauseTaskEnqueue();
        PauseScenarioLineClock(0);
        CacheCurrentParticleEffects(0);
        SetSoundPaused(0);
        ReleaseConversationBuffersIfPlaybackDisabled(0);
        SetRainAndRippleFlagsTo(0);
    } else if (IsSaveAllowed()) {
        g_loadingFlag |= 0x100U;
        HLib::PauseTaskRangeExecution(3, 13);
        PauseScenarioLineClock(1);
        CacheCurrentParticleEffects(1);
        SetSoundPaused(1);
        ReleaseConversationBuffersIfPlaybackDisabled(1);
        SetRainAndRippleFlagsTo(1);
    }
replayCallbacks:
    if (g_renderCallbackState && (entryFlags & 0x102U)) {
        HLib::Task *const savedCurrentTask = HLib::CurrentTask;
        for (std::int32_t index = 0; index < HLib::preservedCallbackCount; ++index) {
            HLib::CurrentTask = HLib::preservedCallbacks[index].task;
            if (HLib::preservedCallbacks[index].callback)
                (*HLib::preservedCallbacks[index].callback)(HLib::preservedCallbacks[index].taskData);
        }
        HLib::CurrentTask = savedCurrentTask;
    }
    if ((g_loadingFlag & 0x102U) == 0)
        HLib::preservedCallbackCount = 0;
}
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void ExecPause_Callback(void *) {
    std::int32_t port = 0;
    const std::uint32_t helpRequested = g_helpIconState;
    const std::uint32_t entryFlags = g_loadingFlag;
    g_helpIconState = 0;
    if (entryFlags & 0x20eU) {
        if ((entryFlags & 0x10U) == 0) {
            if (g_inputBuffer[0].held == 6)
                g_loadingFlag = entryFlags | 0x10U;
        } else if (g_inputBuffer[0].pressedPriority & 0xf6c6U) {
            g_loadingFlag &= ~0x10U;
        }
        const std::uint32_t flags = g_loadingFlag;
        if ((flags & 0x400U) == 0 &&
            (((flags & 0x200U) == 0 && (flags & 0x820U)) || (g_inputBuffer[port].pressedPriority & 0x800U) || helpRequested ||
                (g_inputBuffer[2].pressedPriority & 0x800U))) {
            const std::uint32_t resumedFlags = g_loadingFlag & ~0xe1eU;
            g_loadingFlag = resumedFlags;
            if (resumedFlags & 0x100U)
                goto replayCallbacks;
            goto resumeOwners;
        }
        goto replayCallbacks;
    }
    if ((IsPauseInputAllowed() && (g_loadingFlag & 0x20U) == 0 && (g_inputBuffer[port].pressedPriority & 0x800U)) || helpRequested ||
        (g_inputBuffer[2].pressedPriority & 0x800U) || (g_loadingFlag & 0x400U)) {
        const std::uint32_t pausedFlags = g_loadingFlag | 2U;
        g_loadingFlag = pausedFlags;
        if (g_inputBuffer[2].pressedPriority & 0x800U)
            g_loadingFlag = pausedFlags | 0x200U;
        if ((g_loadingFlag & 0x100U) == 0) {
            HLib::PauseTaskRangeExecution(3, 13);
            PauseScenarioLineClock(1);
            CacheCurrentParticleEffects(1);
            SetSoundPaused(1);
            ReleaseConversationBuffersIfPlaybackDisabled(1);
            SetRainAndRippleFlagsTo(1);
        }
    }
    if (g_loadingFlag & 2U)
        goto replayCallbacks;
    if (g_loadingFlag & 0x100U) {
        if (IsSaveAllowed())
            goto replayCallbacks;
        g_loadingFlag &= ~0x100U;
    resumeOwners:
        HLib::UnpauseTaskEnqueue();
        PauseScenarioLineClock(0);
        CacheCurrentParticleEffects(0);
        SetSoundPaused(0);
        ReleaseConversationBuffersIfPlaybackDisabled(0);
        SetRainAndRippleFlagsTo(0);
    } else if (IsSaveAllowed()) {
        g_loadingFlag |= 0x100U;
        HLib::PauseTaskRangeExecution(3, 13);
        PauseScenarioLineClock(1);
        CacheCurrentParticleEffects(1);
        SetSoundPaused(1);
        ReleaseConversationBuffersIfPlaybackDisabled(1);
        SetRainAndRippleFlagsTo(1);
    }
replayCallbacks:
    if (entryFlags & 0x102U) {
        HLib::Task *const savedCurrentTask = HLib::CurrentTask;
        for (std::int32_t index = 0; index < HLib::preservedCallbackCount; ++index) {
            HLib::CurrentTask = HLib::preservedCallbacks[index].task;
            if (HLib::preservedCallbacks[index].callback)
                (*HLib::preservedCallbacks[index].callback)(HLib::preservedCallbacks[index].taskData);
        }
        HLib::CurrentTask = savedCurrentTask;
    }
    if ((g_loadingFlag & 0x102U) == 0)
        HLib::preservedCallbackCount = 0;
}
#else
void ExecPause_Callback(void *) {
    std::int32_t port = 0;
    const std::uint32_t helpRequested = g_helpIconState;
    const std::uint32_t entryFlags = g_loadingFlag;
    g_helpIconState = 0;
    std::int32_t pauseReady = 0;
    do {
        if ((!g_loadTitleFadeInActive && !authGetLoaded() &&
                IsScreenFilmNotShowing(static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask))->filmTask)) ||
            g_loadTitleFadeInActive < 0 || !GetParentMenu() || UpdateSelectorMemo() || IsAnyItemSelectActive() || !IsCtrlSpeakIconInactive() ||
            (GetSleepActionIconFlags() & 1) || IsSaveAllowed() || IsEasyOptionActive() || IsWristwatchOpenable() || IsWazamakiInactive())
            pauseReady = 1;
    } while (0);
    if (pauseReady)
        --g_execPauseValue;
    else
        g_execPauseValue = 5;
    if (g_loadingFlag & 0x20eU) {
        const std::uint32_t entry = g_loadingFlag;
        if ((entry & 0x10U) == 0) {
            if (g_inputBuffer[0].held == 6)
                g_loadingFlag = entry | 0x10U;
        } else if (g_inputBuffer[0].pressedPriority & 0xf6c6U) {
            g_loadingFlag &= ~0x10U;
        }
        const std::uint32_t flags = g_loadingFlag;
#if SHENMUE_TARGET_S2_DC_US
        if ((flags & 0x400U) == 0 && (((flags & 0x200U) == 0 && (flags & 0x820U)) || (g_inputBuffer[port].pressedPriority & 0x800U) || helpRequested ||
                (g_inputBuffer[2].pressedPriority & 0x800U))) {
#else
        if ((flags & 0x400U) == 0 && ((flags & 0x820U) || (g_inputBuffer[port].pressedPriority & 0x800U) || helpRequested)) {
#endif
            const std::uint32_t resumedFlags = g_loadingFlag & ~0xe1eU;
            g_loadingFlag = resumedFlags;
            if (resumedFlags & 0x100U)
                goto replayCallbacks;
            goto resumeOwners;
        }
        goto replayCallbacks;
    }
#if SHENMUE_TARGET_S2_DC_US
    if ((g_execPauseValue < 0 && (g_loadingFlag & 0x20U) == 0 && (g_inputBuffer[port].pressedPriority & 0x800U)) || helpRequested ||
        (g_inputBuffer[2].pressedPriority & 0x800U) || (g_loadingFlag & 0x400U)) {
        const std::uint32_t pausedFlags = g_loadingFlag | 2U;
        g_loadingFlag = pausedFlags;
        if (g_inputBuffer[2].pressedPriority & 0x800U)
            g_loadingFlag = pausedFlags | 0x200U;
        if ((g_loadingFlag & 0x100U) == 0) {
#else
    if ((g_execPauseValue < 0 && (g_loadingFlag & 0x20U) == 0 && (g_inputBuffer[port].pressedPriority & 0x800U)) || helpRequested ||
        (g_loadingFlag & 0x400U)) {
        const std::uint32_t pausedFlags = g_loadingFlag | 2U;
        g_loadingFlag = pausedFlags;
        if ((pausedFlags & 0x100U) == 0) {
#endif
            HLib::PauseTaskRangeExecution(3, 13);
            PauseScenarioLineClock(1);
            CacheCurrentParticleEffects(1);
            SetSoundPaused(1);
            ReleaseConversationBuffersIfPlaybackDisabled(1);
            SetRainAndRippleFlagsTo(1);
        }
    }
    if (g_loadingFlag & 2U)
        goto replayCallbacks;
    if (g_loadingFlag & 0x100U) {
        if (IsSaveAllowed())
            goto replayCallbacks;
        g_loadingFlag &= ~0x100U;
    resumeOwners:
        HLib::UnpauseTaskEnqueue();
        PauseScenarioLineClock(0);
        CacheCurrentParticleEffects(0);
        SetSoundPaused(0);
        ReleaseConversationBuffersIfPlaybackDisabled(0);
        SetRainAndRippleFlagsTo(0);
    } else if (IsSaveAllowed()) {
        g_loadingFlag |= 0x100U;
        HLib::PauseTaskRangeExecution(3, 13);
        PauseScenarioLineClock(1);
        CacheCurrentParticleEffects(1);
        SetSoundPaused(1);
        ReleaseConversationBuffersIfPlaybackDisabled(1);
        SetRainAndRippleFlagsTo(1);
    }
replayCallbacks:
    if (entryFlags & 0x102U) {
        HLib::Task *const savedCurrentTask = HLib::CurrentTask;
        for (std::int32_t index = 0; index < HLib::preservedCallbackCount; ++index) {
            HLib::CurrentTask = HLib::preservedCallbacks[index].task;
            if (HLib::preservedCallbacks[index].callback)
                (*HLib::preservedCallbacks[index].callback)(HLib::preservedCallbacks[index].taskData);
        }
        HLib::CurrentTask = savedCurrentTask;
    }
    if ((g_loadingFlag & 0x102U) == 0)
        HLib::preservedCallbackCount = 0;
}
#endif

} // namespace

#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
// @verified - d
bool IsPauseInputAllowed() {
    if (!authGetLoaded())
        return true;
    if (g_actNumber != 0x50)
        return false;
    const std::uint32_t name = g_currentMap;
    if (static_cast<std::uint16_t>(name) == static_cast<std::uint32_t>(kPauseDeveloperArea))
        return true;
    return false;
}
#endif

// @verified - d
void ExecPause() {
#if defined(SHENMUE_TARGET_S2_DC_EU)
    g_execPausePort0StartLatch = g_execPausePort2StartLatch = 0;
#endif
    g_helpIconState = 0;
    g_execPauseTask = HLib::EnqueueTaskWithParameter(ExecPause_Callback, 15, 2, sizeof(std::uint32_t), SHEN_NAME4('P', 'A', 'U', 'S'));
    g_loadingFlag = 1;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    g_execPauseValue = 5;
#endif
    SetLoadingBusy();
}

void DestroyExecPause() {
    g_loadingFlag = 0;
    if (g_execPauseTask) {
        HLib::DestroyTaskInternal(g_execPauseTask);
        g_execPauseTask = 0;
    }
}

// @verified - d
void SetLoadingBusy() {
    g_loadingFlag |= 0x20U;
}

// @verified - d
void FinishLoading() {
    g_loadingFlag &= ~0x20U;
}

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
std::uint32_t GetLoadingBusyFlag() {
    return g_loadingFlag & 0x20U;
}
#endif

// @verified - d
std::uint32_t shenIsGamePaused() {
    return static_cast<std::uint8_t>(g_loadingFlag) & 2U;
}

void SetLoadingFlag80() {
    g_loadingFlag |= 0x80U;
}

void ClearLoadingFlag80() {
    g_loadingFlag &= ~0x80U;
}

// @verified - d
void RequestFightTelopPause() {
    g_loadingFlag |= 0x400U;
}

// @verified - d
void RequestFightTelopResume() {
    g_loadingFlag = (g_loadingFlag & ~0x400U) | 0x800U;
}

bool IsLoadingFlag10Set() {
    if (g_loadingFlag & 0x10U)
        return true;
    return false;
}

namespace HLib {

std::intptr_t ExecuteCallbackNow(TaskCallback callback, void *taskData) {
#if defined(SHENMUE_TARGET_S2_DC_EU)
    if (g_renderCallbackState)
#endif
    callback(taskData);

    if ((g_loadingFlag & 0x102U) == 0 && static_cast<std::uint8_t>(GetCurrentTaskIndex() - 3U) <= 10U) {
        if (preservedCallbackCount >= static_cast<std::int32_t>(sizeof(preservedCallbacks) / sizeof(preservedCallbacks[0])))
            return 0;
        preservedCallbacks[static_cast<std::size_t>(preservedCallbackCount)].task = GetCurrentTask();
        preservedCallbacks[static_cast<std::size_t>(preservedCallbackCount)].callback = callback;
        preservedCallbacks[static_cast<std::size_t>(preservedCallbackCount)].taskData = taskData;
        ++preservedCallbackCount;
    }
    return 1;
}

void CancelPreservedCallbacks(void *taskData) {
    for (std::int32_t index = 0; index < preservedCallbackCount; ++index) {
        if (preservedCallbacks[index].taskData == taskData)
            preservedCallbacks[index].callback = 0;
    }
}

#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
std::int32_t debugPauseStartLatch = 0;
#endif
std::int32_t debugPauseBlinkFrame = 0;

namespace {

void ExecDebugPause_Callback(void *) {
    const std::uint32_t entryFlags = g_loadingFlag;
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
    if (debugPauseStartLatch < 0)
        debugPauseStartLatch = 0;
    if (g_inputBuffer[0].pressedPriority & 0x800U)
        debugPauseStartLatch = 1;
    if (debugPauseStartLatch && g_renderCallbackState < 0)
        debugPauseStartLatch = -1;
    if (debugPauseStartLatch && g_renderCallbackState == 1)
        debugPauseStartLatch = -1;
    if (g_loadingFlag & 0xeU) {
        if (!(g_loadingFlag & 0x10U)) {
#else
    if (entryFlags & 0xeU) {
        if (!(entryFlags & 0x10U)) {
#endif
            debugPauseBlinkFrame = (debugPauseBlinkFrame + 1) & 31;
            if (debugPauseBlinkFrame <= 16) {
                SetDebugScreenTextPosition(17, 15);
                shenmue_s2_event_DebugLogToScreen("PAUSE");
            }
            if (g_inputBuffer[0].held == 6)
                g_loadingFlag |= 0x10U;
        }
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
        if ((g_loadingFlag & 0x20U) || debugPauseStartLatch < 0) {
#else
        if ((g_loadingFlag & 0x20U) || (g_inputBuffer[0].pressedPriority & 0x800U)) {
#endif
            g_loadingFlag &= ~0x1eU;
            if (!(g_loadingFlag & 0x100U))
                UnpauseTaskEnqueue();
        }
    } else {
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
        if (!(g_loadingFlag & 0x20U) && debugPauseStartLatch < 0) {
#else
        if (!(g_loadingFlag & 0x20U) && (g_inputBuffer[0].pressedPriority & 0x800U)) {
#endif
            g_loadingFlag |= 2U;
            if (!(g_loadingFlag & 0x100U)) {
                PauseTaskRangeExecution(3, 13);
                debugPauseBlinkFrame = 0;
            }
        }
        if (!(g_loadingFlag & 2U)) {
            g_loadingFlag &= ~0x100U;
            UnpauseTaskEnqueue();
        }
    }
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
    if (g_renderCallbackState && (entryFlags & 0x102U)) {
#else
    if (entryFlags & 0x102U) {
#endif
        Task *const savedCurrentTask = CurrentTask;
        for (std::int32_t index = 0; index < preservedCallbackCount; ++index) {
            CurrentTask = preservedCallbacks[index].task;
            (*preservedCallbacks[index].callback)(preservedCallbacks[index].taskData);
        }
        CurrentTask = savedCurrentTask;
    }
    if (!(g_loadingFlag & 2U))
        preservedCallbackCount = 0;
}

} // namespace

void ExecDebugPause() {
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
    debugPauseStartLatch = 0;
#endif
    g_execPauseTask = EnqueueTaskWithParameter(ExecDebugPause_Callback, 15, 2, sizeof(std::uint32_t), SHEN_NAME4('P', 'A', 'U', 'S'));
    g_loadingFlag = 1;
}

} // namespace HLib

} // namespace s2
} // namespace shenmue

#else
#include "s2/pause.hpp"

#include "s2/conversation.hpp"
#include "s2/help.hpp"
#include "s2/frame_pacing.hpp"
#include "s2/input.hpp"
#include "s2/particle_effects.hpp"
#include "s2/save.hpp"
#include "s2/snapshot.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"

namespace shenmue::s2 {

std::uint32_t g_loadingFlag = 0;

namespace {

HLib::Task *execPauseTask = nullptr;     // g_pExecPause
std::int32_t execPauseValue = 5;         // g_dExecPauseVal
std::int32_t execPauseSnapshotState = 0; // g_dExecPauseVal_0
std::int32_t execPauseRequested = 0;     // g_execPauseRequested

void SuspendPauseOwners(std::int32_t paused) {
    AssignPreviousFrameTimeDelta(paused);
    CacheCurrentParticleEffects(paused);
    PrimeAicaEmulationForPause(paused);
    PauseOrDestroyAudioAndSubtitles(paused);
    SetRainAndRippleFlagsTo(paused);
}

void ResumeGame() {
    g_loadingFlag &= ~0x100U;
    HLib::UnpauseTaskEnqueue();
    SuspendPauseOwners(0);
}

void ExecPause_Callback(void *) {
    if (!HandleGameUIVisibility() && !execPauseRequested && (GetHelpIconEnabled() == 1 || !IsHelpOverlayVisible(UIElement::GameHelp))) {
        HLib::ResetPreservedCallbacks();
        return;
    }
    const std::uint32_t helpRequested = g_helpIconState;
    if (execPauseRequested) {
        g_inputBuffer[0].pressedPriority |= 0x800U;
        execPauseRequested = 0;
    }
    const std::uint16_t entryFlags = static_cast<std::uint16_t>(g_loadingFlag);
    g_helpIconState = 0;
    if (ReturnWindowHandle() == 0)
        g_loadingFlag |= 2U;
    const std::uint16_t pressed = g_inputBuffer[0].pressedPriority;
    const bool slotTwoStart = (g_inputBuffer[2].pressedPriority & 0x800U) != 0;
    if (g_loadingFlag & 0x20eU) {
        if ((g_loadingFlag & 0x10U) && (pressed & 0xf6c6U))
            g_loadingFlag &= ~0x10U;
        const std::uint32_t flags = g_loadingFlag;
        if ((flags & 0x400U) == 0 &&
            (((flags & 0x200U) == 0 && (flags & 0x820U)) || (pressed & 0x800U) || helpRequested || slotTwoStart || (pressed & 0x200U))) {
            g_loadingFlag = flags & ~0xe1eU;
            if ((g_loadingFlag & 0x100U) == 0) {
                SelectInputDeviceForButtons(0x800);
                HLib::UnpauseTaskEnqueue();
                SuspendPauseOwners(0);
            }
        }
    } else {
        if ((execPauseValue < 0 && (g_loadingFlag & 0x20U) == 0 && (pressed & 0x800U)) || helpRequested || slotTwoStart || (g_loadingFlag & 0x400U)) {
            g_loadingFlag |= 2U;
            if (slotTwoStart)
                g_loadingFlag |= 0x200U;
            if ((g_loadingFlag & 0x100U) == 0) {
                HLib::PauseTaskRangeExecution(3, 13);
                SuspendPauseOwners(1);
            }
        }
        if ((g_loadingFlag & 2U) == 0) {
            if ((g_loadingFlag & 0x100U) == 0) {
                if (snapCheckState() && !execPauseSnapshotState)
                    execPauseSnapshotState = 1;
                if (IsSaveAllowed() || execPauseSnapshotState == 1) {
                    g_loadingFlag |= 0x100U;
                    HLib::PauseTaskRangeExecution(3, 13);
                    SuspendPauseOwners(1);
                }
            } else if (execPauseSnapshotState == 1) {
                if (!snapCheckState()) {
                    execPauseSnapshotState = 0;
                    ResumeGame();
                }
            } else if (!IsSaveAllowed()) {
                ResumeGame();
            }
        }
    }
    if (entryFlags & 0x102U)
        HLib::ReplayPreservedCallbacks();
    if ((g_loadingFlag & 0x102U) == 0)
        HLib::ResetPreservedCallbacks();
}

} // namespace

HLib::Task *ExecPause() {
    g_helpIconState = 0;
    execPauseTask = HLib::EnqueueTaskWithParameter(ExecPause_Callback, 15, 2, sizeof(std::uint32_t), TASK_PAUS);
    g_loadingFlag = 1;
    execPauseValue = -1;
    execPauseSnapshotState = 0;
    return execPauseTask;
}

// @verified - p
void FinishLoading() {
    g_loadingFlag &= ~0x20U;
}

// @verified - p
std::uint64_t shenIsGamePaused() {
    return g_loadingFlag & 2U;
}

// @verified - p
void RequestExecPause() {
    execPauseRequested = 1;
}

// @verified - p
bool GetNotPausedOrLoading() {
    return execPauseValue < 0 && (g_loadingFlag & 0x20U) == 0;
}

// @verified - p
std::uint64_t GetLoadingBusyFlag() {
    return g_loadingFlag & 0x20U;
}

// @verified - p
void RequestFightTelopPause() {
    g_loadingFlag |= 0x400U;
}

// @verified - p
std::uint64_t RequestFightTelopResume() {
    g_loadingFlag = (g_loadingFlag & ~0x400U) | 0x800U;
    return g_loadingFlag;
}

} // namespace shenmue::s2

#endif
