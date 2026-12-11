#include "shenmue_dc.h"
#include "s1/task/scen/retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/pack_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/came_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/file_loader_dc.h"
#include <stdio.h>
#include <string.h>

ScenarioSequence *g_pSCNC = nullptr;
SHEN_ARRAY(ScenarioTrackSlot, 70, g_SCNCTrackSlots) = SHEN_ZERO;
int32_t g_sequenceCameraKeyCount = 0;
const float *g_sequenceCameraKeyTimes = nullptr;

void SCNC_ResetActorMotionState() {
    if (g_pSCNC) {
        g_pSCNC->dialogueFrames = 0;
        g_pSCNC->retained48 = 0;
        g_pSCNC->dialogueCharacter = nullptr;
    }
}

ScenarioSequence *ASEQ_SCNC_Init(Task *task) {
    ScenarioSequence *const sequence = ((ScenarioSequence *)(HLib_AllocHeapMemBlock(sizeof(ScenarioSequence), SHEN_NAME_VALUE(TASK_SCNC))));
    g_pSCNC = sequence;
    sequence->header.scenarioTask = task;
    sequence->header.active = 0;
    sequence->header.pendingTrackSwitch = 0;
    sequence->header.needsNextFrame = 0;
    sequence->header.currentTrackIndex = -9999;
    sequence->delayFrames = 0;
    sequence->delayLatched = 0;
    sequence->frameStatus = 0;
    sequence->dialogueFrames = 0;
    sequence->retained48 = 0;
    sequence->dialogueCharacter = nullptr;
    memset(sequence->soundAngleTimers, 0, sizeof(sequence->soundAngleTimers));
    return sequence;
}

void SCNC_FadeTrackVoices(ScenarioSequence *sequence) {
    if (sequence && sequence->header.active == 1) {
        CVWK_FadeVoices(nullptr, 20);
        SCNT_DisableSubtitles(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask);
    }
}

void SCNC_Disable() {
    if (g_pSCNC)
        g_pSCNC->header.active = 0;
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

uint32_t SCNC_GetActiveFrameStatus() {
    return g_pSCNC && g_pSCNC->header.active == 1 ? g_pSCNC->frameStatus : 0;
}

void SCNC_ClearTrackSlot(int32_t index) {
    const int16_t offset = ((int16_t)(((uint16_t)(((uint32_t)(index)) * sizeof(ScenarioTrackSlot)))));
    ScenarioTrackSlot *slot = ((ScenarioTrackSlot *)(((SHEN_BYTE *)((&g_SCNCTrackSlots[0]))) + offset));
    slot->fileBlock = nullptr;
    slot->track = nullptr;
    slot->movementPayload = nullptr;
    slot->loaded = 0;
    slot->enabled = 0;
}

void ASEQ_InitCameraTrackPointers(const void *chunk) {
    int32_t index;
    const uint32_t *cursor;
    for (index = 0; index < 70; ++index)
        SCNC_ClearTrackSlot(index);
    if (!chunk)
        return;
    cursor = ((const uint32_t *)(chunk)) + 2;
    index = 0;
    while (cursor[0] == SHEN_NAME_VALUE(SCNC_TRCK)) {
        const int16_t offset = ((int16_t)(((uint16_t)(((uint32_t)(index)) * sizeof(ScenarioTrackSlot)))));
        ScenarioTrackSlot *slot = ((ScenarioTrackSlot *)(((SHEN_BYTE *)((&g_SCNCTrackSlots[0]))) + offset));
        slot->track = ((uint32_t *)(cursor));
        cursor = ((const uint32_t *)(((uintptr_t)(cursor)) + cursor[1]));
        if (cursor[0] == SHEN_NAME_VALUE(SCNC_MLWD)) {
            slot->movementPayload = ((uint32_t *)(cursor + 2));
            cursor = ((const uint32_t *)(((uintptr_t)(cursor)) + cursor[1]));
        }
        index = ((int16_t)(((uint16_t)(((uint16_t)(index)) + 1U))));
    }
}

void SCNC_ReleaseTrack(int32_t index) {
    const int16_t offset = ((int16_t)(((uint16_t)(((uint32_t)(index)) * sizeof(ScenarioTrackSlot)))));
    ScenarioTrackSlot *slot = ((ScenarioTrackSlot *)(((SHEN_BYTE *)((&g_SCNCTrackSlots[0]))) + offset));
    if (slot->loaded && (g_pSCNC->header.currentTrackIndex != index || g_pSCNC->header.active != 1)) {
        if (!PACK_FindOwnerForAddress(slot->fileBlock))
            HLib_FreeTaskDataDefault(((TaskData *)(slot->fileBlock)));
        SCNC_ClearTrackSlot(((int16_t)(index)));
    }
}

void SCNC_LoadTrack(int32_t index, const char *identifier, const char *packageName) {
    const uint32_t *next;
    char directory[68];
    void *block;
    const int16_t offset = ((int16_t)(((uint16_t)(((uint32_t)(index)) * sizeof(ScenarioTrackSlot)))));
    ScenarioTrackSlot *slot = ((ScenarioTrackSlot *)(((SHEN_BYTE *)((&g_SCNCTrackSlots[0]))) + offset));
    if (slot->track) {
        char warning[68];
        char stars[128];
        char formatted[256];
        sprintf(formatted, "****** Warning : Already set or running authoring data[%d]. ******", ((int)(index)));
        strncpy(warning, formatted, 66);
        warning[66] = 0;
        memset(stars, '*', strlen(warning));
        if (g_pSCNC && g_pSCNC->header.active == 1) {
            SCNC_FadeTrackVoices(g_pSCNC);
            SCNC_StopTrack(g_pSCNC);
        }
        SCNC_ReleaseTrack(index);
    }

    sprintf(directory, "%s", packageName);

    if (!PACK_IsCacheEnabled())
        block = ReadFile(directory, identifier, SHEN_NAME4('S', 'C', 'I', 'F'));
    else if (!packageName || !strlen(packageName))
        block = PACK_GetScenarioTrackData(PACK_FindSlotByName(identifier), index);
    else
        block = LoadFileIntoHeapMem(PACK_FindSlotByName(packageName), identifier, SHEN_NAME4('A', 'U', 'T', 'H'));
    slot->fileBlock = block;
    slot->track = block;
    slot->loaded = 1;
    slot->enabled = 0;
    next = ((const uint32_t *)(((const SHEN_BYTE *)(block)) + ((const uint32_t *)(block))[1]));
    if (next[0] == SHEN_NAME_VALUE(SCNC_MLWD))
        slot->movementPayload = ((uint32_t *)(next + 2));
}

void *SCNC_GetMovementPayload() {
    if (g_pSCNC->header.active != 1)
        return nullptr;
    return ((const ScenarioTrackSlot *)(((const SHEN_BYTE *)((&g_SCNCTrackSlots[0]))) +
               ((int16_t)(g_pSCNC->header.currentTrackIndex * sizeof(ScenarioTrackSlot)))))->movementPayload;
}

#endif
