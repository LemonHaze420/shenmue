#include "shenmue_dc.h"
#include "s1/task/sond_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/math_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/character_components_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/player_control_dc.h"
#include <mathf.h>

void Execute3DSoundCommand(uint32_t command, uint32_t bank, const Vector3 *position, float minimumDistance, float fadeDistance, uint32_t releaseVolume) {
    Vector3 listener;
    float distance;
    int32_t volume;
    int32_t pan;
    int32_t cameraYaw;
    const int32_t sustained = command == UINT32_MAX ? 2 : 0;
    cameraYaw = -ReturnCurrentFixed16Angle();
    CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &listener);
    distance = CalculatePlanarDistanceBetweenPoints(&listener, position);

    if (minimumDistance > distance) {
        volume = 127;
    } else {
        const float limit = fadeDistance + minimumDistance;
        if (distance > limit) {
            if (!sustained)
                return;
            volume = 0;
        } else {
            volume = ((int32_t)((limit - distance) * (127.0f / fadeDistance)));
        }
    }

    SOND_CalculatePan(&pan, cameraYaw, position, &listener);
    if (sustained) {
        shenExecuteAICACommand(0x10a5U, bank, volume);
        if (volume) {
            shenExecuteAICACommand(0x20a5U, bank, pan);
            shenExecuteAICACommand(0xa6U, bank, ((int32_t)(releaseVolume)));
        }
    } else {
        shenExecuteAICACommand(0x27b0U, bank, volume);
        shenExecuteAICACommand(0x2ab0U, bank, pan);
        shenExecuteAICACommand(command, 0, 0);
        shenExecuteAICACommand(0x2ab0U, bank, 0);
        shenExecuteAICACommand(0x27b0U, bank, 127);
    }
}

void SNDWrapper(uint32_t command, uint32_t mode, Character *character) {
    if (command >= 0xffffffU) {
        Shenmue_ExecuteAicaCommand(command, character);
    } else {
        Vector3 position;
        CHAR_GetLocalPosition(character, &position);
        Execute3DSoundCommand(command, mode, &position, 2.0f, 20.0f, 0);
    }
}

bool SOND_CalculatePan(int32_t *pan, int32_t cameraYaw, const Vector3 *source, const Vector3 *listener) {
    int32_t centered;
    int32_t value;
    bool folded = false;
    const uint16_t direction = Shenmue_Atan2NegatedFixed(source->x - listener->x, source->z - listener->z);
    uint16_t relative = ((uint16_t)(direction - cameraYaw + 0x4000));
    if (((int16_t)(relative)) < 0) {
        relative = ((uint16_t)(~relative));
        folded = true;
    }
    centered = ((int16_t)(relative + 0xc000));
    value = -((centered * 64) >> 14);
    if (value > 40)
        value = 40;
    else if (value < -40)
        value = -40;
    *pan = value;
    return folded;
}

void ProcessAmbientSoundEffects() {
    Vector3 listener;
    GameDateTime time;
    int32_t profile;
    int32_t next;
    float fraction;
    int32_t cameraYaw;
    uint32_t channel;
    AmbientSoundEntry *entry = g_activeAmbientSounds;
    if (!entry)
        return;
    g_ambientSoundPhase ^= 1U;

    shenGetCurrentDateTime(&time);
    profile = 2 * ((int8_t)(time.hours));
    if (((int8_t)(time.minutes)) >= 30)
        ++profile;
    profile -= 14;
    if (profile < 0)
        profile = 33;
    next = profile + 1;
    if (next > 33)
        next = 33;
    fraction = ((float)(((int8_t)(time.minutes))));
    if (fraction >= 30.0f)
        fraction += -30.0f;
    cameraYaw = -ReturnCurrentFixed16Angle();

    if (ShouldRun()) {
        CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &listener);
    } else {
        CAME_GetEyePosition(&listener);
    }
    for (channel = 1; channel <= 16; ++channel, ++entry) {
        float distance;
        float volume;
        bool folded;
        int32_t pan;
        int32_t target;
        if (!entry->active)
            continue;
        distance = CalculatePlanarDistanceBetweenPoints(&listener, entry->position);

        if (distance > entry->minimumDistance + entry->fadeDistance)
            volume = 0.0f;
        else if (entry->minimumDistance > distance)
            volume = 127.0f;
        else
            volume = (127.0f / entry->fadeDistance) * ((entry->fadeDistance - distance) + entry->minimumDistance);
        if (volume > 0.0f) {
            const float first = entry->halfHourVolume[profile];
            const float difference = (entry->halfHourVolume[next] - first) * fraction;
            volume = SHEN_FMA(0.033329997f, difference, first) * volume;
            if (volume > 0.0f) {
                switch (entry->weatherMode) {
                case 1:
                    volume -= WEXE_GetCloudIntensity() * volume;
                    break;
                case 2: {
                    float weather = WEXE_GetRainIntensity();
                    const float snow = WEXE_GetSnowIntensity();
                    if (snow > weather)
                        weather = snow;
                    if (weather > 0.01f)
                        weather += 1.0f;
                    else
                        weather = WEXE_GetCloudIntensity();
                    volume -= (volume * weather) * 0.45f;
                    break;
                }
                case 3:
                    volume = WEXE_GetRainIntensity() * volume + 32.0f;
                    if (volume > 127.0f)
                        volume = 127.0f;
                    break;
                }
            }
        }
        if (50.0f > volume)
            volume = 0.0f;
        folded = false;

        if (volume > 0.0f && (!entry->fixedPan || entry->spatialBlend < 1.0f)) {
            folded = SOND_CalculatePan(&pan, cameraYaw, entry->position, &listener);
            if (!entry->fixedPan && pan != entry->currentPan) {
                ExecuteAicaCommand2Ch(1, channel, 0xab0, pan);
                entry->currentPan = pan;
            }
        }
        if (volume > 0.0f && entry->spatialBlend < 1.0f) {
            int32_t crossfeed = 0;
            if (folded) {
                const float foldedPan = SHEN_FABS(((float)(pan)) * 0.015625f);
                crossfeed = ((int32_t)(((1.0f - entry->spatialBlend) * (1.0f - foldedPan)) * 127.0f));
            }
            if (crossfeed != entry->currentCrossfeed) {
                ExecuteAicaCommand2Ch(1, channel, 0x2b0, crossfeed);
                entry->currentCrossfeed = crossfeed;
            }
        }
        target = ((int32_t)(volume));
        if (target == entry->currentVolume)
            continue;
        if (!target)
            shenExecuteAICACommand(0x28a0, 1, ((int32_t)(channel)));
        else if (!entry->currentVolume)
            shenExecuteAICACommand(0x29a0, 1, ((int32_t)(channel)));
        if (!target || ((((uint32_t)(target)) & 1U) != g_ambientSoundPhase)) {
            ExecuteAicaCommand2Ch(1, channel, 0x7b0, target);
            entry->currentVolume = target;
        }
    }
}

void SOND_SetAmbientChannel(int32_t reset, int32_t channel) {
    AmbientSoundEntry *entry;
    if (!g_activeAmbientSounds)
        return;
    entry = &(g_activeAmbientSounds[channel - 1]);
    if (reset) {
        entry->active = 0;
        entry->currentVolume = 0;
        entry->currentPan = 127;
        entry->currentCrossfeed = -1;
        ExecuteAicaCommand2Ch(1, ((uint32_t)(channel)), 0x7b0, 0);
    } else if (entry->position) {
        entry->active = 1;
    }
}

void SOND_ResetAmbientChannels() {
    int32_t channel;
    AmbientSoundEntry *entry = ((AmbientSoundEntry *)(g_pAMB1));
    g_activeAmbientSounds = entry;
    for (channel = 1; channel <= 16; ++channel) {
        ExecuteAicaCommand2Ch(1, ((uint32_t)(channel)), 0x7b0, 0);
        shenExecuteAICACommand(0x28a0, 1, channel);
        entry->currentVolume = 0;
        entry->currentPan = 0;
        entry->currentCrossfeed = 0;
        ++entry;
    }
}

void SOND_ResetCewpChannels() {
    int32_t channel;
    for (channel = 3; channel; --channel)
        ExecuteAicaCommand2Ch(3, ((uint32_t)(channel)), 0x7b0, 0);
    g_cewpSoundState = 1;
}

#endif
