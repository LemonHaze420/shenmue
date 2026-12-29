#include "shenmue_dc.h"
#define NOTEBOOK_TASK_STATE_VALUE(name) name
#define NOTEBOOK_TASK_STATE_PREFIXED(name) NotebookTaskState_##name
#include "s1/task/mmtk_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/input_dc.h"
#include "s1/notebook_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/metk_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/player_control_dc.h"
#include "s1/ui_inventory_dc.h"
#include "s1/initialization_dc.h"
#include "s1/notebook_text_dc.h"
#include "s1/font_dc.h"
#include "s1/pvr_decoder_dc.h"
#include "s1/texture_retail_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/motion_tmnm_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/wind_dc.h"
#if defined(SHENMUE_S1_SHC)
#include "s1/cold_storage_dc.h"
#include "s1/task/scnt_dialogue_dc.h"
#endif
#include "s1/texture_loader_dc.h"
#include "s1/ui_state_retail_dc.h"
#include <mathf.h>
#include <stdio.h>
#include <string.h>
#include "s1/subtitles_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/notebook_flags_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include <stdbool.h>
#include <stdint.h>

NotebookWork g_notebookWork = SHEN_ZERO;
Mt5Object *g_notebookAnimatedNode = nullptr;
int32_t g_notebookSavedAuthorState = 0;
Vector3 g_notebookSavedEye = SHEN_ZERO;
Vector3 g_notebookSavedTarget = SHEN_ZERO;
int32_t g_notebookSavedFieldOfView = 0;
int32_t g_notebookScriptSession = 0;
#define g_notebookModel (g_notebookWork.draw.model)
uint8_t g_notebookManualSession = 0;
int8_t g_notebookSavedHelpToken = 0;
#define g_notebookState (g_notebookWork.state)
int16_t g_notebookSpread = 0;
uint16_t g_notebookInput = 0;
uint16_t g_notebookPreviousInput = 0;
uint8_t g_notebookRepeatedInput = 0;
float g_notebookRestX = 0.0f;
float g_notebookRestZ = 0.0f;
uint16_t g_notebookSavedUiState = 0;
uint8_t g_notebookSavedSicnPolicy = 0;
#if SHENMUE_DC_HOST || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
int32_t g_notebookRefreshPages = 0;
#endif
int32_t g_notebookShowAllLines = 0;
uint16_t g_notebookLastEntryPage = 0;
uint16_t g_notebookPersistenceWord = 0;
uint8_t g_notebookHelpOverrideActive = 0;
CVWKRuntimeSlot *g_notebookJingleSubtitle = nullptr;
int32_t g_notebookJinglePending = 0;
int32_t g_notebookJingleDelayFrames = 0;

extern PadCaptureEntry *g_notebookPadEntry[2];
extern int32_t g_notebookLinesHidden;
int32_t UI_ICONSystemMenuAllowed();
void CVWK_Update(CVWK *work);
void Notebook_RefreshLastEntryPage();

const char *Notebook_GetLineText(int32_t index);
int32_t Notebook_FormatEnglishLine(char *destination, const char *source);
#if (!SHENMUE_DC_HOST && SHENMUE_S1_DC_WESTERN) || (defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP))
void Notebook_PadLine(char *text, int16_t columns);
#else
void Notebook_PadLine(char *text);
#endif
#if SHENMUE_DC_HOST || !SHENMUE_S1_DC_WESTERN
int32_t Notebook_FormatJapaneseLine(char *destination, const char *source);
#endif
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
void Notebook_DrawTextLine(SHEN_BYTE *destination, const char *text, int16_t width, uint16_t colour);
#else
void Notebook_DrawTextLine(SHEN_BYTE *destination, const char *text, int16_t width, uint16_t colour, int32_t language);
#endif
#if defined(SHENMUE_S1_SHC)
SHEN_BYTE *Notebook_GetTextRow(PakChunkHeader *chunk, int16_t offset);
#endif
int32_t Notebook_ReloadTexture(int32_t surface, PakChunkHeader *chunk);

#if SHENMUE_DC_HOST
void MMTK_ResetForEnqueue() {
#else
void EnqueueMETK() {
#endif
    NotebookWork *work;
    int16_t word;
    g_notebookLinesHidden = 0;
    work = &(g_notebookWork);
    work->state = NOTEBOOK_TASK_STATE_VALUE(InactiveClosed);
    work->drawEnabled = 0;
    work->modelOwner = nullptr;
    work->draw.model = nullptr;
    work->cover = nullptr;
    work->leftStack = nullptr;
    work->turningPage = nullptr;
    work->rightStack = nullptr;
    work->finalRotation.z = 0.0f;
    work->curlFrameLimit = 8;
    work->open = 0;
    work->finalRotation.x = 0.0f;
    work->draw.lightColour.x = 2.0f;
    work->draw.lightColour.y = 2.0f;
    work->draw.lightColour.z = 2.0f;
    work->draw.lightColour.w = 2.0f;
    work->draw.lightYaw = 0;
    g_notebookSpread = 0;
    g_notebookScriptSession = 0;
    g_notebookRepeatedInput = 0;
    g_notebookHelpOverrideActive = 0;
    word = g_notebookPersistenceWord;
    if (word)
        Notebook_UpdateLastEntryPage(word);
#if SHENMUE_DC_HOST || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
    g_notebookRefreshPages = 0;
#endif
#if !SHENMUE_DC_HOST
    HLib_EnqueueTaskWithoutParameter(MMTK_Callback, 14, 0);
    HLib_EnqueueTaskWithoutParameter(METK_Callback, 15, 0);
#endif
}

void SetNotebookPersistence(uint16_t page, uint16_t word) {
    g_notebookLastEntryPage = page;
    g_notebookPersistenceWord = word;
}

int32_t GetNotebookPersistence(uint8_t selector) {
    return selector ? ((int16_t)(g_notebookPersistenceWord)) : ((int16_t)(g_notebookLastEntryPage));
}

void Notebook_RefreshLastEntryPage() {
    int16_t word = g_notebookPersistenceWord;
    if (word)
        Notebook_UpdateLastEntryPage(word);
}

#if SHENMUE_DC_HOST || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
void mmtkRequestPageRefresh() {
    if (g_notebookState == NOTEBOOK_TASK_STATE_VALUE(OpenIdle))
        g_notebookRefreshPages = 1;
}
#endif

void CloseNotebook() {
    if (g_notebookModel) {
        shenForceClearCurrentSubtitles(nullptr);
        SOND_ExecuteAICACommand(0x5a0, 4, 0);
        SOND_SetPaused(false);
        g_notebookState = NOTEBOOK_TASK_STATE_PREFIXED(Closing);
        ProcessNotebookStates();
        if (!g_notebookManualSession)
            ProcessNotebookStates();
    }
}

void shenBeginNotebook() {
    if (!g_notebookScriptSession) {
        g_notebookScriptSession = 1;
        g_notebookSavedHelpToken = (int8_t)UI_GetDefaultHelp(1);
        g_notebookHelpOverrideActive = 1;
    }
}

void shenEndNotebook() {
    if (g_notebookScriptSession) {
        int8_t savedHelp;
        SICN_SetUiStateBits(g_notebookSavedUiState, g_notebookSavedSicnPolicy);
        if (g_notebookManualSession && !g_notebookSavedUiState)
            UI_SICNClearAll();
        CloseNotebook();
        g_notebookScriptSession = 0;
        savedHelp = g_notebookSavedHelpToken;
        UI_SetDefaultHelp(savedHelp, 0);
        g_notebookHelpOverrideActive = 0;
    }
}

int32_t GetNotebookHelpOverrideActive() {
    return ((int8_t)(g_notebookHelpOverrideActive));
}

void METK_Callback(TaskData *unused0) {
    if (g_notebookScriptSession && ((uint8_t)(ProcessNotebookStates())))
        shenEndNotebook();
}

void MMTK_Callback(TaskData *unused0) {
    g_notebookPadEntry[0] = AllocateClearedPADCEntry();
    g_notebookManualSession = 0;
    HLib_SetCurrentTaskMainCallback(MMTK_Callback_0);
}

void MMTK_Callback_0(TaskData *unused0) {
    UpdateJinguruSoundAndUIState();
    switch (g_notebookManualSession) {
    case 0:
        if (UI_ICONSystemMenuAllowed() && (PADC_GetInput(MAPCTRL_GetPadCaptureEntry())->pressedPriority & 4U)) {
            SOND_ExecuteAICACommand(0x400ab, 0, 0);
            if (!PADC_IsEntryCaptured(g_notebookPadEntry[0]))
                g_notebookPadEntry[1] = shenUpdateInputsInto(g_notebookPadEntry[0]);
            g_notebookManualSession = 1;
            g_notebookSavedHelpToken = ((int8_t)(UI_GetDefaultHelp(1)));
            g_notebookHelpOverrideActive = 1;
        }
        break;
    case 1:
        if (((uint8_t)(ProcessNotebookStates()))) {
            g_notebookHelpOverrideActive = 0;
            if (PADC_IsEntryCaptured(g_notebookPadEntry[0]))
                shenUpdateInputsInto(g_notebookPadEntry[1]);
            g_notebookManualSession = 0;
            UI_SetDefaultHelp(g_notebookSavedHelpToken, 0);
        }
        break;
    }
    if (g_notebookHelpOverrideActive && ((uint8_t)(ryoGetControlMode())) == 2)
        CHAR_SetDisplacementHandled(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, 1);
}

bool Notebook_ClosePressed() {
    if (g_inputState.slots[0].pressedPriority & 0x204U)
        return true;
    return false;
}

bool Notebook_AbortOpen() {
    int32_t surfaceIndex;
    for (surfaceIndex = 0; surfaceIndex < 4; ++surfaceIndex) {
        if (g_notebookMemoSurfaceIds[surfaceIndex] != -1)
            ReleaseSpriteTexture(g_notebookMemoSurfaceIds[surfaceIndex]);
    }
    HLib_FreeTaskDataDefault(((TaskData *)(g_notebookTextureFile)));
    SOND_ExecuteAICACommand(0x800ab, 0, 0);
    return true;
}

bool ProcessNotebookStates() {
    const InputSlot *input;
    uint16_t pressed;
    NotebookWork *work;
    g_notebookPreviousInput = g_notebookInput;
    input = &g_inputState.slots[0];
    g_notebookInput = input->repeatedPresses;
    pressed = input->pressedPriority;
    work = &g_notebookWork;
    if (!(g_pauseActiveState & 2)) {
        const float stackScale = kNotebookStackScale;
        switch (work->state) {
        case NOTEBOOK_TASK_STATE_VALUE(OpenIdle):
            if ((uint8_t)Notebook_ClosePressed()) {
                work->state = NOTEBOOK_TASK_STATE_PREFIXED(Closing);
                SICN_SetUiStateBits(g_notebookSavedUiState, g_notebookSavedSicnPolicy);
                if (g_notebookManualSession && !g_notebookSavedUiState)
                    UI_SICNClearAll();
                shenForceClearCurrentSubtitles(nullptr);
                SOND_ExecuteAICACommand(0x5a0, 4, 0);
                SOND_SetPaused(false);
            } else if (work->draw.model) {
                CVWK_Update(nullptr);
                if (!CVWK_IsSlotActive(nullptr))
                    CVWK_OpenVoiceWithFlags("MEMO", 1);
#if SHENMUE_DC_HOST || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
                if (g_notebookRefreshPages) {
                    GetLoadedSubtitleLanguage();
                    Notebook_RefreshOpenSpread();
                    g_notebookRefreshPages = 0;
                }
#endif
                if (g_notebookInput & 0x8000U) {
                    if (!work->leftPages) {
                        work->state = NOTEBOOK_TASK_STATE_VALUE(OpenIdle);
                    } else {
                        work->state = NOTEBOOK_TASK_STATE_VALUE(BeginTurnRight);
                        if (g_notebookPreviousInput != g_notebookInput)
                            g_notebookRepeatedInput = 0;
                        else
                            g_notebookRepeatedInput = 1;
                    }
                } else if (g_notebookInput & 0x4000U) {
                    if (work->leftPages == 101) {
                        work->state = NOTEBOOK_TASK_STATE_VALUE(OpenIdle);
                    } else {
                        work->state = NOTEBOOK_TASK_STATE_VALUE(BeginTurnLeft);
                        if (g_notebookPreviousInput != g_notebookInput)
                            g_notebookRepeatedInput = 0;
                        else
                            g_notebookRepeatedInput = 1;
                    }
                } else if (pressed & 0x1000U) {
                    TurnToPage(0);
                } else if (pressed & 0x2000U) {
                    uint8_t page;
                    Notebook_RefreshLastEntryPage();
                    if (((int16_t)(g_notebookLastEntryPage)) < 1)
                        g_notebookLastEntryPage = 0;
                    page = (uint8_t)g_notebookLastEntryPage;
                    TurnToPage(page);
                }
            }
            break;
        case NOTEBOOK_TASK_STATE_VALUE(InactiveClosed): {
            void *file;
            int32_t textureBytes;
            int16_t failed;
            int16_t entry;
            PakChunkHeader *chunk;
            PackModel *model;
            file = UI_LoadFile("model/item", "MEMOTEX.SPR", SHEN_NAME_VALUE(NOTEBOOK_TEXTURES), 0);
            if (!file) {
                SOND_ExecuteAICACommand(0x800ab, 0, 0);
                return true;
            }
            g_notebookTextureFile = file;
            textureBytes = shenOpenFile("model/item", "MEMOTEX.SPR");
            MEMO_LoadPageTextures(file, textureBytes, g_notebookMemoSurfaceIds, g_notebookMemoTextures);
            failed = 0;
            if (g_notebookMemoSurfaceIds[0] == -1)
                failed = 1;
            if (g_notebookMemoSurfaceIds[1] == -1)
                failed = 1;
            if (g_notebookMemoSurfaceIds[2] == -1)
                failed = 1;
            if (g_notebookMemoSurfaceIds[3] == -1)
                failed = 1;
            if (failed)
                return Notebook_AbortOpen();
            chunk = ((PakChunkHeader *)(g_notebookTextureFile));
            for (entry = 0; entry < ((int16_t)(sizeof(g_notebookMemoChunks) / sizeof(g_notebookMemoChunks[0]))); ++entry) {
                g_notebookMemoChunks[entry] = chunk;
                chunk = ((PakChunkHeader *)(((SHEN_BYTE *)(chunk)) + chunk->size));
            }
            file = UI_LoadFile("model/item", "MMA0201G.MT5", SHEN_NAME_VALUE(NOTEBOOK_MODEL), 0);
            if (!file)
                return Notebook_AbortOpen();
            model = MEMO_LoadModel(((PakChunkHeader *)(file)), g_notebookModelTextures, g_notebookStripTextures);
            if (!model) {
                HLib_FreeTaskDataDefault(((TaskData *)(file)));
                return Notebook_AbortOpen();
            }
            {
#if SHENMUE_DC_HOST
                const MapControlData *control;
#else
                Character *ryo;
#endif
                const NotebookTextureBinding *bindings;
                NotebookTextureBinding *copies;
                int16_t index;
                int32_t yaw;
                Vector3 eye;
                uint8_t page;
                work->draw.model = ((Mt5Object *)(model->model));
                work->modelOwner = model;
                g_notebookTextureCount = model->textureCount;
                bindings = g_notebookModelTextures;
                copies = g_notebookModelTextureCopies;
                for (index = 0; index < g_notebookTextureCount; ++index)
                    copies[index] = bindings[index];
                UI_SetDefaultHelp(19, 0);
                g_notebookSavedUiState = ((uint16_t)(UI_SICNQuery(0))) & 0xfdffU;
                g_notebookSavedSicnPolicy = ((uint8_t)(UI_SICNQuery(1)));
                if (UI_SICNQuery(2) & 0xffffU)
                    SICN_SetUiStateBits(0x23, 1);
                else
                    EnqueueSICN(0x23, 1);
                work->open = 1;
                SOND_SetPaused(true);
                SOND_ExecuteAICACommand(0x5a0, 4, -64);
#if SHENMUE_DC_HOST
                control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                if (control->ryo) {
                    g_notebookSavedMotionVisible = CHAR_HasMotionFlags(control->ryo, 3);
                    g_notebookSavedShadowVisible = ccowHasAnyCharaFlags(control->ryo, 0x10);
                    CHAR_SetMotionFlags(control->ryo, 3, 0);
                    CHAR_SetShadowVisible(control->ryo, 0);
                }
#else
                ryo = ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo;
                if (ryo) {
                    g_notebookSavedMotionVisible = CHAR_HasMotionFlags(ryo, 3);
                    g_notebookSavedShadowVisible = CHAR_IsShadowVisible(ryo);
                    CHAR_SetMotionFlags(ryo, 3, 0);
                    CHAR_SetShadowVisible(ryo, 0);
                }
#endif
                g_notebookSavedFieldOfView = CAME_GetFieldOfView();
                CAME_SetFieldOfView(0x2666);
#if SHENMUE_DC_HOST
                WIND_SelectTextFont(control->windTask, 0);
#else
                WIND_SelectTextFont(((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, 0);
#endif
                g_notebookAnimatedNode = work->draw.model->child;
                work->cover = g_notebookAnimatedNode;
                g_notebookAnimatedNode = work->cover->sibling;
                work->turningPage = g_notebookAnimatedNode;
                g_notebookAnimatedNode = work->turningPage->sibling;
                work->rightStack = g_notebookAnimatedNode;
                g_notebookAnimatedNode = work->rightStack->sibling;
                work->leftStack = g_notebookAnimatedNode;
                work->leftStack->scale.x = 0.0f;
                work->leftStack->scale.z = 0.0f;
                work->leftStack->scale.y = 0.0f;
                work->turningPage->scale.x = 0.0f;
                work->turningPage->scale.z = 0.0f;
                work->turningPage->scale.y = 0.0f;
                work->rightStack->scale.x = 1.0f;
                work->rightStack->scale.z = 1.0f;
                work->rightStack->scale.y = 1.0f;
#if SHENMUE_DC_HOST
                yaw = ((int32_t)(0U - ((uint32_t)(CHAR_GetLocalYaw(control->ryo)))));
#else
                yaw = navGetPlayerLocalYaw();
#endif
                work->draw.rotation.x = 0x31c7;
                work->draw.rotation.y = ((int32_t)(0U - ((uint32_t)(yaw))));
                work->draw.rotation.z = 0;
                work->turnAngle = 0;
                work->draw.scale = 1.3f;
                g_notebookSavedAuthorState = CAME_GetAuthorGameState();
                CAME_GetEyePosition(&g_notebookSavedEye);
                CAME_GetTargetPosition(&g_notebookSavedTarget);
                SetNewAuthorGameState(9);

                if (g_notebookManualSession && g_notebookSavedAuthorState == 9) {
                    Vector3 target;
                    if (!SRCH_GetCameraEyeAndTarget(&eye, &target))
                        CAME_GetEyePosition(&eye);
                    yaw = ReturnCurrentFixed16Angle();
                    work->draw.rotation.y = ((int32_t)(0U - ((uint32_t)(yaw))));
                } else {
#if SHENMUE_DC_HOST
                    CHAR_GetLocalPosition(control->ryo, &eye);
#else
                    CHAR_GetPosition(((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo, &eye);
#endif
                    eye.y += 1.6f;
                }
                CAME_SetEyePosition(&eye);
                work->draw.position.x = eye.x;
                work->draw.position.y = eye.y;
                work->draw.position.z = eye.z;
                work->draw.position.x += CalculateFixedSine(yaw) * 0.19999999f;
                work->draw.position.z += -(CalculateFixedCosine(yaw) * 0.19999999f);
                CAME_SetTargetPosition(&work->draw.position);
                work->draw.position.y += 0.005f;
                g_notebookRestX = work->draw.position.x;
                g_notebookRestZ = work->draw.position.z;
                work->finalRotation.x = 0.0f;
                Notebook_RefreshLastEntryPage();
                if (((int16_t)(g_notebookLastEntryPage)) < 1)
                    g_notebookLastEntryPage = 0;
                page = (uint8_t)g_notebookLastEntryPage;
                TurnToPage(page);
                if (!g_notebookScriptSession) {
                    PlayerStatsRuntimeState *const stats = &g_playerStats;
                    if (stats->pages.notebookOpenCount < 0xffff)
                        ++stats->pages.notebookOpenCount;
                }
                g_notebookHelpOverrideActive = 1;
            }
            break;
        }
        case NOTEBOOK_TASK_STATE_PREFIXED(Opening):
            work->drawEnabled = 1;
            work->draw.position.x += CalculateFixedCosine(work->draw.rotation.y) * 0.0018f;
            work->draw.position.z += -(CalculateFixedSine(work->draw.rotation.y) * 0.0018f);
            work->turnAngle += 1456;
            if (work->turnAngle < 0x8000) {
                work->cover->rotation.z = work->turnAngle;
                work->leftStack->rotation.z = work->turnAngle;
            } else {
                work->turnAngle = 0;
                work->cover->rotation.z = 0x8000;
                if (work->leftPages > 0)
                    work->leftStack->rotation.z = 0x8000;
                if (++work->leftPages >= 101)
                    work->leftPages = 101;
                work->state = NOTEBOOK_TASK_STATE_VALUE(OpenIdle);
            }
            break;
        case NOTEBOOK_TASK_STATE_PREFIXED(Closing): {
#if SHENMUE_DC_HOST
            const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            if (control->ryo) {
                CHAR_SetMotionFlags(control->ryo, 3, g_notebookSavedMotionVisible);
                CHAR_SetShadowVisible(control->ryo, g_notebookSavedShadowVisible);
            }
#else
            Character *ryo = ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo;
            if (ryo) {
                CHAR_SetMotionFlags(ryo, 3, g_notebookSavedMotionVisible);
                CHAR_SetShadowVisible(ryo, g_notebookSavedShadowVisible);
            }
#endif
            SetNewAuthorGameState(g_notebookSavedAuthorState);
            CAME_SetEyePosition(&g_notebookSavedEye);
            CAME_SetTargetPosition(&g_notebookSavedTarget);
            CAME_SetFieldOfView(g_notebookSavedFieldOfView);
            work->state = NOTEBOOK_TASK_STATE_VALUE(Teardown);
#if SHENMUE_DC_HOST || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
            g_notebookRefreshPages = 0;
#endif
            break;
        }
        case NOTEBOOK_TASK_STATE_VALUE(Teardown): {
            size_t surfaceIndex;
            const MapControlData *control;
            FreePVR(work->modelOwner);
            work->modelOwner = nullptr;
            work->draw.model = nullptr;
            HLib_FreeTaskDataDefault(((TaskData *)(g_notebookTextureFile)));
            for (surfaceIndex = 0; surfaceIndex < sizeof(g_notebookMemoSurfaceIds) / sizeof(g_notebookMemoSurfaceIds[0]); ++surfaceIndex)
                ReleaseSpriteTexture(g_notebookMemoSurfaceIds[surfaceIndex]);
            work->state = NOTEBOOK_TASK_STATE_VALUE(InactiveClosed);
            work->open = 0;
            control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            WIND_SelectTextFont(control->windTask, 1);
            UI_SetDefaultHelp(17, 0);
            g_notebookHelpOverrideActive = 0;
            break;
        }
        case NOTEBOOK_TASK_STATE_VALUE(BeginTurnLeft): {
            Notebook_PrepareTurnForward();
            ++g_notebookSpread;

            if (!work->leftPages) {
                g_notebookAnimatedNode = work->cover;
                g_notebookAnimatedNode->rotation.z = 0;
                work->finalRotation.x = 0.0f;
                work->turnFrameCount = 22;
                SOND_ExecuteAICACommand(0xb00ab, 0, 0);
            } else {
                g_notebookAnimatedNode = work->turningPage;
                g_notebookAnimatedNode->rotation.z = 0;
                g_notebookAnimatedNode->scale.x = 1.0f;
                g_notebookAnimatedNode->scale.z = 1.0f;
                g_notebookAnimatedNode->scale.y = 1.0f;
                if (--work->rightPages <= 1)
                    work->rightPages = 1;
                work->rightStack->scale.y = ((float)(work->rightPages + 2)) * stackScale;
                work->finalRotation.x = -((float)(work->leftPages)) * kNotebookPageLiftForward + 0.0f;
                g_notebookAnimatedNode->position.y = work->finalRotation.x;
                UpdatePageAngles();
                work->finalRotation.y = (float)work->leftPages * kNotebookPageLiftStepForward;
                work->finalRotation.y = (work->finalRotation.y - work->finalRotation.x) / (float)work->turnFrameCount;
                if (work->leftPages == 100) {
                    work->rightStack->scale.x = 0.0f;
                    work->rightStack->scale.y = 0.0f;
                    work->rightStack->scale.z = 0.0f;
                }
                SOND_ExecuteAICACommand(0xc00ab, 0, 0);
            }
            work->state = NOTEBOOK_TASK_STATE_VALUE(TurnLeftPage);
            break;
        }
        case NOTEBOOK_TASK_STATE_VALUE(BeginTurnRight): {
            if (--work->leftPages <= 0) {
                work->leftPages = 0;
                work->leftStack->scale.x = 0.0f;
                work->leftStack->scale.y = 0.0f;
                work->leftStack->scale.z = 0.0f;
            }
            --g_notebookSpread;
            ProgressPages();

            if (!work->leftPages) {
                g_notebookAnimatedNode = work->cover;
                g_notebookAnimatedNode->rotation.z = 0x8000;
                work->finalRotation.x = 0.0f;
                work->turnFrameCount = 22;
                SOND_ExecuteAICACommand(0xb00ab, 0, 0);
            } else {
                g_notebookAnimatedNode = work->turningPage;
                g_notebookAnimatedNode->rotation.z = 0x8000;
                g_notebookAnimatedNode->scale.x = 1.0f;
                g_notebookAnimatedNode->scale.z = 1.0f;
                g_notebookAnimatedNode->scale.y = 1.0f;
                work->leftStack->scale.y = ((float)(117 - work->rightPages)) * stackScale;
                work->finalRotation.x = ((float)(111 - work->rightPages)) * kNotebookPageLiftBack;
                g_notebookAnimatedNode->position.y = work->finalRotation.x;
                UpdatePageAngles();
                work->finalRotation.y = -(float)(111 - work->rightPages) * kNotebookPageLiftForward + 0.0f;
                work->finalRotation.y = (work->finalRotation.y - work->finalRotation.x) / (float)work->turnFrameCount;
                if (work->leftPages == 1) {
                    work->leftStack->scale.x = 0.0f;
                    work->leftStack->scale.y = 0.0f;
                    work->leftStack->scale.z = 0.0f;
                }
                SOND_ExecuteAICACommand(0xc00ab, 0, 0);
            }
            work->state = NOTEBOOK_TASK_STATE_VALUE(TurnRightPage);
            break;
        }
        case NOTEBOOK_TASK_STATE_VALUE(TurnLeftPage):
            if ((uint8_t)UpdatePageTurnRotation()) {
                g_notebookAnimatedNode->rotation.z = 0x8000;
                work->leftStack->scale.y = ((float)(118 - work->rightPages)) * stackScale;
                if (work->leftPages == 1) {
                    work->leftStack->rotation.z = 0x8000;
                    work->leftStack->scale.x = 1.0f;
                    work->leftStack->scale.z = 1.0f;
                }
                if (++work->leftPages >= 101)
                    work->leftPages = 101;
                work->state = NOTEBOOK_TASK_STATE_VALUE(OpenIdle);
                Notebook_LeftSide();
            } else {
                g_notebookAnimatedNode->rotation.z = work->turnAngle;
            }
            break;
        case NOTEBOOK_TASK_STATE_VALUE(TurnRightPage):
            if ((uint8_t)UpdatePageTurnRotation()) {
                g_notebookAnimatedNode->rotation.z = 0;
                if (++work->rightPages >= 111)
                    work->rightPages = 111;
                work->rightStack->scale.y = ((float)(work->rightPages + 2)) * stackScale;
                if (work->leftPages == 1) {
                    work->leftStack->rotation.z = 0;
                    work->rightStack->scale.y = 1.0f;
                } else if (work->leftPages == 100) {
                    work->rightStack->rotation.z = 0;
                    work->rightStack->scale.x = 1.0f;
                    work->rightStack->scale.z = 1.0f;
                }
                work->state = NOTEBOOK_TASK_STATE_VALUE(OpenIdle);
                Notebook_RightSide();
            } else {
                g_notebookAnimatedNode->rotation.z = 0x8000 - work->turnAngle;
            }
            break;
        }
    }
    if (work->drawEnabled && work->draw.model)
        SubmitRenderCallback(DrawObjectForUI, &work->draw);
    if (!work->open)
        work->drawEnabled = 0;
    return !work->open;
}

#if SHENMUE_DC_HOST || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
void Notebook_RefreshOpenSpread() {
    const int16_t spread = g_notebookSpread > 0 ? ((int16_t)(g_notebookSpread - 1)) : 0;
    MEMO_RenderPageText(((uint16_t)(spread)));
    if (spread & 1) {
        g_notebookModelTextures[7] = g_notebookMemoTextures[2];
        g_notebookModelTextures[6] = g_notebookMemoTextures[3];
    } else {
        g_notebookModelTextures[7] = g_notebookMemoTextures[0];
        g_notebookModelTextures[6] = g_notebookMemoTextures[1];
    }
    MEMO_UpdateModelTextures(g_notebookModel, g_notebookModelTextures, g_notebookTextureCount, g_notebookStripTextures);
}
#endif

void TurnToPage(int16_t page) {
    NotebookWork *work = &(g_notebookWork);
    work->finalRotation.x = 0.0f;
    work->draw.position.x = g_notebookRestX;
    work->draw.position.z = g_notebookRestZ;
    work->leftPages = page;
    work->rightPages = ((int16_t)(111 - work->leftPages));
    g_notebookSpread = work->leftPages;
    work->state = NOTEBOOK_TASK_STATE_PREFIXED(Opening);
    Notebook_PrepareTurnForward();
    ++g_notebookSpread;
    work->finalRotation.y = ((float)(111 - work->rightPages)) * kNotebookPageLiftForward;
    work->finalRotation.y = (work->finalRotation.y - work->finalRotation.x) / 22.0f;
    work->cover->rotation.z = 0;
    work->rightStack->scale.x = 1.0f;
    work->rightStack->scale.z = 1.0f;
    work->rightStack->scale.y = ((float)(work->rightPages)) * kNotebookStackScale;
    work->leftStack->rotation.z = 0;
    if (work->leftPages > 0) {
        work->leftStack->scale.x = 1.0f;
        work->leftStack->scale.z = 1.0f;
        work->leftStack->scale.y = ((float)(125 - work->rightPages)) * kNotebookStackScale;
    } else {
        work->leftStack->scale.x = 0.0f;
        work->leftStack->scale.y = 0.0f;
        work->leftStack->scale.z = 0.0f;
    }
    Notebook_LeftSide();
    SOND_ExecuteAICACommand(0xb00ab, 0, 0);
}

void UpdatePageAngles() {
    NotebookWork *work = &(g_notebookWork);
    work->turnAngle = 0;
    work->turnFrames = 0;
    work->finalRotation.z = 0.0f;
    if (g_notebookRepeatedInput) {
        work->curlFrameLimit /= 2;
        work->turnFrameCount /= 2;
        if (work->curlFrameLimit < 4) {
            work->turnFrameCount = 5;
            work->curlFrameLimit = 1;
            work->finalRotation.w = 1.0f;
            if (work->state == NOTEBOOK_TASK_STATE_VALUE(BeginTurnLeft))
                work->curlMotionId = 1550;
            else
                work->curlMotionId = 1551;
        } else {
            work->turnFrameCount = 11;
            work->curlFrameLimit = 4;
            work->finalRotation.w = 2.0f;
            if (work->state == NOTEBOOK_TASK_STATE_VALUE(BeginTurnLeft))
                work->curlMotionId = 1017;
            else
                work->curlMotionId = 1018;
        }
    } else {
        work->turnFrameCount = 22;
        work->curlFrameLimit = 8;
        work->finalRotation.w = 1.0f;
        if (work->state == NOTEBOOK_TASK_STATE_VALUE(BeginTurnLeft))
            work->curlMotionId = 1017;
        else
            work->curlMotionId = 1018;
    }
}

bool UpdatePageTurnRotation() {
    NotebookWork *work = &(g_notebookWork);
    if (!work->leftPages) {
        const float step = 0.0018f;
        const int32_t *yaw = &work->draw.rotation.y;
        const NotebookTaskState state = work->state;
        if (state == NOTEBOOK_TASK_STATE_VALUE(TurnLeftPage)) {
            work->draw.position.x += CalculateFixedCosine(*yaw) * step;
            work->draw.position.z += -(CalculateFixedSine(*yaw) * step);
        } else if (state == NOTEBOOK_TASK_STATE_VALUE(TurnRightPage)) {
            work->draw.position.x -= CalculateFixedCosine(*yaw) * step;
            work->draw.position.z -= -(CalculateFixedSine(*yaw) * step);
        }
    }
    if (work->leftPages > 0) {
        TMNM_ApplyIntegerPose(work->finalRotation.z, MOTN_GetDataForAnimId(work->curlMotionId), work->draw.model);
        work->finalRotation.z += work->finalRotation.w;
        if (work->finalRotation.z >= 26.0f && work->finalRotation.w == 2.0f)
            work->finalRotation.z = 29.0f;
        else if (work->finalRotation.z >= 29.0f)
            work->finalRotation.z = 29.0f;
        ++work->turnFrames;
        work->leftStack->rotation.z = 0x8000;
        work->leftStack->scale.y = ((float)(117 - work->rightPages)) * kNotebookStackScale;
        if (work->leftPages == 1) {
            work->leftStack->scale.x = 0.0f;
            work->leftStack->scale.y = 0.0f;
            work->leftStack->scale.z = 0.0f;
        }
        work->rightStack->scale.y = ((float)(work->rightPages + 2)) * kNotebookStackScale;
        if (work->leftPages == 100) {
            work->rightStack->scale.x = 0.0f;
            work->rightStack->scale.y = 0.0f;
            work->rightStack->scale.z = 0.0f;
        }
    }
    if (!work->leftPages || work->turnFrames >= work->curlFrameLimit) {
        work->finalRotation.x += work->finalRotation.y;
        work->turnAngle += 0x8000 / work->turnFrameCount;
    }
    g_notebookAnimatedNode->position.y = work->finalRotation.x;
    if (work->turnAngle > 0x8000) {
        work->turnAngle = 0;
        work->turnFrames = 0;
        work->turningPage->scale.x = 0.0f;
        work->turningPage->scale.z = 0.0f;
        work->turningPage->scale.y = 0.0f;
        return true;
    }
    return false;
}

#if defined(SHENMUE_S1_SHC) && (SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_JP))
static void ClearNotebookPages(int16_t page);
#endif

void Notebook_PrepareTurnForward() {
#if defined(SHENMUE_S1_SHC) && (SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_JP))
    const int16_t page = g_notebookSpread;
    ClearNotebookPages(page);
    MEMO_RenderPageText(page);
#else
    MEMO_RenderPageText(((uint16_t)(g_notebookSpread)));
#endif
    g_notebookModelTextures[4] = g_notebookModelTextures[6];
    if (!(g_notebookSpread & 1)) {
        g_notebookModelTextures[6] = g_notebookMemoTextures[1];
        g_notebookModelTextures[5] = g_notebookMemoTextures[0];
    } else {
        g_notebookModelTextures[6] = g_notebookMemoTextures[3];
        g_notebookModelTextures[5] = g_notebookMemoTextures[2];
    }
    MEMO_UpdateModelTextures(g_notebookModel, g_notebookModelTextures, g_notebookTextureCount, g_notebookStripTextures);
}

void Notebook_LeftSide() {
    g_notebookModelTextures[7] = g_notebookModelTextures[5];
    MEMO_UpdateModelTextures(g_notebookModel, g_notebookModelTextures, g_notebookTextureCount, g_notebookStripTextures);
}

void ProgressPages() {
#if defined(SHENMUE_S1_SHC) && (SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_JP))
    const int32_t page = g_notebookSpread <= 0 ? 0 : g_notebookSpread - 1;
    ClearNotebookPages(page);
    MEMO_RenderPageText(page);
#else
    MEMO_RenderPageText(((uint16_t)(g_notebookSpread - 1 < 0 ? 0 : g_notebookSpread - 1)));
#endif
    g_notebookModelTextures[5] = g_notebookModelTextures[7];
    if (g_notebookSpread & 1) {
        g_notebookModelTextures[7] = g_notebookMemoTextures[0];
        g_notebookModelTextures[4] = g_notebookMemoTextures[1];
    } else {
        g_notebookModelTextures[7] = g_notebookMemoTextures[2];
        g_notebookModelTextures[4] = g_notebookMemoTextures[3];
    }
    MEMO_UpdateModelTextures(g_notebookModel, g_notebookModelTextures, g_notebookTextureCount, g_notebookStripTextures);
}

void Notebook_RightSide() {
    g_notebookModelTextures[6] = g_notebookModelTextures[4];
    MEMO_UpdateModelTextures(g_notebookModel, g_notebookModelTextures, g_notebookTextureCount, g_notebookStripTextures);
}

void Notebook_UpdateLastEntryPage(int32_t flag) {
    const uint16_t *record;
    g_notebookPersistenceWord = (uint16_t)flag;
#if defined(SHENMUE_TARGET_S1_DC_JP) || SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    record = GetLanguage() ? (&kDisabledFlagTable[0]) : (&kEnglishFlagTable[0]);
#else
    record = GetNotebookLineData(0);
#endif
    while (((uint8_t)(record[0])) != 0x80U) {
        const uint16_t *flags;
        int32_t line;
        for (line = 0, flags = record + 1; line < kNotebookFlagRecordWords - 1; ++line, ++flags) {
            if (g_notebookPersistenceWord == *flags)
                g_notebookLastEntryPage = ((uint8_t)(record[0]));
        }
        record += kNotebookFlagRecordWords;
    }
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    if (((int16_t)(g_notebookLastEntryPage)) < 1)
        g_notebookLastEntryPage = 1;
#else
    if (((int16_t)(g_notebookLastEntryPage)) < 1)
        g_notebookLastEntryPage = 0;
#endif
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_S1_DC_WESTERN
const char kNotebookSpace[] = " ";
const char kNotebookWideSpace[] = "\xa1\xa1";

#pragma inline(CopyNotebookSpace)
static void CopyNotebookSpace(char *out) {
    const char *space = kNotebookSpace;
    *out++ = *space++;
    *out = *space;
}
#else
static const char *const kNotebookBlankLines[2] = {" ", "\xa1\xa1"};
#endif
#if SHENMUE_DC_HOST || !SHENMUE_S1_DC_WESTERN
static int32_t (*const kNotebookLineFormatters[2])(char *, const char *) = {Notebook_FormatEnglishLine, Notebook_FormatJapaneseLine};
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_S1_DC_WESTERN
#pragma inline(Notebook_GetLineText, GetNotebookLineData)
#endif
#if defined(SHENMUE_S1_SHC) && (SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_JP))
#if defined(SHENMUE_TARGET_S1_DC_JP)
static void FormatNotebookPageLine(char *text, const char *raw);
#endif

#if SHENMUE_S1_DC_WESTERN

static const char *const kNotebookJapaneseText[2 * 8] = {nullptr};
#endif

void MEMO_RenderPageText(int16_t page) {
    int16_t language;
    const NotebookFlagRecord *record;
    const NotebookFlagRecord *next;
    PakChunkHeader *left;
    PakChunkHeader *right;
    int16_t firstPage;
    int16_t noPage;
    int16_t missingLeft;
    int16_t missingRight;
    int16_t hidden;
    int16_t row;
    char text[20];
    char raw[20];

    if (!(page & 1)) {
        left = g_notebookMemoChunks[0];
        right = g_notebookMemoChunks[1];
    } else {
        left = g_notebookMemoChunks[2];
        right = g_notebookMemoChunks[3];
    }

#if SHENMUE_S1_DC_WESTERN
    language = 0;
#else
    language = (uint8_t)GetLoadedSubtitleLanguage();

    if (language)
        record = (const NotebookFlagRecord *)kJapaneseFlagTable;
    else
#endif
        record = (const NotebookFlagRecord *)kEnglishFlagTable;
    for (;;) {
        firstPage = record->page;
        if (firstPage == 128)
            break;
        if (firstPage == page)
            break;
        ++record;
    }

    noPage = missingRight = missingLeft = 0;
    next = record + 1;
    if (firstPage == 128) {
        noPage = 1;
    } else {
        if (record->page == 128U)
            missingLeft = 1;
        else if (record->page != page)
            missingLeft = 1;
        if (record->page == 128U)
            missingRight = 1;
        else if (next->page == 128U)
            missingRight = 1;
        else if (next->page != page)
            missingRight = 1;
    }

    for (row = 0; row < 8; ++row) {
        SHEN_BYTE *destination;
        hidden = 0;
        if (!noPage && !missingLeft) {
            if (!g_notebookShowAllLines) {
                if (!GetFlag((&record->flags[0])[row])) {
                    if ((&record->flags[0])[row])
                        hidden = 1;
                }
            }
            if (language) {
                if (!kNotebookJapaneseText[firstPage * 16 + row])
                    hidden = 1;
            } else if (!kNotebookEnglishText[firstPage * 16 + row])
                hidden = 1;
        }
        if (noPage || hidden || missingLeft)
#if SHENMUE_S1_DC_WESTERN
            CopyNotebookSpace(raw);
#else
            strcpy(raw, "\xa1\xa1");
#endif
        else if (language)
            strcpy(raw, kNotebookJapaneseText[firstPage * 16 + row]);
        else
            strcpy(raw, kNotebookEnglishText[firstPage * 16 + row]);
#if SHENMUE_S1_DC_WESTERN
        Notebook_FormatEnglishLine(text, raw);
        Notebook_PadLine(text, 17);
#else
        FormatNotebookPageLine(text, raw);
        Notebook_PadLine(text, 9);
#endif
        destination = Notebook_GetTextRow(left, kNotebookTextRowOffsets[row]);
        Notebook_DrawTextLine(destination, text, 256, 0xb110);

        hidden = 0;
        if (!noPage && !missingRight) {
            if (!g_notebookShowAllLines) {
                if (!GetFlag((&next->flags[0])[row])) {
                    if ((&next->flags[0])[row])
                        hidden = 1;
                }
            }
            if (language) {
                if (!kNotebookJapaneseText[firstPage * 16 + 8 + row])
                    hidden = 1;
            } else if (!kNotebookEnglishText[firstPage * 16 + 8 + row])
                hidden = 1;
        }
        if (noPage || hidden || missingRight)
#if SHENMUE_S1_DC_WESTERN
            CopyNotebookSpace(raw);
#else
            strcpy(raw, "\xa1\xa1");
#endif
        else if (language)
            strcpy(raw, kNotebookJapaneseText[firstPage * 16 + 8 + row]);
        else
            strcpy(raw, kNotebookEnglishText[firstPage * 16 + 8 + row]);
#if SHENMUE_S1_DC_WESTERN
        Notebook_FormatEnglishLine(text, raw);
        Notebook_PadLine(text, 17);
#else
        FormatNotebookPageLine(text, raw);
        Notebook_PadLine(text, 9);
#endif
        destination = Notebook_GetTextRow(right, kNotebookTextRowOffsets[row]);
        Notebook_DrawTextLine(destination, text, 256, 0xb110);
    }

    if (!(page & 1)) {
        Notebook_ReloadTexture(g_notebookMemoSurfaceIds[0], left);
        Notebook_ReloadTexture(g_notebookMemoSurfaceIds[1], right);
    } else {
        Notebook_ReloadTexture(g_notebookMemoSurfaceIds[2], left);
        Notebook_ReloadTexture(g_notebookMemoSurfaceIds[3], right);
    }
}
#else
void MEMO_RenderPageText(uint16_t requested) {
    const uint16_t *record;
    const uint16_t *next;
    PakChunkHeader *left;
    PakChunkHeader *right;
    uint8_t firstPage;
    int16_t noPage;
    int16_t missingLeft;
    int16_t missingRight;
    int16_t hidden;
    int16_t hiddenRight;
    int16_t row;
    char text[20];
    char raw[20];
    register const int16_t page = ((int16_t)(requested));
    if (!(page & 1)) {
        left = g_notebookMemoChunks[0];
        right = g_notebookMemoChunks[1];
    } else {
        left = g_notebookMemoChunks[2];
        right = g_notebookMemoChunks[3];
    }
    record = GetNotebookLineData(0);
    memset(((SHEN_BYTE *)(left)) + 0x2c, 0, 0x10000);
    memset(((SHEN_BYTE *)(right)) + 0x2c, 0, 0x10000);
    while ((firstPage = *((const uint8_t *)(record))) != 128U && ((int16_t)(firstPage)) != page)
        record += kNotebookFlagRecordWords;
    missingLeft = 0;
    missingRight = 0;
    noPage = 0;
    next = record + kNotebookFlagRecordWords;
    if (((int16_t)(firstPage)) == 128) {
        noPage = 1;
    } else {
        if (((uint8_t)(record[0])) == 128U)
            missingLeft = 1;
        else if (((uint8_t)(record[0])) != page)
            missingLeft = 1;
        if (((uint8_t)(record[0])) == 128U)
            missingRight = 1;
        else if (((uint8_t)(next[0])) == 128U)
            missingRight = 1;
        else if (((uint8_t)(next[0])) != page)
            missingRight = 1;
    }
    row = 0;
    do {
        SHEN_BYTE *destination;
        hidden = 0;
        if (!noPage && !missingLeft) {
            if (!g_notebookShowAllLines && !GetFlag(((int16_t)(record[1 + row]))) && record[1 + row])
                hidden = 1;
            if (!Notebook_GetLineText(((int16_t)(firstPage)) * 16 + row))
                hidden = 1;
        }
        if (noPage || hidden || missingLeft)
            strcpy(raw, kNotebookBlankLines[GetLoadedSubtitleLanguage()]);
        else
            strcpy(raw, Notebook_GetLineText(((int16_t)(firstPage)) * 16 + row));
#if !SHENMUE_DC_HOST && SHENMUE_S1_DC_WESTERN
        Notebook_FormatEnglishLine(text, raw);
        Notebook_PadLine(text, 17);
#else
        kNotebookLineFormatters[GetLoadedSubtitleLanguage()](text, raw);
        Notebook_PadLine(text);
#endif
#if defined(SHENMUE_S1_SHC)
        destination = Notebook_GetTextRow(left, kNotebookTextRowOffsets[row]);
#else
        destination = ((SHEN_BYTE *)(left)) + 0x2c + kNotebookTextRowOffsets[row] * 4;
#endif
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
        Notebook_DrawTextLine(destination, text, 256, 0xb110);
#else
        Notebook_DrawTextLine(destination, text, 256, 0xb110, GetLoadedSubtitleLanguage());
#endif
        hiddenRight = 0;
        if (!noPage && !missingRight) {
            if (!g_notebookShowAllLines && !GetFlag(((int16_t)(next[1 + row]))) && next[1 + row])
                hiddenRight = 1;
            if (!Notebook_GetLineText(((int16_t)(firstPage)) * 16 + row + 8))
                hiddenRight = 1;
        }
        if (noPage || hiddenRight || missingRight)
            strcpy(raw, kNotebookBlankLines[GetLoadedSubtitleLanguage()]);
        else
            strcpy(raw, Notebook_GetLineText(((int16_t)(firstPage)) * 16 + row + 8));
#if !SHENMUE_DC_HOST && SHENMUE_S1_DC_WESTERN
        Notebook_FormatEnglishLine(text, raw);
        Notebook_PadLine(text, 17);
#else
        kNotebookLineFormatters[GetLoadedSubtitleLanguage()](text, raw);
        Notebook_PadLine(text);
#endif
#if defined(SHENMUE_S1_SHC)
        destination = Notebook_GetTextRow(right, kNotebookTextRowOffsets[row]);
#else
        destination = ((SHEN_BYTE *)(right)) + 0x2c + kNotebookTextRowOffsets[row] * 4;
#endif
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
        Notebook_DrawTextLine(destination, text, 256, 0xb110);
#else
        Notebook_DrawTextLine(destination, text, 256, 0xb110, GetLoadedSubtitleLanguage());
#endif
    } while (++row < 8);
    if (!(page & 1)) {
        Notebook_ReloadTexture(g_notebookMemoSurfaceIds[0], left);
        Notebook_ReloadTexture(g_notebookMemoSurfaceIds[1], right);
    } else {
        Notebook_ReloadTexture(g_notebookMemoSurfaceIds[2], left);
        Notebook_ReloadTexture(g_notebookMemoSurfaceIds[3], right);
    }
}
#endif

#if SHENMUE_DC_HOST || !SHENMUE_S1_DC_WESTERN
static const int16_t kNotebookLineWidths[2] = {17, 9};
static const char *const kNotebookPadStrings[2] = {" ", "\xa1\xa1"};
#endif

void WZOG_PadText(char *text, int16_t columns) {
    int32_t index;
    int32_t padding = columns - (strlen(text) >> 1);
    if (padding) {
        for (index = 0; index < padding; ++index) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_S1_DC_WESTERN
            strcat(text, kNotebookWideSpace);
#else
            strcat(text, "\xa1\xa1");
#endif
        }
    }
}

#if !SHENMUE_DC_HOST && SHENMUE_S1_DC_WESTERN
void Notebook_PadLine(char *text, int16_t columns) {
    int32_t index;
    int32_t padding = columns - strlen(text);
    if (padding) {
        for (index = 0; index < padding; ++index) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_S1_DC_WESTERN
            strcat(text, kNotebookSpace);
#else
            strcat(text, " ");
#endif
        }
    }
}
#else
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
void Notebook_PadLine(char *text, int16_t columns) {
#else
void Notebook_PadLine(char *text) {
#endif
    int32_t padding;
    int32_t index;
    const int32_t language = GetLoadedSubtitleLanguage();
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    const int32_t width = language ? columns : kNotebookLineWidths[0];
#else
    const int32_t width = kNotebookLineWidths[language];
#endif
    if (language)
        padding = width - (strlen(text) >> 1);
    else
        padding = width - strlen(text);
    if (padding) {
        for (index = 0; index < padding; ++index)
            strcat(text, kNotebookPadStrings[language]);
    }
}
#endif

#if SHENMUE_DC_HOST || !SHENMUE_S1_DC_WESTERN
int32_t Notebook_FormatJapaneseLine(char *destination, const char *source) {
    int32_t index;
    int32_t indent;
    int32_t shifted;
    int32_t count;
    int32_t found;
    int32_t replacement;
    char *cursor;
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    int32_t marked;
    char text[22];
#else
    char text[20];
#endif
    sprintf(text, "%s", source);
    shifted = 0;
    indent = 0;
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    marked = 0;
    if (text[0] == '0' && text[1] == '0') {
        marked = 1;
        for (index = 2; index < 22; ++index) {
            text[index - 2] = text[index];
            if (!text[index])
                break;
        }
    }
#endif
    if (text[0] == '0') {
        shifted = 1;
        indent = text[1] - '0';
    }
    if (shifted) {
        for (index = 2; index < 20; ++index) {
            text[index - 2] = text[index];
            if (!text[index])
                break;
        }
    }
    cursor = destination;
    for (index = 0; index < 20; ++index)
        *cursor++ = 0;
    if (shifted) {
        for (index = 0; index < indent; ++index)
            strcat(destination, "¡¡");
    }
    count = indent * 2;
    for (index = 0; index < 20; index += 2) {
        found = 0;
        if (!text[index])
            break;
        if (text[index] - '0' >= 1 && text[index] - '0' <= 9) {
            found = 1;
            replacement = (text[index] - '0') * 10 + text[index + 1] - 0x3a;
        } else if (text[index] - 'A' >= 0 && text[index] - '@' <= 9) {
            found = 1;
            replacement = (text[index] - 'A') * 10 + text[index + 1] + 0x2a;
        }
        if (found) {
            strcat(destination, kNotebookJapaneseReplacements[replacement]);
            count += strlen(kNotebookJapaneseReplacements[replacement]);
        } else {
            destination[count] = text[index];
            destination[count + 1] = text[index + 1];
            count += 2;
        }
    }
    destination[count] = 0;
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    return marked;
#else
    return 0;
#endif
}
#endif

int32_t Notebook_FormatEnglishLine(char *destination, const char *source) {
    int32_t index;
    int32_t indent;
    int32_t shifted;
    int32_t count;
    char *cursor;
    char text[20];
    sprintf(text, "%s", source);
    shifted = 0;
    indent = 0;
    if (shifted) {
        for (index = 2; index < 20; ++index) {
            text[index - 2] = text[index];
            if (!text[index])
                break;
        }
    }
    cursor = destination;
    for (index = 0; index < 20; ++index)
        *cursor++ = 0;
    if (shifted) {
        for (index = 0; index < indent; ++index)
            strcat(destination, "¡¡");
    }
    count = indent * 2;
    for (index = 0; index < 20; ++index) {
        if (!text[index])
            break;
        destination[count++] = text[index];
    }
    destination[count] = 0;
    return 0;
}

const char *Notebook_GetLineText(int32_t index) {
#if !SHENMUE_DC_HOST && SHENMUE_S1_DC_WESTERN
    return kNotebookEnglishText[index];
#else
    const char *const *table;
    if (GetLoadedSubtitleLanguage())
        table = kNotebookJapaneseText;
    else
        table = kNotebookEnglishText;
    return table[index];
#endif
}

const uint16_t *GetNotebookLineData(int32_t index) {
#if !SHENMUE_DC_HOST && SHENMUE_S1_DC_WESTERN
    const uint16_t *const flags = kEnglishFlagTable;
#else
    const uint16_t *const flags = GetLoadedSubtitleLanguage() ? (&kJapaneseFlagTable[0]) : (&kEnglishFlagTable[0]);
#endif
    return flags + index * kNotebookFlagRecordWords;
}

#if SHENMUE_IS_S1
int32_t GetLoadedSubtitleLanguage_Wrapper() {
    return GetLoadedSubtitleLanguage();
}
#endif

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
static void FormatNotebookPageLine(char *text, const char *raw) {
    const int32_t language = GetLoadedSubtitleLanguage();

    if (!language && !strcmp(raw, kNotebookBlankLines[1]))
        raw = kNotebookBlankLines[0];
    kNotebookLineFormatters[language](text, raw);
}
#endif

#if defined(SHENMUE_S1_SHC) && (SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_JP))
static void ClearNotebookPages(int16_t page) {
    const int32_t index = (page & 1) * 2;
    memset((SHEN_BYTE *)g_notebookMemoChunks[index] + 0x2c, 0, 0x10000);
    memset((SHEN_BYTE *)g_notebookMemoChunks[index + 1] + 0x2c, 0, 0x10000);
}
#elif defined(SHENMUE_S1_SHC)
#include "s1/task/wind_notebook_text_dc.inc"
#else
void Notebook_DrawTextLine(SHEN_BYTE *destination, const char *text, int16_t width, uint16_t colour, int32_t language) {
    SHEN_CONST WindFontStorage *font;
    const uint8_t *cursor;
    HLib_GetTaskDataForTask(g_defaultTextWindowTask);
    font = ((SHEN_CONST WindFontStorage *)(g_pFont));
    cursor = ((const uint8_t *)(text));
    while (*cursor) {
        if (!WIND_IsMultibyteLead(*cursor)) {
            WIND_RasterTextGlyph(font, ((uint16_t)(*cursor++ | 0x100U)), destination, ((int32_t)(width)) * 2, colour, 0, 0);
            destination += 28;
        } else {
            uint16_t glyph;
            const uint16_t sourceGlyph = ((uint16_t)((cursor[0] << 8) | cursor[1]));
            cursor += 2;

            if (!language) {
                glyph = ((uint16_t)(WIND_ConvertJisGlyph(sourceGlyph)));
                if (glyph < 0x100U)
                    glyph |= 0x100U;
                WIND_RasterTextGlyph(font, glyph, destination, ((int32_t)(width)) * 2, colour, 0, 0);
                destination += 28;
            } else {
                glyph = sourceGlyph & 0x7f7fU;
                WIND_RasterTextGlyph(font, glyph, destination, ((int32_t)(width)) * 2, colour, 0, 0);
                destination += 52;
            }
        }
    }
}
#endif

#if !defined(SHENMUE_S1_SHC) || (!SHENMUE_S1_DC_WESTERN && !defined(SHENMUE_TARGET_S1_DC_JP))
#if defined(SHENMUE_S1_SHC)
SHEN_BYTE *Notebook_GetTextRow(PakChunkHeader *chunk, int16_t offset) {
    return (SHEN_BYTE *)chunk + 0x2c + offset * 4;
}
#endif

int32_t Notebook_ReloadTexture(int32_t surface, PakChunkHeader *chunk) {
    const PvrHeader *header;
    int32_t bytes;
    const uint32_t *payload = ((const uint32_t *)(chunk)) + 4;
    if (*payload == SHEN_NAME_VALUE(TEXTURE_GBIX))
        payload += 3;
    header = ((const PvrHeader *)(payload));
    bytes = ((int16_t)(header->height)) * ((int16_t)(header->width)) * 2;
    PurgeDataCache(((void *)(((uintptr_t)(header + 1)) & ~((uintptr_t)(31)))), bytes / 32 + 1);
    kmLoadTexture(&g_textureCellStorage[surface].surface, ((Uint32 *)(((SHEN_BYTE *)(chunk)) + 0x2c)), 0, 0);
    return surface;
}
#endif

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
const uint16_t kEnglishFlagTable[9 * 143] = {
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0001U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0104U, 0x0104U, 0x0104U,
    0x0001U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0002U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0002U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0003U, 0x0340U, 0x0340U, 0x0340U, 0x0340U, 0x0000U, 0x0340U, 0x0340U, 0x0340U,
    0x0003U, 0x0000U, 0x0000U, 0x038cU, 0x038cU, 0x0000U, 0x038cU, 0x038cU, 0x0000U,
    0x0004U, 0x0328U, 0x0328U, 0x0000U, 0x0234U, 0x0234U, 0x0000U, 0x0283U, 0x0283U,
    0x0004U, 0x0000U, 0x02eaU, 0x02eaU, 0x02eaU, 0x0000U, 0x000aU, 0x000aU, 0x0000U,
    0x0005U, 0x000aU, 0x000aU, 0x0000U, 0x0000U, 0x0014U, 0x0014U, 0x0014U, 0x0014U,
    0x0005U, 0x0033U, 0x0033U, 0x0033U, 0x0000U, 0x025aU, 0x025aU, 0x025aU, 0x0000U,
    0x0006U, 0x001eU, 0x001eU, 0x001eU, 0x0000U, 0x0034U, 0x0034U, 0x0034U, 0x0000U,
    0x0006U, 0x0028U, 0x0028U, 0x0028U, 0x0028U, 0x0000U, 0x025bU, 0x025bU, 0x025bU,
    0x0007U, 0x0000U, 0x0035U, 0x0035U, 0x0035U, 0x0000U, 0x0242U, 0x0242U, 0x0000U,
    0x0007U, 0x0000U, 0x0000U, 0x0032U, 0x0032U, 0x0032U, 0x0000U, 0x0000U, 0x0000U,
    0x0008U, 0x0032U, 0x0000U, 0x0032U, 0x0000U, 0x0032U, 0x0032U, 0x0000U, 0x0000U,
    0x0008U, 0x0032U, 0x0000U, 0x0032U, 0x0032U, 0x0000U, 0x0032U, 0x0000U, 0x0032U,
    0x0009U, 0x022aU, 0x022aU, 0x022aU, 0x022aU, 0x022aU, 0x0000U, 0x003cU, 0x003cU,
    0x0009U, 0x0000U, 0x0041U, 0x0041U, 0x0041U, 0x0000U, 0x0243U, 0x0000U, 0x0000U,
    0x000aU, 0x0036U, 0x0036U, 0x0036U, 0x0000U, 0x0046U, 0x0046U, 0x0046U, 0x0046U,
    0x000aU, 0x0000U, 0x0046U, 0x0046U, 0x0046U, 0x0046U, 0x0046U, 0x0000U, 0x0046U,
    0x000bU, 0x025cU, 0x025cU, 0x025cU, 0x0000U, 0x0038U, 0x0038U, 0x0038U, 0x0000U,
    0x000bU, 0x0267U, 0x0267U, 0x0267U, 0x0000U, 0x0037U, 0x0037U, 0x0037U, 0x0000U,
    0x000cU, 0x0050U, 0x0050U, 0x0000U, 0x028aU, 0x028cU, 0x028fU, 0x0290U, 0x0290U,
    0x000cU, 0x0000U, 0x0064U, 0x0064U, 0x0064U, 0x0064U, 0x0064U, 0x0064U, 0x0000U,
    0x000dU, 0x0000U, 0x0064U, 0x0064U, 0x0000U, 0x0064U, 0x0064U, 0x0064U, 0x0064U,
    0x000dU, 0x0064U, 0x0064U, 0x0000U, 0x0039U, 0x0039U, 0x0039U, 0x0000U, 0x0000U,
    0x000eU, 0x0000U, 0x0067U, 0x0067U, 0x0067U, 0x0067U, 0x0000U, 0x0067U, 0x0067U,
    0x000eU, 0x0000U, 0x003aU, 0x003aU, 0x003aU, 0x0000U, 0x024aU, 0x024aU, 0x0000U,
    0x000fU, 0x006aU, 0x006aU, 0x0000U, 0x0233U, 0x0233U, 0x0000U, 0x00caU, 0x00caU,
    0x000fU, 0x0000U, 0x006eU, 0x006eU, 0x006eU, 0x0000U, 0x006eU, 0x006eU, 0x0000U,
    0x0010U, 0x006eU, 0x006eU, 0x0000U, 0x001fU, 0x001fU, 0x0000U, 0x0293U, 0x0000U,
    0x0010U, 0x0000U, 0x003bU, 0x003bU, 0x0000U, 0x0042U, 0x0042U, 0x0000U, 0x0000U,
    0x0011U, 0x0300U, 0x0300U, 0x0300U, 0x0000U, 0x0020U, 0x0020U, 0x0000U, 0x0020U,
    0x0011U, 0x0043U, 0x0043U, 0x0043U, 0x0000U, 0x0044U, 0x0044U, 0x0044U, 0x0044U,
    0x0012U, 0x0000U, 0x00c9U, 0x00c9U, 0x0000U, 0x0078U, 0x0078U, 0x0000U, 0x0000U,
    0x0012U, 0x0078U, 0x0000U, 0x0297U, 0x0298U, 0x0000U, 0x0082U, 0x0082U, 0x0000U,
    0x0013U, 0x0082U, 0x0082U, 0x0000U, 0x008cU, 0x008cU, 0x008cU, 0x0000U, 0x0000U,
    0x0013U, 0x0045U, 0x0045U, 0x0045U, 0x0000U, 0x034eU, 0x034eU, 0x034eU, 0x034eU,
    0x0014U, 0x0000U, 0x0096U, 0x0096U, 0x0096U, 0x0000U, 0x00a0U, 0x00a0U, 0x0000U,
    0x0014U, 0x00a0U, 0x00a0U, 0x0000U, 0x00a0U, 0x00a0U, 0x00a0U, 0x00a0U, 0x0000U,
    0x0015U, 0x0312U, 0x0312U, 0x0312U, 0x0312U, 0x0000U, 0x00cbU, 0x00cbU, 0x00cbU,
    0x0015U, 0x0022U, 0x0000U, 0x00a5U, 0x00a5U, 0x00a5U, 0x00a5U, 0x0024U, 0x0025U,
    0x0016U, 0x0047U, 0x0047U, 0x0047U, 0x0000U, 0x00bfU, 0x00bfU, 0x0000U, 0x0000U,
    0x0016U, 0x00a8U, 0x00a8U, 0x00a8U, 0x0000U, 0x0048U, 0x0048U, 0x0048U, 0x0048U,
    0x0017U, 0x00aaU, 0x00aaU, 0x00aaU, 0x00aaU, 0x002aU, 0x0000U, 0x00b4U, 0x00b4U,
    0x0017U, 0x00b4U, 0x00b4U, 0x00b4U, 0x00b4U, 0x00b4U, 0x00b4U, 0x00b4U, 0x00b4U,
    0x0018U, 0x00b4U, 0x00b4U, 0x00b4U, 0x00b4U, 0x00b4U, 0x0000U, 0x00b4U, 0x00b4U,
    0x0018U, 0x00b4U, 0x0010U, 0x0000U, 0x00ccU, 0x00ccU, 0x00ccU, 0x0000U, 0x0000U,
    0x0019U, 0x004aU, 0x004aU, 0x0000U, 0x004cU, 0x004cU, 0x004cU, 0x004cU, 0x004cU,
    0x0019U, 0x00beU, 0x00beU, 0x0000U, 0x00beU, 0x00beU, 0x00beU, 0x02a2U, 0x02a2U,
    0x001aU, 0x02a3U, 0x0000U, 0x004dU, 0x004dU, 0x004dU, 0x0000U, 0x00c8U, 0x00c8U,
    0x001aU, 0x004eU, 0x004eU, 0x004eU, 0x004eU, 0x0000U, 0x0281U, 0x0281U, 0x0281U,
    0x001bU, 0x0000U, 0x0281U, 0x0281U, 0x0281U, 0x0000U, 0x004fU, 0x004fU, 0x0000U,
    0x001bU, 0x00d2U, 0x022dU, 0x0000U, 0x00dcU, 0x00dcU, 0x00dcU, 0x00dcU, 0x0000U,
    0x001cU, 0x0348U, 0x0348U, 0x0000U, 0x00e6U, 0x00e6U, 0x00e6U, 0x00e6U, 0x0000U,
    0x001cU, 0x0051U, 0x0051U, 0x0051U, 0x0000U, 0x00f2U, 0x00f2U, 0x00f2U, 0x0000U,
    0x001dU, 0x00f2U, 0x00f2U, 0x0000U, 0x002bU, 0x002bU, 0x0000U, 0x0052U, 0x0052U,
    0x001dU, 0x022eU, 0x022eU, 0x0000U, 0x02fbU, 0x02fbU, 0x0000U, 0x002cU, 0x002cU,
    0x001eU, 0x02fbU, 0x02fbU, 0x02fbU, 0x0000U, 0x00f8U, 0x00f8U, 0x00f8U, 0x0000U,
    0x001eU, 0x00f8U, 0x00f8U, 0x0259U, 0x0259U, 0x0000U, 0x00b7U, 0x00b7U, 0x0000U,
    0x001fU, 0x00b7U, 0x00b7U, 0x00b7U, 0x0000U, 0x0338U, 0x0338U, 0x0338U, 0x0000U,
    0x001fU, 0x0000U, 0x0053U, 0x0053U, 0x0053U, 0x0053U, 0x0053U, 0x0000U, 0x0000U,
    0x0020U, 0x031fU, 0x031fU, 0x031fU, 0x0000U, 0x031fU, 0x0000U, 0x00faU, 0x0000U,
    0x0020U, 0x0104U, 0x0104U, 0x0000U, 0x0104U, 0x0104U, 0x0104U, 0x0104U, 0x0104U,
    0x0021U, 0x0000U, 0x0000U, 0x0104U, 0x0104U, 0x0104U, 0x0000U, 0x0000U, 0x0000U,
    0x0021U, 0x0104U, 0x0000U, 0x0104U, 0x0104U, 0x0104U, 0x0104U, 0x0104U, 0x0104U,
    0x0022U, 0x0054U, 0x0054U, 0x0054U, 0x0000U, 0x0107U, 0x0107U, 0x0000U, 0x0000U,
    0x0022U, 0x0000U, 0x010eU, 0x010eU, 0x010eU, 0x0000U, 0x010eU, 0x0000U, 0x0000U,
    0x0023U, 0x0000U, 0x0056U, 0x0056U, 0x0056U, 0x0056U, 0x0056U, 0x0056U, 0x0000U,
    0x0023U, 0x025dU, 0x025dU, 0x0000U, 0x0118U, 0x0118U, 0x0118U, 0x0000U, 0x039eU,
    0x0024U, 0x0273U, 0x0000U, 0x0273U, 0x0000U, 0x0273U, 0x0273U, 0x0273U, 0x0273U,
    0x0024U, 0x0273U, 0x0273U, 0x0273U, 0x0273U, 0x0273U, 0x0273U, 0x0273U, 0x0273U,
    0x0025U, 0x0057U, 0x0057U, 0x0057U, 0x0000U, 0x011dU, 0x011dU, 0x011dU, 0x011dU,
    0x0025U, 0x0000U, 0x0058U, 0x0058U, 0x0058U, 0x0058U, 0x0000U, 0x0389U, 0x0389U,
    0x0026U, 0x0392U, 0x0392U, 0x0000U, 0x011fU, 0x011fU, 0x011fU, 0x0000U, 0x011fU,
    0x0026U, 0x0059U, 0x0059U, 0x0059U, 0x0000U, 0x0352U, 0x0352U, 0x0000U, 0x035bU,
    0x0027U, 0x036fU, 0x036fU, 0x0000U, 0x0374U, 0x0374U, 0x0000U, 0x0374U, 0x0374U,
    0x0027U, 0x0351U, 0x0350U, 0x034fU, 0x034fU, 0x0000U, 0x0122U, 0x0122U, 0x0122U,
    0x0028U, 0x0000U, 0x005bU, 0x005bU, 0x005bU, 0x005bU, 0x005bU, 0x0000U, 0x0000U,
    0x0028U, 0x0332U, 0x0332U, 0x0332U, 0x0332U, 0x0332U, 0x0332U, 0x0000U, 0x0000U,
    0x0029U, 0x0000U, 0x0332U, 0x0332U, 0x0332U, 0x0332U, 0x0332U, 0x0332U, 0x0000U,
    0x0029U, 0x0355U, 0x0355U, 0x0355U, 0x0355U, 0x0355U, 0x0355U, 0x0355U, 0x0355U,
    0x002aU, 0x0331U, 0x0331U, 0x0331U, 0x0331U, 0x0000U, 0x0331U, 0x0331U, 0x0331U,
    0x002aU, 0x0136U, 0x0136U, 0x0136U, 0x0136U, 0x0000U, 0x0136U, 0x0136U, 0x0136U,
    0x002bU, 0x0136U, 0x0136U, 0x0136U, 0x0136U, 0x0000U, 0x0136U, 0x0136U, 0x0136U,
    0x002bU, 0x0136U, 0x0136U, 0x0136U, 0x0000U, 0x0136U, 0x0136U, 0x0136U, 0x0000U,
    0x002cU, 0x0399U, 0x0399U, 0x0399U, 0x0399U, 0x0399U, 0x0000U, 0x0399U, 0x0399U,
    0x002cU, 0x014aU, 0x014aU, 0x014aU, 0x0000U, 0x014aU, 0x014aU, 0x014aU, 0x014aU,
    0x002dU, 0x014aU, 0x014aU, 0x014aU, 0x0000U, 0x014aU, 0x014aU, 0x014aU, 0x0000U,
    0x002dU, 0x036dU, 0x036dU, 0x036dU, 0x036dU, 0x0000U, 0x00c6U, 0x00c6U, 0x00c6U,
    0x002eU, 0x0000U, 0x0000U, 0x030fU, 0x030fU, 0x030fU, 0x0000U, 0x0000U, 0x0000U,
    0x002eU, 0x02dcU, 0x02dcU, 0x02dcU, 0x0000U, 0x0154U, 0x0154U, 0x0154U, 0x0000U,
    0x002fU, 0x035eU, 0x035eU, 0x035dU, 0x035dU, 0x0000U, 0x0154U, 0x0154U, 0x0154U,
    0x002fU, 0x0000U, 0x0000U, 0x0154U, 0x0154U, 0x0154U, 0x0000U, 0x0000U, 0x0000U,
    0x0030U, 0x0000U, 0x0000U, 0x0159U, 0x0159U, 0x0159U, 0x0159U, 0x0000U, 0x0000U,
    0x0030U, 0x0000U, 0x0000U, 0x0159U, 0x0159U, 0x0159U, 0x0000U, 0x0000U, 0x0000U,
    0x0031U, 0x0159U, 0x0159U, 0x0000U, 0x0260U, 0x0260U, 0x0000U, 0x0261U, 0x0261U,
    0x0031U, 0x0263U, 0x0263U, 0x0263U, 0x0263U, 0x015eU, 0x015eU, 0x015eU, 0x015eU,
    0x0032U, 0x005eU, 0x005eU, 0x005eU, 0x0000U, 0x0060U, 0x0060U, 0x0060U, 0x0060U,
    0x0032U, 0x0000U, 0x0000U, 0x0027U, 0x0027U, 0x0000U, 0x0168U, 0x0168U, 0x0168U,
    0x0033U, 0x0168U, 0x0168U, 0x0168U, 0x0168U, 0x0000U, 0x0172U, 0x0172U, 0x0172U,
    0x0033U, 0x0190U, 0x0190U, 0x0190U, 0x0190U, 0x0000U, 0x0172U, 0x0172U, 0x0172U,
    0x0034U, 0x039cU, 0x039cU, 0x0000U, 0x039dU, 0x039dU, 0x039dU, 0x039dU, 0x0000U,
    0x0034U, 0x0186U, 0x0186U, 0x0186U, 0x0186U, 0x0000U, 0x018bU, 0x018bU, 0x018bU,
    0x0035U, 0x018bU, 0x018bU, 0x0000U, 0x03bcU, 0x0000U, 0x0190U, 0x0190U, 0x0190U,
    0x0035U, 0x0190U, 0x0190U, 0x0190U, 0x0000U, 0x0190U, 0x0190U, 0x0190U, 0x0190U,
    0x0036U, 0x0000U, 0x0061U, 0x0061U, 0x0061U, 0x0061U, 0x0061U, 0x0000U, 0x0000U,
    0x0036U, 0x0000U, 0x023fU, 0x023fU, 0x023fU, 0x0000U, 0x023fU, 0x023fU, 0x0000U,
    0x0037U, 0x0017U, 0x0017U, 0x0017U, 0x0017U, 0x0000U, 0x0017U, 0x0017U, 0x0000U,
    0x0037U, 0x0294U, 0x0294U, 0x0000U, 0x0316U, 0x0316U, 0x0316U, 0x0316U, 0x0316U,
    0x0038U, 0x019aU, 0x019aU, 0x019aU, 0x019aU, 0x019aU, 0x0000U, 0x0335U, 0x0335U,
    0x0038U, 0x0062U, 0x0062U, 0x0062U, 0x0062U, 0x0000U, 0x01a4U, 0x01a4U, 0x01a4U,
    0x0039U, 0x0240U, 0x0240U, 0x0240U, 0x0000U, 0x01aeU, 0x01aeU, 0x01aeU, 0x01aeU,
    0x0039U, 0x01aeU, 0x01aeU, 0x01aeU, 0x01aeU, 0x01aeU, 0x01aeU, 0x01aeU, 0x01aeU,
    0x003aU, 0x0000U, 0x0000U, 0x01aeU, 0x01aeU, 0x01aeU, 0x01aeU, 0x0000U, 0x0000U,
    0x003aU, 0x01aeU, 0x01aeU, 0x01aeU, 0x0000U, 0x000bU, 0x000cU, 0x000dU, 0x000dU,
    0x003bU, 0x0063U, 0x0063U, 0x0063U, 0x0063U, 0x0000U, 0x000eU, 0x000eU, 0x0000U,
    0x003bU, 0x0000U, 0x01b8U, 0x01b8U, 0x01b8U, 0x0000U, 0x01b8U, 0x01b8U, 0x0000U,
    0x003cU, 0x006fU, 0x006fU, 0x006fU, 0x006fU, 0x006fU, 0x0000U, 0x0018U, 0x0018U,
    0x003cU, 0x01c2U, 0x01c2U, 0x01c2U, 0x0000U, 0x0070U, 0x0070U, 0x0070U, 0x0070U,
    0x003dU, 0x0000U, 0x01ccU, 0x01ccU, 0x01ccU, 0x01ccU, 0x0000U, 0x01ccU, 0x0000U,
    0x003dU, 0x01ccU, 0x01ccU, 0x01ccU, 0x01ccU, 0x01ccU, 0x01ccU, 0x01ccU, 0x01ccU,
    0x003eU, 0x0000U, 0x0071U, 0x0071U, 0x0071U, 0x0071U, 0x0071U, 0x0000U, 0x0000U,
    0x003eU, 0x001aU, 0x001aU, 0x001aU, 0x0000U, 0x001bU, 0x0000U, 0x001aU, 0x0000U,
    0x003fU, 0x0072U, 0x0072U, 0x0072U, 0x0000U, 0x01d6U, 0x0000U, 0x01d6U, 0x01d6U,
    0x003fU, 0x0000U, 0x0029U, 0x0029U, 0x0029U, 0x0000U, 0x0029U, 0x0029U, 0x0000U,
    0x0040U, 0x0029U, 0x0029U, 0x0000U, 0x0029U, 0x0029U, 0x0029U, 0x0000U, 0x0029U,
    0x0040U, 0x01e0U, 0x01e0U, 0x01e0U, 0x0000U, 0x01e0U, 0x01e0U, 0x01e0U, 0x01e0U,
    0x0041U, 0x01e0U, 0x01e0U, 0x0000U, 0x0074U, 0x0074U, 0x0074U, 0x0074U, 0x0074U,
    0x0041U, 0x0252U, 0x0252U, 0x001dU, 0x0252U, 0x0000U, 0x001cU, 0x001cU, 0x001cU,
    0x0042U, 0x0000U, 0x0385U, 0x0385U, 0x0385U, 0x0000U, 0x01f4U, 0x01f4U, 0x0000U,
    0x0042U, 0x0000U, 0x0000U, 0x01feU, 0x01feU, 0x01feU, 0x01feU, 0x0000U, 0x0000U,
    0x0043U, 0x0245U, 0x0245U, 0x0245U, 0x0245U, 0x0000U, 0x0246U, 0x0246U, 0x0000U,
    0x0043U, 0x0244U, 0x0244U, 0x0244U, 0x0000U, 0x024eU, 0x024eU, 0x024eU, 0x0000U,
    0x0044U, 0x03a6U, 0x0000U, 0x03a6U, 0x03a6U, 0x03a6U, 0x0000U, 0x03a6U, 0x03a6U,
    0x0044U, 0x0000U, 0x03beU, 0x03beU, 0x03beU, 0x0000U, 0x0212U, 0x0212U, 0x0000U,
    0x0045U, 0x0076U, 0x0076U, 0x0076U, 0x0000U, 0x0212U, 0x0212U, 0x0212U, 0x0000U,
    0x0045U, 0x0000U, 0x0217U, 0x0217U, 0x0000U, 0x0226U, 0x0226U, 0x0226U, 0x0000U,
    0x0046U, 0x0000U, 0x0345U, 0x0345U, 0x0000U, 0x0345U, 0x0000U, 0x0345U, 0x0000U,
    0x0046U, 0x0000U, 0x03d0U, 0x03d0U, 0x03d0U, 0x03d0U, 0x03d0U, 0x03d0U, 0x0000U,
    0x0080U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U
};
#else
const uint16_t kEnglishFlagTable[9 * 143] = {
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0001U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE,
    0x0001U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0002U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0002U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0003U, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE, 0x0000U, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE,
    0x0003U, SHENMUE_FLAG_JHD0_SA1116_DOJO_TALK_DONE, SHENMUE_FLAG_JHD0_SA1116_DOJO_TALK_DONE, 0, SHENMUE_FLAG_JHD0_SA1116_DOJO_TALK_DONE, SHENMUE_FLAG_JHD0_SA1116_DOJO_TALK_DONE, SHENMUE_FLAG_JHD0_SA1116_DOJO_TALK_DONE, SHENMUE_FLAG_JHD0_SA1116_DOJO_TALK_DONE, 0x0000U,
    0x0004U, SHENMUE_FLAG_JHD0_KHKS_HINT_INTRO_SEEN, SHENMUE_FLAG_JHD0_KHKS_HINT_INTRO_SEEN, SHENMUE_FLAG_JHD0_KHKS_HINT_INTRO_SEEN, SHENMUE_FLAG_NOTE_CANT_INVOLVE_FUKU, SHENMUE_FLAG_NOTE_CANT_INVOLVE_FUKU, 0x0000U, SHENMUE_FLAG_NOTE_SUMIYA_MAY_KNOW, SHENMUE_FLAG_NOTE_SUMIYA_MAY_KNOW,
    0x0004U, SHENMUE_FLAG_JD00_KAME_YAMAMOTO_SEARCH_STARTED, SHENMUE_FLAG_JD00_KAME_YAMAMOTO_SEARCH_STARTED, SHENMUE_FLAG_JD00_KAME_YAMAMOTO_SEARCH_STARTED, SHENMUE_FLAG_JD00_KAME_YAMAMOTO_SEARCH_STARTED, 0x0000U, SHENMUE_FLAG_JU00_CATA1_NBO_BRANCH_CHOSEN, SHENMUE_FLAG_JU00_CATA1_NBO_BRANCH_CHOSEN, SHENMUE_FLAG_JU00_CATA1_NBO_BRANCH_CHOSEN,
    0x0005U, SHENMUE_FLAG_JU00_CATA1_NBO_BRANCH_CHOSEN, SHENMUE_FLAG_JU00_CATA1_NBO_BRANCH_CHOSEN, 0x0000U, 0x0000U, SHENMUE_FLAG_PROGRESS_STEP_14_REACHED, SHENMUE_FLAG_PROGRESS_STEP_14_REACHED, SHENMUE_FLAG_PROGRESS_STEP_14_REACHED, SHENMUE_FLAG_PROGRESS_STEP_14_REACHED,
    0x0005U, SHENMUE_FLAG_NOTE_CLUE_SURROUNDED_BY_FLOWERS, SHENMUE_FLAG_NOTE_CLUE_SURROUNDED_BY_FLOWERS, SHENMUE_FLAG_NOTE_CLUE_SURROUNDED_BY_FLOWERS, 0x0000U, SHENMUE_FLAG_NOTE_NOZOMI_SPLASHED_BY_BLACK_CAR, SHENMUE_FLAG_NOTE_NOZOMI_SPLASHED_BY_BLACK_CAR, SHENMUE_FLAG_NOTE_NOZOMI_SPLASHED_BY_BLACK_CAR, SHENMUE_FLAG_NOTE_NOZOMI_SPLASHED_BY_BLACK_CAR,
    0x0006U, SHENMUE_FLAG_PROGRESS_STEP_1E_REACHED, SHENMUE_FLAG_PROGRESS_STEP_1E_REACHED, SHENMUE_FLAG_PROGRESS_STEP_1E_REACHED, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_DANCES_TO_CHEERFUL_MUSIC, SHENMUE_FLAG_NOTE_CLUE_DANCES_TO_CHEERFUL_MUSIC, SHENMUE_FLAG_NOTE_CLUE_DANCES_TO_CHEERFUL_MUSIC, SHENMUE_FLAG_NOTE_CLUE_DANCES_TO_CHEERFUL_MUSIC,
    0x0006U, SHENMUE_FLAG_PROGRESS_STEP_28_REACHED, SHENMUE_FLAG_PROGRESS_STEP_28_REACHED, SHENMUE_FLAG_PROGRESS_STEP_28_REACHED, SHENMUE_FLAG_PROGRESS_STEP_28_REACHED, 0x0000U, SHENMUE_FLAG_NOTE_ASK_TAO_AT_AJIICHI, SHENMUE_FLAG_NOTE_ASK_TAO_AT_AJIICHI, SHENMUE_FLAG_NOTE_ASK_TAO_AT_AJIICHI,
    0x0007U, SHENMUE_FLAG_NOTE_CLUE_COOK_SHOWS_NEW_PATH, SHENMUE_FLAG_NOTE_CLUE_COOK_SHOWS_NEW_PATH, SHENMUE_FLAG_NOTE_CLUE_COOK_SHOWS_NEW_PATH, 0x0000U, SHENMUE_FLAG_NOTE_AJIICHI_ACROSS_FROM_HATTORI, SHENMUE_FLAG_NOTE_AJIICHI_ACROSS_FROM_HATTORI, SHENMUE_FLAG_NOTE_AJIICHI_ACROSS_FROM_HATTORI, SHENMUE_FLAG_NOTE_AJIICHI_ACROSS_FROM_HATTORI,
    0x0007U, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0008U, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES,
    0x0008U, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, 0x0000U, 0x0000U, SHENMUE_FLAG_NOTE_EX_THREE_BLADES_YONG_AND_WU, SHENMUE_FLAG_NOTE_EX_THREE_BLADES_YONG_AND_WU, SHENMUE_FLAG_NOTE_EX_THREE_BLADES_YONG_AND_WU, 0x0000U,
    0x0009U, SHENMUE_FLAG_NOTE_EX_THREE_BLADES_YONG_AND_WU, SHENMUE_FLAG_NOTE_EX_THREE_BLADES_YONG_AND_WU, SHENMUE_FLAG_NOTE_EX_THREE_BLADES_YONG_AND_WU, 0x0000U, SHENMUE_FLAG_NOTE_VISIT_LIU_BARBER, SHENMUE_FLAG_NOTE_VISIT_LIU_BARBER, SHENMUE_FLAG_NOTE_VISIT_LIU_BARBER, 0x0000U,
    0x0009U, SHENMUE_FLAG_RYU_EVENT_ACTIVE, SHENMUE_FLAG_RYU_EVENT_ACTIVE, SHENMUE_FLAG_RYU_EVENT_ACTIVE, SHENMUE_FLAG_RYU_EVENT_ACTIVE, SHENMUE_FLAG_NOTE_SUZUME_PARK_NEAR_YAMAJI_SOBA, SHENMUE_FLAG_NOTE_SUZUME_PARK_NEAR_YAMAJI_SOBA, 0x0000U, 0x0000U,
    0x000aU, SHENMUE_FLAG_NOTE_CLUE_GUIDE_IN_PARK, SHENMUE_FLAG_NOTE_CLUE_GUIDE_IN_PARK, SHENMUE_FLAG_NOTE_CLUE_GUIDE_IN_PARK, 0x0000U, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE,
    0x000aU, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, 0, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, 0,
    0x000bU, SHENMUE_FLAG_NOTE_SAILORS_IN_BARS_AT_NIGHT, SHENMUE_FLAG_NOTE_SAILORS_IN_BARS_AT_NIGHT, SHENMUE_FLAG_NOTE_SAILORS_IN_BARS_AT_NIGHT, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_NEON_LIGHTS_GUIDE, SHENMUE_FLAG_NOTE_CLUE_NEON_LIGHTS_GUIDE, SHENMUE_FLAG_NOTE_CLUE_NEON_LIGHTS_GUIDE, 0x0000U,
    0x000bU, SHENMUE_FLAG_NOTE_SAILORS_FREQUENT_BARS, SHENMUE_FLAG_NOTE_SAILORS_FREQUENT_BARS, SHENMUE_FLAG_NOTE_SAILORS_FREQUENT_BARS, SHENMUE_FLAG_NOTE_SAILORS_FREQUENT_BARS, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_WAITS_ON_DARK_STREET, SHENMUE_FLAG_NOTE_CLUE_WAITS_ON_DARK_STREET, SHENMUE_FLAG_NOTE_CLUE_WAITS_ON_DARK_STREET,
    0x000cU, SHENMUE_FLAG_DJAZ_BALL_EVENT_SUCCESS, SHENMUE_FLAG_DJAZ_BALL_EVENT_SUCCESS, SHENMUE_FLAG_NOTE_HEARTBEATS_NEAR_MOTORCYCLE_SHOP, SHENMUE_FLAG_NOTE_HEARTBEATS_NEAR_MOTORCYCLE_SHOP, SHENMUE_FLAG_NOTE_HEARTBEATS_ON_MAHJONG_PARLOR_SIDE, SHENMUE_FLAG_NOTE_HEARTBEATS_ON_MAHJONG_PARLOR_SIDE, SHENMUE_FLAG_NOTE_HEARTBEATS_BY_SLOT_HOUSE, SHENMUE_FLAG_NOTE_HEARTBEATS_NEAR_BAR_LINDA,
    0x000cU, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, 0, 0x0000U,
    0x000dU, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, 0x0000U, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, 0x0000U,
    0x000dU, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_ON_NIGHT_STREETS, SHENMUE_FLAG_NOTE_CLUE_ON_NIGHT_STREETS, SHENMUE_FLAG_NOTE_CLUE_ON_NIGHT_STREETS, SHENMUE_FLAG_NOTE_CLUE_ON_NIGHT_STREETS, 0x0000U,
    0x000eU, SHENMUE_FLAG_NOTE_VISIT_NAGAI_INDUSTRIES, SHENMUE_FLAG_NOTE_VISIT_NAGAI_INDUSTRIES, SHENMUE_FLAG_NOTE_VISIT_NAGAI_INDUSTRIES, SHENMUE_FLAG_NOTE_VISIT_NAGAI_INDUSTRIES, 0x0000U, SHENMUE_FLAG_NOTE_VISIT_NAGAI_INDUSTRIES, SHENMUE_FLAG_NOTE_VISIT_NAGAI_INDUSTRIES, 0x0000U,
    0x000eU, SHENMUE_FLAG_NOTE_CLUE_SEEK_AMUSEMENT, SHENMUE_FLAG_NOTE_CLUE_SEEK_AMUSEMENT, SHENMUE_FLAG_NOTE_CLUE_SEEK_AMUSEMENT, 0x0000U, SHENMUE_FLAG_NOTE_CHARLIE_IN_DOBUITA_AT_NIGHT, SHENMUE_FLAG_NOTE_CHARLIE_IN_DOBUITA_AT_NIGHT, 0x0000U, 0x0000U,
    0x000fU, SHENMUE_FLAG_NOTE_CHARLIE_AT_MILITARY_SURPLUS, SHENMUE_FLAG_NOTE_CHARLIE_AT_MILITARY_SURPLUS, 0x0000U, SHENMUE_FLAG_NOTE_JUPITORS_JACKETS_AT_7, SHENMUE_FLAG_NOTE_JUPITORS_JACKETS_AT_7, 0x0000U, SHENMUE_FLAG_NOTE_ASK_TSURUOKA_AT_JACKET_SHOP, SHENMUE_FLAG_NOTE_ASK_TSURUOKA_AT_JACKET_SHOP,
    0x000fU, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, 0x0000U, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, 0x0000U, 0x0000U,
    0x0010U, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, 0x0000U, SHENMUE_FLAG_NOTE_ASK_AKEMI_AT_YOKOSUKA_BAR, SHENMUE_FLAG_NOTE_ASK_AKEMI_AT_YOKOSUKA_BAR, 0x0000U, SHENMUE_FLAG_NOTE_ASK_SAIJO_ABOUT_TATTOO_PARLOR, 0x0000U,
    0x0010U, SHENMUE_FLAG_NOTE_CLUE_TWO_MEN_WITH_ARM_TATTOOS, SHENMUE_FLAG_NOTE_CLUE_TWO_MEN_WITH_ARM_TATTOOS, SHENMUE_FLAG_NOTE_CLUE_TWO_MEN_WITH_ARM_TATTOOS, SHENMUE_FLAG_NOTE_CLUE_TWO_MEN_NEAR_MOTORCYCLES, SHENMUE_FLAG_NOTE_CLUE_TWO_MEN_NEAR_MOTORCYCLES, SHENMUE_FLAG_NOTE_CLUE_TWO_MEN_NEAR_MOTORCYCLES, 0x0000U, 0x0000U,
    0x0011U, SHENMUE_FLAG_NOTE_BIKERS_MAY_KNOW_TATTOO_PARLOR, SHENMUE_FLAG_NOTE_BIKERS_MAY_KNOW_TATTOO_PARLOR, SHENMUE_FLAG_NOTE_BIKERS_MAY_KNOW_TATTOO_PARLOR, 0x0000U, SHENMUE_FLAG_NOTE_TATTOOED_MAN_AT_YOU_ARCADE, SHENMUE_FLAG_NOTE_TATTOOED_MAN_AT_YOU_ARCADE, SHENMUE_FLAG_NOTE_TATTOOED_MAN_AT_YOU_ARCADE, SHENMUE_FLAG_NOTE_TATTOOED_MAN_AT_YOU_ARCADE,
    0x0011U, SHENMUE_FLAG_NOTE_CLUE_OLD_APARTMENT, SHENMUE_FLAG_NOTE_CLUE_OLD_APARTMENT, SHENMUE_FLAG_NOTE_CLUE_OLD_APARTMENT, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_APARTMENT_DRAGON_DOOR, SHENMUE_FLAG_NOTE_CLUE_APARTMENT_DRAGON_DOOR, SHENMUE_FLAG_NOTE_CLUE_APARTMENT_DRAGON_DOOR, SHENMUE_FLAG_NOTE_CLUE_APARTMENT_DRAGON_DOOR,
    0x0012U, SHENMUE_FLAG_NOTE_TATTOO_PARLOR_AT_HEIGHTS, SHENMUE_FLAG_NOTE_TATTOO_PARLOR_AT_HEIGHTS, 0x0000U, SHENMUE_FLAG_TATQ_HORS_EVENT_PENDING, SHENMUE_FLAG_TATQ_HORS_EVENT_PENDING, SHENMUE_FLAG_TATQ_HORS_EVENT_PENDING, 0x0000U, 0x0000U,
    0x0012U, SHENMUE_FLAG_TATQ_HORS_EVENT_PENDING, SHENMUE_FLAG_TATQ_HORS_EVENT_PENDING, SHENMUE_FLAG_NOTE_HEIGHTS_BY_MANPUKUKEN, SHENMUE_FLAG_NOTE_HEIGHTS_BY_MANPUKUKEN, SHENMUE_FLAG_NOTE_HEIGHTS_NEAR_YOKOSUKA_BAR, SHENMUE_FLAG_NOTE_LEAD_ON_CHARLIE, SHENMUE_FLAG_NOTE_LEAD_ON_CHARLIE, 0x0000U,
    0x0013U, SHENMUE_FLAG_NOTE_LEAD_ON_CHARLIE, SHENMUE_FLAG_NOTE_LEAD_ON_CHARLIE, SHENMUE_FLAG_NOTE_LEAD_ON_CHARLIE, 0x0000U, SHENMUE_FLAG_TATQ_FOLLOWUP_COMPLETE, SHENMUE_FLAG_TATQ_FOLLOWUP_COMPLETE, SHENMUE_FLAG_TATQ_FOLLOWUP_COMPLETE, 0x0000U,
    0x0013U, SHENMUE_FLAG_NOTE_CLUE_POND_AND_CHERRY_TREE, SHENMUE_FLAG_NOTE_CLUE_POND_AND_CHERRY_TREE, SHENMUE_FLAG_NOTE_CLUE_POND_AND_CHERRY_TREE, 0x0000U, SHENMUE_FLAG_D000_YBHN_EVENT_DONE, SHENMUE_FLAG_D000_YBHN_EVENT_DONE, SHENMUE_FLAG_D000_YBHN_EVENT_DONE, 0,
    0x0014U, SHENMUE_FLAG_JOMO_A01124_INE_EVENT_DONE, SHENMUE_FLAG_JOMO_A01124_INE_EVENT_DONE, SHENMUE_FLAG_JOMO_A01124_INE_EVENT_DONE, 0x0000U, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, 0x0000U,
    0x0014U, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, 0x0000U, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE,
    0x0015U, SHENMUE_FLAG_JOMO_POST_DNOZ_ROUTE_ACTIVE, SHENMUE_FLAG_JOMO_POST_DNOZ_ROUTE_ACTIVE, SHENMUE_FLAG_JOMO_POST_DNOZ_ROUTE_ACTIVE, SHENMUE_FLAG_JOMO_POST_DNOZ_ROUTE_ACTIVE, SHENMUE_FLAG_NOTE_TALK_TO_LIU, SHENMUE_FLAG_NOTE_TALK_TO_LIU, SHENMUE_FLAG_NOTE_TALK_TO_LIU, SHENMUE_FLAG_NOTE_GO_TO_AJIICHI,
    0x0015U, SHENMUE_FLAG_D000_YKHI_EVENT_PENDING, SHENMUE_FLAG_D000_YKHI_EVENT_PENDING, SHENMUE_FLAG_D000_YKHI_EVENT_PENDING, SHENMUE_FLAG_D000_YKHI_EVENT_PENDING, SHENMUE_FLAG_NOTE_WANG_ON_DOBUITA_BACK_STREET, SHENMUE_FLAG_NOTE_WANG_ON_DOBUITA_BACK_STREET, SHENMUE_FLAG_NOTE_WANG_AT_VENDING_MACHINE, SHENMUE_FLAG_NOTE_WANG_AT_VENDING_MACHINE,
    0x0016U, SHENMUE_FLAG_NOTE_CLUE_HELP_ONE_TROUBLED, SHENMUE_FLAG_NOTE_CLUE_HELP_ONE_TROUBLED, SHENMUE_FLAG_NOTE_CLUE_HELP_ONE_TROUBLED, 0x0000U, SHENMUE_FLAG_NOTE_WANG_COULD_NOT_READ_LETTER, SHENMUE_FLAG_NOTE_WANG_COULD_NOT_READ_LETTER, 0x0000U, 0x0000U,
    0x0016U, SHENMUE_FLAG_NOTE_ASK_WHO_READS_CHINESE, SHENMUE_FLAG_NOTE_ASK_WHO_READS_CHINESE, SHENMUE_FLAG_NOTE_ASK_WHO_READS_CHINESE, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_EAST_AMONG_OLD_CHINA, SHENMUE_FLAG_NOTE_CLUE_EAST_AMONG_OLD_CHINA, SHENMUE_FLAG_NOTE_CLUE_EAST_AMONG_OLD_CHINA, SHENMUE_FLAG_NOTE_CLUE_EAST_AMONG_OLD_CHINA,
    0x0017U, SHENMUE_FLAG_D000_VENDING_MACHINE_PURCHASED_ONCE, SHENMUE_FLAG_D000_VENDING_MACHINE_PURCHASED_ONCE, SHENMUE_FLAG_D000_VENDING_MACHINE_PURCHASED_ONCE, SHENMUE_FLAG_D000_VENDING_MACHINE_PURCHASED_ONCE, SHENMUE_FLAG_NOTE_RUSSIYA_NEAR_WATER_DRAGON_2, SHENMUE_FLAG_NOTE_RUSSIYA_NEAR_WATER_DRAGON_2, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE,
    0x0017U, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE,
    0x0018U, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, 0x0000U, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE,
    0x0018U, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_NOTE_USE_TOBACCO_SHOP_PHONE, 0x0000U, SHENMUE_FLAG_NOTE_ALTAR_SCROLL_HEAVEN_DRAGON, SHENMUE_FLAG_NOTE_ALTAR_SCROLL_HEAVEN_DRAGON, SHENMUE_FLAG_NOTE_ALTAR_SCROLL_HEAVEN_DRAGON, SHENMUE_FLAG_NOTE_ALTAR_SCROLL_HEAVEN_DRAGON,
    0x0019U, SHENMUE_FLAG_NOTE_CLUE_TERMS_INTERCHANGEABLE, SHENMUE_FLAG_NOTE_CLUE_TERMS_INTERCHANGEABLE, SHENMUE_FLAG_NOTE_CLUE_TERMS_INTERCHANGEABLE, SHENMUE_FLAG_NOTE_HEAVEN_IS_DRAGON_EARTH_IS_COMRADE, SHENMUE_FLAG_NOTE_HEAVEN_IS_DRAGON_EARTH_IS_COMRADE, SHENMUE_FLAG_NOTE_HEAVEN_IS_DRAGON_EARTH_IS_COMRADE, SHENMUE_FLAG_NOTE_HEAVEN_IS_DRAGON_EARTH_IS_COMRADE, SHENMUE_FLAG_NOTE_HEAVEN_IS_DRAGON_EARTH_IS_COMRADE,
    0x0019U, SHENMUE_FLAG_E1032_PHONE_I_BRANCH_UNLOCKED, SHENMUE_FLAG_E1032_PHONE_I_BRANCH_UNLOCKED, 0x0000U, SHENMUE_FLAG_E1032_PHONE_I_BRANCH_UNLOCKED, SHENMUE_FLAG_E1032_PHONE_I_BRANCH_UNLOCKED, SHENMUE_FLAG_NOTE_ADDRESS_FROM_PHONE_NUMBER, SHENMUE_FLAG_NOTE_ADDRESS_FROM_PHONE_NUMBER, SHENMUE_FLAG_NOTE_ADDRESS_FROM_PHONE_NUMBER,
    0x001aU, SHENMUE_FLAG_NOTE_CALL_104, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_ONE_FOND_OF_YOU, SHENMUE_FLAG_NOTE_CLUE_ONE_FOND_OF_YOU, SHENMUE_FLAG_NOTE_CLUE_ONE_FOND_OF_YOU, 0x0000U, SHENMUE_FLAG_E1032_PHONE_I_BRANCH_DONE, SHENMUE_FLAG_E1032_PHONE_I_BRANCH_DONE,
    0x001aU, SHENMUE_FLAG_NOTE_CLUE_SHOP_NEAR_BUS_STOP, SHENMUE_FLAG_NOTE_CLUE_SHOP_NEAR_BUS_STOP, SHENMUE_FLAG_NOTE_CLUE_SHOP_NEAR_BUS_STOP, 0, SHENMUE_FLAG_SPEND_BUDGET_BONUS_ACTIVE, SHENMUE_FLAG_SPEND_BUDGET_BONUS_ACTIVE, SHENMUE_FLAG_SPEND_BUDGET_BONUS_ACTIVE, SHENMUE_FLAG_SPEND_BUDGET_BONUS_ACTIVE,
    0x001bU, 0x0000U, SHENMUE_FLAG_SPEND_BUDGET_BONUS_ACTIVE, SHENMUE_FLAG_SPEND_BUDGET_BONUS_ACTIVE, SHENMUE_FLAG_SPEND_BUDGET_BONUS_ACTIVE, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_KEEP_SEARCHING, SHENMUE_FLAG_NOTE_CLUE_KEEP_SEARCHING, 0x0000U,
    0x001bU, SHENMUE_FLAG_MFSY_COFFEE_ROUTE_ENABLED, SHENMUE_FLAG_MFSY_COFFEE_ROUTE_ENABLED, SHENMUE_FLAG_NOTE_CHECK_WAREHOUSE_NUMBERS, SHENMUE_FLAG_MFSY_GORO_QTE_COMPLETE, SHENMUE_FLAG_MFSY_GORO_QTE_COMPLETE, SHENMUE_FLAG_MFSY_GORO_QTE_COMPLETE, SHENMUE_FLAG_MFSY_GORO_QTE_COMPLETE, SHENMUE_FLAG_MFSY_GORO_QTE_COMPLETE,
    0x001cU, SHENMUE_FLAG_MFSY_COFFEE_SPECIAL_VARIANT, SHENMUE_FLAG_MFSY_COFFEE_SPECIAL_VARIANT, SHENMUE_FLAG_MFSY_COFFEE_SPECIAL_VARIANT, 0x0000U, SHENMUE_FLAG_MFSY_BOX_RESCUE_ROUTE_UNLOCKED, SHENMUE_FLAG_MFSY_BOX_RESCUE_ROUTE_UNLOCKED, SHENMUE_FLAG_MFSY_BOX_RESCUE_ROUTE_UNLOCKED, SHENMUE_FLAG_MFSY_BOX_RESCUE_ROUTE_UNLOCKED,
    0x001cU, SHENMUE_FLAG_NOTE_CLUE_ALLEY_WITH_WOODEN_CRATES, SHENMUE_FLAG_NOTE_CLUE_ALLEY_WITH_WOODEN_CRATES, SHENMUE_FLAG_NOTE_CLUE_ALLEY_WITH_WOODEN_CRATES, 0x0000U, SHENMUE_FLAG_MS8S_MAIN_EVENT_COMPLETE, SHENMUE_FLAG_MS8S_MAIN_EVENT_COMPLETE, SHENMUE_FLAG_MS8S_MAIN_EVENT_COMPLETE, SHENMUE_FLAG_MS8S_MAIN_EVENT_COMPLETE,
    0x001dU, SHENMUE_FLAG_MS8S_MAIN_EVENT_COMPLETE, SHENMUE_FLAG_MS8S_MAIN_EVENT_COMPLETE, SHENMUE_FLAG_NOTE_HISAKA_KNOWS_HARBOR, SHENMUE_FLAG_NOTE_HISAKA_KNOWS_HARBOR, SHENMUE_FLAG_NOTE_HISAKA_KNOWS_HARBOR, SHENMUE_FLAG_NOTE_CLUE_SEA_WIND_FROM_NW, SHENMUE_FLAG_NOTE_CLUE_SEA_WIND_FROM_NW, SHENMUE_FLAG_NOTE_CLUE_SEA_WIND_FROM_NW,
    0x001dU, SHENMUE_FLAG_NOTE_OLD_WAREHOUSE_DISTRICT_IS_NW, SHENMUE_FLAG_NOTE_OLD_WAREHOUSE_DISTRICT_IS_NW, 0x0000U, SHENMUE_FLAG_NOTE_SNEAK_IN_AT_NIGHT, SHENMUE_FLAG_NOTE_SNEAK_IN_AT_NIGHT, 0x0000U, SHENMUE_FLAG_NOTE_FEW_GUARDS_ON_NIGHT_SHIFT, SHENMUE_FLAG_NOTE_FEW_GUARDS_ON_NIGHT_SHIFT,
    0x001eU, SHENMUE_FLAG_NOTE_SNEAK_IN_AT_NIGHT, SHENMUE_FLAG_NOTE_SNEAK_IN_AT_NIGHT, SHENMUE_FLAG_NOTE_SNEAK_IN_AT_NIGHT, SHENMUE_FLAG_NOTE_SNEAK_IN_AT_NIGHT, 0x0000U, SHENMUE_FLAG_MFSY_HISA_REQUEST_ACCEPTED, SHENMUE_FLAG_MFSY_HISA_REQUEST_ACCEPTED, SHENMUE_FLAG_MFSY_HISA_REQUEST_ACCEPTED,
    0x001eU, SHENMUE_FLAG_MFSY_HISA_REQUEST_ACCEPTED, SHENMUE_FLAG_NOTE_MAI_NEAR_WAREHOUSE_17, SHENMUE_FLAG_NOTE_MAI_NEAR_WAREHOUSE_17, SHENMUE_FLAG_NOTE_MAI_NEAR_WAREHOUSE_17, 0x0000U, SHENMUE_FLAG_NOTE_REPORT_MAI_TO_HISAKA, SHENMUE_FLAG_NOTE_REPORT_MAI_TO_HISAKA, 0x0000U,
    0x001fU, SHENMUE_FLAG_NOTE_REPORT_MAI_TO_HISAKA, SHENMUE_FLAG_NOTE_REPORT_MAI_TO_HISAKA, SHENMUE_FLAG_NOTE_REPORT_MAI_TO_HISAKA, 0x0000U, SHENMUE_FLAG_NOTE_WHAT_HAPPENED_TO_MAI, SHENMUE_FLAG_NOTE_WHAT_HAPPENED_TO_MAI, SHENMUE_FLAG_NOTE_WHAT_HAPPENED_TO_MAI, 0x0000U,
    0x001fU, SHENMUE_FLAG_NOTE_CLUE_FORTUNE_IN_NW_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_FORTUNE_IN_NW_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_FORTUNE_IN_NW_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_FORTUNE_IN_NW_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_FORTUNE_IN_NW_AT_NIGHT, 0, 0x0000U, 0x0000U,
    0x0020U, SHENMUE_FLAG_NOTE_AFTER_8PM_GUARD_SHIFT, SHENMUE_FLAG_NOTE_AFTER_8PM_GUARD_SHIFT, SHENMUE_FLAG_NOTE_AFTER_8PM_GUARD_SHIFT, SHENMUE_FLAG_NOTE_AFTER_8PM_GUARD_SHIFT, SHENMUE_FLAG_NOTE_AFTER_8PM_GUARD_SHIFT, SHENMUE_FLAG_MKSG_MS08_TRANSITION_TRIGGERED, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE,
    0x0020U, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE,
    0x0021U, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, 0x0000U, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE,
    0x0021U, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, 0, 0,
    0x0022U, SHENMUE_FLAG_NOTE_CLUE_SOMEONE_FAMILIAR, SHENMUE_FLAG_NOTE_CLUE_SOMEONE_FAMILIAR, SHENMUE_FLAG_NOTE_CLUE_SOMEONE_FAMILIAR, 0x0000U, 0x0000U, SHENMUE_FLAG_JHD0_SORA_SCENE_PENDING, SHENMUE_FLAG_JHD0_SORA_SCENE_PENDING, 0x0000U,
    0x0022U, SHENMUE_FLAG_JHD0_AKIR_INE_DUO_SCENE_COMPLETE, SHENMUE_FLAG_JHD0_AKIR_INE_DUO_SCENE_COMPLETE, SHENMUE_FLAG_JHD0_AKIR_INE_DUO_SCENE_COMPLETE, 0x0000U, SHENMUE_FLAG_JHD0_AKIR_INE_DUO_SCENE_COMPLETE, SHENMUE_FLAG_JHD0_AKIR_INE_DUO_SCENE_COMPLETE, 0x0000U, 0x0000U,
    0x0023U, SHENMUE_FLAG_NOTE_CLUE_ELDER_AMONG_ANTIQUES, SHENMUE_FLAG_NOTE_CLUE_ELDER_AMONG_ANTIQUES, SHENMUE_FLAG_NOTE_CLUE_ELDER_AMONG_ANTIQUES, SHENMUE_FLAG_NOTE_CLUE_ELDER_AMONG_ANTIQUES, SHENMUE_FLAG_NOTE_CLUE_ELDER_AMONG_ANTIQUES, SHENMUE_FLAG_NOTE_ANTIQUE_SHOP_OPPOSITE_LUNCH_BOX, SHENMUE_FLAG_NOTE_ANTIQUE_SHOP_OPPOSITE_LUNCH_BOX, SHENMUE_FLAG_NOTE_ANTIQUE_SHOP_OPPOSITE_LUNCH_BOX,
    0x0023U, SHENMUE_FLAG_DKTY_TUBA_CUTSCENE_COMPLETE, SHENMUE_FLAG_DKTY_TUBA_CUTSCENE_COMPLETE, SHENMUE_FLAG_DKTY_TUBA_CUTSCENE_COMPLETE, 0x0000U, SHENMUE_FLAG_JD00_TAIKE_EVENT_DONE, SHENMUE_FLAG_JD00_TAIKE_EVENT_DONE, SHENMUE_FLAG_JD00_TAIKE_EVENT_DONE, 0,
    0x0024U, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES,
    0x0024U, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, 0,
    0x0025U, SHENMUE_FLAG_NOTE_CLUE_ITEM_NEAR_IN_THE_DARK, SHENMUE_FLAG_NOTE_CLUE_ITEM_NEAR_IN_THE_DARK, SHENMUE_FLAG_NOTE_CLUE_ITEM_NEAR_IN_THE_DARK, 0x0000U, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_PENDING, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_PENDING, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_PENDING, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_PENDING,
    0x0025U, SHENMUE_FLAG_NOTE_CLUE_SWORD_THEN_HANDGUARD, SHENMUE_FLAG_NOTE_CLUE_SWORD_THEN_HANDGUARD, SHENMUE_FLAG_NOTE_CLUE_SWORD_THEN_HANDGUARD, SHENMUE_FLAG_NOTE_CLUE_SWORD_THEN_HANDGUARD, 0x0000U, SHENMUE_FLAG_NOTE_HANGING_SCROLL_MEANING, SHENMUE_FLAG_NOTE_HANGING_SCROLL_MEANING, SHENMUE_FLAG_NOTE_HANGING_SCROLL_MEANING,
    0x0026U, SHENMUE_FLAG_NOTE_ANYTHING_IN_DADS_ROOM, SHENMUE_FLAG_NOTE_ANYTHING_IN_DADS_ROOM, 0x0000U, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_CUTSCENE_SEEN, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_CUTSCENE_SEEN, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_CUTSCENE_SEEN, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_CUTSCENE_SEEN, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_CUTSCENE_SEEN,
    0x0026U, SHENMUE_FLAG_NOTE_CLUE_GODS_HELP_THE_PERSEVERING, SHENMUE_FLAG_NOTE_CLUE_GODS_HELP_THE_PERSEVERING, SHENMUE_FLAG_NOTE_CLUE_GODS_HELP_THE_PERSEVERING, SHENMUE_FLAG_NOTE_CLUE_GODS_HELP_THE_PERSEVERING, SHENMUE_FLAG_NOTE_OLD_PHOTO_OF_DAD, SHENMUE_FLAG_NOTE_OLD_PHOTO_OF_DAD, 0x0000U, SHENMUE_FLAG_NOTE_FLOOR_SCRATCHES,
    0x0027U, SHENMUE_FLAG_NOTE_SHELF_MOVED, SHENMUE_FLAG_NOTE_SHELF_MOVED, 0x0000U, SHENMUE_FLAG_NOTE_SPACE_BEHIND_WALL, SHENMUE_FLAG_NOTE_SPACE_BEHIND_WALL, 0x0000U, SHENMUE_FLAG_NOTE_SPACE_BEHIND_WALL, SHENMUE_FLAG_NOTE_SPACE_BEHIND_WALL,
    0x0027U, SHENMUE_FLAG_NOTE_FUKU_TIPS, SHENMUE_FLAG_NOTE_TIP_FLOOR_SCRATCHES, SHENMUE_FLAG_NOTE_TIP_WALL_DIFFERENT_COLOR, SHENMUE_FLAG_NOTE_TIP_WALL_DIFFERENT_COLOR, 0x0000U, SHENMUE_FLAG_YDB1_SECRET_BOX_OPENING_COMPLETE, SHENMUE_FLAG_YDB1_SECRET_BOX_OPENING_COMPLETE, SHENMUE_FLAG_YDB1_SECRET_BOX_OPENING_COMPLETE,
    0x0028U, SHENMUE_FLAG_NOTE_CLUE_FATHERS_HEAVEN_WORDS, SHENMUE_FLAG_NOTE_CLUE_FATHERS_HEAVEN_WORDS, SHENMUE_FLAG_NOTE_CLUE_FATHERS_HEAVEN_WORDS, SHENMUE_FLAG_NOTE_CLUE_FATHERS_HEAVEN_WORDS, SHENMUE_FLAG_NOTE_CLUE_FATHERS_HEAVEN_WORDS, SHENMUE_FLAG_NOTE_CLUE_FATHERS_HEAVEN_WORDS, SHENMUE_FLAG_NOTE_CLUE_FATHERS_HEAVEN_WORDS, 0x0000U,
    0x0028U, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, 0x0000U,
    0x0029U, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, 0x0000U, 0x0000U,
    0x0029U, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE,
    0x002aU, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG, 0x0000U, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG,
    0x002aU, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, 0x0000U, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE,
    0x002bU, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE,
    0x002bU, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, 0x0000U, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, 0x0000U,
    0x002cU, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE, 0x0000U, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE,
    0x002cU, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, 0x0000U, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE,
    0x002dU, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, 0x0000U, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE,
    0x002dU, SHENMUE_FLAG_JU00_HRSK_CAT_FOLLOWUP_PENDING, SHENMUE_FLAG_JU00_HRSK_CAT_FOLLOWUP_PENDING, SHENMUE_FLAG_JU00_HRSK_CAT_FOLLOWUP_PENDING, SHENMUE_FLAG_JU00_HRSK_CAT_FOLLOWUP_PENDING, 0x0000U, SHENMUE_FLAG_NOTE_KITTEN_FOUND, SHENMUE_FLAG_NOTE_KITTEN_FOUND, SHENMUE_FLAG_NOTE_KITTEN_FOUND,
    0x002eU, 0x0000U, SHENMUE_FLAG_NOTE_GLOBAL_TRAVEL_GOOD_REPUTATION, SHENMUE_FLAG_NOTE_GLOBAL_TRAVEL_GOOD_REPUTATION, SHENMUE_FLAG_NOTE_GLOBAL_TRAVEL_GOOD_REPUTATION, SHENMUE_FLAG_NOTE_GLOBAL_TRAVEL_GOOD_REPUTATION, 0x0000U, 0x0000U, 0x0000U,
    0x002eU, SHENMUE_FLAG_NOTE_ASIA_TRAVEL_BAD_REPUTATION, SHENMUE_FLAG_NOTE_ASIA_TRAVEL_BAD_REPUTATION, SHENMUE_FLAG_NOTE_ASIA_TRAVEL_BAD_REPUTATION, SHENMUE_FLAG_NOTE_ASIA_TRAVEL_BAD_REPUTATION, 0x0000U, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE,
    0x002fU, SHENMUE_FLAG_DSKI_01MIT_CUTSCENE_PHASE_A_DONE, SHENMUE_FLAG_DSKI_01MIT_CUTSCENE_PHASE_A_DONE, SHENMUE_FLAG_ARAR_ETUKO_CASSETTE_REWARD_COMPLETE, SHENMUE_FLAG_ARAR_ETUKO_CASSETTE_REWARD_COMPLETE, 0x0000U, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE,
    0x002fU, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, 0, 0, 0x0000U, 0x0000U, 0x0000U,
    0x0030U, 0x0000U, 0x0000U, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, 0x0000U, 0x0000U,
    0x0030U, 0x0000U, 0x0000U, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, 0x0000U, 0x0000U,
    0x0031U, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, 0x0000U, SHENMUE_FLAG_NOTE_WANG_MAY_KNOW, SHENMUE_FLAG_NOTE_WANG_MAY_KNOW, 0x0000U, SHENMUE_FLAG_NOTE_ASK_SAIJO_AT_YOKOSUKA_BAR, SHENMUE_FLAG_NOTE_ASK_SAIJO_AT_YOKOSUKA_BAR,
    0x0031U, SHENMUE_FLAG_NOTE_TATSUMI_AT_WATER_DRAGON, SHENMUE_FLAG_NOTE_TATSUMI_AT_WATER_DRAGON, SHENMUE_FLAG_NOTE_TATSUMI_AT_WATER_DRAGON, SHENMUE_FLAG_NOTE_TATSUMI_AT_WATER_DRAGON, SHENMUE_FLAG_ARAR_ETUKO_REWARD_ROUTE_COMPLETE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_ROUTE_COMPLETE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_ROUTE_COMPLETE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_ROUTE_COMPLETE,
    0x0032U, SHENMUE_FLAG_NOTE_CLUE_LUCKY_TRAVEL_AGENCY, SHENMUE_FLAG_NOTE_CLUE_LUCKY_TRAVEL_AGENCY, SHENMUE_FLAG_NOTE_CLUE_LUCKY_TRAVEL_AGENCY, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_HE_HAS_GONE, SHENMUE_FLAG_NOTE_CLUE_HE_HAS_GONE, SHENMUE_FLAG_NOTE_CLUE_HE_HAS_GONE, SHENMUE_FLAG_NOTE_CLUE_HE_HAS_GONE,
    0x0032U, SHENMUE_FLAG_NOTE_BOAT_FARE_AT_ASIA_TRAVEL, SHENMUE_FLAG_NOTE_BOAT_FARE_AT_ASIA_TRAVEL, 0x0000U, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED, 0x0000U,
    0x0033U, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED, 0, SHENMUE_FLAG_JOMO_HANA_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_HANA_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_HANA_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_HANA_STAGE_ACTIVE,
    0x0033U, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, 0x0000U, SHENMUE_FLAG_JOMO_HANA_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_HANA_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_HANA_STAGE_ACTIVE,
    0x0034U, SHENMUE_FLAG_JOMO_POST_0172_SCENE2_PROMPT_SHOWN, SHENMUE_FLAG_JOMO_POST_0172_SCENE2_PROMPT_SHOWN, 0x0000U, SHENMUE_FLAG_JOMO_POST_0172_RETURN_PROMPT_SHOWN, SHENMUE_FLAG_JOMO_POST_0172_RETURN_PROMPT_SHOWN, SHENMUE_FLAG_JOMO_POST_0172_RETURN_PROMPT_SHOWN, SHENMUE_FLAG_JOMO_POST_0172_RETURN_PROMPT_SHOWN, 0x0000U,
    0x0034U, SHENMUE_FLAG_GMCT_ROUTE_STARTED, SHENMUE_FLAG_GMCT_ROUTE_STARTED, SHENMUE_FLAG_GMCT_ROUTE_STARTED, SHENMUE_FLAG_GMCT_ROUTE_STARTED, 0x0000U, SHENMUE_FLAG_GMCT_ROUTE_ADVANCED, SHENMUE_FLAG_GMCT_ROUTE_ADVANCED, SHENMUE_FLAG_GMCT_ROUTE_ADVANCED,
    0x0035U, SHENMUE_FLAG_GMCT_ROUTE_ADVANCED, SHENMUE_FLAG_GMCT_ROUTE_ADVANCED, 0x0000U, SHENMUE_FLAG_D000_JIMSE_EVENT_DONE, 0x0000U, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE,
    0x0035U, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, 0x0000U, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE,
    0x0036U, SHENMUE_FLAG_NOTE_CLUE_LUCKY_PERSON_NE_BY_SEA, SHENMUE_FLAG_NOTE_CLUE_LUCKY_PERSON_NE_BY_SEA, SHENMUE_FLAG_NOTE_CLUE_LUCKY_PERSON_NE_BY_SEA, SHENMUE_FLAG_NOTE_CLUE_LUCKY_PERSON_NE_BY_SEA, 0, 0, 0x0000U, 0x0000U,
    0x0036U, SHENMUE_FLAG_NOTE_ASK_FOREMAN_AT_WAREHOUSE_18, SHENMUE_FLAG_NOTE_ASK_FOREMAN_AT_WAREHOUSE_18, SHENMUE_FLAG_NOTE_ASK_FOREMAN_AT_WAREHOUSE_18, SHENMUE_FLAG_NOTE_ASK_FOREMAN_AT_WAREHOUSE_18, 0x0000U, SHENMUE_FLAG_NOTE_ASK_FOREMAN_AT_WAREHOUSE_18, SHENMUE_FLAG_NOTE_ASK_FOREMAN_AT_WAREHOUSE_18, 0x0000U,
    0x0037U, SHENMUE_FLAG_NOTE_NOZOMI_DEPRESSED, SHENMUE_FLAG_NOTE_NOZOMI_DEPRESSED, SHENMUE_FLAG_NOTE_NOZOMI_DEPRESSED, SHENMUE_FLAG_NOTE_NOZOMI_DEPRESSED, 0x0000U, SHENMUE_FLAG_NOTE_NOZOMI_DEPRESSED, SHENMUE_FLAG_NOTE_NOZOMI_DEPRESSED, 0x0000U,
    0x0037U, SHENMUE_FLAG_NOTE_MEET_NOZOMI_AT_SAKURAGAOKA_PARK, SHENMUE_FLAG_NOTE_MEET_NOZOMI_AT_SAKURAGAOKA_PARK, 0x0000U, SHENMUE_FLAG_NOTE_NOZOMI_CRIED, SHENMUE_FLAG_NOTE_NOZOMI_CRIED, SHENMUE_FLAG_NOTE_NOZOMI_CRIED, SHENMUE_FLAG_NOTE_NOZOMI_CRIED, SHENMUE_FLAG_NOTE_NOZOMI_CRIED,
    0x0038U, SHENMUE_FLAG_NOTE_GORO_JOB_AT_WAREHOUSE_1, SHENMUE_FLAG_NOTE_GORO_JOB_AT_WAREHOUSE_1, SHENMUE_FLAG_NOTE_GORO_JOB_AT_WAREHOUSE_1, SHENMUE_FLAG_NOTE_GORO_JOB_AT_WAREHOUSE_1, SHENMUE_FLAG_NOTE_GORO_JOB_AT_WAREHOUSE_1, 0x0000U, SHENMUE_FLAG_NOTE_GO_MEET_GORO, SHENMUE_FLAG_NOTE_GO_MEET_GORO,
    0x0038U, SHENMUE_FLAG_NOTE_CLUE_FISHERMENS_BUILDING, SHENMUE_FLAG_NOTE_CLUE_FISHERMENS_BUILDING, SHENMUE_FLAG_NOTE_CLUE_FISHERMENS_BUILDING, SHENMUE_FLAG_NOTE_CLUE_FISHERMENS_BUILDING, 0x0000U, SHENMUE_FLAG_NOTE_SPEAK_TO_YADA_BY_2PM, SHENMUE_FLAG_NOTE_SPEAK_TO_YADA_BY_2PM, SHENMUE_FLAG_NOTE_SPEAK_TO_YADA_BY_2PM,
    0x0039U, SHENMUE_FLAG_NOTE_ALPHA_TRADING_OFFICE, SHENMUE_FLAG_NOTE_ALPHA_TRADING_OFFICE, SHENMUE_FLAG_NOTE_ALPHA_TRADING_OFFICE, 0x0000U, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE,
    0x0039U, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE,
    0x003aU, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, 0x0000U, 0x0000U, 0x0000U,
    0x003aU, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_NOTE_MAD_ANGELS_MANY_FOREIGNERS, SHENMUE_FLAG_NOTE_MAD_ANGELS_BACKED_BY_CARTEL, SHENMUE_FLAG_NOTE_MAD_ANGELS_BACKED_BY_CARTEL, SHENMUE_FLAG_NOTE_MAD_ANGELS_DUMP_BODIES_AT_SEA, SHENMUE_FLAG_NOTE_MAD_ANGELS_DUMP_BODIES_AT_SEA,
    0x003bU, SHENMUE_FLAG_NOTE_CLUE_FALLEN_ANGELS, SHENMUE_FLAG_NOTE_CLUE_FALLEN_ANGELS, SHENMUE_FLAG_NOTE_CLUE_FALLEN_ANGELS, SHENMUE_FLAG_NOTE_CLUE_FALLEN_ANGELS, 0x0000U, SHENMUE_FLAG_NOTE_MARK_KNOWS_SOMETHING, SHENMUE_FLAG_NOTE_MARK_KNOWS_SOMETHING, SHENMUE_FLAG_NOTE_MARK_KNOWS_SOMETHING,
    0x003bU, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_COMPLETE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_COMPLETE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_COMPLETE, 0x0000U, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_COMPLETE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_COMPLETE, 0x0000U, 0x0000U,
    0x003cU, SHENMUE_FLAG_NOTE_CLUE_EVIL_IN_THE_DARK, SHENMUE_FLAG_NOTE_CLUE_EVIL_IN_THE_DARK, SHENMUE_FLAG_NOTE_CLUE_EVIL_IN_THE_DARK, SHENMUE_FLAG_NOTE_CLUE_EVIL_IN_THE_DARK, SHENMUE_FLAG_NOTE_CLUE_EVIL_IN_THE_DARK, 0x0000U, SHENMUE_FLAG_NOTE_PEOPLE_ON_EDGE, SHENMUE_FLAG_NOTE_PEOPLE_ON_EDGE,
    0x003cU, SHENMUE_FLAG_NOTE_MAD_ANGELS_BEHIND_WAREHOUSE_17, SHENMUE_FLAG_NOTE_MAD_ANGELS_BEHIND_WAREHOUSE_17, SHENMUE_FLAG_NOTE_MAD_ANGELS_BEHIND_WAREHOUSE_17, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_HELP_A_NEW_FRIEND, SHENMUE_FLAG_NOTE_CLUE_HELP_A_NEW_FRIEND, SHENMUE_FLAG_NOTE_CLUE_HELP_A_NEW_FRIEND, SHENMUE_FLAG_NOTE_CLUE_HELP_A_NEW_FRIEND,
    0x003dU, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, 0x0000U, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, 0x0000U,
    0x003dU, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, 0, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED,
    0x003eU, SHENMUE_FLAG_NOTE_CLUE_EVIL_SEA_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_EVIL_SEA_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_EVIL_SEA_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_EVIL_SEA_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_EVIL_SEA_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_EVIL_SEA_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_EVIL_SEA_AT_NIGHT, 0x0000U,
    0x003eU, SHENMUE_FLAG_NOTE_BIKERS_GATHER_AT_NIGHT, SHENMUE_FLAG_NOTE_BIKERS_GATHER_AT_NIGHT, SHENMUE_FLAG_NOTE_BIKERS_GATHER_AT_NIGHT, 0x0000U, SHENMUE_FLAG_NOTE_BIKERS_NEAR_HARBOR_CAFETERIA, SHENMUE_FLAG_NOTE_BIKERS_NEAR_HARBOR_CAFETERIA, 0x0000U, SHENMUE_FLAG_NOTE_BIKERS_GATHER_AT_NIGHT,
    0x003fU, SHENMUE_FLAG_NOTE_CLUE_GRUDGE_HAS_HINT, SHENMUE_FLAG_NOTE_CLUE_GRUDGE_HAS_HINT, SHENMUE_FLAG_NOTE_CLUE_GRUDGE_HAS_HINT, 0x0000U, SHENMUE_FLAG_NOTE_LAN_DI_STILL_IN_HARBOR, SHENMUE_FLAG_NOTE_LAN_DI_STILL_IN_HARBOR, SHENMUE_FLAG_NOTE_LAN_DI_STILL_IN_HARBOR, SHENMUE_FLAG_NOTE_LAN_DI_STILL_IN_HARBOR,
    0x003fU, 0x0000U, 0x0000U, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, 0x0000U, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK,
    0x0040U, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, 0x0000U, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, 0x0000U, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK,
    0x0040U, SHENMUE_FLAG_NOTE_LONG_ZHA, SHENMUE_FLAG_NOTE_LONG_ZHA, SHENMUE_FLAG_NOTE_LONG_ZHA, 0x0000U, SHENMUE_FLAG_NOTE_LONG_ZHA, SHENMUE_FLAG_NOTE_LONG_ZHA, SHENMUE_FLAG_NOTE_LONG_ZHA, SHENMUE_FLAG_NOTE_LONG_ZHA,
    0x0041U, SHENMUE_FLAG_NOTE_LONG_ZHA, SHENMUE_FLAG_NOTE_LONG_ZHA, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_TWO_PATHS, SHENMUE_FLAG_NOTE_CLUE_TWO_PATHS, SHENMUE_FLAG_NOTE_CLUE_TWO_PATHS, SHENMUE_FLAG_NOTE_CLUE_TWO_PATHS, SHENMUE_FLAG_NOTE_CLUE_TWO_PATHS,
    0x0041U, SHENMUE_FLAG_NOTE_TWO_FOREIGNERS_IN_LONG_ZHA, SHENMUE_FLAG_NOTE_TWO_FOREIGNERS_IN_LONG_ZHA, SHENMUE_FLAG_NOTE_TONY_AND_SMITH, SHENMUE_FLAG_NOTE_TWO_FOREIGNERS_IN_LONG_ZHA, SHENMUE_FLAG_NOTE_TWO_FOREIGNERS_IN_LONG_ZHA, SHENMUE_FLAG_NOTE_FOREIGNERS_AT_CAFETERIA, SHENMUE_FLAG_NOTE_FOREIGNERS_AT_CAFETERIA, SHENMUE_FLAG_NOTE_FOREIGNERS_AT_CAFETERIA,
    0x0042U, SHENMUE_FLAG_NOTE_GORO_AND_MAI_MARRYING, SHENMUE_FLAG_NOTE_GORO_AND_MAI_MARRYING, SHENMUE_FLAG_NOTE_GORO_AND_MAI_MARRYING, 0, 0x0000U, SHENMUE_FLAG_NOTE_FIND_TERRY, SHENMUE_FLAG_NOTE_FIND_TERRY, 0x0000U,
    0x0042U, SHENMUE_FLAG_NOTE_NOZOMI_KIDNAPPED, SHENMUE_FLAG_NOTE_NOZOMI_KIDNAPPED, SHENMUE_FLAG_NOTE_NOZOMI_KIDNAPPED, SHENMUE_FLAG_NOTE_NOZOMI_KIDNAPPED, SHENMUE_FLAG_NOTE_NOZOMI_KIDNAPPED, 0x0000U, 0x0000U, 0x0000U,
    0x0043U, SHENMUE_FLAG_NOTE_BUS_TOO_SLOW_TO_HARBOR, SHENMUE_FLAG_NOTE_BUS_TOO_SLOW_TO_HARBOR, SHENMUE_FLAG_NOTE_BUS_TOO_SLOW_TO_HARBOR, SHENMUE_FLAG_NOTE_BUS_TOO_SLOW_TO_HARBOR, 0x0000U, SHENMUE_FLAG_NOTE_GO_BY_MOTORCYCLE, SHENMUE_FLAG_NOTE_GO_BY_MOTORCYCLE, 0x0000U,
    0x0043U, SHENMUE_FLAG_NOTE_ASK_ONO_AT_MOTORCYCLE_SHOP, SHENMUE_FLAG_NOTE_ASK_ONO_AT_MOTORCYCLE_SHOP, SHENMUE_FLAG_NOTE_ASK_ONO_AT_MOTORCYCLE_SHOP, 0x0000U, SHENMUE_FLAG_NOTE_BORROW_ITOS_MOTORCYCLE, SHENMUE_FLAG_NOTE_BORROW_ITOS_MOTORCYCLE, SHENMUE_FLAG_NOTE_BORROW_ITOS_MOTORCYCLE, SHENMUE_FLAG_NOTE_BORROW_ITOS_MOTORCYCLE,
    0x0044U, SHENMUE_FLAG_NOTE_PROMISED_TERRY_TO_FIGHT_CHEN_GUI_ZHANG, 0x0000U, SHENMUE_FLAG_NOTE_PROMISED_TERRY_TO_FIGHT_CHEN_GUI_ZHANG, SHENMUE_FLAG_NOTE_PROMISED_TERRY_TO_FIGHT_CHEN_GUI_ZHANG, SHENMUE_FLAG_NOTE_PROMISED_TERRY_TO_FIGHT_CHEN_GUI_ZHANG, 0x0000U, SHENMUE_FLAG_NOTE_PROMISED_TERRY_TO_FIGHT_CHEN_GUI_ZHANG, SHENMUE_FLAG_NOTE_PROMISED_TERRY_TO_FIGHT_CHEN_GUI_ZHANG,
    0x0044U, SHENMUE_FLAG_NOTE_LUNCH_WITH_TOM, SHENMUE_FLAG_NOTE_LUNCH_WITH_TOM, 0, 0x0000U, SHENMUE_FLAG_NOTE_FIRED_FROM_JOB, SHENMUE_FLAG_NOTE_FIRED_FROM_JOB, 0x0000U, 0x0000U,
    0x0045U, SHENMUE_FLAG_NOTE_CLUE_FRIENDS_LEAVING, SHENMUE_FLAG_NOTE_CLUE_FRIENDS_LEAVING, SHENMUE_FLAG_NOTE_CLUE_FRIENDS_LEAVING, 0x0000U, SHENMUE_FLAG_NOTE_FIRED_FROM_JOB, SHENMUE_FLAG_NOTE_FIRED_FROM_JOB, SHENMUE_FLAG_NOTE_FIRED_FROM_JOB, 0x0000U,
    0x0045U, SHENMUE_FLAG_NOTE_TOM_WENT_HOME, SHENMUE_FLAG_NOTE_TOM_WENT_HOME, 0x0000U, SHENMUE_FLAG_NOTE_TERRY_DEFEATED, SHENMUE_FLAG_NOTE_TERRY_DEFEATED, SHENMUE_FLAG_NOTE_TERRY_DEFEATED, 0x0000U, 0x0000U,
    0x0046U, SHENMUE_FLAG_NOTE_NOZOMIS_AMULET, SHENMUE_FLAG_NOTE_NOZOMIS_AMULET, 0x0000U, SHENMUE_FLAG_NOTE_NOZOMIS_AMULET, SHENMUE_FLAG_NOTE_NOZOMIS_AMULET, 0, 0x0000U, 0x0000U,
    0x0046U, SHENMUE_FLAG_NOTE_LETTER_FOR_TAO_LI_SHAO, SHENMUE_FLAG_NOTE_LETTER_FOR_TAO_LI_SHAO, SHENMUE_FLAG_NOTE_LETTER_FOR_TAO_LI_SHAO, SHENMUE_FLAG_NOTE_LETTER_FOR_TAO_LI_SHAO, SHENMUE_FLAG_NOTE_LETTER_FOR_TAO_LI_SHAO, SHENMUE_FLAG_NOTE_LETTER_FOR_TAO_LI_SHAO, SHENMUE_FLAG_NOTE_LETTER_FOR_TAO_LI_SHAO, 0x0000U,
    0x0080U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
};
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && (SHENMUE_DC_HOST || !SHENMUE_S1_DC_WESTERN)
const uint16_t kJapaneseFlagTable[9 * 143] = {
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0001U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE,
    0x0001U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0002U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0002U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0003U, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE, 0x0000U, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE, SHENMUE_FLAG_JOMO_SCENE1_DOOR_0B_PROMPT_DONE,
    0x0003U, 0, 0, SHENMUE_FLAG_JHD0_SA1116_DOJO_TALK_DONE, SHENMUE_FLAG_JHD0_SA1116_DOJO_TALK_DONE, 0, SHENMUE_FLAG_JHD0_SA1116_DOJO_TALK_DONE, SHENMUE_FLAG_JHD0_SA1116_DOJO_TALK_DONE, 0x0000U,
    0x0004U, SHENMUE_FLAG_JHD0_KHKS_HINT_INTRO_SEEN, SHENMUE_FLAG_JHD0_KHKS_HINT_INTRO_SEEN, 0, SHENMUE_FLAG_NOTE_CANT_INVOLVE_FUKU, SHENMUE_FLAG_NOTE_CANT_INVOLVE_FUKU, 0x0000U, SHENMUE_FLAG_NOTE_SUMIYA_MAY_KNOW, SHENMUE_FLAG_NOTE_SUMIYA_MAY_KNOW,
    0x0004U, 0, SHENMUE_FLAG_JD00_KAME_YAMAMOTO_SEARCH_STARTED, SHENMUE_FLAG_JD00_KAME_YAMAMOTO_SEARCH_STARTED, SHENMUE_FLAG_JD00_KAME_YAMAMOTO_SEARCH_STARTED, 0x0000U, SHENMUE_FLAG_JU00_CATA1_NBO_BRANCH_CHOSEN, SHENMUE_FLAG_JU00_CATA1_NBO_BRANCH_CHOSEN, 0,
    0x0005U, SHENMUE_FLAG_JU00_CATA1_NBO_BRANCH_CHOSEN, SHENMUE_FLAG_JU00_CATA1_NBO_BRANCH_CHOSEN, 0x0000U, 0x0000U, SHENMUE_FLAG_PROGRESS_STEP_14_REACHED, SHENMUE_FLAG_PROGRESS_STEP_14_REACHED, SHENMUE_FLAG_PROGRESS_STEP_14_REACHED, SHENMUE_FLAG_PROGRESS_STEP_14_REACHED,
    0x0005U, SHENMUE_FLAG_NOTE_CLUE_SURROUNDED_BY_FLOWERS, SHENMUE_FLAG_NOTE_CLUE_SURROUNDED_BY_FLOWERS, SHENMUE_FLAG_NOTE_CLUE_SURROUNDED_BY_FLOWERS, 0x0000U, SHENMUE_FLAG_NOTE_NOZOMI_SPLASHED_BY_BLACK_CAR, SHENMUE_FLAG_NOTE_NOZOMI_SPLASHED_BY_BLACK_CAR, SHENMUE_FLAG_NOTE_NOZOMI_SPLASHED_BY_BLACK_CAR, 0,
    0x0006U, SHENMUE_FLAG_PROGRESS_STEP_1E_REACHED, SHENMUE_FLAG_PROGRESS_STEP_1E_REACHED, SHENMUE_FLAG_PROGRESS_STEP_1E_REACHED, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_DANCES_TO_CHEERFUL_MUSIC, SHENMUE_FLAG_NOTE_CLUE_DANCES_TO_CHEERFUL_MUSIC, SHENMUE_FLAG_NOTE_CLUE_DANCES_TO_CHEERFUL_MUSIC, 0,
    0x0006U, SHENMUE_FLAG_PROGRESS_STEP_28_REACHED, SHENMUE_FLAG_PROGRESS_STEP_28_REACHED, SHENMUE_FLAG_PROGRESS_STEP_28_REACHED, SHENMUE_FLAG_PROGRESS_STEP_28_REACHED, 0x0000U, SHENMUE_FLAG_NOTE_ASK_TAO_AT_AJIICHI, SHENMUE_FLAG_NOTE_ASK_TAO_AT_AJIICHI, SHENMUE_FLAG_NOTE_ASK_TAO_AT_AJIICHI,
    0x0007U, 0, SHENMUE_FLAG_NOTE_CLUE_COOK_SHOWS_NEW_PATH, SHENMUE_FLAG_NOTE_CLUE_COOK_SHOWS_NEW_PATH, SHENMUE_FLAG_NOTE_CLUE_COOK_SHOWS_NEW_PATH, 0, SHENMUE_FLAG_NOTE_AJIICHI_ACROSS_FROM_HATTORI, SHENMUE_FLAG_NOTE_AJIICHI_ACROSS_FROM_HATTORI, 0,
    0x0007U, 0, 0, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, 0x0000U, 0x0000U, 0x0000U,
    0x0008U, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, 0, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, 0, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, 0, 0,
    0x0008U, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, 0, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, 0, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES, 0, SHENMUE_FLAG_NOTE_SEEK_THE_THREE_BLADES,
    0x0009U, SHENMUE_FLAG_NOTE_EX_THREE_BLADES_YONG_AND_WU, SHENMUE_FLAG_NOTE_EX_THREE_BLADES_YONG_AND_WU, SHENMUE_FLAG_NOTE_EX_THREE_BLADES_YONG_AND_WU, SHENMUE_FLAG_NOTE_EX_THREE_BLADES_YONG_AND_WU, SHENMUE_FLAG_NOTE_EX_THREE_BLADES_YONG_AND_WU, 0, SHENMUE_FLAG_NOTE_VISIT_LIU_BARBER, SHENMUE_FLAG_NOTE_VISIT_LIU_BARBER,
    0x0009U, 0, SHENMUE_FLAG_RYU_EVENT_ACTIVE, SHENMUE_FLAG_RYU_EVENT_ACTIVE, SHENMUE_FLAG_RYU_EVENT_ACTIVE, 0, SHENMUE_FLAG_NOTE_SUZUME_PARK_NEAR_YAMAJI_SOBA, 0x0000U, 0x0000U,
    0x000aU, SHENMUE_FLAG_NOTE_CLUE_GUIDE_IN_PARK, SHENMUE_FLAG_NOTE_CLUE_GUIDE_IN_PARK, SHENMUE_FLAG_NOTE_CLUE_GUIDE_IN_PARK, 0x0000U, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE,
    0x000aU, 0, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE, 0, SHENMUE_FLAG_DBYO_DJAZ_DHQB_CHAIN_ACTIVE,
    0x000bU, SHENMUE_FLAG_NOTE_SAILORS_IN_BARS_AT_NIGHT, SHENMUE_FLAG_NOTE_SAILORS_IN_BARS_AT_NIGHT, SHENMUE_FLAG_NOTE_SAILORS_IN_BARS_AT_NIGHT, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_NEON_LIGHTS_GUIDE, SHENMUE_FLAG_NOTE_CLUE_NEON_LIGHTS_GUIDE, SHENMUE_FLAG_NOTE_CLUE_NEON_LIGHTS_GUIDE, 0x0000U,
    0x000bU, SHENMUE_FLAG_NOTE_SAILORS_FREQUENT_BARS, SHENMUE_FLAG_NOTE_SAILORS_FREQUENT_BARS, SHENMUE_FLAG_NOTE_SAILORS_FREQUENT_BARS, 0, SHENMUE_FLAG_NOTE_CLUE_WAITS_ON_DARK_STREET, SHENMUE_FLAG_NOTE_CLUE_WAITS_ON_DARK_STREET, SHENMUE_FLAG_NOTE_CLUE_WAITS_ON_DARK_STREET, 0,
    0x000cU, SHENMUE_FLAG_DJAZ_BALL_EVENT_SUCCESS, SHENMUE_FLAG_DJAZ_BALL_EVENT_SUCCESS, 0, SHENMUE_FLAG_NOTE_HEARTBEATS_NEAR_MOTORCYCLE_SHOP, SHENMUE_FLAG_NOTE_HEARTBEATS_ON_MAHJONG_PARLOR_SIDE, SHENMUE_FLAG_NOTE_HEARTBEATS_BY_SLOT_HOUSE, SHENMUE_FLAG_NOTE_HEARTBEATS_NEAR_BAR_LINDA, SHENMUE_FLAG_NOTE_HEARTBEATS_NEAR_BAR_LINDA,
    0x000cU, 0, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, 0x0000U,
    0x000dU, 0, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, 0, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE,
    0x000dU, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, SHENMUE_FLAG_DHQB_CHALLENGE_COMPLETE, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_ON_NIGHT_STREETS, SHENMUE_FLAG_NOTE_CLUE_ON_NIGHT_STREETS, SHENMUE_FLAG_NOTE_CLUE_ON_NIGHT_STREETS, 0, 0x0000U,
    0x000eU, 0, SHENMUE_FLAG_NOTE_VISIT_NAGAI_INDUSTRIES, SHENMUE_FLAG_NOTE_VISIT_NAGAI_INDUSTRIES, SHENMUE_FLAG_NOTE_VISIT_NAGAI_INDUSTRIES, SHENMUE_FLAG_NOTE_VISIT_NAGAI_INDUSTRIES, 0, SHENMUE_FLAG_NOTE_VISIT_NAGAI_INDUSTRIES, SHENMUE_FLAG_NOTE_VISIT_NAGAI_INDUSTRIES,
    0x000eU, 0, SHENMUE_FLAG_NOTE_CLUE_SEEK_AMUSEMENT, SHENMUE_FLAG_NOTE_CLUE_SEEK_AMUSEMENT, SHENMUE_FLAG_NOTE_CLUE_SEEK_AMUSEMENT, 0, SHENMUE_FLAG_NOTE_CHARLIE_IN_DOBUITA_AT_NIGHT, SHENMUE_FLAG_NOTE_CHARLIE_IN_DOBUITA_AT_NIGHT, 0x0000U,
    0x000fU, SHENMUE_FLAG_NOTE_CHARLIE_AT_MILITARY_SURPLUS, SHENMUE_FLAG_NOTE_CHARLIE_AT_MILITARY_SURPLUS, 0x0000U, SHENMUE_FLAG_NOTE_JUPITORS_JACKETS_AT_7, SHENMUE_FLAG_NOTE_JUPITORS_JACKETS_AT_7, 0x0000U, SHENMUE_FLAG_NOTE_ASK_TSURUOKA_AT_JACKET_SHOP, SHENMUE_FLAG_NOTE_ASK_TSURUOKA_AT_JACKET_SHOP,
    0x000fU, 0, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, 0, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, 0x0000U,
    0x0010U, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, SHENMUE_FLAG_TATQ_FOLLOWUP_QUEUED, 0x0000U, SHENMUE_FLAG_NOTE_ASK_AKEMI_AT_YOKOSUKA_BAR, SHENMUE_FLAG_NOTE_ASK_AKEMI_AT_YOKOSUKA_BAR, 0x0000U, SHENMUE_FLAG_NOTE_ASK_SAIJO_ABOUT_TATTOO_PARLOR, 0x0000U,
    0x0010U, 0, SHENMUE_FLAG_NOTE_CLUE_TWO_MEN_WITH_ARM_TATTOOS, SHENMUE_FLAG_NOTE_CLUE_TWO_MEN_WITH_ARM_TATTOOS, 0, SHENMUE_FLAG_NOTE_CLUE_TWO_MEN_NEAR_MOTORCYCLES, SHENMUE_FLAG_NOTE_CLUE_TWO_MEN_NEAR_MOTORCYCLES, 0x0000U, 0x0000U,
    0x0011U, SHENMUE_FLAG_NOTE_BIKERS_MAY_KNOW_TATTOO_PARLOR, SHENMUE_FLAG_NOTE_BIKERS_MAY_KNOW_TATTOO_PARLOR, SHENMUE_FLAG_NOTE_BIKERS_MAY_KNOW_TATTOO_PARLOR, 0x0000U, SHENMUE_FLAG_NOTE_TATTOOED_MAN_AT_YOU_ARCADE, SHENMUE_FLAG_NOTE_TATTOOED_MAN_AT_YOU_ARCADE, 0, SHENMUE_FLAG_NOTE_TATTOOED_MAN_AT_YOU_ARCADE,
    0x0011U, SHENMUE_FLAG_NOTE_CLUE_OLD_APARTMENT, SHENMUE_FLAG_NOTE_CLUE_OLD_APARTMENT, SHENMUE_FLAG_NOTE_CLUE_OLD_APARTMENT, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_APARTMENT_DRAGON_DOOR, SHENMUE_FLAG_NOTE_CLUE_APARTMENT_DRAGON_DOOR, SHENMUE_FLAG_NOTE_CLUE_APARTMENT_DRAGON_DOOR, SHENMUE_FLAG_NOTE_CLUE_APARTMENT_DRAGON_DOOR,
    0x0012U, 0, SHENMUE_FLAG_NOTE_TATTOO_PARLOR_AT_HEIGHTS, SHENMUE_FLAG_NOTE_TATTOO_PARLOR_AT_HEIGHTS, 0, SHENMUE_FLAG_TATQ_HORS_EVENT_PENDING, SHENMUE_FLAG_TATQ_HORS_EVENT_PENDING, 0x0000U, 0x0000U,
    0x0012U, SHENMUE_FLAG_TATQ_HORS_EVENT_PENDING, 0, SHENMUE_FLAG_NOTE_HEIGHTS_BY_MANPUKUKEN, SHENMUE_FLAG_NOTE_HEIGHTS_NEAR_YOKOSUKA_BAR, 0, SHENMUE_FLAG_NOTE_LEAD_ON_CHARLIE, SHENMUE_FLAG_NOTE_LEAD_ON_CHARLIE, 0x0000U,
    0x0013U, SHENMUE_FLAG_NOTE_LEAD_ON_CHARLIE, SHENMUE_FLAG_NOTE_LEAD_ON_CHARLIE, 0, SHENMUE_FLAG_TATQ_FOLLOWUP_COMPLETE, SHENMUE_FLAG_TATQ_FOLLOWUP_COMPLETE, SHENMUE_FLAG_TATQ_FOLLOWUP_COMPLETE, 0, 0x0000U,
    0x0013U, SHENMUE_FLAG_NOTE_CLUE_POND_AND_CHERRY_TREE, SHENMUE_FLAG_NOTE_CLUE_POND_AND_CHERRY_TREE, SHENMUE_FLAG_NOTE_CLUE_POND_AND_CHERRY_TREE, 0x0000U, SHENMUE_FLAG_D000_YBHN_EVENT_DONE, SHENMUE_FLAG_D000_YBHN_EVENT_DONE, SHENMUE_FLAG_D000_YBHN_EVENT_DONE, SHENMUE_FLAG_D000_YBHN_EVENT_DONE,
    0x0014U, 0, SHENMUE_FLAG_JOMO_A01124_INE_EVENT_DONE, SHENMUE_FLAG_JOMO_A01124_INE_EVENT_DONE, SHENMUE_FLAG_JOMO_A01124_INE_EVENT_DONE, 0, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, 0x0000U,
    0x0014U, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, 0x0000U, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE, 0,
    0x0015U, SHENMUE_FLAG_JOMO_POST_DNOZ_ROUTE_ACTIVE, SHENMUE_FLAG_JOMO_POST_DNOZ_ROUTE_ACTIVE, SHENMUE_FLAG_JOMO_POST_DNOZ_ROUTE_ACTIVE, SHENMUE_FLAG_JOMO_POST_DNOZ_ROUTE_ACTIVE, 0, SHENMUE_FLAG_NOTE_TALK_TO_LIU, SHENMUE_FLAG_NOTE_TALK_TO_LIU, SHENMUE_FLAG_NOTE_TALK_TO_LIU,
    0x0015U, SHENMUE_FLAG_NOTE_GO_TO_AJIICHI, 0, SHENMUE_FLAG_D000_YKHI_EVENT_PENDING, SHENMUE_FLAG_D000_YKHI_EVENT_PENDING, SHENMUE_FLAG_D000_YKHI_EVENT_PENDING, SHENMUE_FLAG_D000_YKHI_EVENT_PENDING, SHENMUE_FLAG_NOTE_WANG_ON_DOBUITA_BACK_STREET, SHENMUE_FLAG_NOTE_WANG_AT_VENDING_MACHINE,
    0x0016U, SHENMUE_FLAG_NOTE_CLUE_HELP_ONE_TROUBLED, SHENMUE_FLAG_NOTE_CLUE_HELP_ONE_TROUBLED, SHENMUE_FLAG_NOTE_CLUE_HELP_ONE_TROUBLED, 0x0000U, SHENMUE_FLAG_NOTE_WANG_COULD_NOT_READ_LETTER, SHENMUE_FLAG_NOTE_WANG_COULD_NOT_READ_LETTER, 0x0000U, 0x0000U,
    0x0016U, SHENMUE_FLAG_NOTE_ASK_WHO_READS_CHINESE, SHENMUE_FLAG_NOTE_ASK_WHO_READS_CHINESE, SHENMUE_FLAG_NOTE_ASK_WHO_READS_CHINESE, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_EAST_AMONG_OLD_CHINA, SHENMUE_FLAG_NOTE_CLUE_EAST_AMONG_OLD_CHINA, SHENMUE_FLAG_NOTE_CLUE_EAST_AMONG_OLD_CHINA, SHENMUE_FLAG_NOTE_CLUE_EAST_AMONG_OLD_CHINA,
    0x0017U, SHENMUE_FLAG_D000_VENDING_MACHINE_PURCHASED_ONCE, SHENMUE_FLAG_D000_VENDING_MACHINE_PURCHASED_ONCE, SHENMUE_FLAG_D000_VENDING_MACHINE_PURCHASED_ONCE, SHENMUE_FLAG_D000_VENDING_MACHINE_PURCHASED_ONCE, SHENMUE_FLAG_NOTE_RUSSIYA_NEAR_WATER_DRAGON_2, 0, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE,
    0x0017U, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE,
    0x0018U, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, 0x0000U, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE,
    0x0018U, SHENMUE_FLAG_TOKI_TEGS_CUTSCENE_COMPLETE, SHENMUE_FLAG_NOTE_USE_TOBACCO_SHOP_PHONE, 0, SHENMUE_FLAG_NOTE_ALTAR_SCROLL_HEAVEN_DRAGON, SHENMUE_FLAG_NOTE_ALTAR_SCROLL_HEAVEN_DRAGON, SHENMUE_FLAG_NOTE_ALTAR_SCROLL_HEAVEN_DRAGON, 0, 0,
    0x0019U, SHENMUE_FLAG_NOTE_CLUE_TERMS_INTERCHANGEABLE, SHENMUE_FLAG_NOTE_CLUE_TERMS_INTERCHANGEABLE, 0, SHENMUE_FLAG_NOTE_HEAVEN_IS_DRAGON_EARTH_IS_COMRADE, SHENMUE_FLAG_NOTE_HEAVEN_IS_DRAGON_EARTH_IS_COMRADE, SHENMUE_FLAG_NOTE_HEAVEN_IS_DRAGON_EARTH_IS_COMRADE, SHENMUE_FLAG_NOTE_HEAVEN_IS_DRAGON_EARTH_IS_COMRADE, SHENMUE_FLAG_NOTE_HEAVEN_IS_DRAGON_EARTH_IS_COMRADE,
    0x0019U, SHENMUE_FLAG_E1032_PHONE_I_BRANCH_UNLOCKED, SHENMUE_FLAG_E1032_PHONE_I_BRANCH_UNLOCKED, 0x0000U, SHENMUE_FLAG_E1032_PHONE_I_BRANCH_UNLOCKED, SHENMUE_FLAG_E1032_PHONE_I_BRANCH_UNLOCKED, SHENMUE_FLAG_E1032_PHONE_I_BRANCH_UNLOCKED, SHENMUE_FLAG_NOTE_ADDRESS_FROM_PHONE_NUMBER, SHENMUE_FLAG_NOTE_ADDRESS_FROM_PHONE_NUMBER,
    0x001aU, SHENMUE_FLAG_NOTE_CALL_104, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_ONE_FOND_OF_YOU, SHENMUE_FLAG_NOTE_CLUE_ONE_FOND_OF_YOU, SHENMUE_FLAG_NOTE_CLUE_ONE_FOND_OF_YOU, 0x0000U, SHENMUE_FLAG_E1032_PHONE_I_BRANCH_DONE, SHENMUE_FLAG_E1032_PHONE_I_BRANCH_DONE,
    0x001aU, SHENMUE_FLAG_NOTE_CLUE_SHOP_NEAR_BUS_STOP, SHENMUE_FLAG_NOTE_CLUE_SHOP_NEAR_BUS_STOP, SHENMUE_FLAG_NOTE_CLUE_SHOP_NEAR_BUS_STOP, SHENMUE_FLAG_NOTE_CLUE_SHOP_NEAR_BUS_STOP, 0, SHENMUE_FLAG_SPEND_BUDGET_BONUS_ACTIVE, SHENMUE_FLAG_SPEND_BUDGET_BONUS_ACTIVE, SHENMUE_FLAG_SPEND_BUDGET_BONUS_ACTIVE,
    0x001bU, 0x0000U, SHENMUE_FLAG_SPEND_BUDGET_BONUS_ACTIVE, SHENMUE_FLAG_SPEND_BUDGET_BONUS_ACTIVE, SHENMUE_FLAG_SPEND_BUDGET_BONUS_ACTIVE, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_KEEP_SEARCHING, SHENMUE_FLAG_NOTE_CLUE_KEEP_SEARCHING, 0x0000U,
    0x001bU, SHENMUE_FLAG_MFSY_COFFEE_ROUTE_ENABLED, SHENMUE_FLAG_NOTE_CHECK_WAREHOUSE_NUMBERS, 0, SHENMUE_FLAG_MFSY_GORO_QTE_COMPLETE, SHENMUE_FLAG_MFSY_GORO_QTE_COMPLETE, SHENMUE_FLAG_MFSY_GORO_QTE_COMPLETE, SHENMUE_FLAG_MFSY_GORO_QTE_COMPLETE, 0,
    0x001cU, SHENMUE_FLAG_MFSY_COFFEE_SPECIAL_VARIANT, SHENMUE_FLAG_MFSY_COFFEE_SPECIAL_VARIANT, 0, SHENMUE_FLAG_MFSY_BOX_RESCUE_ROUTE_UNLOCKED, SHENMUE_FLAG_MFSY_BOX_RESCUE_ROUTE_UNLOCKED, SHENMUE_FLAG_MFSY_BOX_RESCUE_ROUTE_UNLOCKED, SHENMUE_FLAG_MFSY_BOX_RESCUE_ROUTE_UNLOCKED, 0,
    0x001cU, SHENMUE_FLAG_NOTE_CLUE_ALLEY_WITH_WOODEN_CRATES, SHENMUE_FLAG_NOTE_CLUE_ALLEY_WITH_WOODEN_CRATES, SHENMUE_FLAG_NOTE_CLUE_ALLEY_WITH_WOODEN_CRATES, 0x0000U, SHENMUE_FLAG_MS8S_MAIN_EVENT_COMPLETE, SHENMUE_FLAG_MS8S_MAIN_EVENT_COMPLETE, SHENMUE_FLAG_MS8S_MAIN_EVENT_COMPLETE, 0,
    0x001dU, SHENMUE_FLAG_MS8S_MAIN_EVENT_COMPLETE, SHENMUE_FLAG_MS8S_MAIN_EVENT_COMPLETE, 0, SHENMUE_FLAG_NOTE_HISAKA_KNOWS_HARBOR, SHENMUE_FLAG_NOTE_HISAKA_KNOWS_HARBOR, 0, SHENMUE_FLAG_NOTE_CLUE_SEA_WIND_FROM_NW, SHENMUE_FLAG_NOTE_CLUE_SEA_WIND_FROM_NW,
    0x001dU, SHENMUE_FLAG_NOTE_OLD_WAREHOUSE_DISTRICT_IS_NW, SHENMUE_FLAG_NOTE_OLD_WAREHOUSE_DISTRICT_IS_NW, 0x0000U, SHENMUE_FLAG_NOTE_SNEAK_IN_AT_NIGHT, SHENMUE_FLAG_NOTE_SNEAK_IN_AT_NIGHT, 0x0000U, SHENMUE_FLAG_NOTE_FEW_GUARDS_ON_NIGHT_SHIFT, SHENMUE_FLAG_NOTE_FEW_GUARDS_ON_NIGHT_SHIFT,
    0x001eU, SHENMUE_FLAG_NOTE_SNEAK_IN_AT_NIGHT, SHENMUE_FLAG_NOTE_SNEAK_IN_AT_NIGHT, SHENMUE_FLAG_NOTE_SNEAK_IN_AT_NIGHT, 0, SHENMUE_FLAG_MFSY_HISA_REQUEST_ACCEPTED, SHENMUE_FLAG_MFSY_HISA_REQUEST_ACCEPTED, SHENMUE_FLAG_MFSY_HISA_REQUEST_ACCEPTED, 0,
    0x001eU, SHENMUE_FLAG_MFSY_HISA_REQUEST_ACCEPTED, SHENMUE_FLAG_MFSY_HISA_REQUEST_ACCEPTED, SHENMUE_FLAG_NOTE_MAI_NEAR_WAREHOUSE_17, SHENMUE_FLAG_NOTE_MAI_NEAR_WAREHOUSE_17, 0x0000U, SHENMUE_FLAG_NOTE_REPORT_MAI_TO_HISAKA, SHENMUE_FLAG_NOTE_REPORT_MAI_TO_HISAKA, 0x0000U,
    0x001fU, SHENMUE_FLAG_NOTE_REPORT_MAI_TO_HISAKA, SHENMUE_FLAG_NOTE_REPORT_MAI_TO_HISAKA, SHENMUE_FLAG_NOTE_REPORT_MAI_TO_HISAKA, 0x0000U, SHENMUE_FLAG_NOTE_WHAT_HAPPENED_TO_MAI, SHENMUE_FLAG_NOTE_WHAT_HAPPENED_TO_MAI, SHENMUE_FLAG_NOTE_WHAT_HAPPENED_TO_MAI, 0x0000U,
    0x001fU, 0, SHENMUE_FLAG_NOTE_CLUE_FORTUNE_IN_NW_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_FORTUNE_IN_NW_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_FORTUNE_IN_NW_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_FORTUNE_IN_NW_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_FORTUNE_IN_NW_AT_NIGHT, 0x0000U, 0x0000U,
    0x0020U, SHENMUE_FLAG_NOTE_AFTER_8PM_GUARD_SHIFT, SHENMUE_FLAG_NOTE_AFTER_8PM_GUARD_SHIFT, SHENMUE_FLAG_NOTE_AFTER_8PM_GUARD_SHIFT, 0, SHENMUE_FLAG_NOTE_AFTER_8PM_GUARD_SHIFT, 0, SHENMUE_FLAG_MKSG_MS08_TRANSITION_TRIGGERED, 0,
    0x0020U, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, 0, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE,
    0x0021U, 0, 0, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, 0, 0, 0,
    0x0021U, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, 0, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE, SHENMUE_FLAG_MS08_SCENE_EXIT_COMPLETE,
    0x0022U, SHENMUE_FLAG_NOTE_CLUE_SOMEONE_FAMILIAR, SHENMUE_FLAG_NOTE_CLUE_SOMEONE_FAMILIAR, SHENMUE_FLAG_NOTE_CLUE_SOMEONE_FAMILIAR, 0x0000U, SHENMUE_FLAG_JHD0_SORA_SCENE_PENDING, SHENMUE_FLAG_JHD0_SORA_SCENE_PENDING, 0, 0x0000U,
    0x0022U, 0, SHENMUE_FLAG_JHD0_AKIR_INE_DUO_SCENE_COMPLETE, SHENMUE_FLAG_JHD0_AKIR_INE_DUO_SCENE_COMPLETE, SHENMUE_FLAG_JHD0_AKIR_INE_DUO_SCENE_COMPLETE, 0, SHENMUE_FLAG_JHD0_AKIR_INE_DUO_SCENE_COMPLETE, 0x0000U, 0x0000U,
    0x0023U, 0, SHENMUE_FLAG_NOTE_CLUE_ELDER_AMONG_ANTIQUES, SHENMUE_FLAG_NOTE_CLUE_ELDER_AMONG_ANTIQUES, SHENMUE_FLAG_NOTE_CLUE_ELDER_AMONG_ANTIQUES, SHENMUE_FLAG_NOTE_CLUE_ELDER_AMONG_ANTIQUES, SHENMUE_FLAG_NOTE_CLUE_ELDER_AMONG_ANTIQUES, SHENMUE_FLAG_NOTE_CLUE_ELDER_AMONG_ANTIQUES, 0,
    0x0023U, SHENMUE_FLAG_NOTE_ANTIQUE_SHOP_OPPOSITE_LUNCH_BOX, SHENMUE_FLAG_NOTE_ANTIQUE_SHOP_OPPOSITE_LUNCH_BOX, 0, SHENMUE_FLAG_DKTY_TUBA_CUTSCENE_COMPLETE, SHENMUE_FLAG_DKTY_TUBA_CUTSCENE_COMPLETE, SHENMUE_FLAG_DKTY_TUBA_CUTSCENE_COMPLETE, 0, SHENMUE_FLAG_JD00_TAIKE_EVENT_DONE,
    0x0024U, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, 0, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, 0, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES,
    0x0024U, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES, SHENMUE_FLAG_NOTE_LEGEND_OF_HEAVEN_DRAGON_EARTH_COMRADES,
    0x0025U, SHENMUE_FLAG_NOTE_CLUE_ITEM_NEAR_IN_THE_DARK, SHENMUE_FLAG_NOTE_CLUE_ITEM_NEAR_IN_THE_DARK, SHENMUE_FLAG_NOTE_CLUE_ITEM_NEAR_IN_THE_DARK, 0x0000U, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_PENDING, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_PENDING, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_PENDING, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_PENDING,
    0x0025U, 0, SHENMUE_FLAG_NOTE_CLUE_SWORD_THEN_HANDGUARD, SHENMUE_FLAG_NOTE_CLUE_SWORD_THEN_HANDGUARD, SHENMUE_FLAG_NOTE_CLUE_SWORD_THEN_HANDGUARD, SHENMUE_FLAG_NOTE_CLUE_SWORD_THEN_HANDGUARD, 0, SHENMUE_FLAG_NOTE_HANGING_SCROLL_MEANING, SHENMUE_FLAG_NOTE_HANGING_SCROLL_MEANING,
    0x0026U, SHENMUE_FLAG_NOTE_ANYTHING_IN_DADS_ROOM, SHENMUE_FLAG_NOTE_ANYTHING_IN_DADS_ROOM, 0x0000U, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_CUTSCENE_SEEN, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_CUTSCENE_SEEN, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_CUTSCENE_SEEN, 0, SHENMUE_FLAG_YDB1_WAKE_FROM_SLEEP_CUTSCENE_SEEN,
    0x0026U, SHENMUE_FLAG_NOTE_CLUE_GODS_HELP_THE_PERSEVERING, SHENMUE_FLAG_NOTE_CLUE_GODS_HELP_THE_PERSEVERING, SHENMUE_FLAG_NOTE_CLUE_GODS_HELP_THE_PERSEVERING, 0, SHENMUE_FLAG_NOTE_OLD_PHOTO_OF_DAD, SHENMUE_FLAG_NOTE_OLD_PHOTO_OF_DAD, 0x0000U, SHENMUE_FLAG_NOTE_FLOOR_SCRATCHES,
    0x0027U, SHENMUE_FLAG_NOTE_SHELF_MOVED, SHENMUE_FLAG_NOTE_SHELF_MOVED, 0x0000U, SHENMUE_FLAG_NOTE_SPACE_BEHIND_WALL, SHENMUE_FLAG_NOTE_SPACE_BEHIND_WALL, 0x0000U, SHENMUE_FLAG_NOTE_SPACE_BEHIND_WALL, SHENMUE_FLAG_NOTE_SPACE_BEHIND_WALL,
    0x0027U, SHENMUE_FLAG_NOTE_FUKU_TIPS, SHENMUE_FLAG_NOTE_TIP_FLOOR_SCRATCHES, SHENMUE_FLAG_NOTE_TIP_WALL_DIFFERENT_COLOR, SHENMUE_FLAG_NOTE_TIP_WALL_DIFFERENT_COLOR, 0x0000U, SHENMUE_FLAG_YDB1_SECRET_BOX_OPENING_COMPLETE, SHENMUE_FLAG_YDB1_SECRET_BOX_OPENING_COMPLETE, SHENMUE_FLAG_YDB1_SECRET_BOX_OPENING_COMPLETE,
    0x0028U, 0, SHENMUE_FLAG_NOTE_CLUE_FATHERS_HEAVEN_WORDS, SHENMUE_FLAG_NOTE_CLUE_FATHERS_HEAVEN_WORDS, SHENMUE_FLAG_NOTE_CLUE_FATHERS_HEAVEN_WORDS, SHENMUE_FLAG_NOTE_CLUE_FATHERS_HEAVEN_WORDS, SHENMUE_FLAG_NOTE_CLUE_FATHERS_HEAVEN_WORDS, 0, 0x0000U,
    0x0028U, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, 0, 0x0000U,
    0x0029U, 0, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, SHENMUE_FLAG_NOTE_PHOENIX_LEGEND, 0x0000U,
    0x0029U, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE, SHENMUE_FLAG_NOTE_PHOENIX_MIRROR_STONE,
    0x002aU, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG, 0x0000U, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG, SHENMUE_FLAG_NOTE_SECRET_OF_YIN_YANG,
    0x002aU, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, 0x0000U, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE,
    0x002bU, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, 0, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE,
    0x002bU, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, 0x0000U, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, SHENMUE_FLAG_JOMO_A0160_FUKU_EVENT_DONE, 0x0000U,
    0x002cU, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE, 0x0000U, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_POST_0140_BANK_STAGE_ACTIVE,
    0x002cU, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, 0x0000U, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE,
    0x002dU, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, 0x0000U, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, SHENMUE_FLAG_JOMO_PRE_0172_FUKU_INE_STAGE_DONE, 0,
    0x002dU, SHENMUE_FLAG_JU00_HRSK_CAT_FOLLOWUP_PENDING, SHENMUE_FLAG_JU00_HRSK_CAT_FOLLOWUP_PENDING, SHENMUE_FLAG_JU00_HRSK_CAT_FOLLOWUP_PENDING, SHENMUE_FLAG_JU00_HRSK_CAT_FOLLOWUP_PENDING, 0x0000U, SHENMUE_FLAG_NOTE_KITTEN_FOUND, SHENMUE_FLAG_NOTE_KITTEN_FOUND, SHENMUE_FLAG_NOTE_KITTEN_FOUND,
    0x002eU, 0x0000U, 0, SHENMUE_FLAG_NOTE_GLOBAL_TRAVEL_GOOD_REPUTATION, SHENMUE_FLAG_NOTE_GLOBAL_TRAVEL_GOOD_REPUTATION, SHENMUE_FLAG_NOTE_GLOBAL_TRAVEL_GOOD_REPUTATION, 0x0000U, 0x0000U, 0x0000U,
    0x002eU, SHENMUE_FLAG_NOTE_ASIA_TRAVEL_BAD_REPUTATION, SHENMUE_FLAG_NOTE_ASIA_TRAVEL_BAD_REPUTATION, SHENMUE_FLAG_NOTE_ASIA_TRAVEL_BAD_REPUTATION, 0, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, 0,
    0x002fU, SHENMUE_FLAG_DSKI_01MIT_CUTSCENE_PHASE_A_DONE, SHENMUE_FLAG_DSKI_01MIT_CUTSCENE_PHASE_A_DONE, SHENMUE_FLAG_ARAR_ETUKO_CASSETTE_REWARD_COMPLETE, SHENMUE_FLAG_ARAR_ETUKO_CASSETTE_REWARD_COMPLETE, 0x0000U, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE,
    0x002fU, 0, 0, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_STAGE_ACTIVE, 0x0000U, 0x0000U, 0x0000U,
    0x0030U, 0x0000U, 0x0000U, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, 0x0000U, 0x0000U,
    0x0030U, 0x0000U, 0x0000U, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, 0, 0x0000U, 0x0000U,
    0x0031U, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN, 0x0000U, SHENMUE_FLAG_NOTE_WANG_MAY_KNOW, SHENMUE_FLAG_NOTE_WANG_MAY_KNOW, 0x0000U, SHENMUE_FLAG_NOTE_ASK_SAIJO_AT_YOKOSUKA_BAR, SHENMUE_FLAG_NOTE_ASK_SAIJO_AT_YOKOSUKA_BAR,
    0x0031U, SHENMUE_FLAG_NOTE_TATSUMI_AT_WATER_DRAGON, SHENMUE_FLAG_NOTE_TATSUMI_AT_WATER_DRAGON, SHENMUE_FLAG_NOTE_TATSUMI_AT_WATER_DRAGON, SHENMUE_FLAG_NOTE_TATSUMI_AT_WATER_DRAGON, SHENMUE_FLAG_ARAR_ETUKO_REWARD_ROUTE_COMPLETE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_ROUTE_COMPLETE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_ROUTE_COMPLETE, SHENMUE_FLAG_ARAR_ETUKO_REWARD_ROUTE_COMPLETE,
    0x0032U, SHENMUE_FLAG_NOTE_CLUE_LUCKY_TRAVEL_AGENCY, SHENMUE_FLAG_NOTE_CLUE_LUCKY_TRAVEL_AGENCY, SHENMUE_FLAG_NOTE_CLUE_LUCKY_TRAVEL_AGENCY, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_HE_HAS_GONE, SHENMUE_FLAG_NOTE_CLUE_HE_HAS_GONE, SHENMUE_FLAG_NOTE_CLUE_HE_HAS_GONE, SHENMUE_FLAG_NOTE_CLUE_HE_HAS_GONE,
    0x0032U, 0, 0, SHENMUE_FLAG_NOTE_BOAT_FARE_AT_ASIA_TRAVEL, SHENMUE_FLAG_NOTE_BOAT_FARE_AT_ASIA_TRAVEL, 0, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED,
    0x0033U, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED, SHENMUE_FLAG_D000_VENDING_LOCK_CLEARED, 0, SHENMUE_FLAG_JOMO_HANA_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_HANA_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_HANA_STAGE_ACTIVE,
    0x0033U, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, 0x0000U, SHENMUE_FLAG_JOMO_HANA_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_HANA_STAGE_ACTIVE, SHENMUE_FLAG_JOMO_HANA_STAGE_ACTIVE,
    0x0034U, SHENMUE_FLAG_JOMO_POST_0172_SCENE2_PROMPT_SHOWN, SHENMUE_FLAG_JOMO_POST_0172_SCENE2_PROMPT_SHOWN, 0x0000U, SHENMUE_FLAG_JOMO_POST_0172_RETURN_PROMPT_SHOWN, SHENMUE_FLAG_JOMO_POST_0172_RETURN_PROMPT_SHOWN, SHENMUE_FLAG_JOMO_POST_0172_RETURN_PROMPT_SHOWN, SHENMUE_FLAG_JOMO_POST_0172_RETURN_PROMPT_SHOWN, 0x0000U,
    0x0034U, SHENMUE_FLAG_GMCT_ROUTE_STARTED, SHENMUE_FLAG_GMCT_ROUTE_STARTED, SHENMUE_FLAG_GMCT_ROUTE_STARTED, SHENMUE_FLAG_GMCT_ROUTE_STARTED, 0x0000U, SHENMUE_FLAG_GMCT_ROUTE_ADVANCED, SHENMUE_FLAG_GMCT_ROUTE_ADVANCED, SHENMUE_FLAG_GMCT_ROUTE_ADVANCED,
    0x0035U, SHENMUE_FLAG_GMCT_ROUTE_ADVANCED, SHENMUE_FLAG_GMCT_ROUTE_ADVANCED, 0x0000U, SHENMUE_FLAG_D000_JIMSE_EVENT_DONE, 0x0000U, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE,
    0x0035U, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, 0x0000U, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE, SHENMUE_FLAG_ARAR_POST_GMCT_STAGE_ACTIVE,
    0x0036U, 0, SHENMUE_FLAG_NOTE_CLUE_LUCKY_PERSON_NE_BY_SEA, SHENMUE_FLAG_NOTE_CLUE_LUCKY_PERSON_NE_BY_SEA, SHENMUE_FLAG_NOTE_CLUE_LUCKY_PERSON_NE_BY_SEA, SHENMUE_FLAG_NOTE_CLUE_LUCKY_PERSON_NE_BY_SEA, SHENMUE_FLAG_NOTE_CLUE_LUCKY_PERSON_NE_BY_SEA, 0x0000U, 0x0000U,
    0x0036U, 0, SHENMUE_FLAG_NOTE_ASK_FOREMAN_AT_WAREHOUSE_18, SHENMUE_FLAG_NOTE_ASK_FOREMAN_AT_WAREHOUSE_18, SHENMUE_FLAG_NOTE_ASK_FOREMAN_AT_WAREHOUSE_18, 0x0000U, SHENMUE_FLAG_NOTE_ASK_FOREMAN_AT_WAREHOUSE_18, SHENMUE_FLAG_NOTE_ASK_FOREMAN_AT_WAREHOUSE_18, 0x0000U,
    0x0037U, SHENMUE_FLAG_NOTE_NOZOMI_DEPRESSED, SHENMUE_FLAG_NOTE_NOZOMI_DEPRESSED, SHENMUE_FLAG_NOTE_NOZOMI_DEPRESSED, SHENMUE_FLAG_NOTE_NOZOMI_DEPRESSED, 0x0000U, SHENMUE_FLAG_NOTE_NOZOMI_DEPRESSED, SHENMUE_FLAG_NOTE_NOZOMI_DEPRESSED, 0x0000U,
    0x0037U, SHENMUE_FLAG_NOTE_MEET_NOZOMI_AT_SAKURAGAOKA_PARK, SHENMUE_FLAG_NOTE_MEET_NOZOMI_AT_SAKURAGAOKA_PARK, 0x0000U, SHENMUE_FLAG_NOTE_NOZOMI_CRIED, SHENMUE_FLAG_NOTE_NOZOMI_CRIED, SHENMUE_FLAG_NOTE_NOZOMI_CRIED, SHENMUE_FLAG_NOTE_NOZOMI_CRIED, SHENMUE_FLAG_NOTE_NOZOMI_CRIED,
    0x0038U, SHENMUE_FLAG_NOTE_GORO_JOB_AT_WAREHOUSE_1, SHENMUE_FLAG_NOTE_GORO_JOB_AT_WAREHOUSE_1, SHENMUE_FLAG_NOTE_GORO_JOB_AT_WAREHOUSE_1, SHENMUE_FLAG_NOTE_GORO_JOB_AT_WAREHOUSE_1, SHENMUE_FLAG_NOTE_GORO_JOB_AT_WAREHOUSE_1, 0x0000U, SHENMUE_FLAG_NOTE_GO_MEET_GORO, SHENMUE_FLAG_NOTE_GO_MEET_GORO,
    0x0038U, SHENMUE_FLAG_NOTE_CLUE_FISHERMENS_BUILDING, SHENMUE_FLAG_NOTE_CLUE_FISHERMENS_BUILDING, SHENMUE_FLAG_NOTE_CLUE_FISHERMENS_BUILDING, SHENMUE_FLAG_NOTE_CLUE_FISHERMENS_BUILDING, 0x0000U, SHENMUE_FLAG_NOTE_SPEAK_TO_YADA_BY_2PM, SHENMUE_FLAG_NOTE_SPEAK_TO_YADA_BY_2PM, SHENMUE_FLAG_NOTE_SPEAK_TO_YADA_BY_2PM,
    0x0039U, SHENMUE_FLAG_NOTE_ALPHA_TRADING_OFFICE, SHENMUE_FLAG_NOTE_ALPHA_TRADING_OFFICE, SHENMUE_FLAG_NOTE_ALPHA_TRADING_OFFICE, 0x0000U, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE,
    0x0039U, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE,
    0x003aU, 0, 0, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, 0x0000U, 0x0000U,
    0x003aU, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_ACTIVE, 0, SHENMUE_FLAG_NOTE_MAD_ANGELS_MANY_FOREIGNERS, SHENMUE_FLAG_NOTE_MAD_ANGELS_BACKED_BY_CARTEL, SHENMUE_FLAG_NOTE_MAD_ANGELS_DUMP_BODIES_AT_SEA, SHENMUE_FLAG_NOTE_MAD_ANGELS_DUMP_BODIES_AT_SEA,
    0x003bU, SHENMUE_FLAG_NOTE_CLUE_FALLEN_ANGELS, SHENMUE_FLAG_NOTE_CLUE_FALLEN_ANGELS, SHENMUE_FLAG_NOTE_CLUE_FALLEN_ANGELS, SHENMUE_FLAG_NOTE_CLUE_FALLEN_ANGELS, 0x0000U, SHENMUE_FLAG_NOTE_MARK_KNOWS_SOMETHING, SHENMUE_FLAG_NOTE_MARK_KNOWS_SOMETHING, 0,
    0x003bU, 0, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_COMPLETE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_COMPLETE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_COMPLETE, 0, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_COMPLETE, SHENMUE_FLAG_PARTTIME_JOB_WAKE_ROUTE_COMPLETE, 0x0000U,
    0x003cU, SHENMUE_FLAG_NOTE_CLUE_EVIL_IN_THE_DARK, SHENMUE_FLAG_NOTE_CLUE_EVIL_IN_THE_DARK, SHENMUE_FLAG_NOTE_CLUE_EVIL_IN_THE_DARK, SHENMUE_FLAG_NOTE_CLUE_EVIL_IN_THE_DARK, SHENMUE_FLAG_NOTE_CLUE_EVIL_IN_THE_DARK, 0x0000U, SHENMUE_FLAG_NOTE_PEOPLE_ON_EDGE, SHENMUE_FLAG_NOTE_PEOPLE_ON_EDGE,
    0x003cU, SHENMUE_FLAG_NOTE_MAD_ANGELS_BEHIND_WAREHOUSE_17, SHENMUE_FLAG_NOTE_MAD_ANGELS_BEHIND_WAREHOUSE_17, SHENMUE_FLAG_NOTE_MAD_ANGELS_BEHIND_WAREHOUSE_17, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_HELP_A_NEW_FRIEND, SHENMUE_FLAG_NOTE_CLUE_HELP_A_NEW_FRIEND, SHENMUE_FLAG_NOTE_CLUE_HELP_A_NEW_FRIEND, SHENMUE_FLAG_NOTE_CLUE_HELP_A_NEW_FRIEND,
    0x003dU, 0, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, 0x0000U, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, 0x0000U,
    0x003dU, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED, SHENMUE_FLAG_NOTE_MARKS_BROTHER_KILLED,
    0x003eU, 0, SHENMUE_FLAG_NOTE_CLUE_EVIL_SEA_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_EVIL_SEA_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_EVIL_SEA_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_EVIL_SEA_AT_NIGHT, SHENMUE_FLAG_NOTE_CLUE_EVIL_SEA_AT_NIGHT, 0, 0x0000U,
    0x003eU, SHENMUE_FLAG_NOTE_BIKERS_GATHER_AT_NIGHT, SHENMUE_FLAG_NOTE_BIKERS_GATHER_AT_NIGHT, SHENMUE_FLAG_NOTE_BIKERS_GATHER_AT_NIGHT, 0x0000U, SHENMUE_FLAG_NOTE_BIKERS_NEAR_HARBOR_CAFETERIA, 0, SHENMUE_FLAG_NOTE_BIKERS_GATHER_AT_NIGHT, 0,
    0x003fU, SHENMUE_FLAG_NOTE_CLUE_GRUDGE_HAS_HINT, SHENMUE_FLAG_NOTE_CLUE_GRUDGE_HAS_HINT, SHENMUE_FLAG_NOTE_CLUE_GRUDGE_HAS_HINT, 0x0000U, SHENMUE_FLAG_NOTE_LAN_DI_STILL_IN_HARBOR, 0, SHENMUE_FLAG_NOTE_LAN_DI_STILL_IN_HARBOR, SHENMUE_FLAG_NOTE_LAN_DI_STILL_IN_HARBOR,
    0x003fU, 0x0000U, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, 0, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, 0,
    0x0040U, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, 0x0000U, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK, 0x0000U, SHENMUE_FLAG_NOTE_SPIED_ON_AT_WORK,
    0x0040U, SHENMUE_FLAG_NOTE_LONG_ZHA, SHENMUE_FLAG_NOTE_LONG_ZHA, SHENMUE_FLAG_NOTE_LONG_ZHA, 0x0000U, SHENMUE_FLAG_NOTE_LONG_ZHA, SHENMUE_FLAG_NOTE_LONG_ZHA, SHENMUE_FLAG_NOTE_LONG_ZHA, SHENMUE_FLAG_NOTE_LONG_ZHA,
    0x0041U, SHENMUE_FLAG_NOTE_LONG_ZHA, SHENMUE_FLAG_NOTE_LONG_ZHA, 0x0000U, SHENMUE_FLAG_NOTE_CLUE_TWO_PATHS, SHENMUE_FLAG_NOTE_CLUE_TWO_PATHS, SHENMUE_FLAG_NOTE_CLUE_TWO_PATHS, SHENMUE_FLAG_NOTE_CLUE_TWO_PATHS, SHENMUE_FLAG_NOTE_CLUE_TWO_PATHS,
    0x0041U, SHENMUE_FLAG_NOTE_TWO_FOREIGNERS_IN_LONG_ZHA, SHENMUE_FLAG_NOTE_TWO_FOREIGNERS_IN_LONG_ZHA, SHENMUE_FLAG_NOTE_TONY_AND_SMITH, SHENMUE_FLAG_NOTE_TWO_FOREIGNERS_IN_LONG_ZHA, 0, SHENMUE_FLAG_NOTE_FOREIGNERS_AT_CAFETERIA, SHENMUE_FLAG_NOTE_FOREIGNERS_AT_CAFETERIA, SHENMUE_FLAG_NOTE_FOREIGNERS_AT_CAFETERIA,
    0x0042U, 0, SHENMUE_FLAG_NOTE_GORO_AND_MAI_MARRYING, SHENMUE_FLAG_NOTE_GORO_AND_MAI_MARRYING, SHENMUE_FLAG_NOTE_GORO_AND_MAI_MARRYING, 0x0000U, SHENMUE_FLAG_NOTE_FIND_TERRY, SHENMUE_FLAG_NOTE_FIND_TERRY, 0x0000U,
    0x0042U, 0, 0, SHENMUE_FLAG_NOTE_NOZOMI_KIDNAPPED, SHENMUE_FLAG_NOTE_NOZOMI_KIDNAPPED, SHENMUE_FLAG_NOTE_NOZOMI_KIDNAPPED, SHENMUE_FLAG_NOTE_NOZOMI_KIDNAPPED, 0x0000U, 0x0000U,
    0x0043U, SHENMUE_FLAG_NOTE_BUS_TOO_SLOW_TO_HARBOR, SHENMUE_FLAG_NOTE_BUS_TOO_SLOW_TO_HARBOR, SHENMUE_FLAG_NOTE_BUS_TOO_SLOW_TO_HARBOR, SHENMUE_FLAG_NOTE_BUS_TOO_SLOW_TO_HARBOR, 0x0000U, SHENMUE_FLAG_NOTE_GO_BY_MOTORCYCLE, SHENMUE_FLAG_NOTE_GO_BY_MOTORCYCLE, 0x0000U,
    0x0043U, SHENMUE_FLAG_NOTE_ASK_ONO_AT_MOTORCYCLE_SHOP, SHENMUE_FLAG_NOTE_ASK_ONO_AT_MOTORCYCLE_SHOP, SHENMUE_FLAG_NOTE_ASK_ONO_AT_MOTORCYCLE_SHOP, 0x0000U, SHENMUE_FLAG_NOTE_BORROW_ITOS_MOTORCYCLE, SHENMUE_FLAG_NOTE_BORROW_ITOS_MOTORCYCLE, SHENMUE_FLAG_NOTE_BORROW_ITOS_MOTORCYCLE, 0,
    0x0044U, SHENMUE_FLAG_NOTE_PROMISED_TERRY_TO_FIGHT_CHEN_GUI_ZHANG, 0x0000U, SHENMUE_FLAG_NOTE_PROMISED_TERRY_TO_FIGHT_CHEN_GUI_ZHANG, SHENMUE_FLAG_NOTE_PROMISED_TERRY_TO_FIGHT_CHEN_GUI_ZHANG, SHENMUE_FLAG_NOTE_PROMISED_TERRY_TO_FIGHT_CHEN_GUI_ZHANG, 0x0000U, SHENMUE_FLAG_NOTE_PROMISED_TERRY_TO_FIGHT_CHEN_GUI_ZHANG, SHENMUE_FLAG_NOTE_PROMISED_TERRY_TO_FIGHT_CHEN_GUI_ZHANG,
    0x0044U, 0, SHENMUE_FLAG_NOTE_LUNCH_WITH_TOM, SHENMUE_FLAG_NOTE_LUNCH_WITH_TOM, SHENMUE_FLAG_NOTE_LUNCH_WITH_TOM, 0, SHENMUE_FLAG_NOTE_FIRED_FROM_JOB, SHENMUE_FLAG_NOTE_FIRED_FROM_JOB, 0x0000U,
    0x0045U, SHENMUE_FLAG_NOTE_CLUE_FRIENDS_LEAVING, SHENMUE_FLAG_NOTE_CLUE_FRIENDS_LEAVING, SHENMUE_FLAG_NOTE_CLUE_FRIENDS_LEAVING, 0x0000U, SHENMUE_FLAG_NOTE_FIRED_FROM_JOB, SHENMUE_FLAG_NOTE_FIRED_FROM_JOB, SHENMUE_FLAG_NOTE_FIRED_FROM_JOB, 0x0000U,
    0x0045U, 0, SHENMUE_FLAG_NOTE_TOM_WENT_HOME, SHENMUE_FLAG_NOTE_TOM_WENT_HOME, 0, SHENMUE_FLAG_NOTE_TERRY_DEFEATED, SHENMUE_FLAG_NOTE_TERRY_DEFEATED, SHENMUE_FLAG_NOTE_TERRY_DEFEATED, 0x0000U,
    0x0046U, 0, SHENMUE_FLAG_NOTE_NOZOMIS_AMULET, SHENMUE_FLAG_NOTE_NOZOMIS_AMULET, 0, SHENMUE_FLAG_NOTE_NOZOMIS_AMULET, 0, SHENMUE_FLAG_NOTE_NOZOMIS_AMULET, 0x0000U,
    0x0046U, 0, SHENMUE_FLAG_NOTE_LETTER_FOR_TAO_LI_SHAO, SHENMUE_FLAG_NOTE_LETTER_FOR_TAO_LI_SHAO, SHENMUE_FLAG_NOTE_LETTER_FOR_TAO_LI_SHAO, SHENMUE_FLAG_NOTE_LETTER_FOR_TAO_LI_SHAO, SHENMUE_FLAG_NOTE_LETTER_FOR_TAO_LI_SHAO, SHENMUE_FLAG_NOTE_LETTER_FOR_TAO_LI_SHAO, 0x0000U,
    0x0080U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
};
#endif
