#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/input_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_constraints_dc.h"
#include "s1/face_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/task/pack_base_dc.h"
#else
#include "s1/task/hplg_retail_dc.h"
#endif
#include "platform/dc/sdk_dc.h"
#include <string.h>
#include <stdio.h>
#include "s1/file_loader_dc.h"
#include "common/float_bits_dc.h"
#include "enhancements/misc_mods_dc.h"

#if SHENMUE_IS_DEMO
ScenarioSequence *g_pSCNC = nullptr;
SHEN_ARRAY(ScenarioTrackSlot, 70, g_SCNCTrackSlots) = SHEN_ZERO;
int32_t g_SCNCSelectedTrackIndex = 0;
int32_t g_sequenceDialogueFrames = 0;
uint32_t g_sequenceDialogueCharacterId = 0;
Character *g_sequenceDialogueCharacter = nullptr;
int32_t g_sequenceSoundAngleTimers[17] = SHEN_ZERO;
int32_t g_sequenceCameraKeyCount = 0;
const float *g_sequenceCameraKeyTimes = nullptr;

uint32_t SCNC_GetDialogueCharacterId() {
    return g_pSCNC && g_pSCNC->header.active == 1 ? g_sequenceDialogueCharacterId : 0;
}

Character *SCNC_GetActiveFrameStatus() {
    return g_pSCNC && g_pSCNC->header.active == 1 ? g_sequenceDialogueCharacter : nullptr;
}

void SCNC_StartTrack(void *track) {
    ScenarioSequence *const sequence = g_pSCNC;
    sequence->header.track = track;
    sequence->header.sequence = SCNC_FindTrackChunk(track, SCNC_ASEQ);
    sequence->header.camera = SCNC_FindTrackChunk(track, SCNC_ACAM);
    sequence->header.movement = SCNC_FindTrackChunk(track, SCNC_AMOV);
    sequence->header.stringData = SCNC_FindTrackChunk(track, SCNC_ASTR);
    sequence->header.lipData = SCNC_FindTrackChunk(track, SCNC_ALIP);
    sequence->sequenceCursor = ((const uint32_t *)(sequence->header.sequence)) + 4;
    sequence->frameIndex = 0;
    sequence->frameCount = ((const int32_t *)(sequence->header.sequence))[3];
    sequence->updateMode = 0;
    memset(sequence->functionSlots, 0, sizeof(*sequence) - offsetof(ScenarioSequence, functionSlots));
    g_sequenceDialogueFrames = 0;
    g_sequenceDialogueCharacterId = 0;
    g_sequenceDialogueCharacter = nullptr;
    g_sequenceCameraKeyCount = 0;
    sequence->header.active = 1;
}

#endif

#if SHENMUE_IS_S1
typedef MotionInformationWork SequenceMotion;
#else
typedef MotionInformationPrefix SequenceMotion;
#endif

int32_t SCNC_AnimatedMovement(int32_t command, const int32_t *parameters, ScenarioActorState *runtime);
int32_t SCNC_PlayDialogue(int32_t command, const int32_t *parameters, ScenarioActorState *runtime);
int32_t SCNC_PlaySound(int32_t command, const int32_t *parameters, ScenarioActorState *runtime);

int32_t SCNC_CameraSnapshot(int32_t unused, const int32_t *unused2, ScenarioActorState *scenarioActorState);

int32_t SCNC_StartCameraTrack(int32_t unused, const int32_t *parameters, ScenarioActorState *scenarioActorState) {
    const uint32_t *keys;
    uint32_t offset;
    const void *state[3];
    const SHEN_BYTE *const camera = ((const SHEN_BYTE *)(g_pSCNC->header.camera));
    offset = ((const uint32_t *)(camera + 16))[parameters[1]];
    keys = ((const uint32_t *)(camera + offset));
    g_sequenceCameraKeyCount = ((int32_t)(keys[1]));
    g_sequenceCameraKeyTimes = ((const float *)(keys + 2));
    state[0] = keys;
    state[1] = nullptr;
    state[2] = nullptr;
    CAME_SetSequenceParameters(3, state);
    SetNewAuthorGameState(8);
    return 0;
}

#if SHENMUE_IS_S1
int32_t SCNC_ApplyFaceMorph(int32_t unused, const int32_t *parameters, ScenarioActorState *scenarioActorState) {
    if (parameters[0]) {
        Character *const character = CHID_Find(g_pSCNC->header.scenarioTask, ((uint32_t)(parameters[0])));
        if (character && MOTM_HasComponent(character))
            FACE_ApplyScriptMorph(character, parameters[1], parameters[2], parameters[3]);
    }
    return 0;
}
#else
int32_t SCNC_ReturnZero_0(int32_t unused, const int32_t *unused2, ScenarioActorState *scenarioActorState);
#endif

const ScenarioSequenceFunction kScenarioSequenceFunctions[7] = {SCNC_CameraSnapshot, SCNC_StartCameraTrack, SCNC_AnimatedMovement, SCNC_AnimateCharacter,
#if SHENMUE_IS_S1
    SCNC_ApplyFaceMorph,
#else
    SCNC_ReturnZero_0,
#endif
    SCNC_PlayDialogue, SCNC_PlaySound};

int32_t SCNC_AnimatedMovement(int32_t command, const int32_t *parameters, ScenarioActorState *runtime) {
    AnimatedMovementSample sample;
    Character *const character = CHID_Find(g_pSCNC->header.scenarioTask, ((uint32_t)(parameters[0])));
    AnimatedMovementCurveWork *const work = &runtime->movementCurves;

    switch (command) {
    case 0: {
        uint32_t offset;
        const float *cursor;
        int32_t axis;
        const SHEN_BYTE *const movement = ((const SHEN_BYTE *)(g_pSCNC->header.movement));
        offset = ((const uint32_t *)(movement + 16))[parameters[1]];
        cursor = ((const float *)(movement + offset));
        for (axis = 0; axis < 9; ++axis) {
            if (axis < 6 || ((const int8_t *)(g_pSCNC->header.sequence))[9] >= 5) {
                work->channels[axis].keyCount = *((const int32_t *)(cursor++));
                work->channels[axis].times = cursor;
                cursor += work->channels[axis].keyCount;
                work->channels[axis].values = cursor;
                cursor += work->channels[axis].keyCount;
                work->channels[axis].slopes = cursor;
                cursor += work->channels[axis].keyCount;
            } else {
                work->channels[axis].keyCount = 0;
                work->channels[axis].times = nullptr;
                work->channels[axis].values = nullptr;
                work->channels[axis].slopes = nullptr;
            }
        }
        runtime->savedPosition.x = work->channels[0].values[0];
        runtime->savedPosition.y = work->channels[1].values[0];
        runtime->savedPosition.z = work->channels[2].values[0];
        runtime->savedRotation.x = ((int32_t)((work->channels[3].values[0] * 8192.0f) / 45.0f)) & 0xffff;
        runtime->savedRotation.y = ((int32_t)((work->channels[4].values[0] * 8192.0f) / 45.0f)) & 0xffff;
        runtime->savedRotation.z = ((int32_t)((work->channels[5].values[0] * 8192.0f) / 45.0f)) & 0xffff;
        if (work->channels[6].keyCount) {
            runtime->savedRoot.x = work->channels[6].values[0];
            runtime->savedRoot.y = work->channels[7].values[0];
            runtime->savedRoot.z = work->channels[8].values[0];
        }
        AllocSPLI_Wrapper_AnimatedMovementCurveWork(work);
        runtime->flags |= 1U;
        runtime->movementDelay = 0;
        AnimatedMoveObject_ReadFCVKey_Internal_AnimatedMovementCurveWork(work, &sample);
        AnimatedMoveObject_ReadFCVKey_Internal_AnimatedMovementCurveWork(work, &sample);
        CHAR_SetLocalPosition(character, &sample.position);
        CHAR_SetLocalRotation(character, &sample.rotation);
        if (work->channels[6].keyCount)
            MOTM_SetLocalTarget(character, 6, &sample.root);
        break;
    }
    case 1:
        if (runtime->movementDelay) {
            --runtime->movementDelay;
            break;
        }
        if (!AnimatedMoveObject_ReadFCVKey_Internal_AnimatedMovementCurveWork(work, &sample))
            return 0;
        runtime->savedPosition.x = sample.position.x;
        runtime->savedPosition.y = sample.position.y;
        runtime->savedPosition.z = sample.position.z;
        runtime->savedRotation.x = sample.rotation.x;
        runtime->savedRotation.y = sample.rotation.y;
        runtime->savedRotation.z = sample.rotation.z;
        runtime->savedRoot.x = sample.root.x;
        runtime->savedRoot.y = sample.root.y;
        runtime->savedRoot.z = sample.root.z;
        CHAR_SetLocalPosition(character, &sample.position);
        CHAR_SetLocalRotation(character, &sample.rotation);
        if (work->channels[6].keyCount)
            MOTM_SetLocalTarget(character, 6, &sample.root);
        break;
    case 2:
        FreeMovementSplines(work);
        runtime->flags &= ~1U;
    default:
        return 0;
    }
    return 1;
}

int32_t ASEQ_CalculateAngle(uint32_t characterId);

int32_t SCNC_PlaySound(int32_t command, const int32_t *parameters, ScenarioActorState *scenarioActorState) {
#if SHENMUE_IS_S1
    int32_t *soundAngleTimers = g_pSCNC->soundAngleTimers;
#else
    int32_t *soundAngleTimers = g_sequenceSoundAngleTimers;
#endif
    if (!command) {
        int32_t channel;
        int32_t bank;
        int32_t volume;
        uint32_t flags;
        int32_t angle;
        if (parameters[1] <= 0)
            return 0;

        if (parameters[3] == -1) {
            flags = ((uint32_t)(parameters[7]));
            volume = parameters[4];
            bank = parameters[5];
            channel = parameters[6];
#if SHENMUE_IS_S1
            if (flags & 4U)
                return 1;
#endif
            if (flags & 2U) {
                angle = ASEQ_CalculateAngle(((uint32_t)(parameters[0])));
                soundAngleTimers[channel] = ((int32_t)(SHEN_DC_BITS_FLOAT(parameters[8]) * 30.0f));
            }
        } else {
            channel = 16;
            flags = 0;
            volume = 127;
            bank = 4;
        }
        sondExecuteAICACommand(((uint32_t)(parameters[1])), 0, 0);
        if (flags & 1U)
            SOND_ExecuteSequenceSoundParameter(bank, channel, 0x7b0, volume);
        if (flags & 2U) {
            SOND_ExecuteSequenceSoundParameter(bank, channel, 0xab0, angle);
            return 1;
        }
        return 0;
    }
    if (command == 1) {
        int32_t angle;
        const int32_t bank = parameters[5];
        const int32_t channel = parameters[6];
        const int32_t previous = soundAngleTimers[channel];
        --soundAngleTimers[channel];
        if (!previous)
            return 0;
        angle = ASEQ_CalculateAngle(((uint32_t)(parameters[0])));
        SOND_ExecuteSequenceSoundParameter(bank, channel, 0xab0, angle);
    }
    return 1;
}

int32_t SCNC_PlayDialogue(int32_t command, const int32_t *parameters, ScenarioActorState *runtime) {
    const SHEN_BYTE *const lipData = ((const SHEN_BYTE *)(g_pSCNC->header.lipData));
    const SHEN_BYTE *const stringData = ((const SHEN_BYTE *)(g_pSCNC->header.stringData));
    if (!command) {
        Character *character;
        int8_t version;
        const float duration = SHEN_DC_BITS_FLOAT(parameters[4]);
#if SHENMUE_IS_S1
        g_pSCNC->dialogueFrames = ((int32_t)(duration * 30.0f));
#else
        g_sequenceDialogueFrames = ((int32_t)(duration * 30.0f));
        g_sequenceDialogueCharacterId = ((uint32_t)(parameters[0]));
#endif
        character = CHID_Find(g_pSCNC->header.scenarioTask, ((uint32_t)(parameters[0])));
#if SHENMUE_IS_S1
        g_pSCNC->dialogueCharacter = character;
#else
        g_sequenceDialogueCharacter = character;
#endif
        if (!character)
            return 0;
        if (parameters[3] > 0) {
            sondExecuteAICACommand(((uint32_t)(parameters[3])), 0, 0);
        } else {
            const char *const path = ((const char *)(stringData + ((const uint32_t *)(stringData + 16))[parameters[1]]));
            const char *const filename = strrchr(path, '/');
            if (filename) {
                char *extension;
                char voice[40];
                strcpy(voice, filename + 1);
                extension = strchr(voice, '.');
                if (extension)
                    *extension = 0;
                if (CVWK_OpenSequenceVoice(voice))
                    return 0;
            }
        }
        runtime->lipDelay = 13;
        version = ((const int8_t *)(g_pSCNC->header.sequence))[9];
        if (version >= 3 && parameters[3] != -1 && ((uint32_t)(parameters[3])) > 0x0c000000U) {
            CVWK_OpenSequenceVoice(((const char *)(((uint32_t)(parameters[3])))));
            runtime->lipDelay = 5;
        }
        version = ((const int8_t *)(g_pSCNC->header.sequence))[9];
        if (version >= 4 && parameters[2] == -1) {
            int32_t count;
            int32_t index;
            if (duration < 0.5f || !parameters[4])
                return 0;
            count = ((int32_t)((duration * 60.0f) / 8.0f));
            if (count > 73)
                count = 73;
            index = 0;
            for (; index < count; ++index) {
                runtime->generatedLipCues[index].viseme = ((int16_t)(((int32_t)(RandomFloat() * 6.0f))));
                runtime->generatedLipCues[index].mode = 2;
                runtime->generatedLipCues[index].durationFrames = 8;
            }
            runtime->generatedLipCues[index].viseme = -1;
            return 1;
        }
        return lipData ? 1 : 0;
    }
    if (command == 1) {
        Character *character;
        const uint8_t previous = runtime->lipDelay;
        runtime->lipDelay = ((uint8_t)(previous - 1U));
        if (previous)
            return 1;
        character = CHID_Find(g_pSCNC->header.scenarioTask, ((uint32_t)(parameters[0])));
        if (character) {
            const void *cues;
            if (parameters[2] != -1)
                cues = lipData + ((const uint32_t *)(lipData + 16))[parameters[2]];
            else
                cues = runtime->generatedLipCues;
            CHAR_SetClipComponent(character, cues);
        }
    }
    return 0;
}

#if SHENMUE_IS_DEMO

void SCNC_FadeTrackVoices(ScenarioSequence *sequence) {
    if (sequence && sequence->header.active == 1) {
        CVWK_FadeVoices(nullptr, 20);
        {
const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCNT_DisableSubtitles(map->scenarioTask);
    
}
}
}

#endif

void SCNC_SaveMotionInterpolationFlags(ScenarioActorState *runtime, SequenceMotion *motion) {
    runtime->savedMotionFlags = 0x80;
    runtime->savedMotionFlags |= ((motion->motionFlags & 0x40U) ? 1U : 0U);
    motion->motionFlags &= ~0x40U;
}

#if SHENMUE_IS_DEMO

ScenarioSequence *ASEQ_SCNC_Init(Task *scenarioTask) {
    ScenarioSequence *const sequence = ((ScenarioSequence *)(HLib_AllocHeapMemBlock(sizeof(ScenarioSequence), TASK_SCNC)));
    g_pSCNC = sequence;
    sequence->header.scenarioTask = scenarioTask;
    sequence->header.active = 0;
    sequence->header.pendingTrackSwitch = 0;
    sequence->header.needsNextFrame = 0;
    sequence->header.currentTrackIndex = -9999;
    sequence->skipRequested = 0;
    sequence->delayFrames = 0;
    sequence->delayLatched = 0;
    return sequence;
}

void SCNC_Disable() {
    if (g_pSCNC)
        g_pSCNC->header.active = 0;
}

void SCNC_RequestAdvance() {
    if (g_pSCNC) {
        g_pSCNC->header.pendingTrackSwitch = 0;
        g_pSCNC->header.needsNextFrame = 1;
        g_pSCNC->skipRequested = 0;
    }
}

int32_t SCNC_GetCurrentActionType() {
    return g_pSCNC ? ((int8_t)(g_pSCNC->header.active)) : 0;
}

int32_t SCNC_GetFrameIndex() {
    return g_pSCNC && g_pSCNC->header.active == 1 ? g_pSCNC->frameIndex : -1;
}

int32_t SCNC_GetActiveFrameCount() {
    return g_pSCNC && g_pSCNC->header.active == 1 ? g_pSCNC->frameCount : -1;
}

void *SCNC_GetMovementPayload() {
    return g_pSCNC->header.active == 1 ? g_SCNCTrackSlots[g_pSCNC->header.currentTrackIndex].movementPayload : nullptr;
}

void SCNC_ClearTrackSlot(int32_t index) {
    ScenarioTrackSlot *slot = &(g_SCNCTrackSlots[index]);
    slot->fileBlock = nullptr;
    slot->track = nullptr;
    slot->movementPayload = nullptr;
    slot->loaded = 0;
}

void SCNC_ReleaseTrack(int32_t index) {
    ScenarioTrackSlot *slot = &(g_SCNCTrackSlots[index]);
    if (slot->loaded && (g_pSCNC->header.currentTrackIndex != index || g_pSCNC->header.active != 1)) {
        if (!PACK_FindOwnerForAddress(slot->fileBlock))
            HLib_FreeTaskDataDefault(((TaskData *)(slot->fileBlock)));
        SCNC_ClearTrackSlot(index);
    }
}

void SCNC_LoadTrack(int32_t index, const char *identifier, const char *packageName) {
    char directory[64];
    void *block;
    ScenarioTrackSlot *slot = &(g_SCNCTrackSlots[index]);
    if (slot->track)
        return;

    sprintf(directory, "%s", packageName);

    if (PACK_IsCacheEnabled())
        block = PACK_GetScenarioTrackData(PACK_FindSlotByName(identifier), index);
    else
        block = ReadFile(directory, identifier, SCNC_SCIF);
    slot->fileBlock = block;
    slot->track = block;
    slot->loaded = 1;
    {
const uint32_t *const chunk = ((const uint32_t *)(((const SHEN_BYTE *)(block)) + ((const uint32_t *)(block))[1]));
    if (chunk[0] == SCNC_MLWD)
        slot->movementPayload = ((uint32_t *)(chunk + 2));

}
}

void ASEQ_InitCameraTrackPointers(const void *chunk) {
    int32_t index;
    uint32_t *cursor;
    for (index = 0; index < 70; ++index)
        SCNC_ClearTrackSlot(index);
    if (!chunk)
        return;
    cursor = ((const uint32_t *)(chunk)) + 2;
    index = 0;
    while (cursor[0] == SCNC_TRCK) {
        g_SCNCTrackSlots[index].track = ((uint32_t *)(cursor));
        cursor = ((const uint32_t *)(((const SHEN_BYTE *)(cursor)) + cursor[1]));
        if (cursor[0] == SCNC_MLWD) {
            g_SCNCTrackSlots[index].movementPayload = ((uint32_t *)(cursor + 2));
            cursor = ((const uint32_t *)(((const SHEN_BYTE *)(cursor)) + cursor[1]));
        }
        ++index;
    }
}

#endif

void SCNC_RestoreMotionInterpolationFlags(ScenarioActorState *runtime, SequenceMotion *motion) {
    if (runtime->savedMotionFlags & 0x80U) {
        if (runtime->savedMotionFlags & 1U)
            motion->motionFlags |= 0x40U;
        else
            motion->motionFlags &= ~0x40U;
        runtime->savedMotionFlags = 0;
    }
}

int32_t SCNC_CameraSnapshot(int32_t unused, const int32_t *unused2, ScenarioActorState *scenarioActorState) {
    Vector3 eye;
    Vector3 target;
    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    return 1;
}

int32_t SCNC_AnimateCharacter(int32_t command, const int32_t *parameters, ScenarioActorState *runtime) {
    Character *const character = CHID_Find(g_pSCNC->header.scenarioTask, ((uint32_t)(parameters[0])));
    SequenceMotion *const motion = MOTN_getMOTM(character);
    Vector3 restored;
    switch (command) {
    case 0: {
        float start;
        float end;
#if SHENMUE_IS_DEMO
        uint32_t first;
        uint32_t last;
#endif
        int8_t version;
        if (runtime->flags & 1U) {
            MOTI_SetRootRotation(motion, &runtime->savedRotation);
        } else {
            const Vector3 position = SHEN_ZERO;
            const Vector3i rotation = SHEN_ZERO;
#if SHENMUE_IS_S1
            const Vector3i *zeroRotation = &rotation;
            CHAR_SetLocalPosition(character, &position);
            CHAR_SetLocalRotation(character, zeroRotation);
            MOTI_SetRootRotation(motion, zeroRotation);
#else
            CHAR_SetLocalPosition(character, &position);
            CHAR_SetLocalRotation(character, &rotation);
            MOTI_SetRootRotation(motion, &rotation);
#endif
            runtime->savedPosition.z = 0.0f;
            runtime->savedPosition.y = 0.0f;
            runtime->savedPosition.x = 0.0f;
        }
        MOTM_SetActive(character, 0);
        MOTI_SetPendingAnimation(motion, ((uint16_t)(parameters[1])));
#if SHENMUE_IS_S1
        motion->scriptStartFrame = 0.0f;
        start = (float)(int32_t)((uint32_t)parameters[2] - 1U);
        motion->forcedFrameTime = start < 0.0f ? start + 4.2949673e+09f : start;
        end = (float)(int32_t)((uint32_t)parameters[3] - 1U);
        motion->scriptEndFrame = end < 0.0f ? end + 4.2949673e+09f : end;
#else
        motion->frameAccumulator = 0.0f;
        first = ((uint32_t)(parameters[2])) - 1U;
        start = ((float)(((int32_t)(first))));
        if (start < 0.0f)
            start += 4.2949673e+09f;
        motion->startFrame = start;
        last = ((uint32_t)(parameters[3])) - 1U;
        end = ((float)(((int32_t)(last))));
        if (end < 0.0f)
            end += 4.2949673e+09f;
        motion->endFrame = end;
#endif
        motion->playbackRate = 1.0f;
        motion->motionFlags |= 0x1000000U;
        version = ((const int8_t *)(g_pSCNC->header.sequence))[9];
        if (version >= 4 && (parameters[4] & 1))
            motion->motionFlags |= 0x80U;
        runtime->animationFrames = ((int16_t)(parameters[3] - parameters[2]));
        runtime->flags |= 6U;
        return 1;
    }
    case 1:
        if (runtime->flags & 4U)
            runtime->flags &= ~4U;
        runtime->animationFrames = ((int16_t)(runtime->animationFrames - 1));
        if (runtime->animationFrames)
            return 1;
        motion->playbackRate = 0.0f;
        break;
    case 2:
        break;
    case 3: {
        MOTM_SetActive(character, 1);
        motion->playbackRate = 1.0f;
        motion->motionFlags &= ~0x1000000U;

#if SHENMUE_IS_S1
        restored.x = motion->rootWorldPosition.x;
        restored.z = motion->rootWorldPosition.z;
#else
        restored.x = motion->currentRootPosition.x;
        restored.z = motion->currentRootPosition.z;
#endif
        restored.y = CHAR_GetLocalY(character);
        CHAR_SetLocalPosition(character, &restored);
        SCNC_RestoreMotionInterpolationFlags(runtime, motion);
        break;
    }
    }
    return 0;
}

#if SHENMUE_IS_DEMO
int32_t SCNC_ReturnZero_0(int32_t unused, const int32_t *unused2, ScenarioActorState *scenarioActorState) {
    return 0;
}
#endif

int32_t ASEQ_CalculateAngle(uint32_t characterId) {
    Vector3 position;
    Vector3 eye;
    int32_t cameraYaw;
    uint32_t yaw;
    uint32_t folded;
    int32_t delta;
    Character *const character = CHID_Find(g_pSCNC->header.scenarioTask, characterId);
    if (!character)
        return 0;

    CAME_GetEyePosition(&eye);
    CHAR_GetLocalPosition(character, &position);
    cameraYaw = -ReturnCurrentFixed16Angle();
#if SHENMUE_IS_S1
    yaw = Shenmue_Atan2NegatedFixed(position.x - eye.x, position.z - eye.z);
#else
    yaw = Shenmue_Atan2Fixed(position.x - eye.x, position.z - eye.z);
#endif
    folded = yaw - ((uint32_t)(cameraYaw)) + 0x4000U;
    if (((int16_t)(folded)) < 0)
        folded = ~folded;
    delta = ((int16_t)(folded - 0x4000U));
    delta = -(delta * 63 / 0x4000);
    return delta;
}

void SCNC_UpdateFunctionSlots(ScenarioSequence *sequence) {
    int32_t index;
    ScenarioSequenceFunctionSlot *slot;
    slot = sequence->functionSlots;
    for (index = 0; index < 70; ++index, ++slot) {
        if (*((int32_t *)(&slot->parameters)) && !slot->function(1, slot->parameters, slot->runtime)) {
            slot->function(2, slot->parameters, slot->runtime);
            slot->parameters = nullptr;
        }
    }
}

void SCNC_StartFunction(int32_t command, const int32_t *parameters) {
    int32_t index;
    ScenarioSequenceFunctionSlot *slot;
    ScenarioSequenceFunctionSlot *replaced = nullptr;
    slot = g_pSCNC->functionSlots;
    for (index = 0; index < 70; ++index, ++slot) {
        if (slot->parameters && slot->command == command && slot->runtime->characterId == ((uint32_t)(parameters[0]))) {
            replaced = slot;
            break;
        }
    }
    slot = g_pSCNC->functionSlots;
    for (index = 0; index < 70; ++index, ++slot) {
        if (!slot->parameters) {
            slot->command = command;
            slot->function = kScenarioSequenceFunctions[command];
            slot->parameters = parameters;
            slot->runtime = SCNC_GetActorState(((uint32_t)(parameters[0])));
            if (!kScenarioSequenceFunctions[command](0, parameters, slot->runtime))
                slot->parameters = nullptr;
            if (replaced)
                replaced->parameters = nullptr;
            return;
        }
    }
}

ScenarioActorState *SCNC_GetActorState(uint32_t characterId) {
    int32_t index;
    ScenarioActorState *state;
    ScenarioSequence *sequence;
#if MATCHING
    *(&sequence) = g_pSCNC;
#else
    sequence = g_pSCNC;
#endif
    state = sequence->actorStates;
    for (index = 0; index < 35; ++index, ++state) {
        if (state->characterId == characterId)
            return state;
    }
    state = sequence->actorStates;
    for (index = 0; index < 35; ++index, ++state) {
        if (!state->characterId) {
            state->characterId = characterId;
            return state;
        }
    }
    return state;
}

void SCNC_ClearFunctionSlots(ScenarioSequence *sequence) {
    int32_t index;
    ScenarioSequenceFunctionSlot *slot;
    ScenarioActorState *runtime;
    uint32_t parameters[1];
    slot = sequence->functionSlots;
    for (index = 0; index < 70; ++index, ++slot) {
        if (slot->parameters) {
            slot->function(2, slot->parameters, slot->runtime);
            slot->parameters = nullptr;
        }
    }
    runtime = sequence->actorStates;
    for (index = 0; index < 35; ++index, ++runtime) {
        if (runtime->flags & 2U) {
            parameters[0] = runtime->characterId;
            SCNC_AnimateCharacter(3, ((const int32_t *)(parameters)), runtime);
        }
    }
}

void SCNC_StopTrack(ScenarioSequence *sequence) {
    if (sequence && sequence->header.active == 1) {
        sequence->header.active = 0;
        g_pSCNC->header.active = 0;
        SCNC_ClearFunctionSlots(sequence);
        CAME_SetRollAngle(0);
    }
}

void SCNC_UpdateActorInterpolation(ScenarioSequence *sequence) {
    int32_t index;
    ScenarioActorState *state;
    int32_t restart = 0;
    float window[2];
    const float *keys;
    if (g_sequenceCameraKeyCount >= 2) {
        window[0] = ((float)(sequence->frameIndex)) / 30.0f;
        window[1] = ((float)(sequence->frameIndex + 1)) / 30.0f;
        window[0] -= 0.016666666f;
        window[1] -= 0.016666666f;
        keys = g_sequenceCameraKeyTimes;
        while (g_sequenceCameraKeyCount >= 2 && window[0] > *keys) {
            if (window[1] > keys[1] && *keys != keys[1])
                restart = 1;
            --g_sequenceCameraKeyCount;
            ++keys;
        }
        g_sequenceCameraKeyTimes = keys;
    }
    state = sequence->actorStates;
    for (index = 0; index < 35; ++index, ++state) {
        if (state->flags & 2U) {
            Character *const character = CHID_Find(sequence->header.scenarioTask, state->characterId);
            SequenceMotion *const motion = MOTN_getMOTM(character);
            if (restart) {
                if (state->flags & 4U)
                    SCNC_SaveMotionInterpolationFlags(state, motion);
                CHAR_ResetAttachedSimulation(character);
            } else {
                SCNC_RestoreMotionInterpolationFlags(state, motion);
            }
        }
    }
}

void SEQ_ParseFrame(ScenarioSequence *sequence) {
    g_pSCNC = sequence;
    if (sequence->header.active == 1) {
#if SHENMUE_IS_S1
        int16_t trackOffset;
        const ScenarioTrackSlot *track;
#endif
        if (!sequence->delayLatched && sequence->delayFrames) {
            --sequence->delayFrames;
            if (!sequence->delayFrames) {
#if SHENMUE_IS_S1
                if (g_pSCNC) {
                    g_pSCNC->header.pendingTrackSwitch = 0;
                    g_pSCNC->header.needsNextFrame = 1;
                }
#else
                SCNC_RequestAdvance();
#endif
                g_pSCNC->delayLatched = 1;
            }
        } else {
            SCNC_AdvanceCurrentTrack(sequence);
        }
#if SHENMUE_IS_S1
        trackOffset = ((int16_t)(((uint16_t)(g_pSCNC->header.currentTrackIndex * sizeof(ScenarioTrackSlot)))));
        track = ((const ScenarioTrackSlot *)(((const SHEN_BYTE *)((&g_SCNCTrackSlots[0]))) + trackOffset));
        if (track->enabled && g_currentSaveProgress && (g_inputState.slots[0].pressedPriority & 0x200) && (g_pSCNC->commandState & 0x200) &&
            g_pSCNC->frameIndex - g_pSCNC->previousCommand < 21)
            g_pSCNC->frameStatus = 1;
#if SHENMUE_DC_MODS
        if (track->enabled && MOD_ENABLED(SkipCutscenes))
            g_pSCNC->frameStatus = 1;
#endif
#else
        if (g_pSCNC->skipRequested && (g_inputState.slots[0].pressedPriority & 0x200) && !g_pSCNC->delayLatched) {
            g_pSCNC->delayFrames = 2;
            CVWK_FadeVoices(nullptr, 20);
            {
const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            SCNT_DisableSubtitles(map->scenarioTask);
        
}
}
#endif
    }
#if SHENMUE_IS_S1
    if (g_inputState.slots[0].pressedPriority) {
        g_pSCNC->commandState = ((int16_t)(g_inputState.slots[0].pressedPriority));
        if (g_inputState.slots[0].pressedPriority & 0x200)
            g_pSCNC->previousCommand = g_pSCNC->frameIndex;
    }
#endif
    if (g_pSCNC->header.pendingTrackSwitch && g_pSCNC->header.currentTrackIndex >= 0) {
        int32_t track;
        g_pSCNC->header.pendingTrackSwitch = 0;
        track = g_pSCNC->header.currentTrackIndex;
        Script_shenSeqUtils(nullptr, &track);
    }
    AnimateObjects();
}

void SCNC_AdvanceCurrentTrack(ScenarioSequence *sequence) {
    int32_t index;
    const ScenarioActorState *state;
    const int32_t hold = CVWK_QuerySequenceHold() | sequence->updateMode;
    state = sequence->actorStates;
    for (index = 0; index < 35; ++index, ++state) {
        if (state->flags & 2U) {
            SequenceMotion *const motion = MOTN_getMOTM(CHID_Find(g_pSCNC->header.scenarioTask, state->characterId));
            if (hold)
                motion->playbackRate = 0.0f;
            else if (state->animationFrames)
                motion->playbackRate = 1.0f;
            else
                motion->playbackRate = 0.0f;
        }
    }
    if (hold) {
        CAME_SetSequenceHold(1);
        return;
    }
    CAME_SetSequenceHold(0);
    ++sequence->frameIndex;
#if SHENMUE_IS_S1
    if (g_pSCNC->dialogueFrames && !--g_pSCNC->dialogueFrames)
        SCNC_ResetActorMotionState();
#else
    if (g_sequenceDialogueFrames && !--g_sequenceDialogueFrames) {
        g_sequenceDialogueFrames = 0;
        g_sequenceDialogueCharacterId = 0;
        g_sequenceDialogueCharacter = nullptr;
    }
#endif
    SCNC_UpdateFunctionSlots(sequence);
    if (*sequence->sequenceCursor <= ((uint32_t)(sequence->frameIndex)))
        sequence->sequenceCursor = SCNC_ParseFrameCommands(((const int8_t *)(sequence->sequenceCursor + 1)));
    SCNC_UpdateActorInterpolation(sequence);
    if (g_pSCNC->header.needsNextFrame) {
        g_pSCNC->header.needsNextFrame = 0;
        sequence->frameIndex = sequence->frameCount + 1;
        SCNC_StopTrack(sequence);
    }
    if (*sequence->sequenceCursor == 0xffffffffU && sequence->frameCount < sequence->frameIndex)
        SCNC_StopTrack(sequence);
}

const uint32_t *SCNC_ParseFrameCommands(const int8_t *instruction) {
    while (*instruction) {
        SCNC_StartFunction(*instruction, ((const int32_t *)(instruction + 4)));
        instruction += (instruction[1] + 1) * 4;
    }
    return ((const uint32_t *)(instruction + 4));
}

#endif
