#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/subtitles_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/render_callbacks_dc.h"

#include <stdio.h>
#include <string.h>

int32_t g_trialSubtitleSurface = 0;

void TrialSubtitle_Idle(TaskData * unused) {
}

Task *TrialSubtitle_Load(const char *filename) {
    const uint32_t size = ((uint32_t)(shenOpenFile("title", filename)));
    void *const data = HLib_AllocHeapMemBlock(size, kTrialSubtitleToken);
    shenLoadFile("title", filename, data, ((int32_t)(size)));
    LoadSpriteTextureList(data, size, &g_trialSubtitleSurface);
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    {
Task *const task = HLib_EnqueueTaskWithoutParameter(TrialSubtitle_Idle, 8, 10);
    TrialSubtitleTaskData *const work = ((TrialSubtitleTaskData *)(HLib_AllocateTaskData(task, sizeof(TrialSubtitleTaskData))));
    work->task = task;
    return task;

}
}

void TrialSubtitle_Draw(TrialSubtitleTaskData *work) {
    OriginalStrip *strip = &(work->strip);
    strip->flags = 0;
    strip->corner0 = 0xffffffffU;
    strip->vertexCount = 0;
    strip->normalizedY1 = 0.0f;
    strip->normalizedX2 = 0.0f;
    strip->normalizedY2 = 1.0f;
    strip->normalizedX3 = 1.0f;
    strip->normalizedY3 = 0.0f;
    strip->corner0 = (((uint32_t)(((int32_t)(work->alpha)))) << 24) | 0x00ffffffU;
    AdjustAspectRatioMatrix(&(*strip), 5, ((int32_t)(work->x)), ((int32_t)(work->y)), 512, 128, 0);
    strip->flags |= 0x400U;
    SetRenderFlags_UnmapAndDraw_0(&(*strip), g_trialSubtitleSurface, 1.0f);
}

void TrialSubtitle_FadeIn(TaskData *data) {
    TrialSubtitleTaskData *const work = ((TrialSubtitleTaskData *)(data));
    work->alpha = ((int16_t)(work->alpha + work->fadeStep));
    if (work->alpha > 255)
        work->alpha = 255;
    SubmitRenderCallback((RenderCallback)TrialSubtitle_Draw, work);
}

void TrialSubtitle_FadeOut(TaskData *data) {
    TrialSubtitleTaskData *const work = ((TrialSubtitleTaskData *)(data));
    work->alpha = ((int16_t)(work->alpha - work->fadeStep));
    if (work->alpha < 0) {
        work->alpha = 0;
        ReleaseSpriteTexture(g_trialSubtitleSurface);
        {
Task *const task = work->task;
        HLib_FreeTaskDataForTask(task);
        HLib_DestroyTask(task);
    
}
} else {
        SubmitRenderCallback((RenderCallback)TrialSubtitle_Draw, work);
    }
}

uint32_t TrialSubtitle_Show(Task *task, float x, float y, int16_t step) {
    HLib_SetTaskMainCallback(task, TrialSubtitle_FadeIn);
    {
TrialSubtitleTaskData *const work = ((TrialSubtitleTaskData *)(HLib_GetTaskDataForTask(task)));
    work->x = x;
    work->y = y;
    work->alpha = 0;
    work->fadeStep = step;
    return 1;

}
}

uint32_t TrialSubtitle_Hide(Task *task) {
    HLib_SetTaskMainCallback(task, TrialSubtitle_FadeOut);
    return 1;
}

CVWKRuntimeSlot *CVWK_OpenSequenceVoice(const char *identifier) {
    return CVWK_OpenVoice(identifier, 0, 0);
}

CVWK *g_pCVWK = nullptr;
CVWKRuntimeSlot *g_currentSubtitleSlot = nullptr;
CVRSTable *g_CVRS = nullptr;

uint32_t S1SettingsFlags_Get() noexcept;

VoiceIndexRecord *CVRS_FindVoiceRecord(VoiceIndexRecord *records, int32_t count, const char *identifier) {
    int32_t index;
    strncpy(records[count].id.text, identifier, 12);
    index = 0;
    for (;;) {
        if (records->id.words[2] == ((const uint32_t *)(identifier))[2] && records->id.words[1] == ((const uint32_t *)(identifier))[1] &&
            records->id.words[0] == ((const uint32_t *)(identifier))[0])
            break;
        ++records;
        ++index;
    }
    return count <= index ? nullptr : records;
}

VoiceIndexRecord *CVRS_FindVoiceInIndexList(SHEN_BYTE *const *indexes, int32_t count, const char *identifier) {
    int32_t index;
    for (index = 0; index < count; ++index) {
        SHEN_BYTE *const table = indexes[index];
        if (table) {
            const uint16_t records = *((const uint16_t *)(table + 6));
            VoiceIndexRecord *const record = CVRS_FindVoiceRecord(((VoiceIndexRecord *)(table + 20)), records, identifier);
            if (record)
                return record;
        }
    }
    return nullptr;
}

#if SHENMUE_IS_DEMO
int32_t CVRS_ReturnZero_0() {
    return 0;
}
#endif

int32_t CVWK_TryReuseAuxiliaryBlock(void *buffer, const char *bank, int32_t entry, int32_t sector) {
    int32_t index;
    SHEN_BYTE *const bytes = ((SHEN_BYTE *)(buffer));
    const uint32_t *const words = ((const uint32_t *)(buffer));
    if (words[0x207] == ((uint32_t)(sector)) && words[0x206] == ((uint32_t)(entry)) && !strcmp(((const char *)(bytes + 0x800)), bank))
        return 1;
    for (index = 0; index < 2; ++index) {
        const void *const other = g_pCVWK->slots[index].cvfbBlock;
        const uint32_t *const cached = ((const uint32_t *)(other));
        if (other != buffer && !cached[0x208] && cached[0x207] == ((uint32_t)(sector)) && cached[0x206] == ((uint32_t)(entry)) &&
            !strcmp(((const char *)(((const SHEN_BYTE *)(other)) + 0x800)), bank)) {
            memcpy(buffer, other, 0x824);
            return 1;
        }
    }
    return 0;
}

#if SHENMUE_IS_DEMO
void CVWK_NoOp_1() {
}
#endif

CVWKRuntimeSlot *CVWK_OpenVoice(const char *identifier, uint32_t participant, uint32_t flags) {
    int32_t index;
    CVRSEntry *bank;
    VoiceIndexRecord *record;
    int32_t bankIndex;
    CVWKRuntimeSlot *slot;
    char normalized[16];
    strncpy(normalized, identifier, 12);
    for (index = 0; index < 12; ++index) {
        if (normalized[index] >= 'a' && normalized[index] <= 'z')
            normalized[index] -= 0x20;
    }
    bank = g_CVRS->entries;
    record = nullptr;
    bankIndex = 0;
    for (; bankIndex < 20; ++bankIndex) {
        if (bank->name[0]) {
            uint16_t count;
            SHEN_BYTE *const data = ((SHEN_BYTE *)(bank->fileData));
            count = *((const uint16_t *)(data + 6));
            if (*((const uint32_t *)(data)) == VOICE_INDEX_LIST)
                record = CVRS_FindVoiceInIndexList(((SHEN_BYTE *const *)(data + 20)), count, normalized);
            else
                record = CVRS_FindVoiceRecord(((VoiceIndexRecord *)(data + 20)), count, normalized);
            if (record)
                break;
            ++bank;
        }
    }
    if (bankIndex >= 20)
        return nullptr;
    slot = g_pCVWK->slots;
    index = 0;
    while (index < 2 && slot->callback) {
        ++index;
        ++slot;
    }
    if (g_currentSubtitleSlot) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCNT_DisableSubtitles(control->scenarioTask);
    }
    if (index >= 2 || !SOND_StartStream(&slot->audioContext, bank->afs->id, record->voiceEntry)) {
        slot = g_pCVWK->slots;
        index = 0;
        while (index < 2 && slot->field24) {
            ++index;
            ++slot;
        }
        FreeSequenceFileHandles(slot);
        SOND_StartStream(&slot->audioContext, bank->afs->id, record->voiceEntry);
    }
    if (record->subtitleEntry == 0xffffU) {
        slot->auxiliaryFile = nullptr;
        slot->callback = SubtitlePlaybackCallback;
    } else {
        const int32_t sector = ((int32_t)(record->subtitleBytes)) / 0x800;
        if (CVWK_TryReuseAuxiliaryBlock(slot->cvfbBlock, bank->name, record->subtitleEntry, sector)) {
            slot->auxiliaryFile = nullptr;
        } else {
            slot->auxiliaryFile = SOND_ReadAuxiliarySector(((const uint32_t *)(bank->afs)), record->subtitleEntry, sector, slot->cvfbBlock);
            {
SHEN_BYTE *const buffer = ((SHEN_BYTE *)(slot->cvfbBlock));
            strcpy(((char *)(buffer + 0x800)), bank->name);
            {
uint32_t *const words = ((uint32_t *)(slot->cvfbBlock));
            words[0x206] = record->subtitleEntry;
            words[0x207] = ((uint32_t)(sector));
            words[0] = SHEN_NAME4('S', 'E', 'G', 'A');
            words[0x208] = 1;
        
}

}
}
        slot->sequenceOffset = record->subtitleBytes & 0x7ffU;
        slot->callback = SubtitleAuxLoadCallback;
    }
    slot->participantId = participant == SHEN_NAME4('n', 'u', 'l', 'l') ? 0 : participant;
    slot->fileOrSequence = bank;
    slot->field24 = flags;
    if (!(S1SettingsFlags_Get() & 2U) && !flags)
        CVWK_SetVolume(slot, -999);
    g_currentSubtitleSlot = slot;
    return slot;
}

CVWKRuntimeSlot *ProcessSubtitleFile(const char *identifier, uint32_t participant, uint32_t unused, uint32_t * unused1) {
    return CVWK_OpenVoice(identifier, participant, 0);
}

CVWK *CVWK_Initialize() {
    g_pCVWK = ((CVWK *)(HLib_AllocHeapMemBlock(sizeof(CVWK), TASK_CVWK)));
    memset(g_pCVWK, 0, sizeof(*g_pCVWK));
    {
    int32_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < (int32_t)(sizeof(g_pCVWK->slots) / sizeof(g_pCVWK->slots[0])); ++arrayIndex0) {
        CVWKRuntimeSlot *slot = &g_pCVWK->slots[arrayIndex0];

        (*slot).callback = nullptr;
        (*slot).cvfbBlock = HLib_AllocHeapMemBlock(0x824, TASK_CVBF);
        ((int32_t *)((*slot).cvfbBlock))[0x207] = -1;
    
    }
}
    g_CVRS = ((CVRSTable *)(HLib_AllocHeapMemBlock(sizeof(CVRSTable), TASK_CVRS)));
    memset(g_CVRS, 0, sizeof(*g_CVRS));
    SOND_AllocateSharedVoiceBuffer();
    SOND_ResetPartitions();
    g_currentSubtitleSlot = nullptr;
    if (g_sceneId == 1)
        CVRS_BankUtility(1, "BGM00");
    return g_pCVWK;
}

void CVRS_MakePath(const char *name, const char *extension, char *directory, char *filename) {
    char path[40];
    sprintf(path, "SCENE/%02d/STREAM/%s", g_sceneId, name);
    {
char *separator = strrchr(path, '/');
    *separator++ = 0;
    strcpy(filename, separator);
    strcat(filename, extension);
    strcpy(directory, path);

}
}

void CVRS_ReadIndex(const char *name) {
    char directory[40];
    char filename[20];
    uint32_t bytes;
    int32_t index = 0;
    CVRSEntry *entry = g_CVRS->entries;
    while (index < 20 && entry->name[0]) {
        if (!strcmp(entry->name, name))
            return;
        ++index;
        ++entry;
    }
    strcpy(entry->name, name);

    CVRS_MakePath(name, kCvrsIndexExtension, directory, filename);
    bytes = ((uint32_t)(shenOpenFile(directory, filename)));
    {
void *const data = HLib_AllocHeapMemBlock(bytes + 12, TASK_CVIX);
    shenLoadFile(directory, filename, data, bytes);
    entry->fileData = data;

}
}

int32_t CVRS_CompleteBankLoad(const char *name) {
    CVRSEntry *entry = g_CVRS->entries;
    int32_t index = 0;
    while (index < 20 && strcmp(entry->name, name)) {
        ++index;
        ++entry;
    }
    if (!entry->afs) {
        char directory[40];
        char filename[20];
        CVRS_MakePath(name, kCvrsArchiveExtension, directory, filename);
        entry->afs = SOND_LoadPartition(directory, filename, ((const uint16_t *)(entry->fileData))[2]);
        if (!entry->afs) {
            entry->name[0] = 0;
            HLib_FreeTaskDataDefault(((TaskData *)(entry->fileData)));
        }
    }
    return 1;
}

void CVRS_ReleaseBank(const char *name) {
    int32_t index;
    CVRSEntry *const entries = g_CVRS->entries;
    for (index = 0; index < 20; ++index) {
        CVRSEntry *entry = &entries[index];
        if (!strcmp(entry->name, name)) {
            SOND_FreePartition(entry->afs);
            entry->afs = nullptr;
            HLib_FreeTaskDataDefault(((TaskData *)(entry->fileData)));
            entry->name[0] = 0;
        }
    }
}

int32_t CVRS_BankUtility(int32_t operation, const char *name) {
    if (!operation) {
        CVRS_ReleaseBank(name);
    } else if (operation == 1) {
        CVRS_ReadIndex(name);
        while (!CVRS_CompleteBankLoad(name)) {
        }
    } else if (operation == 2) {
        CVRS_ReadIndex(name);
    } else if (operation == 3 && !CVRS_CompleteBankLoad(name)) {
        return 0;
    }
    return 1;
}

void CVWK_BeginFade(CVWKRuntimeSlot *slot, int32_t frames) {
    slot->fadeFrames = 200 / frames;
    slot->fadeFrame = 0;
    slot->callback = SubtitleFadeCallback;
}

void CVWK_FadeVoices(CVWKRuntimeSlot *slot, int32_t frames) {
    CVWKRuntimeSlot *current = g_pCVWK->slots;
    if (!slot) {
        int32_t remaining;
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCNT_DisableSubtitles(control->scenarioTask);
        for (remaining = 2; remaining; --remaining, ++current) {
            if (current->callback)
                CVWK_BeginFade(current, frames);
        }
    } else {
        if (g_currentSubtitleSlot == slot) {
            const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            SCNT_DisableSubtitles(control->scenarioTask);
        }
        if (slot->callback)
            CVWK_BeginFade(slot, frames);
    }
}

void CVWK_CancelStreamingSlots() {
    if (!g_pCVWK)
        return;
    {
    int32_t arrayIndex1;
    for (arrayIndex1 = 0; arrayIndex1 < (int32_t)(sizeof(g_pCVWK->slots) / sizeof(g_pCVWK->slots[0])); ++arrayIndex1) {
        CVWKRuntimeSlot *slot = &g_pCVWK->slots[arrayIndex1];

        if ((*slot).callback == SubtitleAuxLoadCallback || (*slot).callback == SubtitlePlaybackCallback || (*slot).callback == SubtitleFadeCallback) {
            SOND_StopStream(&(*slot).audioContext);
            SOND_CloseAuxiliaryFile((*slot).auxiliaryFile);
            (*slot).auxiliaryFile = nullptr;
            (*slot).callback = nullptr;
        }
    
    }
}
}

void CVWK_ClearParticipantClip(Task *scenario, const void *clip, uint32_t participant) {
    Character *const character = CHID_Find(scenario, participant);
    if (character)
        CHAR_SetClipComponent(character, clip);
}

void FreeSequenceFileHandles(CVWKRuntimeSlot *slot) {
    SOND_StopStream(&slot->audioContext);
    SOND_CloseAuxiliaryFile(slot->auxiliaryFile);
    if (slot->participantId) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        CVWK_ClearParticipantClip(control->scenarioTask, &g_emptyLipClip, slot->participantId);
    }
    slot->auxiliaryFile = nullptr;
    slot->callback = nullptr;
}

void shenForceClearCurrentSubtitles(CVWKRuntimeSlot *slot) {
    CVWK *const work = g_pCVWK;
    if (!slot) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCNT_DisableSubtitles(control->scenarioTask);
        {
            size_t slotIndex;
            for (slotIndex = 0; slotIndex < sizeof(work->slots) / sizeof(work->slots[0]); ++slotIndex) {
                CVWKRuntimeSlot *candidate = &work->slots[slotIndex];
                if (candidate->callback)
                    FreeSequenceFileHandles(candidate);
            }
        }
    } else {
        if (g_currentSubtitleSlot == slot) {
            const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            SCNT_DisableSubtitles(control->scenarioTask);
        }
        if (slot->callback)
            FreeSequenceFileHandles(slot);
    }
}

void SubtitleAuxLoadCallback(CVWKRuntimeSlot *slot) {
    uint32_t *cursor;
    SOND_UpdateStream(&slot->audioContext);
    if (SOND_IsAuxiliaryReadPending(slot->auxiliaryFile))
        return;
    SOND_CloseAuxiliaryFile(slot->auxiliaryFile);
    slot->auxiliaryFile = nullptr;
    {
uint32_t *const buffer = ((uint32_t *)(slot->cvfbBlock));
    if (buffer[0] == SHEN_NAME4('S', 'E', 'G', 'A')) {
        const uint32_t *const partition = *((const uint32_t **)(slot->fileOrSequence));
        slot->auxiliaryFile = SOND_ReadAuxiliarySector(partition, buffer[0x206], buffer[0x207], buffer);
        return;
    }
    buffer[0x208] = 0;
    {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Task *const scenario = control->scenarioTask;
    cursor = ((uint32_t *)(((SHEN_BYTE *)(buffer)) + (slot->sequenceOffset & ~3U)));
    if (!slot->participantId)
        slot->participantId = cursor[1];
    cursor = ((uint32_t *)(((SHEN_BYTE *)(cursor)) + (cursor[0] & ~3U)));
    if (cursor[0] > 8) {
        Character *const participant = CHID_Find(scenario, slot->participantId);
        const MapControlData *const currentControl = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCNT_ShowSubtitleText(scenario, 1, ((const char *)(cursor + 1)), currentControl->ryo == participant);
    }
    cursor = ((uint32_t *)(((SHEN_BYTE *)(cursor)) + (cursor[0] & ~3U)));
    if (cursor[0] > 16)
        CVWK_ClearParticipantClip(scenario, cursor + 1, slot->participantId);
    slot->callback = SubtitlePlaybackCallback;

}

}
}

int32_t CVWK_FinishSubtitlePage(Task *scenario) {
    if (SCNT_SubtitlePageIsActive(scenario)) {
        SCNT_AdvanceSubtitlePage(scenario);
        return 1;
    }
    SCNT_DisableSubtitles(scenario);
    return 0;
}

void SubtitlePlaybackCallback(CVWKRuntimeSlot *slot) {
    SOND_UpdateStream(&slot->audioContext);
    if (SOND_IsStreamActive(&slot->audioContext))
        return;
    SOND_StopStream(&slot->audioContext);
    {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Task *const scenario = control->scenarioTask;
    if (g_currentSubtitleSlot == slot) {
        if (CVWK_FinishSubtitlePage(scenario))
            return;
        g_currentSubtitleSlot = nullptr;
    }
    if (slot->participantId) {
        CVWKRuntimeSlot *candidate = g_pCVWK->slots;
        int32_t remaining = 2;
        while (remaining) {
            if (candidate != slot && candidate->callback && candidate->participantId == slot->participantId)
                break;
            ++candidate;
            --remaining;
        }
        if (!remaining)
            CVWK_ClearParticipantClip(scenario, &g_emptyLipClip, slot->participantId);
    }
    slot->callback = nullptr;

}
}

void SubtitleFadeCallback(CVWKRuntimeSlot *slot) {
    slot->fadeFrame = (int32_t)(((uint32_t)(slot->fadeFrame)) - ((uint32_t)(slot->fadeFrames)));
    if (slot->fadeFrame > -200) {
        if (S1SettingsFlags_Get() & 2U) {
            CVWK_SetVolume(slot, slot->fadeFrame);
            SOND_UpdateStream(&slot->audioContext);
        }
    } else {
        shenForceClearCurrentSubtitles(slot);
    }
}

#endif
