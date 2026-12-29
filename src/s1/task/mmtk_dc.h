#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_MMTK_HPP)
#define SHENMUE_S1_TASK_MMTK_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/model_loader_dc.h"
#endif

#include <stdbool.h>
#include <stdint.h>

#if SHENMUE_IS_DEMO
void MMTK_DrawScriptInstructions();
#endif

enum SHEN_ENUM_CLASS NotebookTaskState SHEN_ENUM_BASE(uint8_t) {
    OpenIdle = 1,
    BeginTurnLeft = 2,
    BeginTurnRight = 3,
    TurnLeftPage = 4,
    TurnRightPage = 5,
    Teardown = 6,
    NotebookTaskState_Opening = 7,
    InactiveClosed = 8,
    NotebookTaskState_Closing = 9
};

struct NotebookTextureEntry {
    int32_t dataOffset;
    uint32_t idLow;
    uint32_t idHigh;
};

struct NotebookPresentationSnapshot {
    NotebookTaskState state SHEN_DEFAULT({NotebookTaskState::InactiveClosed});
    uint16_t currentPage SHEN_DEFAULT({});
    uint16_t lastEntryPage SHEN_DEFAULT({});
    uint32_t openCount SHEN_DEFAULT({});
    uint32_t closeCount SHEN_DEFAULT({});
    uint8_t active SHEN_DEFAULT({});
};

extern uint8_t g_notebookHelpOverrideActive;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
struct UIDrawObject {
    Mt5Object *model;
    Vector3 position;
    Vector3i rotation;
    float scale;
    Vector4 lightColour;
    int32_t lightYaw;
};

struct NotebookWork {
    UIDrawObject draw;
    PackModel *modelOwner;
    Mt5Object *cover;
    Mt5Object *leftStack;
    Mt5Object *turningPage;
    Mt5Object *rightStack;
    Vector4 finalRotation;
    int32_t turnFrameCount;
    int32_t curlFrameLimit;
    int32_t turnFrames;
    int32_t turnAngle;
    int16_t leftPages;
    int16_t rightPages;
    int16_t curlMotionId;
    uint8_t drawEnabled;
    NotebookTaskState state;
    uint8_t open;
    SHEN_BYTE retained71[3];
};

extern NotebookWork g_notebookWork;
extern Mt5Object *g_notebookAnimatedNode;
extern int32_t g_notebookSavedAuthorState;
extern Vector3 g_notebookSavedEye;
extern Vector3 g_notebookSavedTarget;
extern int32_t g_notebookSavedFieldOfView;
extern int32_t g_notebookScriptSession;
extern NotebookTaskState g_notebookState;
extern Mt5Object *g_notebookModel;
extern int16_t g_notebookSpread;
extern uint16_t g_notebookInput;
extern uint16_t g_notebookPreviousInput;
extern uint8_t g_notebookRepeatedInput;
extern float g_notebookRestX;
extern float g_notebookRestZ;
extern uint16_t g_notebookSavedUiState;
extern uint8_t g_notebookSavedSicnPolicy;
#define NOTEBOOK_TEXTURES ((shen_name)(SHEN_NAME4('M', 'E', 'M', 'T')))
#define NOTEBOOK_MODEL ((shen_name)(SHEN_NAME4('M', 'E', 'M', 'O')))
#if SHENMUE_DC_HOST
SHEN_INLINE constexpr float kNotebookStackScale = 0.009f;
SHEN_INLINE constexpr float kNotebookPageLiftForward = 2.0399999e-05f;
SHEN_INLINE constexpr float kNotebookPageLiftStepForward = 3.29e-05f;
SHEN_INLINE constexpr float kNotebookPageLiftBack = 3.9199997e-05f;
#else
#define kNotebookStackScale 0.009f
#define kNotebookPageLiftForward 2.0399999e-05f
#define kNotebookPageLiftStepForward 3.29e-05f
#define kNotebookPageLiftBack 3.9199997e-05f
#endif
void DrawObjectForUI(void *object);
void Notebook_PrepareTurnForward();
void Notebook_LeftSide();
void ProgressPages();
void Notebook_RightSide();
#if SHENMUE_DC_HOST || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
void Notebook_RefreshOpenSpread();
#endif
void TurnToPage(int16_t page);
void UpdatePageAngles();
bool UpdatePageTurnRotation();
extern uint8_t g_notebookManualSession;
#if SHENMUE_DC_HOST || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
extern int32_t g_notebookRefreshPages;
void mmtkRequestPageRefresh();
#endif
int32_t GetNotebookHelpOverrideActive();
extern int32_t g_notebookJinglePending;
extern int32_t g_notebookJingleDelayFrames;
const uint16_t *GetNotebookLineData(int32_t index);
void Notebook_UpdateLastEntryPage(int32_t flag);
void ResetNotebookJingle();
#endif

extern uint16_t g_notebookLastEntryPage;
extern uint16_t g_notebookPersistenceWord;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t GetNotebookPersistence(uint8_t selector);
#endif

extern CVWKRuntimeSlot *g_notebookJingleSubtitle;

extern int32_t g_hudPromptJinguruIconOverrideActive;

extern SHEN_ARRAY(SHEN_BYTE *, 4, g_notebookMemoTextureChunks);

extern SHEN_ARRAY(int32_t, 4, g_notebookMemoSurfaces);

extern int32_t g_notebookRequestedEntryPage;

Task *MMTK_Init();
#if SHENMUE_DC_HOST
void MMTK_ResetForEnqueue();
#endif
void MMTK_Shutdown();
void MMTK_Callback(TaskData *taskData);
void MMTK_Callback_0(TaskData *taskData);
Task *MMTK_GetTask();
PadCaptureEntry *MMTK_GetInputEntry();
bool MMTK_CanOpenFromFreeRoam();

void shenBeginNotebook();
void shenEndNotebook();
void CloseNotebook();
bool ProcessNotebookStates();
void PrepareBothNotebookPages(int16_t page, uint32_t leftTexture, uint32_t rightTexture);
void MMTK_BeginManualSession();

bool MMTK_IsNotebookActive();
bool MMTK_HasScriptSession();

bool MMTK_HasManualSession();
NotebookTaskState MMTK_GetNotebookState();
uint16_t MMTK_GetLastEntryPage();
void MMTK_SetLastEntryPage(uint16_t page);
void MMTK_UpdateEntryForFlag(uint16_t flag);
uint16_t MMTK_GetPersistenceWord();
void MMTK_SetPersistenceWord(uint16_t value);
NotebookPresentationSnapshot MMTK_GetPresentationSnapshot();
#if defined(SHENMUE_NULL_LIBRARY)
#pragma region NullLibrary
const UIDrawObject *MMTK_GetNullNotebookObject();
#pragma endregion
#endif

void MMTK_ScriptMemoToggle(ScenarioContext *context, void *rawParams);

#if SHENMUE_IS_DC && SHENMUE_IS_S1
typedef struct NotebookFlagRecord {
    uint8_t page;
    uint8_t reserved;
    int16_t flags[8];
} NotebookFlagRecord;
#endif

#endif
