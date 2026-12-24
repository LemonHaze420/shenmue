#if !defined(__cplusplus) && !defined(SHENMUE_S1_SUBTITLES_HPP)
#define SHENMUE_S1_SUBTITLES_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "s1/screen_space_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#if SHENMUE_IS_DEMO
#pragma pack(push, 4)
struct TrialSubtitleTaskData {
    Task *task;
    OriginalStrip strip;
    float x;
    float y;
    int16_t alpha;
    int16_t fadeStep;
};
#pragma pack(pop)


#define kTrialSubtitleToken ((shen_name)(SHEN_NAME4('S', 'B', 'T', 'T')))
extern int32_t g_trialSubtitleSurface;
Task *TrialSubtitle_Load(const char *filename);
void TrialSubtitle_Idle(TaskData *taskData);
void TrialSubtitle_FadeIn(TaskData *taskData);
void TrialSubtitle_FadeOut(TaskData *taskData);
void TrialSubtitle_Draw(TrialSubtitleTaskData *work);
uint32_t TrialSubtitle_Show(Task *task, float x, float y, int16_t step);
uint32_t TrialSubtitle_Hide(Task *task);
#endif

struct SubtitleStringId {
    uint32_t word0;
    uint32_t word1;
    uint32_t word2;
};


#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

struct CVRSEntry {
    AudioPartition *afs;
    void *fileData;
    char name[24];
};

struct CVRSTable {
    CVRSEntry entries[20];
};





#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct VoiceIndexRecord {
    union {
        char text[12];
        uint32_t words[3];
    } id;
    uint16_t voiceEntry;
    uint16_t subtitleEntry;
    uint32_t subtitleBytes;
};
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
void SEQ_Cleanup();
struct VoiceIndexHeader {
    shen_name signature;
    uint16_t archiveEntries;
    uint16_t voiceRecords;
    SHEN_BYTE retained08[12];
};
struct VoiceIndexRecord {
    union {
        char text[12];
        uint32_t words[3];
    } id;
    uint16_t voiceEntry;
    uint16_t subtitleEntry;
    uint32_t subtitleOffset;
};
struct CVWKSubtitleBlock {
    SHEN_BYTE data[0x800];
    char bank[24];
    uint32_t entry;
    int32_t sector;
    uint32_t pending;
};

#define VOICE_INDEX_DIRECT ((shen_name)(SHEN_NAME4('I', 'D', 'X', '1')))
#define SUBTITLE_READ_PENDING ((shen_name)(SHEN_NAME4('S', 'E', 'G', 'A')))
#define SUBTITLE_JAPANESE_TEXT ((shen_name)(SHEN_NAME4('J', 'T', 'X', 'T')))
#define SUBTITLE_NULL_PARTICIPANT ((shen_name)(SHEN_NAME4('n', 'u', 'l', 'l')))
CVWKRuntimeSlot *CVWK_OpenVoice(const char *identifier, uint32_t participant, uint32_t flags);
CVWKRuntimeSlot *CVWK_OpenVoiceWithFlags(const char *identifier, uint32_t flags);
extern CVRSEntry g_preloadedAudioEntries[2];
extern void *g_preloadedAudioAdfs[2];
#define TASK_CVIX ((shen_name)(SHEN_NAME4('C', 'V', 'I', 'X')))
void BuildAudioBankPath(const char *name, const char *extension, char *directory, char *filename, int32_t scene);
void *LoadAudio(const char *name, int32_t scene, int32_t fromEnd);
void SelectAudio();
void StreamedAudioErrorCallback(void *context, char *message);
PackAdfsWrapper *ReadAudioADFS(const char *name, int32_t scene, int32_t entries, void *buffer);
void ReloadPreloadedAudioPartitions();
void InitializeStreamedAudio();
void ReleaseStreamedAudio();
extern int32_t g_uiLoadedLanguage;
int32_t GetLoadedSubtitleLanguage();
void SetLoadedSubtitleLanguage(int32_t language);
#endif

struct CVWKAudioContext {
    void *sourceVoice;
    void *streamBuffer;
    volatile int32_t volume;
    int32_t pan;
};

struct CVWKRuntimeSlot {
    void *cvfbBlock;
    void (*callback)(CVWKRuntimeSlot *);
    uint32_t sequenceOffset;
    void *fileOrSequence;
    CVWKAudioContext audioContext;
    void *auxiliaryFile;
    uint32_t field24;
    uint32_t participantId;
    int32_t fadeFrame;
    int32_t fadeFrames;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !defined(SHENMUE_TARGET_S1_DC_EU) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    const char *text;
    const char *japaneseText;
    int32_t subtitleEncoding;
#endif
#endif
};

struct CVWK {
    CVWKRuntimeSlot slots[2];
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#define TASK_CVWK ((shen_name)(SHEN_NAME4('C', 'V', 'W', 'K')))
#define TASK_CVBF ((shen_name)(SHEN_NAME4('C', 'V', 'B', 'F')))
#define TASK_CVRS ((shen_name)(SHEN_NAME4('C', 'V', 'R', 'S')))
#define TASK_CVIX ((shen_name)(SHEN_NAME4('C', 'V', 'I', 'X')))
SHEN_INLINE constexpr char kCvrsIndexExtension[] = ".IDX";
SHEN_INLINE constexpr char kCvrsArchiveExtension[] = ".AFS";
#define VOICE_INDEX_LIST ((shen_name)(SHEN_NAME4('I', 'D', 'X', '1')))

extern CVRSTable *g_CVRS;
void CVRS_MakePath(const char *name, const char *extension, char *directory, char *filename);
void CVRS_ReadIndex(const char *name);
int32_t CVRS_CompleteBankLoad(const char *name);
void CVRS_ReleaseBank(const char *name);
int32_t CVRS_BankUtility(int32_t operation, const char *name);
void SEQ_Cleanup();
void CVWK_BeginFade(CVWKRuntimeSlot *slot, int32_t step);
void CVWK_FadeVoices(CVWKRuntimeSlot *slot, int32_t step);
int32_t CVWK_QuerySequenceHold();
VoiceIndexRecord *CVRS_FindVoiceRecord(VoiceIndexRecord *records, int32_t count, const char *identifier);
VoiceIndexRecord *CVRS_FindVoiceInIndexList(SHEN_BYTE *const *indexes, int32_t count, const char *identifier);
int32_t CVWK_TryReuseAuxiliaryBlock(void *buffer, const char *bank, int32_t entry, int32_t sector);
CVWKRuntimeSlot *CVWK_OpenVoice(const char *identifier, uint32_t participant, uint32_t flags);
CVWKRuntimeSlot *CVWK_OpenSequenceVoice(const char *identifier);

extern CVWKRuntimeSlot *g_currentSubtitleSlot;
SHEN_INLINE constexpr uint32_t g_emptyLipClip = 0xffffffff;
void CVWK_CancelStreamingSlots();
void SubtitleAuxLoadCallback(CVWKRuntimeSlot *slot);
void SubtitlePlaybackCallback(CVWKRuntimeSlot *slot);
void SubtitleFadeCallback(CVWKRuntimeSlot *slot);
void FreeSequenceFileHandles(CVWKRuntimeSlot *slot);
void CVWK_ClearParticipantClip(Task *scenario, const void *clip, uint32_t participant);
int32_t CVWK_FinishSubtitlePage(Task *scenario);
void CVWK_SetVolume(CVWKRuntimeSlot *slot, int32_t volume);
void CVWK_SetPan(CVWKRuntimeSlot *slot, int32_t pan);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t CVWK_HasActiveClip();

#define TASK_CVWK ((shen_name)(SHEN_NAME4('C', 'V', 'W', 'K')))
#define TASK_CVBF ((shen_name)(SHEN_NAME4('C', 'V', 'B', 'F')))
#define TASK_CVRS ((shen_name)(SHEN_NAME4('C', 'V', 'R', 'S')))
extern uint32_t g_emptyLipClip;
extern CVRSTable *g_CVRS;
extern CVWKRuntimeSlot *g_currentSubtitleSlot;
extern void *g_sharedVoiceStreamBuffer;
CVWKRuntimeSlot *CVWK_OpenSequenceVoice(const char *identifier);
void *CVRS_FindPreloadedIndex(const char *name);
AudioPartition *CVRS_FindPreloadedPartition(const char *name);
void CVRS_ReadIndex(const char *name);
int32_t CVRS_CompleteBankLoad(const char *name);
void CVRS_ReleaseBank(const char *name);
int32_t CVRS_BankUtility(int32_t operation, const char *name);
void FreeSequenceFileHandles(CVWKRuntimeSlot *slot);
void CVWK_FadeVoices(CVWKRuntimeSlot *slot, int32_t frames);
void CVWK_BeginFade(CVWKRuntimeSlot *slot, int32_t frames);
void SubtitleFadeCallback(CVWKRuntimeSlot *slot);
void CVWK_ClearParticipantClip(Task *scenario, const void *clip, uint32_t participant);
void CVWK_SetVolume(CVWKRuntimeSlot *slot, int32_t volume);
void CVWK_SetPan(CVWKRuntimeSlot *slot, int32_t pan);
VoiceIndexRecord *CVRS_FindVoiceRecord(VoiceIndexRecord *records, int32_t count, const char *identifier);
int32_t CVWK_TryReuseAuxiliaryBlock(void *buffer, const char *bank, int32_t entry, int32_t sector);
void SubtitleAuxLoadCallback(CVWKRuntimeSlot *slot);
void SubtitlePlaybackCallback(CVWKRuntimeSlot *slot);
int32_t CVWK_FinishSubtitlePage(Task *scenario);
#endif

extern CVWK *g_pCVWK;
CVWK *CVWK_Initialize();
void CVWK_SetAudioPauseState(bool paused);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
CVWKRuntimeSlot *ProcessSubtitleFile(const char *voiceId, uint32_t participantId, uint32_t flags, uint32_t *aliasState);
#else
CVWKRuntimeSlot *ProcessSubtitleFile(const char *voiceId, uint32_t participantId SHEN_DEFAULT(0), uint32_t flags SHEN_DEFAULT(1), uint32_t *aliasState SHEN_DEFAULT(nullptr));
#endif
void SEQ_FreeFileHandles(CVWKRuntimeSlot *slot);
void SEQ_ResetSubtitleAudioSlots();
void SEQ_EndActiveScenarioSubtitles();
void shenForceClearCurrentSubtitles(CVWKRuntimeSlot *slot);
void DisableSubtitles();
bool CVWK_IsSlotActive(const CVWKRuntimeSlot *slot);
void AssignReadSubtitleByID(CVWKRuntimeSlot *slot);
void CVWK_StopSlotAudio(CVWKRuntimeSlot *slot);
void SubtitleHoldCallback(CVWKRuntimeSlot *slot);
VoiceIndexRecord *CVRS_FindVoiceInIndexList(SHEN_BYTE *const *indexes, int32_t count, const char *identifier);
void CVWK_ShowSubtitle(Task *scenario, const char *text, uint32_t speakerClass);
void ReadSubtitleByID(Task *scenarioTask, CVWKRuntimeSlot *slot);

uint32_t scntCheckHasParticipant(uint32_t name);

const char *ReadStringFromStringTableById(SHEN_CREF(SubtitleStringId) id);
const char *InitAndRetrieveStringFromID(const char *stringId);
const char *ReadSubtitleStringById(SHEN_CREF(SubtitleStringId) id, bool japaneseAudio);
void ProcessSubtitleText(const char *text);
void ApplySubtitlePresentationClass(uint32_t presentationClass);
const char (*CurrentSubtitleLines(void))[512];

#endif
