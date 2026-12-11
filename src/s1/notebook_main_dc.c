#include "shenmue_dc.h"
#include "s1/notebook_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/file_loader_dc.h"
#include "s1/input_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_tmnm_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/texture_loader_dc.h"
#include <sg_xpt.h>
#include "platform/dc/ninja_dc.h"
#include <mathf.h>

int32_t MEMO_Update() {
    NotebookModelWork *work = &(g_notebookModelWork);
    const uint16_t pressed = g_inputState.slots[0].pressedPriority;
    const uint16_t repeated = g_inputState.slots[0].repeatedPresses;
    if (!(g_pauseActiveState & 2)) {
        switch (work->state) {
        case 1:
            if (pressed & 0x200U) {
                work->state = 8;
                UI_SetDefaultHelp(18, 0);
                UI_SICNSetState(15, 1);
                if (g_notebookManualSession)
                    UI_SICNClearAll();
                shenForceClearCurrentSubtitles(nullptr);
                shenExecuteAICACommand(0x5a0U, 4, 0);
                if (g_sceneId == 80)
                    SOND_SetNotebookAudioMode(0);
            } else if (work->draw.model) {
                SEQ_Cleanup();
                if (!CVWK_IsSlotActive(nullptr))
                    CVWK_OpenVoice("MEMO", 0, 1);
                if (repeated & 0x8000U)
                    work->state = work->leftPages ? 3 : 1;
                if ((repeated & 0x4000U) && work->leftPages != 61)
                    work->state = 2;
                else if ((repeated & 0x4000U) && work->leftPages == 61)
                    work->state = 1;
            }
            break;
        case 7: {
            Vector3 player;
            KMUINT32 total;
            KMUINT32 largest;
            uint16_t restoreLoading;
            uint32_t textureBytes;
            void *textureFile;
            PakChunkHeader *modelFile;
            PackModel *model;
            PakChunkHeader *cursor;
            int16_t failed;
            int16_t index;
            int32_t yaw;
            Character *ryo;
            restoreLoading = 0;
            kmGetFreeTextureMem(&total, &largest);
            if (largest < 0x60000U) {
                SetLoadingEnabled(0);
                ReclaimLoadedModels();
                kmGetFreeTextureMem(&total, &largest);
                restoreLoading = 1;
            }
            textureBytes = shenOpenFile("model/item", "MEMOTEX.SPR");
            if (!textureBytes) {
                if (restoreLoading == 1)
                    SetLoadingEnabled(1);
                shenExecuteAICACommand(0x800abU, 0, 0);
                return 1;
            }
            textureFile = HLib_AllocHeapMemBlock(textureBytes, SHEN_NAME4('M', 'E', 'M', 'T'));
            if (!textureFile) {
                if (restoreLoading == 1)
                    SetLoadingEnabled(1);
                shenExecuteAICACommand(0x800abU, 0, 0);
                return 1;
            }
            shenLoadFile("model/item", "MEMOTEX.SPR", textureFile, ((int32_t)(textureBytes)));
            MEMO_LoadPageTextures(textureFile, textureBytes, g_notebookMemoSurfaceIds, g_notebookMemoTextures);
            failed = 0;
            if (g_notebookMemoSurfaceIds[0] == -1)
                failed = 1;
            if (g_notebookMemoSurfaceIds[1] == -1)
                failed = 1;
            if (g_notebookMemoSurfaceIds[2] == -1)
                failed = 1;
            if (g_notebookMemoSurfaceIds[3] == -1)
                failed = 1;
            if (failed == 1) {
                for (index = 0; index < 4; ++index) {
                    if (g_notebookMemoSurfaceIds[index] != -1)
                        ReleaseSpriteTexture(g_notebookMemoSurfaceIds[index]);
                }
                HLib_FreeTaskDataDefault(((TaskData *)(g_notebookTextureFile)));
                if (restoreLoading == 1)
                    SetLoadingEnabled(1);
                shenExecuteAICACommand(0x800abU, 0, 0);
                return 1;
            }
            g_notebookTextureFile = textureFile;
            cursor = ((PakChunkHeader *)(textureFile));
            for (index = 0; index < 4; ++index) {
                g_notebookMemoChunks[index] = cursor;
                cursor = ((PakChunkHeader *)(((SHEN_BYTE *)(cursor)) + cursor->size));
            }
            if (largest < 0x20000U) {
                for (index = 0; index < 4; ++index)
                    ReleaseSpriteTexture(g_notebookMemoSurfaceIds[index]);
                HLib_FreeTaskDataDefault(((TaskData *)(g_notebookTextureFile)));
                if (restoreLoading == 1)
                    SetLoadingEnabled(1);
                shenExecuteAICACommand(0x800abU, 0, 0);
                return 1;
            }
            modelFile = ((PakChunkHeader *)(ReadFile("model/item", "MMA0201G.MT5", SHEN_NAME4('M', 'E', 'M', 'O'))));
            if (!modelFile) {
                for (index = 0; index < 4; ++index)
                    ReleaseSpriteTexture(g_notebookMemoSurfaceIds[index]);
                HLib_FreeTaskDataDefault(((TaskData *)(g_notebookTextureFile)));
                if (restoreLoading == 1)
                    SetLoadingEnabled(1);
                shenExecuteAICACommand(0x800abU, 0, 0);
                return 1;
            }
            model = MEMO_LoadModel(modelFile, g_notebookModelTextures, g_notebookStripTextures);
            if (!model) {
                for (index = 0; index < 4; ++index)
                    ReleaseSpriteTexture(g_notebookMemoSurfaceIds[index]);
                HLib_FreeTaskDataDefault(((TaskData *)(g_notebookTextureFile)));
                HLib_FreeTaskDataDefault(((TaskData *)(modelFile)));
                if (restoreLoading == 1)
                    SetLoadingEnabled(1);
                shenExecuteAICACommand(0x800abU, 0, 0);
                return 1;
            }
            work->draw.model = ((Mt5Object *)(model->model));
            work->modelOwner = model;
            g_notebookTextureCount = model->textureCount;
            for (index = 0; index < g_notebookTextureCount; ++index)
                g_notebookModelTextureCopies[index] = g_notebookModelTextures[index];
            if (g_notebookManualSession) {
                UI_SetDefaultHelp(49, 0);
                UI_SICNEnqueue(9, 1);
            } else {
                UI_SetDefaultHelp(20, 0);
                UI_SICNEnqueue(11, 1);
                UI_SICNSetState(11, 1);
            }
            work->requestMode = 1;
            if (g_sceneId == 80)
                SOND_SetNotebookAudioMode(1);
            shenExecuteAICACommand(0x5a0U, 4, -64);
            ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
            g_notebookSavedMotionVisible = CHAR_HasMotionFlags(ryo, 3);
            g_notebookSavedShadowVisible = CHAR_IsShadowVisible(ryo);
            CHAR_SetMotionFlags(ryo, 3, 0);
            CHAR_SetShadowVisible(ryo, 0);
            CAME_SetFieldOfView(9830);
            WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, 0);
            work->turningPage = work->draw.model->child;
            work->frontPage = work->turningPage;
            work->turningPage = work->turningPage->sibling;
            work->backPage = work->turningPage;
            work->turningPage = work->turningPage->sibling;
            work->backStack = work->turningPage;
            work->turningPage = work->turningPage->sibling;
            work->frontStack = work->turningPage;
            work->frontStack->scale.x = 0.0f;
            work->frontStack->scale.z = 0.0f;
            work->frontStack->scale.y = 0.0f;
            work->backPage->scale.x = 0.0f;
            work->backPage->scale.z = 0.0f;
            work->backPage->scale.y = 0.0f;
            work->backStack->scale.x = 1.0f;
            work->backStack->scale.z = 1.0f;
            work->backStack->scale.y = 1.0f;
            yaw = -CHAR_GetLocalYaw(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo);
            work->draw.rotation.x = 12743;
            work->draw.rotation.y = -yaw;
            work->draw.rotation.z = 0;
            work->pageRotation = 0;
            work->draw.scale = 1.3f;
            CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &player);
            player.y += 1.6f;
            work->draw.position.x = player.x;
            work->draw.position.y = player.y;
            work->draw.position.z = player.z;
            work->draw.position.x = SHEN_FMA(0.2f, CalculateFixedSine(yaw), work->draw.position.x);
            work->draw.position.z += -(CalculateFixedCosine(yaw) * 0.2f);
            work->savedAuthorState = CAME_GetAuthorGameState();
            SetNewAuthorGameState(9);
            CAME_SetEyePosition(&player);
            CAME_SetTargetPosition(&work->draw.position);
            work->draw.position.y += 0.005f;
            work->leftPages = ((uint8_t)(MEMO_FindLastPage()));
            work->rightPages = ((int16_t)(71 - work->leftPages));
            g_notebookPageTurnCount = ((uint16_t)(work->leftPages));
            work->pagePosition = 0.0f;
            work->state = 6;
            MEMO_PrepareNextPage();
            ++g_notebookPageTurnCount;
            work->backStack->scale.y = ((float)(work->rightPages)) * 0.0143f;
            work->pagePositionStep = ((float)(71 - work->rightPages)) * 3.2099997e-05f;
            work->pagePositionStep = (work->pagePositionStep - work->pagePosition) / 22.0f;
            if (work->leftPages >= 1) {
                work->frontStack->rotation.z = 0;
                work->frontStack->scale.x = 1.0f;
                work->frontStack->scale.z = 1.0f;
                work->frontStack->scale.y = ((float)(75 - work->rightPages)) * 0.0143f;
            }
            MEMO_CommitNextPage();
            shenExecuteAICACommand(0xb00abU, 0, 0);
            if (restoreLoading)
                SetLoadingEnabled(1);
            break;
        }
        case 6:
            work->initialized = 1;
            work->draw.position.x = SHEN_FMA(0.0018f, CalculateFixedCosine(work->draw.rotation.y), work->draw.position.x);
            work->draw.position.z += -(CalculateFixedSine(work->draw.rotation.y) * 0.0018f);
            work->pageRotation += 1456;
            if (work->pageRotation < 32768) {
                work->frontPage->rotation.z = work->pageRotation;
                work->frontStack->rotation.z = work->pageRotation;
            } else {
                work->pageRotation = 0;
                work->frontPage->rotation.z = 32768;
                if (work->leftPages >= 1)
                    work->frontStack->rotation.z = 32768;
                work->leftPages = ((int16_t)(work->leftPages + 1));
                if (work->leftPages >= 61)
                    work->leftPages = 61;
                work->state = 1;
            }
            break;
        case 8: {
            int16_t index;
            Character *ryo;
            PAKF_ReleaseCharacterModel(work->modelOwner);
            work->modelOwner = nullptr;
            work->draw.model = nullptr;
            HLib_FreeTaskDataDefault(((TaskData *)(g_notebookTextureFile)));
            for (index = 0; index < 4; ++index)
                ReleaseSpriteTexture(g_notebookMemoSurfaceIds[index]);
            ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
            CHAR_SetMotionFlags(ryo, 3, g_notebookSavedMotionVisible);
            CHAR_SetShadowVisible(ryo, g_notebookSavedShadowVisible);
            SetNewAuthorGameState(work->savedAuthorState);
            work->initialized = 0;
            work->state = 7;
            work->requestMode = 0;
            CAME_SetFieldOfView(CAME_GetBaseFieldOfView());
            WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, 1);
            break;
        }
        case 2:
            if (!work->leftPages) {
                work->turningPage = work->frontPage;
                work->pagePosition = work->turningPage->position.x;
                MEMO_PrepareNextPage();
                ++g_notebookPageTurnCount;
                shenExecuteAICACommand(0xb00abU, 0, 0);
            } else {
                MEMO_PrepareNextPage();
                ++g_notebookPageTurnCount;
                work->animationFrame = 0.0f;
                work->turningPage = work->backPage;
                work->turningPage->scale.x = 1.0f;
                work->turningPage->scale.z = 1.0f;
                work->turningPage->scale.y = 1.0f;
                work->rightPages = ((int16_t)(work->rightPages - 1));
                if (work->rightPages <= 1)
                    work->rightPages = 1;
                work->backStack->scale.y = ((float)(work->rightPages)) * 0.0143f;
                work->pagePosition = 0.0f + -(((float)(71 - work->rightPages)) * 3.2099997e-05f);
                work->turningPage->position.x = work->pagePosition;
                work->pagePositionStep = (((float)(71 - work->rightPages)) * 4.81e-05f - work->pagePosition) / 22.0f;
                if (work->leftPages == 60)
                    {
    work->backStack->scale.x = 0.0f;
    work->backStack->scale.y = 0.0f;
    work->backStack->scale.z = 0.0f;
}
                shenExecuteAICACommand(0xc00abU, 0, 0);
            }
            work->turningPage->rotation.z = 0;
            work->state = 4;
            break;
        case 3:
            work->leftPages = ((int16_t)(work->leftPages - 1));
            if (work->leftPages <= 0) {
                work->leftPages = 0;
                {
    work->frontStack->scale.x = 0.0f;
    work->frontStack->scale.y = 0.0f;
    work->frontStack->scale.z = 0.0f;
}
            }
            if (!work->leftPages) {
                work->turningPage = work->frontPage;
                work->pagePosition = work->turningPage->position.x;
                --g_notebookPageTurnCount;
                MEMO_PreparePreviousPage();
                shenExecuteAICACommand(0xb00abU, 0, 0);
            } else {
                float previousPosition;
                --g_notebookPageTurnCount;
                MEMO_PreparePreviousPage();
                work->animationFrame = 0.0f;
                work->turningPage = work->backPage;
                work->turningPage->scale.x = 1.0f;
                work->turningPage->scale.z = 1.0f;
                work->turningPage->scale.y = 1.0f;
                work->frontStack->scale.y = ((float)(74 - work->rightPages)) * 0.0143f;
                work->pagePosition = ((float)(71 - work->rightPages)) * 5.3599997e-05f;
                work->turningPage->position.x = work->pagePosition;
                previousPosition = 0.0f + -(((float)(71 - work->rightPages)) * 3.2099997e-05f);
                work->pagePositionStep = (work->pagePosition - previousPosition) / 22.0f;
                if (work->leftPages == 1)
                    {
    work->frontStack->scale.x = 0.0f;
    work->frontStack->scale.y = 0.0f;
    work->frontStack->scale.z = 0.0f;
}
                shenExecuteAICACommand(0xc00abU, 0, 0);
            }
            work->turningPage->rotation.z = 32768;
            work->state = 5;
            break;
        case 4:
            if (!work->leftPages) {
                work->draw.position.x = SHEN_FMA(0.0018f, CalculateFixedCosine(work->draw.rotation.y), work->draw.position.x);
                work->draw.position.z += -(CalculateFixedSine(work->draw.rotation.y) * 0.0018f);
            }
            if (work->leftPages > 0) {
                TMNM_ApplyIntegerPose(work->animationFrame, MOTN_GetDataForAnimId(1017), work->draw.model);
                work->animationFrame += 1.0f;
                work->frontStack->rotation.z = 32768;
                work->frontStack->scale.y = ((float)(74 - work->rightPages)) * 0.0143f;
                if (work->leftPages == 1)
                    {
    work->frontStack->scale.x = 0.0f;
    work->frontStack->scale.y = 0.0f;
    work->frontStack->scale.z = 0.0f;
}
                work->backStack->scale.y = ((float)(work->rightPages)) * 0.0143f;
                if (work->leftPages == 60)
                    {
    work->backStack->scale.x = 0.0f;
    work->backStack->scale.y = 0.0f;
    work->backStack->scale.z = 0.0f;
}
            }
            work->turningPage->position.x = work->pagePosition;
            if (work->leftPages && work->animationFrame < 8.0f)
                break;
            work->pagePosition += work->pagePositionStep;
            work->turningPage->position.x = work->pagePosition;
            work->pageRotation += 1456;
            if (work->pageRotation < 32768) {
                work->turningPage->rotation.z = work->pageRotation;
            } else {
                work->pageRotation = 0;
                work->backPage->scale.x = 0.0f;
                work->backPage->scale.z = 0.0f;
                work->backPage->scale.y = 0.0f;
                work->turningPage->rotation.z = 32768;
                work->frontStack->scale.y = ((float)(75 - work->rightPages)) * 0.0143f;
                if (work->leftPages == 1) {
                    work->frontStack->rotation.z = 32768;
                    work->frontStack->scale.x = 1.0f;
                    work->frontStack->scale.z = 1.0f;
                }
                work->leftPages = ((int16_t)(work->leftPages + 1));
                if (work->leftPages >= 61)
                    work->leftPages = 61;
                work->state = 1;
                MEMO_CommitNextPage();
            }
            break;
        case 5:
            if (!work->leftPages) {
                work->draw.position.x -= CalculateFixedCosine(work->draw.rotation.y) * 0.0018f;
                work->draw.position.z -= -(CalculateFixedSine(work->draw.rotation.y) * 0.0018f);
            }
            if (work->leftPages > 0) {
                TMNM_ApplyIntegerPose(work->animationFrame, MOTN_GetDataForAnimId(1018), work->draw.model);
                work->animationFrame += 1.0f;
                work->frontStack->rotation.z = 32768;
                work->frontStack->scale.y = ((float)(74 - work->rightPages)) * 0.0143f;
                if (work->leftPages == 1)
                    {
    work->frontStack->scale.x = 0.0f;
    work->frontStack->scale.y = 0.0f;
    work->frontStack->scale.z = 0.0f;
}
                work->backStack->scale.y = ((float)(work->rightPages)) * 0.0143f;
                if (work->leftPages == 60)
                    {
    work->backStack->scale.x = 0.0f;
    work->backStack->scale.y = 0.0f;
    work->backStack->scale.z = 0.0f;
}
            }
            work->turningPage->position.x = work->pagePosition;
            if (work->leftPages && work->animationFrame < 8.0f)
                break;
            work->pagePosition -= work->pagePositionStep;
            work->turningPage->position.x = work->pagePosition;
            work->pageRotation += 1456;
            if (work->pageRotation < 32768) {
                work->turningPage->rotation.z = 32768 - work->pageRotation;
            } else {
                work->pageRotation = 0;
                work->backPage->scale.x = 0.0f;
                work->backPage->scale.z = 0.0f;
                work->backPage->scale.y = 0.0f;
                work->turningPage->rotation.z = 0;
                work->rightPages = ((int16_t)(work->rightPages + 1));
                if (work->rightPages >= 71)
                    work->rightPages = 71;
                work->backStack->scale.y = ((float)(work->rightPages)) * 0.0143f;
                if (work->leftPages == 1) {
                    work->frontStack->rotation.z = 0;
                    work->backStack->scale.y = 1.0f;
                } else if (work->leftPages == 60) {
                    work->backStack->rotation.z = 0;
                    work->backStack->scale.x = 1.0f;
                    work->backStack->scale.z = 1.0f;
                }
                work->state = 1;
                MEMO_CommitPreviousPage();
            }
            break;
        }
    }
    if (work->initialized && work->draw.model)
        SubmitRenderCallback(UI_DrawItemPreview, &work->draw);
    return work->requestMode ? 0 : 1;
}

#endif
