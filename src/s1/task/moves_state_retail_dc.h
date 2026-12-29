#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_MOVES_STATE_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_MOVES_STATE_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/math_dc.h"
#include "s1/hlib_dc.h"
#include "s1/screen_space_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#if defined(SHENMUE_S1_SHC)
typedef uint16_t WzogSurfaceId;
#else
typedef int16_t WzogSurfaceId;
#endif

struct MovesHelpRectangle {
    float centreX;
    float x;
    float retained08;
    float retained0c;
    float depth;
    uint32_t colour;
    int16_t width;
    int16_t height;
};

typedef union MovesSelection {
    int16_t selectedMove;
    uint8_t trainingSelections[4];
} MovesSelection;

typedef struct MovesTrainingState {
    SHEN_CONST MovesMenuEntry *trainingTextBank;
    MoveSetRuntimeState *trainingBank;
    float transitionOffset;
    int16_t menuTimer;
    uint8_t shortcutSet;
    int8_t shortcutMove;
    uint8_t selectedTrainingSet;
    int8_t trainingFocusMoveIndex;
    uint8_t menuState;
    uint8_t category;
    MovesSelection u;
    uint8_t trainingFocusFlags[4];
    uint8_t trainingMoveCounts[4];
    uint8_t trainingFocusMoveSet;
    int8_t trainingFocusSelectionMode;
    uint8_t trainingListVisible;
    uint8_t helpPopupState;
    uint8_t menuVisible;
    uint8_t confirmationChoice;
    uint8_t confirmationPhase;
    SHEN_BYTE retained027;
} MovesTrainingState;

typedef struct MovesPreviewState {
    PackModel *previewModelOwner;
    PackModel *groundModelOwner;
    Character *previewCharacter;
    Mt5Object *previewModelNode;
    Mt5Object *groundModelRoot;
    Vector3 previewPosition;
    Matrix4x4 previewMatrix;
    float previewScale;
    float previewScaleStep;
    Vector3i previewRotation;
    int32_t previewCameraYaw;
    int32_t previewRotationActive;
    uint16_t previewAnimation;
    int8_t previewStickX;
    int8_t previewStickY;
    int8_t previewRevealFrames;
    SHEN_BYTE retained081[3];
} MovesPreviewState;

typedef struct MovesListState {
    float listX;
    float listY;
    float listTargetX;
    float listSpeed;
    float backgroundSpeedY;
    float listMarkerX;
    float listMarkerStep;
    uint16_t listPage;
    uint16_t listPageCount;
    uint16_t listScrollDirection;
    int16_t listQueuedScroll;
} MovesListState;

extern uint16_t g_wzogTransitionFlags;
extern MovesListState g_wzogList;
extern PadCaptureEntry *g_wzogPreviousInput;
extern PadCaptureEntry *g_wzogInput;
extern ScreenSpaceParams g_wzogListText;
extern ScreenSpaceParams g_wzogListCommand;
extern ScreenSpaceParams g_wzogListArrow;
extern Task *g_wzogTask;
extern Task *g_wzogPopupTask;
extern int16_t g_wzogMoveIds[64];
extern int16_t g_wzogMoveIndices[64];
extern const uint8_t *g_wzogMoveState[64];
extern int32_t g_wzogSurfaces[23];
extern MovesTrainingState g_wzogTraining;
extern ScreenSpaceParams g_wzogCategorySprite;
extern ScreenSpaceParams g_wzogChoiceSprites[2];
extern ScreenSpaceParams g_wzogPopupTextSprite;
extern ScreenSpaceParams g_wzogBackgroundSprite;
extern ScreenSpaceFillParams g_wzogSelectionBar;
extern MovesHelpRectangle g_wzogHelpRectangle;
extern ScreenSpaceFillParams g_wzogUnderline;
extern ScreenSpaceFillParams g_wzogFooter;
extern ScreenSpaceParams g_wzogMarker;
extern WzogSurfaceId g_wzogPopupSurfaces[3];
extern WzogSurfaceId g_wzogTrainingExtraSurface;
extern WzogSurfaceId g_wzogTrainingCaptions[2];
extern int16_t g_wzogCategorySurfaces[4];
extern int16_t g_wzogSavedHelpToken;
extern uint16_t g_wzogRefreshState;
extern uint16_t g_wzogPopupSavedSicnState;
extern uint16_t g_wzogPendingPopupMoveId;
extern uint16_t g_wzogPendingPopupAnimationSet;
extern uint16_t g_wzogMoveList[64];
extern int16_t g_wzogMoveUsageDelta[64];
extern uint16_t g_wzogUsageCounts[3][20];
extern uint32_t g_wzogPackedStyle;
extern uint32_t g_wzogPackedLayout;
extern uint16_t g_wzogPopupSelection;
extern uint16_t g_wzogPopupItemCount;
extern MovesPreviewState g_wzogPreview;
extern uint8_t g_wzogAnimationSet;
extern uint8_t g_wzogAnimationMode;
extern int8_t g_wzogPopupSoundFrames;
extern int8_t g_wzogRepeatFrames[2];
extern int16_t g_wzogHelpSurfaces[7];
extern ScreenSpaceParams g_wzogHelpTextSprite;
extern int32_t g_wzogSavedCameraState;
extern Vector3 g_wzogSavedEye;
extern Vector3 g_wzogSavedTarget;
void ResetMoveUsageCounts();
void InitializeMovesScreenRuntimeData();
void shenRefreshUI();
void WZOG_FreeHelpSurfaces(int8_t reset);
void FreeMovesListSurfaces(int8_t initializeOnly);
void DestroyForMovesScreen();
void WZOG_ClosePresentation();
void WZOG_SyncTrainingFocus();
void WZOG_SetLanguageScale();
bool WZOG_HasTextureSpace(int32_t width, int32_t height);
void WZOG_PadText(char *text, int16_t columns);
void WZOG_PadAsciiText(char *text, int16_t columns);
uint16_t WZOG_RepeatInput(uint8_t index, uint16_t pressed, uint16_t held);
bool WZOG_CreateListRow(int16_t bank, int16_t ordinal, int16_t index, int16_t mode);
bool WZOG_RebuildList(uint8_t mode);
uint32_t WZOG_InitMoves(int16_t index, int16_t mode, int16_t bank);
void WZOG_UpdateListInput(int8_t mode, uint16_t buttons);
void WZOG_DrawMovesList(void *parameter);
void WZOG_LoadPreview(int16_t bank, int16_t move, int8_t reveal);
void WZOG_UpdatePreview();
void WZOG_UpdateMoveHelp(TaskData *parameter);
void DecodeMoveShortcut(uint8_t shortcut, int8_t *decoded);
void GetMoveShortcutSelection(int16_t *set, int16_t *move);

#endif

#endif
