#include "shenmue_dc.h"
#include "s1/task/sond_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/matrix_stack_dc.h"
#include "s1/character_components_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/wexe_dc.h"

#include <mathf.h>

int32_t g_notebookAudioReferences = 0;

void SOND_ResetAmbientChannels() {
    int32_t channel;
    for (channel = 1; channel <= 16; ++channel)
        ExecuteAicaCommand2Ch(1, channel, 0x7b0, 0);
}

void SOND_SetNotebookAudioMode(int32_t open) {
    if (!open) {
        g_notebookAudioReferences = ((int32_t)(((uint32_t)(g_notebookAudioReferences)) - 1U));
        if (g_notebookAudioReferences < 1) {
            uint32_t bank;
            for (bank = 1; bank < 8; ++bank) {
                sondExecuteAICACommand(0x11a0, bank, 0);
                sondExecuteAICACommand(0x3a0, bank, 0);
            }
        }
    } else {
        if (g_notebookAudioReferences < 1) {
            uint32_t bank;
            sondExecuteAICACommand(0x400a0, 0, 0);
            sondExecuteAICACommand(0x1100a0, 0, 0);
            for (bank = 1; bank < 8; ++bank) {
                sondExecuteAICACommand(0x2a0, bank, 0);
                sondExecuteAICACommand(0x11a0, bank, -64);
            }
        }
        g_notebookAudioReferences = ((int32_t)(((uint32_t)(g_notebookAudioReferences)) + 1U));
    }
}

bool SOND_CalculatePan(int32_t *pan, int32_t cameraYaw, const Vector3 *source, const Vector3 *listener) {
    int32_t centered;
    bool folded = false;
    const uint32_t direction = Shenmue_Atan2Fixed(source->x - listener->x, source->z - listener->z);
    uint32_t relative = direction - ((uint32_t)(cameraYaw)) + 0x4000U;
    if (((int16_t)(relative)) < 0) {
        relative = ~relative;
        folded = true;
    }
    centered = ((int16_t)(relative - 0x4000U));
    centered = -(centered * 40 / 0x4000);
    *pan = centered;
    return folded;
}

void Execute3DSoundCommand(uint32_t command, uint32_t bank, const Vector3 *position, float minimumDistance, float fadeDistance, uint32_t releaseVolume) {
    int32_t pan;
    int32_t volume;
    float distance;
    int32_t sustained;
    int32_t cameraYaw;
    Vector3 listener;
    if (command == UINT32_MAX)
        sustained = 2;
    else
        sustained = 0;
    cameraYaw = -ReturnCurrentFixed16Angle();
    navGetPlayerPosition(&listener);
    distance = CalculatePlanarDistanceBetweenPoints(&listener, position);
    if (minimumDistance > distance) {
        volume = 127;
    } else {
        const float limit = minimumDistance + fadeDistance;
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
        sondExecuteAICACommand(0x10a5U, bank, volume);
        if (volume) {
            sondExecuteAICACommand(0x20a5U, bank, pan);
            sondExecuteAICACommand(0xa6U, bank, ((int32_t)(releaseVolume)));
        }
    } else {
        sondExecuteAICACommand(0x27b0U, bank, volume);
        sondExecuteAICACommand(0x2ab0U, bank, pan);
        sondExecuteAICACommand(command, 0, 0);
        sondExecuteAICACommand(0x2ab0U, bank, 0);
        sondExecuteAICACommand(0x27b0U, bank, 127);
    }
}

uint32_t COLS_GetSoundMaterialAt(float x, float z) {
    uint32_t material;
    Vector3 point;
    point.x = x;
    point.y = 0.0f;
    point.z = z;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&(point), &(point));
        Matrix4x4_Pop(1);
    }
    material = 0;
    if (g_activeMapQuerySet)
        COLS_FindPointRecord(&material, &point, 4, nullptr, g_activeMapQuerySet->sound, g_activeMapQuerySet->soundSize, 1);
    return material;
}

void Shenmue_ExecuteAicaCommand(uint32_t command, Character *character) {
    Vector3 position;
    uint16_t material;
    uint32_t variation;
    const StepWork *step;
    command &= 0x7fffffU;
    step = ((const StepWork *)(GetHeapMemoryForMODL(character, COMPONENT_STEP)));
    if (!step || !step->enabled)
        return;

    MOTI_GetCurrentRootPosition(MOTN_getMOTM(character), &position);
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    material = ((uint16_t)(COLS_GetSoundMaterialAt(position.x, position.z)));
    if (!material)
        material = ((uint16_t)(((int8_t)(step->mode))));
    variation = command == 6U || command == 7U ? 3U : RandomInt() % 3U;
    sondExecuteAICACommand(kFootstepSoundCommands[material] + (variation << 16), 0, 0);
}

void SNDWrapper(uint32_t command, uint32_t mode, Character *character) {
    if (command >= 0xffffffU) {
        Shenmue_ExecuteAicaCommand(command, character);
    } else if (mode == 4) {
        Vector3 position;
        CHAR_GetPosition(character, &position);
        Execute3DSoundCommand(command, g_sceneId == 80 ? 2U : 4U, &position, 2.0f, 20.0f, 0);
    } else {
        sondExecuteAICACommand(command, 0, 0);
    }
}

void ProcessAmbientSoundEffects() {
    int32_t minutes;
    int32_t profile;
    int32_t nextProfile;
    float profileMinutes;
    int32_t cameraYaw;
    Vector3 listener;
    int32_t channel;
    AmbientSoundEntry *entry = ((AmbientSoundEntry *)(g_pAMB1));
    GameDateTime time;
    shenGetCurrentDateTime(&time);
    minutes = ((int8_t)(time.minutes));
    profile = 2 * ((int8_t)(time.hours)) + minutes / 30 - 14;
    if (profile < 0)
        profile = 33;
    nextProfile = profile + 1;
    if (nextProfile > 33)
        nextProfile = 33;
    profileMinutes = ((float)(minutes >= 30 ? minutes - 30 : minutes));
    cameraYaw = -ReturnCurrentFixed16Angle();

    if (navIsNavigationControlBlocked())
        navGetPlayerPosition(&listener);
    else
        CAME_GetEyePosition(&listener);
    for (channel = 1; channel <= 16; ++channel, ++entry) {
        float dx;
        float dz;
        float distance;
        float volume;
        bool folded;
        int32_t pan;
        int32_t target;
        if (!entry->active)
            continue;
        dx = listener.x - entry->position->x;
        dz = listener.z - entry->position->z;
        distance = SHEN_SQRT(dx * dx + dz * dz);

        if (distance > entry->minimumDistance + entry->fadeDistance)
            volume = 0.0f;
        else if (entry->minimumDistance > distance)
            volume = 127.0f;
        else
            volume = (127.0f / entry->fadeDistance) * ((entry->fadeDistance - distance) + entry->minimumDistance);
        if (volume != 0.0f) {
            const float first = entry->halfHourVolume[profile];
            const float difference = (entry->halfHourVolume[nextProfile] - first) * profileMinutes;
            volume *= SHEN_FMA(0.033329997f, difference, first);
            if (volume != 0.0f && entry->weatherMode > 0) {
                float weather = WEXE_GetCloudIntensity();
                if (entry->weatherMode > 1) {
                    weather += WEXE_GetRainIntensity();
                    weather += WEXE_GetSnowIntensity();
                    weather *= 0.5f;
                }
                volume -= weather * volume;
            }
        }
        folded = false;

        if (!entry->fixedPan && volume != 0.0f) {
            folded = SOND_CalculatePan(&pan, cameraYaw, entry->position, &listener);
            if (pan != entry->currentPan) {
                ExecuteAicaCommand2Ch(1, ((uint32_t)(channel)), 0xab0U, pan);
                entry->currentPan = pan;
            }
        }
        if (folded && volume != 0.0f)
            volume *= SHEN_FMA(((float)(pan)) / 40.0f, 1.0f - entry->spatialBlend, entry->spatialBlend);
        target = ((int32_t)(volume));
        if (target != entry->currentVolume) {
            ExecuteAicaCommand2Ch(1, ((uint32_t)(channel)), 0x7b0U, target);
            entry->currentVolume = target;
        }
    }
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void ConfigureAmbientSound(int32_t index, int32_t value, const void *source, float minimumDistance, float fadeDistance, float spatialBlend,
    uint32_t weatherMode, const void *halfHourVolume) {
    AmbientSoundEntry *entry = &(((AmbientSoundEntry *)(g_pAMB1))[index - 1]);
    entry->active = 1;
    entry->fixedPan = value;
    entry->position = ((const Vector3 *)(source));
    entry->minimumDistance = minimumDistance;
    entry->fadeDistance = fadeDistance;
    entry->spatialBlend = spatialBlend;
    entry->weatherMode = ((int32_t)(weatherMode));
    entry->halfHourVolume = ((const float *)(halfHourVolume));
}

#endif

