#include "s1/subtitles_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
#include "s1/adfs_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/file_loader_dc.h"
#endif
#include "s1/player_stats_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/sond_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/save_format_dc.h"
#endif
#if SHENMUE_IS_S1
#include <stdio.h>
#endif
#include <string.h>

#if SHENMUE_IS_S1
int32_t g_uiLoadedLanguage = 0;
CVWK *g_pCVWK = nullptr;
uint32_t g_emptyLipClip = 0xffffffffU;
CVRSEntry g_preloadedAudioEntries[2] = SHEN_ZERO;
void *g_preloadedAudioAdfs[2] = SHEN_ZERO;
CVRSTable *g_CVRS;
CVWKRuntimeSlot *g_currentSubtitleSlot;

CVWK *CVWK_Initialize() {
    CVWKRuntimeSlot *slot;
    int32_t remaining;
    g_pCVWK = ((CVWK *)(HLib_AllocHeapMemBlock(sizeof(CVWK), SHEN_NAME_VALUE(TASK_CVWK))));
    memset(g_pCVWK, 0, sizeof(*g_pCVWK));
    slot = g_pCVWK->slots;
    for (remaining = 2; remaining; --remaining, ++slot) {
        slot->callback = nullptr;
        slot->cvfbBlock = HLib_AllocHeapMemBlock(0x824, SHEN_NAME_VALUE(TASK_CVBF));
        ((CVWKSubtitleBlock *)(slot->cvfbBlock))->sector = -1;
    }
    g_CVRS = ((CVRSTable *)(HLib_AllocHeapMemBlock(sizeof(CVRSTable), SHEN_NAME_VALUE(TASK_CVRS))));
    memset(g_CVRS, 0, sizeof(*g_CVRS));
    SOND_AllocateSharedVoiceBuffer();
    SOND_ResetPartitions();
    g_currentSubtitleSlot = nullptr;
    switch (g_sceneId) {
    case 1:
        CVRS_BankUtility(1, "BGM01");
        CVRS_BankUtility(1, "FREE01");
        break;
    case 2:
        CVRS_BankUtility(1, "BGM02");
        CVRS_BankUtility(1, "FREE02");
        break;
    case 3:
        CVRS_BankUtility(1, "BGM03");
        CVRS_BankUtility(1, "FREE03");
        break;
    case 99:
        CVRS_BankUtility(1, "BGM01");
        break;
    }
    return g_pCVWK;
}

void SelectAudio() {
    char name[12];
    const int32_t scene = g_actNumber;
    if (scene == 99)
        return;
    sprintf(name, "BGM0%d", scene);
    strcpy(g_preloadedAudioEntries[0].name, name);
    g_preloadedAudioEntries[0].fileData = LoadAudio(name, scene, 1);
    g_preloadedAudioAdfs[0] = AllocateADFS(((const uint16_t *)(g_preloadedAudioEntries[0].fileData))[2]);
    sprintf(name, "FREE0%d", scene);
    strcpy(g_preloadedAudioEntries[1].name, name);
    g_preloadedAudioEntries[1].fileData = LoadAudio(name, scene, 1);
    g_preloadedAudioAdfs[1] = AllocateADFS(((const uint16_t *)(g_preloadedAudioEntries[1].fileData))[2]);
}

void ReloadPreloadedAudioPartitions() {
    int32_t index;
    CVRSEntry *entry = g_preloadedAudioEntries;
    void **adfs = g_preloadedAudioAdfs;
    for (index = 0; index < 2; ++index, ++entry) {
        if (!entry->name[0])
            return;
        entry->afs = ((AudioPartition *)(ReadAudioADFS(entry->name, g_actNumber, ((const uint16_t *)(entry->fileData))[2], *adfs++)));
        SOND_PreserveNextPartition();
    }
}

void CVWK_Update(CVWK *work) {
    SEQ_Cleanup();
}

int32_t CVRS_BankUtility(int32_t operation, const char *name) {
    switch (operation) {
    case 1:
        CVRS_ReadIndex(name);
        while (!CVRS_CompleteBankLoad(name)) {
        }
        break;
    case 0:
        CVRS_ReleaseBank(name);
        break;
    case 2:
        CVRS_ReadIndex(name);
        break;
    case 3:
        if (!CVRS_CompleteBankLoad(name))
            return 0;
        break;
    }
    return 1;
}

void CVRS_ReadIndex(const char *name) {
    int32_t remaining = 20;
    void *data;
    CVRSEntry *entry = g_CVRS->entries;
    do {
        if (!entry->name[0])
            break;
        if (!strcmp(entry->name, name))
            return;
        ++entry;
    } while (--remaining);
    strcpy(entry->name, name);
    data = CVRS_FindPreloadedIndex(name);
    if (!data)
        data = LoadAudio(name, g_sceneId, 0);
    entry->fileData = data;
}

void *CVRS_FindPreloadedIndex(const char *name) {
    int32_t remaining = 2;
    const CVRSEntry *entry = g_preloadedAudioEntries;
    do {
        if (!entry->name[0])
            return nullptr;
        if (!strcmp(entry->name, name))
            return entry->fileData;
        ++entry;
    } while (--remaining);
    return nullptr;
}

AudioPartition *CVRS_FindPreloadedPartition(const char *name) {
    int32_t remaining = 2;
    const CVRSEntry *entry = g_preloadedAudioEntries;
    do {
        if (!entry->name[0])
            return nullptr;
        if (!strcmp(entry->name, name)) {
            if (!entry->afs)
                return nullptr;
            return entry->afs;
        }
        ++entry;
    } while (--remaining);
    return nullptr;
}

void *LoadAudio(const char *name, int32_t scene, int32_t fromEnd) {
    uint32_t size;
    void *index;
    char directory[40];
    char filename[16];
    BuildAudioBankPath(name, ".IDX", directory, filename, scene);
    size = ((uint32_t)(shenOpenFile(directory, filename)));
    index = fromEnd ? HLib_AllocMemBlock(size + 12U, SHEN_NAME_VALUE(TASK_CVIX)) : HLib_AllocHeapMemBlock(size + 12U, SHEN_NAME_VALUE(TASK_CVIX));
    shenLoadFile(directory, filename, index, size);
    return index;
}

int32_t CVRS_CompleteBankLoad(const char *name) {
    CVRSEntry *entry = g_CVRS->entries;
    int32_t remaining = 20;
    do {
        if (!strcmp(entry->name, name))
            break;
        ++entry;
    } while (--remaining);
    if (!entry->afs) {
        entry->afs = CVRS_FindPreloadedPartition(name);
        if (!entry->afs)
            entry->afs = ((AudioPartition *)(ReadAudioADFS(name, g_sceneId, ((const uint16_t *)(entry->fileData))[2], nullptr)));
        if (!entry->afs) {
            entry->name[0] = 0;
            HLib_FreeTaskDataDefault(((TaskData *)(entry->fileData)));
        }
    }
    return 1;
}

PackAdfsWrapper *ReadAudioADFS(const char *name, int32_t scene, int32_t entries, void *buffer) {
    char filename[16];
    char directory[40];
    BuildAudioBankPath(name, ".AFS", directory, filename, scene);
    return ReadADFSIntoBuffer(directory, filename, entries, buffer);
}

void BuildAudioBankPath(const char *name, const char *extension, char *directory, char *filename, int32_t scene) {
    char path[40];
    sprintf(path, "SCENE/%02d/STREAM/%s", scene, name);
    {
        char *separator = strrchr(path, '/');
        *separator++ = '\0';
        strcpy(filename, separator);
        strcat(filename, extension);
        strcpy(directory, path);
    }
}

void CVRS_ReleaseBank(const char *name) {
    CVRSEntry *entry = g_CVRS->entries;
    int32_t remaining = 20;
    do {
        if (!strcmp(entry->name, name) && !CVRS_FindPreloadedIndex(name)) {
            FreeADFS(((PackAdfsWrapper *)(entry->afs)));
            entry->afs = nullptr;
            HLib_FreeTaskDataDefault(((TaskData *)(entry->fileData)));
            entry->name[0] = 0;
        }
        ++entry;
    } while (--remaining);
}

#if defined(SHENMUE_TARGET_S1_DC_JP) || SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CVRS_UpdateDirectIndex(int32_t operation, VoiceIndexHeader *index) {
    int32_t remaining;
    VoiceIndexHeader **slot;
    int32_t count;
    int32_t recordCount;
    CVRSEntry *entry;
    VoiceIndexHeader *const requestedIndex = index;
    remaining = 20;
    entry = g_CVRS->entries;
    do {
        if (!strcmp(entry->name, ((const char *)(index->retained08))))
            break;
        ++entry;
    } while (--remaining);
    if (!remaining)
        return;
    slot = ((VoiceIndexHeader **)(((SHEN_BYTE *)(entry->fileData)) + sizeof(VoiceIndexHeader)));
    recordCount = ((const VoiceIndexHeader *)(entry->fileData))->voiceRecords;
    switch (operation) {
    case 1:
        count = recordCount;
        if (count) {
            do {
                if (!*slot) {
                    *slot = requestedIndex;
                    break;
                }
                ++slot;
            } while (--count);
        }
        break;
    case 0:
        count = recordCount;
        if (count) {
            do {
                if (*slot == requestedIndex) {
                    *slot = nullptr;
                    break;
                }
                ++slot;
            } while (--count);
        }
        break;
    }
}
#endif

CVWKRuntimeSlot *CVWK_OpenSequenceVoice(const char *identifier) {
    return CVWK_OpenVoice(identifier, 0, 0);
}

CVWKRuntimeSlot *CVWK_OpenVoiceWithFlags(const char *identifier, uint32_t flags) {
    return CVWK_OpenVoice(identifier, 0, flags);
}

CVWKRuntimeSlot *ProcessSubtitleFile(const char *identifier, uint32_t participant, uint32_t unused, uint32_t *unused2) {
    return CVWK_OpenVoice(identifier, participant, 0);
}

CVWKRuntimeSlot *CVWK_OpenVoice(const char *identifier, uint32_t participant, uint32_t flags) {
    char *cursor;
    int32_t sectorSize;
    int32_t started;
    int32_t count;
    CVRSEntry *bank;
    const VoiceIndexHeader *header;
    VoiceIndexRecord *record;
    int32_t remaining;
    CVWKRuntimeSlot *slot;
    char normalized[12];
    remaining = 20;
    cursor = normalized;
    strncpy(cursor, identifier, sizeof(normalized));
    for (count = 12; count; --count, ++cursor) {
        if (*cursor >= 'a' && *cursor <= 'z')
            *cursor -= 0x20;
    }
    bank = g_CVRS->entries;
    while (remaining) {
        if (bank->name[0]) {
            header = ((const VoiceIndexHeader *)(bank->fileData));
            record = ((VoiceIndexRecord *)(((SHEN_BYTE *)(header)) + sizeof(*header)));
#if defined(SHENMUE_TARGET_S1_DC_JP) || SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
            if (header->signature == VOICE_INDEX_DIRECT)
                record = CVRS_FindVoiceInIndexList(((SHEN_BYTE *const *)(record)), header->voiceRecords, normalized);
            else
                record = CVRS_FindVoiceRecord(record, header->voiceRecords, normalized);
#else
            if (header->signature != VOICE_INDEX_DIRECT)
                record = CVRS_FindVoiceRecord(((VoiceIndexRecord *)(((SHEN_BYTE *)(bank->fileData)) + sizeof(*header))), header->voiceRecords, normalized);
#endif
            if (record)
                break;
        }
        ++bank;
        --remaining;
    }
    if (!remaining)
        return nullptr;
    slot = g_pCVWK->slots;
    remaining = 2;
    for (; remaining; --remaining, ++slot) {
        if (!slot->callback)
            break;
    }
    if (g_currentSubtitleSlot && record->subtitleEntry != 0xffffU)
        SCNT_DisableSubtitles(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask);
    started = remaining ? SOND_StartStream(&slot->audioContext, ((const PackAdfsWrapper *)(bank->afs))->status, record->voiceEntry) : 0;
    if (!started) {
        slot = g_pCVWK->slots;
        remaining = 2;
        for (; remaining; --remaining, ++slot) {
            if (!slot->field24)
                break;
        }
        if (!remaining)
            return nullptr;
        FreeSequenceFileHandles(slot);
        SOND_StartStream(&slot->audioContext, ((const PackAdfsWrapper *)(bank->afs))->status, record->voiceEntry);
    }
    if (record->subtitleEntry != 0xffffU) {
        sectorSize = 0x800;
        if (CVWK_TryReuseAuxiliaryBlock(slot->cvfbBlock, bank->name, record->subtitleEntry, ((int32_t)(record->subtitleOffset)) / sectorSize)) {
            slot->auxiliaryFile = nullptr;
        } else {
            slot->auxiliaryFile = SOND_ReadAuxiliarySector(((const uint32_t *)(bank->afs)), record->subtitleEntry, ((int32_t)(record->subtitleOffset)) / sectorSize,
                                                           slot->cvfbBlock);
            strcpy(((CVWKSubtitleBlock *)(slot->cvfbBlock))->bank, bank->name);
            ((CVWKSubtitleBlock *)(slot->cvfbBlock))->entry = record->subtitleEntry;
            ((CVWKSubtitleBlock *)(slot->cvfbBlock))->sector = ((int32_t)(record->subtitleOffset)) / sectorSize;
            *((shen_name *)(((CVWKSubtitleBlock *)(slot->cvfbBlock))->data)) = SUBTITLE_READ_PENDING;
            ((CVWKSubtitleBlock *)(slot->cvfbBlock))->pending = 1;
        }
        slot->sequenceOffset = record->subtitleOffset & 0x7ffU;
        slot->callback = SubtitleAuxLoadCallback;
    } else {
        slot->sequenceOffset = UINT32_MAX;
        slot->auxiliaryFile = nullptr;
        slot->callback = SubtitlePlaybackCallback;
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !SHENMUE_S1_DC_WESTERN && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        slot->text = nullptr;
        slot->japaneseText = nullptr;
#endif
    }
    if (participant == SHEN_NAME_VALUE(SUBTITLE_NULL_PARTICIPANT))
        participant = 0;
    slot->participantId = participant;
    slot->fileOrSequence = bank;
    slot->field24 = flags;
    if (!((uint8_t)(GetVoicePlaybackEnabled())) && !flags)
        CVWK_SetVolume(slot, -999);
    g_currentSubtitleSlot = slot;
    return slot;
}


#if !defined(SHENMUE_TARGET_S1_DC_JP) && !SHENMUE_S1_DC_WESTERN && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void AssignReadSubtitleByID(CVWKRuntimeSlot *slot) {
    Task *const mapTask = g_mapControlTask;
    if (!slot) {
        CVWKRuntimeSlot *candidate = ((CVWKRuntimeSlot *)(g_pCVWK));
        int32_t remaining;
        SCNT_DisableSubtitles(((const MapControlData *)(HLib_GetTaskDataForTask(mapTask)))->scenarioTask);
        remaining = 2;
        do {
            if (candidate->callback) {
                CVWK_StopSlotAudio(candidate);
                candidate->callback = SubtitleHoldCallback;
            }
            ++candidate;
        } while (--remaining);
    } else {
        CVWKRuntimeSlot *single = slot;
        if (g_currentSubtitleSlot == single)
            SCNT_DisableSubtitles(((const MapControlData *)(HLib_GetTaskDataForTask(mapTask)))->scenarioTask);
        if (single->callback) {
            CVWK_StopSlotAudio(single);
            single->callback = SubtitleHoldCallback;
        }
    }
}
#endif

void shenForceClearCurrentSubtitles(CVWKRuntimeSlot *slot) {
    Task *const mapTask = g_mapControlTask;
    if (!slot) {
        CVWKRuntimeSlot *candidate = ((CVWKRuntimeSlot *)(g_pCVWK));
        int32_t remaining;
        SCNT_DisableSubtitles(((const MapControlData *)(HLib_GetTaskDataForTask(mapTask)))->scenarioTask);
        remaining = 2;
        do {
            if (candidate->callback)
                FreeSequenceFileHandles(candidate);
            ++candidate;
        } while (--remaining);
    } else {
        CVWKRuntimeSlot *single = slot;
        if (g_currentSubtitleSlot == single)
            SCNT_DisableSubtitles(((const MapControlData *)(HLib_GetTaskDataForTask(mapTask)))->scenarioTask);
        if (single->callback)
            FreeSequenceFileHandles(single);
    }
}

void FreeSequenceFileHandles(CVWKRuntimeSlot *slot) {
    SOND_StopStream(&slot->audioContext);
    SOND_CloseAuxiliaryFile(slot->auxiliaryFile);
    if (slot->participantId)
        CVWK_ClearParticipantClip(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, &g_emptyLipClip, slot->participantId);
    slot->auxiliaryFile = nullptr;
    slot->callback = nullptr;
}

#if !defined(SHENMUE_TARGET_S1_DC_JP) && !SHENMUE_S1_DC_WESTERN && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CVWK_StopSlotAudio(CVWKRuntimeSlot *slot) {
    SOND_StopStream(&slot->audioContext);
    if (slot->participantId)
        CVWK_ClearParticipantClip(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, &g_emptyLipClip, slot->participantId);
}
#endif
#endif

void CVWK_SetAudioPauseState(bool paused) {
#if SHENMUE_IS_S1
    if (paused) {
        if (!((uint8_t)(GetVoicePlaybackEnabled()))) {
            CVWKRuntimeSlot *slot = ((CVWKRuntimeSlot *)(g_pCVWK));
            int32_t remaining;
            for (remaining = 2; remaining; --remaining, ++slot) {
                if (slot->callback)
                    FreeSequenceFileHandles(slot);
            }
        }
    } else if (!((uint8_t)(GetVoicePlaybackEnabled()))) {
        Task *const scenario = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask;
        SCNT_DisableSubtitles(scenario);
    }
    (void)paused;
#else
    const bool voicesEnabled = (S1SettingsFlags_Get() & 2U) != 0;
    if (paused) {
        if (!voicesEnabled) {
            int32_t remaining;
            CVWKRuntimeSlot *slot = g_pCVWK->slots;
            for (remaining = 2; remaining; --remaining, ++slot) {
                if (slot->callback)
                    FreeSequenceFileHandles(slot);
            }
        }
    } else if (!voicesEnabled) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCNT_DisableSubtitles(control->scenarioTask);
    }
#endif
}

#if SHENMUE_IS_S1
void CVWK_FadeVoices(CVWKRuntimeSlot *slot, int32_t frames) {
    Task *const mapTask = g_mapControlTask;
    if (!slot) {
        CVWKRuntimeSlot *candidate = ((CVWKRuntimeSlot *)(g_pCVWK));
        int32_t remaining;
        SCNT_DisableSubtitles(((const MapControlData *)(HLib_GetTaskDataForTask(mapTask)))->scenarioTask);
        remaining = 2;
        do {
            if (candidate->callback)
                CVWK_BeginFade(candidate, frames);
            ++candidate;
        } while (--remaining);
    } else {
        CVWKRuntimeSlot *single = slot;
        if (g_currentSubtitleSlot == single)
            SCNT_DisableSubtitles(((const MapControlData *)(HLib_GetTaskDataForTask(mapTask)))->scenarioTask);
        if (single->callback)
            CVWK_BeginFade(single, frames);
    }
}

void CVWK_BeginFade(CVWKRuntimeSlot *slot, int32_t frames) {
    slot->fadeFrames = 200 / frames;
    slot->fadeFrame = 0;
    slot->callback = SubtitleFadeCallback;
}

void SCEN_ReservedDisplayRequest(uint32_t unused, uint32_t unused2, float unused3, float unused4, uint32_t unused5) {
}
#endif

void CVWK_SetVolume(CVWKRuntimeSlot *slot, int32_t volume) {
    if (slot == nullptr) {
        CVWKRuntimeSlot *candidate = ((CVWKRuntimeSlot *)(g_pCVWK));
        int32_t remaining = 2;
        do {
            if (candidate->callback != nullptr)
                SOND_SetStreamVolume(&candidate->audioContext, volume);
            candidate++;
            remaining--;
        } while (remaining);
    } else {
        CVWKRuntimeSlot *single = slot;
        SOND_SetStreamVolume(&single->audioContext, volume);
    }
}

void CVWK_SetPan(CVWKRuntimeSlot *slot, int32_t pan) {
    if (slot == nullptr) {
        CVWKRuntimeSlot *candidate = ((CVWKRuntimeSlot *)(g_pCVWK));
        int32_t remaining = 2;
        do {
            if (candidate->callback != nullptr)
                SOND_SetStreamPan(&candidate->audioContext, pan);
            candidate++;
            remaining--;
        } while (remaining);
    } else {
        CVWKRuntimeSlot *single = slot;
        SOND_SetStreamPan(&single->audioContext, pan);
    }
}

#if SHENMUE_IS_S1
VoiceIndexRecord *CVRS_FindVoiceRecord(VoiceIndexRecord *records, int32_t count, const char *identifier) {
    int32_t remaining;
    strncpy(records[count].id.text, identifier, 12);
    remaining = count;
    for (;;) {
        if (records->id.words[2] == ((const uint32_t *)(identifier))[2] && records->id.words[1] == ((const uint32_t *)(identifier))[1] &&
            records->id.words[0] == ((const uint32_t *)(identifier))[0])
            break;
        ++records;
        --remaining;
    }
    return remaining == 0 ? nullptr : records;
}

#if defined(SHENMUE_TARGET_S1_DC_JP) || SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
VoiceIndexRecord *CVRS_FindVoiceInIndexList(SHEN_BYTE *const *indexes, int32_t count, const char *identifier) {
    if (count) {
        do {
            SHEN_BYTE *const table = *indexes;
            if (table) {
                VoiceIndexRecord *const record = CVRS_FindVoiceRecord(((VoiceIndexRecord *)(table + 20)), *((const uint16_t *)(table + 6)), identifier);
                if (record)
                    return record;
            }
            ++indexes;
        } while (--count);
    }
    return nullptr;
}
#endif
#endif

bool CVWK_IsSlotActive(const CVWKRuntimeSlot *slot) {
    const CVWKRuntimeSlot *candidate = ((CVWKRuntimeSlot *)(g_pCVWK));
    int32_t remaining;
    if (slot)
        return slot->callback != nullptr;
    remaining = 2;
    do {
        if (candidate->callback)
            return true;
        ++candidate;
    } while (--remaining);
    return false;
}

void SEQ_Cleanup() {
    int32_t remaining;
    CVWKRuntimeSlot *slot = g_pCVWK->slots;
    remaining = 2;
    do {
        if (slot->callback)
            slot->callback(slot);
        ++slot;
    } while (--remaining);
}

#if SHENMUE_IS_S1
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !SHENMUE_S1_DC_WESTERN && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t GetLoadedSubtitleLanguage() {
    return g_uiLoadedLanguage;
}

void SetLoadedSubtitleLanguage(int32_t language) {
    g_uiLoadedLanguage = language;
}

#endif
void SubtitleAuxLoadCallback(CVWKRuntimeSlot *slot) {
    Task *scenario;
    const char *text;
    uint32_t *cursor;
    SOND_UpdateStream(&slot->audioContext);
    if (SOND_IsAuxiliaryReadPending(slot->auxiliaryFile))
        return;
    SOND_CloseAuxiliaryFile(slot->auxiliaryFile);
    slot->auxiliaryFile = nullptr;
    if (*((const shen_name *)(slot->cvfbBlock)) != SUBTITLE_READ_PENDING) {
        ((CVWKSubtitleBlock *)(slot->cvfbBlock))->pending = 0;
    } else {
        CVWKSubtitleBlock *const block = ((CVWKSubtitleBlock *)(slot->cvfbBlock));
        slot->auxiliaryFile = SOND_ReadAuxiliarySector(((const uint32_t *)(((const CVRSEntry *)(slot->fileOrSequence))->afs)), block->entry, block->sector, block);
        return;
    }
    scenario = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask;
    cursor = ((uint32_t *)(((SHEN_BYTE *)(slot->cvfbBlock)) + ((slot->sequenceOffset >> 2) << 2)));
    if (!slot->participantId)
        slot->participantId = cursor[1];
    cursor = ((uint32_t *)(((SHEN_BYTE *)(cursor)) + ((cursor[0] >> 2) << 2)));
    text = ((const char *)(cursor + 1));
    if (cursor[0] > 8 || (cursor[0] == 8 && text[0]))
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !SHENMUE_S1_DC_WESTERN && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        slot->text = text;
    else
        slot->text = nullptr;
#else
        SCNT_ShowSubtitleText(scenario, 1, text, scntCheckHasParticipant(slot->participantId) ? 1 : 0);
#endif
    cursor = ((uint32_t *)(((SHEN_BYTE *)(cursor)) + ((cursor[0] >> 2) << 2)));
    if (cursor[0] >= 16)
        CVWK_ClearParticipantClip(scenario, cursor + 1, slot->participantId);
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !SHENMUE_S1_DC_WESTERN && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    cursor = ((uint32_t *)(((SHEN_BYTE *)(cursor)) + ((cursor[0] >> 2) << 2)));
    if (*((const shen_name *)(cursor)) == SUBTITLE_JAPANESE_TEXT)
        slot->japaneseText = ((const char *)(cursor + 2));
    else
        slot->japaneseText = nullptr;
    ReadSubtitleByID(scenario, slot);
#endif
    slot->callback = SubtitlePlaybackCallback;
}

void SubtitlePlaybackCallback(CVWKRuntimeSlot *slot) {
    CVWKRuntimeSlot *const playing = slot;
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !SHENMUE_S1_DC_WESTERN && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    Task *const scenario = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask;
    if (playing->subtitleEncoding != g_uiLoadedLanguage && playing->subtitleEncoding >= 0 && g_currentSubtitleSlot == slot)
        ReadSubtitleByID(scenario, playing);
#else
    Task *scenario;
#endif
    SOND_UpdateStream(&playing->audioContext);
    if (SOND_IsStreamActive(&playing->audioContext))
        return;
    SOND_StopStream(&playing->audioContext);
#if !(!defined(SHENMUE_TARGET_S1_DC_JP) && !SHENMUE_S1_DC_WESTERN && !defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    scenario = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask;
#endif
    if (g_currentSubtitleSlot == slot) {
        if (CVWK_FinishSubtitlePage(scenario))
            return;
        g_currentSubtitleSlot = nullptr;
    }
    if (playing->participantId) {
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !SHENMUE_S1_DC_WESTERN && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        CVWKRuntimeSlot *other = g_pCVWK->slots;
#else
        CVWKRuntimeSlot *other = ((CVWKRuntimeSlot *)(g_pCVWK));
#endif
        int32_t remaining = 2;
        for (; remaining; --remaining, ++other) {
            if (other != playing && other->callback && playing->participantId == other->participantId)
                break;
        }
        if (!remaining)
            CVWK_ClearParticipantClip(scenario, &g_emptyLipClip, playing->participantId);
    }
    playing->callback = nullptr;
}

void SubtitleFadeCallback(CVWKRuntimeSlot *slot) {
    slot->fadeFrame -= slot->fadeFrames;
    if (slot->fadeFrame > -200) {
        if (((uint8_t)(GetVoicePlaybackEnabled()))) {
            CVWK_SetVolume(slot, slot->fadeFrame);
            SOND_UpdateStream(&slot->audioContext);
        }
    } else
        shenForceClearCurrentSubtitles(slot);
}

#if !defined(SHENMUE_TARGET_S1_DC_JP) && !SHENMUE_S1_DC_WESTERN && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SubtitleHoldCallback(CVWKRuntimeSlot *slot) {
    CVWKRuntimeSlot *const hold = slot;
    if (hold->subtitleEncoding != g_uiLoadedLanguage && hold->subtitleEncoding >= 0 && g_currentSubtitleSlot == slot) {
        Task *const scenario = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask;
        SCNT_ForceSubtitleDisplay(scenario);
        ReadSubtitleByID(scenario, hold);
    }
}

#endif
#if defined(SHENMUE_TARGET_S1_DC_JP) || SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CVWK_ClearParticipantClip(Task *scenario, const void *clip, uint32_t participant) {
    Character *const character = CHID_Find(scenario, participant);
    if (!character) {
        uint32_t *ids;
        uint32_t id[1];
        id[0] = participant;
        *(&ids) = id;
        return;
    }
    CHAR_SetClipComponent(character, clip);
}
#else
void CVWK_ClearParticipantClip(Task *scenario, const void *clip, uint32_t participant) {
    Character *const character = CHID_Find(scenario, participant);
    if (character)
        CHAR_SetClipComponent(character, clip);
}
#endif

#if !defined(SHENMUE_TARGET_S1_DC_JP) && !SHENMUE_S1_DC_WESTERN && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void ReadSubtitleByID(Task *scenario, CVWKRuntimeSlot *slot) {
    const char *text;
    slot->subtitleEncoding = g_uiLoadedLanguage;
    text = g_uiLoadedLanguage ? slot->japaneseText : slot->text;
    if (!slot->japaneseText) {
        text = slot->text;
        slot->subtitleEncoding = -1;
    }
    if (text)
        SCNT_ShowSubtitleText(scenario, 1, text, scntCheckHasParticipant(slot->participantId) != 0);
}

#endif
void CVWK_ShowSubtitle(Task *scenario, const char *text, uint32_t speakerClass) {
    SCNT_ShowSubtitleText(scenario, 1, text, speakerClass);
}

int32_t CVWK_FinishSubtitlePage(Task *scenario) {
    if (SCNT_SubtitlePageIsActive(scenario)) {
        SCNT_AdvanceSubtitlePage(scenario);
        return 1;
    } else {
        SCNT_DisableSubtitles(scenario);
        return 0;
    }
}

void CVWK_DisableSubtitles(Task *scenario) {
    SCNT_DisableSubtitles(scenario);
}

int32_t CVWK_TryReuseAuxiliaryBlock(void *buffer, const char *bank, int32_t entry, int32_t sector) {
    int32_t remaining;
    CVWKRuntimeSlot *slot;
    CVWKSubtitleBlock *block = ((CVWKSubtitleBlock *)(buffer));
    if (block->sector == sector && block->entry == ((uint32_t)(entry)) && !strcmp(block->bank, bank))
        return 1;
    slot = g_pCVWK->slots;
    for (remaining = 2; remaining; --remaining, ++slot) {
        const CVWKSubtitleBlock *cached;
        if (slot->cvfbBlock == buffer)
            continue;
        cached = ((const CVWKSubtitleBlock *)(slot->cvfbBlock));
        if (!cached->pending && cached->sector == sector && cached->entry == ((uint32_t)(entry)) && !strcmp(cached->bank, bank)) {
            memcpy(buffer, cached, sizeof(*cached));
            return 1;
        }
    }
    return 0;
}

int32_t CVWK_HasActiveClip() {
    const CVWKRuntimeSlot *slot = ((const CVWKRuntimeSlot *)(g_pCVWK));
    int32_t remaining = 2;
    do {
        if (slot->callback && !(slot->sequenceOffset & 0x80000000U))
            return 1;
        ++slot;
    } while (--remaining);
    return 0;
}

#endif

#endif
