#include "shenmue_dc.h"
#include "s1/ui_item_menu_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_collection_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/item_catalog_dc.h"
#include "s1/inventory_retail_dc.h"
#include "s1/player_control_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/ewzo_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/initialization_dc.h"
#include "s1/render_callbacks_dc.h"
#include "platform/dc/sdk_dc.h"
#include <stdio.h>
#include <mathf.h>

const char *GetSharedItemRemark(SharedItemLookState *work, int16_t *move);
#if defined(SHENMUE_S1_SHC)
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SetIconDeferredAction(uint16_t value);
#else
void BONE_SetIconDeferredAction(uint16_t value);
#define SetIconDeferredAction BONE_SetIconDeferredAction
#endif
#else
#define SetIconDeferredAction(value) (g_iconDeferredAction = (value))
#endif

static void UpdateSharedItemLookInput();
static void DrawSharedItemLook();
static void DrawSharedItemBattery(void *data);

void UI_ICLICallback(TaskData *unused0) {
    SharedItemLookState *work = &(g_sharedItemLookState);
    work->state = 0;
    work->input = nullptr;
    work->input = AllocateClearedPADCEntry();
    work->model = nullptr;
    work->owner = nullptr;
    work->item = -1;
    work->entry = nullptr;
    work->cassette = 0;
    work->lightYaw = 0;
    g_sharedItemLookState.scriptOpened = 0;
    HLib_SetCurrentTaskMainCallback(UI_ICLIMainCallback);
}

static bool LoadSharedItemLookModel(SharedItemLookState *work) {
    char filename[32];
    PakChunkHeader *file;
    const char *name;
    if (!work->entry)
        return false;
    name = work->entry->modelName;
    if (!name)
        return false;

    sprintf(filename, "%sG.MT5", name);
    file = ((PakChunkHeader *)(UI_LoadFile("model/item", filename, SHEN_NAME4('I', 'T', 'E', 'M'), 0)));
    if (!file)
        return false;
    work->owner = PAKF_ReadStandalone(file);
    if (!work->owner)
        return false;
    work->model = (Mt5Object *)work->owner->model;
    if (!work->model)
        return false;
    return true;
}

static bool IsPaperItem(int16_t item) {
    return item >= 43 && item <= 50;
}

static void PlaceSharedItemLookModel(SharedItemLookState *work) {
    uint32_t yaw;
    Vector3 eye;
    uint32_t angle;
    Character *const player = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!player)
        return;
    if (!work->entry)
        UI_ICLIResetSharedItemMenu();
    work->minimumScale = ((float)(work->entry->previewZoomMin)) / 1000.0f;
    work->maximumScale = ((float)(work->entry->previewZoomMax)) / 1000.0f;
    work->scale = (work->minimumScale + work->maximumScale) / 2.0f;
    yaw = ((uint16_t)(-charaGetWorldYaw(player)));

    CHAR_GetPosition(player, &eye);
    work->position = eye;
    work->lightYaw = 0;
    if (!work->cassette) {
        if (IsPaperItem(work->item)) {
            work->model->rotation.z = ReturnCurrentFixed16Angle() + MAPCTRL_GetDirection();
        } else if (work->item >= 67) {
            work->model->rotation.y -= 5461;
            work->lightYaw = 10922;
        } else if (work->item == 35 || work->item == 36) {
            work->lightYaw = 0;
        } else {
            work->model->rotation.y += 5461;
            work->model->rotation.x -= 3640;
        }
    } else {
        work->model->rotation.y += 5461;
        work->model->rotation.x -= 3640;
    }
    work->model->rotation.x &= 0xffff;
    work->model->rotation.y &= 0xffff;
    work->model->rotation.z &= 0xffff;
    work->yaw = -yaw & 0xffff;
    angle = yaw + 0x8000U;
    work->position.y += 1.6f;
    work->position.x += 0.15000001f * CalculateFixedSine(angle);
    work->position.z += -(CalculateFixedCosine(angle) * 0.15000001f);
    eye.y += 1.6f;
    eye.x = SHEN_FMA(0.35f, CalculateFixedSine(angle), eye.x);
    eye.z += -(CalculateFixedCosine(angle) * 0.35f);
    CAME_SetEyePosition(&eye);
}

void UI_ICLIMainCallback(TaskData *unused0) {
    SharedItemLookState *work;
    int32_t *const frames = &g_sharedItemLookState.teachFrames;
    if (g_pauseActiveState & 2) {
        DrawSharedItemLook();
        return;
    }
    work = &g_sharedItemLookState;
    switch (work->state) {
    case 0:
        return;
#if !defined(SHENMUE_S1_SHC)
    case 1:
        UpdateSharedItemLookInput();
        break;
#endif
    case 2: {
        const char *remark;
        uint16_t sicn;
        Character *ryo;
        work->dialogue = nullptr;
        if (LoadSharedItemLookModel(&g_sharedItemLookState)) {
            if (work->input && !PADC_IsEntryCaptured(work->input)) {
                PadCaptureEntry **previous = &work->previousInput;
                *previous = shenUpdateInputsInto(work->input);
            }
            if (!work->cassette && (remark = GetSharedItemRemark(&g_sharedItemLookState, ((int16_t *)(&g_sharedItemLookState.remarkAnimationSet))))) {
                CVRS_BankUtility(1, "E1060");
                work->dialogue = CVWK_OpenSequenceVoice(remark);
                work->state = 3;
                CVRS_BankUtility(0, "E1060");
            } else
                work->state = 1;
            UI_ICONSetModalFlag(5, 0);
            CAME_GetEyePosition(&work->savedEye);
            CAME_GetTargetPosition(&work->savedTarget);
            if (work->savedPendingState = CAME_GetPendingGameState())
                work->savedAuthorState = 0;
            else
                work->savedAuthorState = CAME_GetAuthorGameState();
            work->savedFieldOfView = CAME_GetFieldOfView();
            work->savedHelpToken = UI_GetDefaultHelp(1);
            work->savedHelpButton = UI_GetDefaultHelp(0);
            work->savedSicnPausePolicy = UI_SICNQuery(1);
            work->savedSicnState = UI_SICNQuery(0);
            ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
            if (ryo) {
                work->savedMotionVisible = CHAR_HasMotionFlags(ryo, 3);
                work->savedShadowVisible = CHAR_IsShadowVisible(ryo);
                CHAR_SetMotionFlags(ryo, 3, 0);
                CHAR_SetShadowVisible(ryo, 0);
            }
            ApplyPendingGameState(0);
            SetNewAuthorGameState(9);
            CAME_SetFieldOfView(8192);
            UI_SetDefaultHelp(18, 0);
            if (HasOwnedItemMenuAttribute(work->item) && !work->scriptOpened)
                sicn = 0x27;
            else
                sicn = 0x23;
            work->savedSicnActive = UI_SICNQuery(2);
            if (work->savedSicnActive)
                SICN_SetUiStateBits(sicn, 1);
            else
                EnqueueSICN(sicn, 1);
            PlaceSharedItemLookModel(&g_sharedItemLookState);
            CAME_SetTargetPosition(&work->position);
            return;
        }
        work->state = 0;
        sondExecuteAICACommand(0x800ab, 0, 0);
        SetIconDeferredAction(0);
        return;
    }
#if defined(SHENMUE_S1_SHC)
    case 1:
        UpdateSharedItemLookInput();
        break;
#endif
    case 3:
        if (work->dialogue && !CVWK_IsSlotActive(work->dialogue)) {
            if (((int16_t)(g_sharedItemLookState.remarkAnimationSet)) >= 0) {
                EnqueueEWZO(0, g_sharedItemLookState.remarkAnimationSet, work->remarkMove);
                work->state = 5;
            } else
                work->state = 1;
            *frames = 0;
        }
        break;
    case 4:
        if (work->dialogue && !CVWK_IsSlotActive(work->dialogue))
            work->state = 1;
        break;
    case 5:
        if (++(*frames) >= 90) {
            EnqueueEWZO(1, 0, 0);
            work->state = 1;
        }
        break;
    default:
        return;
    }
    DrawSharedItemLook();
}

static void UpdateSharedItemLookInput() {
    uint16_t held;
    uint16_t pressed;
    int32_t rotationStep;
    int32_t *pitch;
    int32_t *turn;
    float *slide;
    const int16_t item = g_sharedItemLookState.item;
    register const float step = (((float)(g_sharedItemLookState.entry->previewZoomMax)) / 1000.0f - ((float)(g_sharedItemLookState.entry->previewZoomMin)) / 1000.0f) / 50.0f;
    slide = nullptr;
    pitch = &g_sharedItemLookState.model->rotation.x;
    turn = &g_sharedItemLookState.model->rotation.y;
    rotationStep = 256;
    held = PADC_GetInput(g_sharedItemLookState.input)->held;
    pressed = PADC_GetInput(g_sharedItemLookState.input)->pressedPriority;
    pressed |= g_iconMenuFollowupInput;
    g_iconMenuFollowupInput = 0;
    if (HasOwnedItemMenuAttribute(item) && !g_sharedItemLookState.scriptOpened && (pressed & 0x402U)) {
        if (!g_sharedItemLookState.cassette && item == 1 && CountOwnedCassetteTapes()) {
            if (GetFlag(0x1fe) && !GetFlag(0x20d) ? 1 : 0) {
                CVRS_BankUtility(1, "E1060");
                g_sharedItemLookState.dialogue = CVWK_OpenSequenceVoice("E1060A020");
                g_sharedItemLookState.state = 4;
                CVRS_BankUtility(0, "E1060");
            } else {
                sondExecuteAICACommand(0x500ab, 0, 0);
                UI_ICLIResetSharedItemMenu();
                shenPrepareCassetteUI();
            }
        } else {
            sondExecuteAICACommand(0x500ab, 0, 0);
            UI_ICLIResetSharedItemMenu();
            SetIconDeferredAction(2);
        }
        return;
    }
    if (!g_sharedItemLookState.cassette && IsPaperItem(item)) {
        held &= 0xcfffU;
        rotationStep = -256;
        turn = &g_sharedItemLookState.model->rotation.z;
    } else if (!g_sharedItemLookState.cassette && (item == 35 || item == 36)) {
        slide = &g_sharedItemLookState.model->position.x;
    }
    if ((pressed & 0x200U) || (g_sharedItemLookState.scriptOpened && (pressed & 4U))) {
        sondExecuteAICACommand(0x100ab, 0, 0);
        UI_ICLIResetSharedItemMenu();
        return;
    }
    if (held & 0xf000U) {
        if (held & 0x1000U)
            *pitch -= rotationStep;
        if (held & 0x2000U)
            *pitch += rotationStep;
        if (slide) {
            if (held & 0x8000U) {
                *slide -= 0.01f;
                if (*slide <= -0.14f)
                    *slide = -0.14f;
            }
            if (held & 0x4000U) {
                *slide += 0.01f;
                if (*slide >= 0.21f)
                    *slide = 0.21f;
            }
        } else {
            if (held & 0x8000U)
                *turn += rotationStep;
            if (held & 0x4000U)
                *turn -= rotationStep;
        }
    }
    g_sharedItemLookState.model->rotation.x &= 0xffff;
    g_sharedItemLookState.model->rotation.y &= 0xffff;
    g_sharedItemLookState.model->rotation.z &= 0xffff;
    if (held & 0x80U) {
        g_sharedItemLookState.scale += step;
        if (g_sharedItemLookState.scale >= g_sharedItemLookState.maximumScale)
            g_sharedItemLookState.scale = g_sharedItemLookState.maximumScale;
    } else if (held & 0x40U) {
        g_sharedItemLookState.scale -= step;
        if (g_sharedItemLookState.scale <= g_sharedItemLookState.minimumScale)
            g_sharedItemLookState.scale = g_sharedItemLookState.minimumScale;
    }
}

#undef SetIconDeferredAction

static void DrawSharedItemLook() {
    UIDrawObject object;
    SharedItemLookState *const work = &g_sharedItemLookState;
    Mt5Object *const model = work->model;
    if (!model)
        return;

    object.model = model;
    object.position.x = work->position.x;
    object.position.y = work->position.y;
    object.position.z = work->position.z;
    object.rotation.x = 0;
    object.rotation.y = ((int32_t)(work->yaw));
    object.rotation.z = 0;
    object.scale = work->scale;
    object.lightColour.x = 2.0f;
    object.lightColour.y = 0.5f;
    object.lightColour.z = 0.5f;
    object.lightColour.w = 0.5f;
    object.lightYaw = work->lightYaw;
    SubmitRenderCallback(DrawObjectForUI, &object);
    if (!work->cassette && (work->item == 51 || work->item == 1)) {
        int32_t battery;
        if (work->item == 51)
            battery = 0;
        else
            battery = 1;
        SubmitRenderCallback(DrawSharedItemBattery, &battery);
    }
}

void InitScreenSpaceParams(ScreenSpaceParams *params) {
    params->scaledWidth = 32;
    params->scaledHeight = 32;
    params->positionScaleX = 1.0f;
    params->positionScaleY = 1.0f;
    params->depthOrScale = 1.0f;
    params->alignmentType = 5;
    params->angle = 0;
    params->flags14 = 0;
    params->halfScreenX = 0.0f;
    params->halfScreenY = 0.0f;
    params->pvrSurfaceIndex = 0;
}

static void DrawSharedItemBattery(void *data) {
    float xScale;
    float unit;
    int16_t fill;
    int16_t remainder;
    ScreenSpaceParams sprite;
    ScreenSpaceFillParams bar;
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    unit = 1.0f;
    xScale = !*((const int32_t *)(data)) ? unit : 0.75f;
    InitScreenSpaceParams(&sprite);
    sprite.scaledHeight = 64;
    sprite.depthOrScale = unit;
    sprite.pvrSurfaceIndex = 311;
    sprite.halfScreenX = 32.0f;
    sprite.halfScreenY = 418.0f;
    sprite.scaledWidth = 64;
    sprite.positionScaleX = xScale;
    bar.maxExtent = unit;
    bar.scaledWidth = 36;
    bar.positionScaleX = xScale;
    bar.positionScaleY = unit;
    bar.colour = 0xff00ff00U;
    bar.angle = 0;
    bar.halfScreenX = 32.0f;
    fill = ((int16_t)(((int16_t)(GetBatteryLifePercentage(*((const int32_t *)(data))))) * 54 / 100));
    remainder = ((int16_t)(54 - fill));
    AdjustDefaultScreenSpace(&sprite);
    bar.alignmentType = 9;
    bar.scaledHeight = fill;
    bar.colour = 0xff00ff00U;
    bar.halfScreenY = 446.0f;
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    DrawScaledScreenSpaceFill(&bar);
#else
    AdjustScreenSpaceWithRenderFlags(&bar, 0);
#endif
    bar.alignmentType = 1;
    bar.scaledHeight = remainder;
    bar.colour = 0x7f500000U;
    bar.halfScreenY = 395.0f;
    if (bar.scaledHeight > 0)
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
        DrawScaledScreenSpaceFill(&bar);
#else
        AdjustScreenSpaceWithRenderFlags(&bar, 0);
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/file_loader_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include <sg_xpt.h>
#include "platform/dc/ninja_dc.h"
#include <mathf.h>

ItemLookWork g_itemLookWork = SHEN_ZERO;
int32_t g_itemLookSavedMotionVisible = 0;
int32_t g_itemLookSavedShadowVisible = 0;
void UI_ICLICallback(TaskData *unused0) {
    g_itemLookWork.state = 0;
    g_iconItemLookScriptOpened = 0;
    g_iconItemLookLightYaw = 0;
    HLib_SetCurrentTaskMainCallback(UI_ICLIMainCallback);
}

bool UI_LoadItemLookModel(ItemLookWork *work, uint16_t item) {
    TrialItemCatalogEntry *entry;
    work->item = item;
    entry = &(kTrialItemCatalog[item]);
    if (entry->model) {
        PakChunkHeader *const data = ((PakChunkHeader *)(ReadFile("model/item", entry->model, SHEN_NAME4('I', 'T', 'E', 'M'))));
        if (data) {
            work->owner = PAKF_ReadStandalone(data);
            if (work->owner && (work->model = ((Mt5Object *)(work->owner->model)))) {
                UI_InitializeItemLookModel(work);
                CAME_SetTargetPosition(&work->position);
                return true;
            }
        }
    }
    return false;
}

void UI_InitializeItemLookModel(ItemLookWork *work) {
    Vector3 player;
    const TrialItemCatalogEntry *entry = &(kTrialItemCatalog[work->item]);
    const MapControlData *control;
    work->scale = (*(const float *)&(entry->retained08[1]));
    work->autoRotation = ((uint8_t)(entry->retained08[4]));
    work->minimumScale = (*(const float *)&(entry->retained08[2]));
    work->maximumScale = (*(const float *)&(entry->retained08[3]));
    work->rotation.x = 0;
    work->rotation.z = 0;
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    work->rotation.y = -CHAR_GetLocalYaw(control->ryo);

    navGetPlayerPosition(&player);
    work->position = player;
    work->position.y += 1.6f;
    work->position.x = SHEN_FMA(0.19999999f, CalculateFixedSine(work->rotation.y), work->position.x);
    work->position.z += -(CalculateFixedCosine(work->rotation.y) * 0.19999999f);
    work->rotation.y = CHAR_GetLocalYaw(control->ryo);
    player.y += 1.6f;
    CAME_SetEyePosition(&player);
}

void UI_UpdateItemLookInput() {
    const int16_t item = g_playerStats.trialInventory[g_inventorySelectedItem].itemId;
    const TrialItemCatalogEntry *entry = &(kTrialItemCatalog[item]);
    const float minimum = (*(const float *)&(entry->retained08[2]));
    const float maximum = (*(const float *)&(entry->retained08[3]));
    const float scaleStep = (maximum - minimum) / 50.0f;
    const uint16_t held = g_iconInputCache[0];
    Mt5Object *model;
    if (g_iconInputCache[1] & 0x200U) {
        sondExecuteAICACommand(0x100abU, 0, 0);
        UI_CloseItemLook();
        UI_SICNSetState(15, 1);
        return;
    }
    model = g_itemLookWork.model;
    if (held & 0xf000U) {
        if (held & 0x1000U)
            model->rotation.x -= 256;
        if (held & 0x2000U)
            model->rotation.x += 256;
        if (held & 0x8000U) {
            model->rotation.y += 256;
            g_itemLookWork.autoRotation = g_itemLookWork.autoRotation ? 1 : 0;
        }
        if (held & 0x4000U) {
            model->rotation.y -= 256;
            g_itemLookWork.autoRotation = g_itemLookWork.autoRotation ? 2 : 0;
        }
    } else if (!(g_pauseActiveState & 2)) {
        if (g_itemLookWork.autoRotation == 1)
            model->rotation.y += 32;
        else if (g_itemLookWork.autoRotation == 2)
            model->rotation.y -= 32;
    }
    model->rotation.x &= 0xffff;
    model->rotation.y &= 0xffff;
    model->rotation.z &= 0xffff;
    if (held & 0x80U) {
        g_itemLookWork.scale += scaleStep;
        if (g_itemLookWork.scale >= maximum)
            g_itemLookWork.scale = maximum;
    } else if (held & 0x40U) {
        g_itemLookWork.scale -= scaleStep;
        if (g_itemLookWork.scale <= minimum)
            g_itemLookWork.scale = minimum;
    }
}

void UI_CloseItemLook() {
    const MapControlData *control;
    if (g_itemLookWork.owner) {
        PAKF_ReleaseCharacterModel(g_itemLookWork.owner);
        g_itemLookWork.owner = nullptr;
        g_itemLookWork.model = nullptr;
    }
    g_iconDeferredAction = 0;
    g_itemLookWork.state = 0;
    UI_ICONSetModalFlag(5, 1);
    g_iconSubmenuMode = 5;
    UI_SetDefaultHelp(18, 0);
    CAME_SetFieldOfView(CAME_GetBaseFieldOfView());
    SetNewAuthorGameState(g_itemLookWork.savedAuthorState);
    ApplyPendingGameState(g_itemLookWork.savedPendingState);
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo) {
        CHAR_SetMotionFlags(control->ryo, 3, g_itemLookSavedMotionVisible);
        CHAR_SetShadowVisible(control->ryo, g_itemLookSavedShadowVisible);
    }
    if (g_sceneId == 80)
        g_iconItemLookScriptOpened = 0;
}

void UI_ICLIMainCallback(TaskData *unused0) {
    const int16_t item = g_playerStats.trialInventory[g_inventorySelectedItem].itemId;
    switch (g_itemLookWork.state) {
    case 2: {
        KMUINT32 total;
        KMUINT32 largest;
        const MapControlData *control;
        kmGetFreeTextureMem(&total, &largest);
        if (largest < 0x28000U || !UI_LoadItemLookModel(&g_itemLookWork, ((uint16_t)(item)))) {
            g_itemLookWork.state = 0;
            g_iconDeferredAction = 0;
            sondExecuteAICACommand(0x800abU, 0, 0);
            g_iconMenuBufferedInput = 0;
            break;
        }
        g_itemLookWork.state = 1;
        UI_ICONSetModalFlag(5, 0);
        control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (control->ryo) {
            g_itemLookSavedMotionVisible = CHAR_HasMotionFlags(control->ryo, 3);
            g_itemLookSavedShadowVisible = ccowHasAnyCharaFlags(control->ryo, 0x10);
            CHAR_SetMotionFlags(control->ryo, 3, 0);
            CHAR_SetShadowVisible(control->ryo, 0);
        }
        g_itemLookWork.savedPendingState = CAME_GetPendingGameState();
        g_itemLookWork.savedAuthorState = g_itemLookWork.savedPendingState ? 0 : CAME_GetAuthorGameState();
        ApplyPendingGameState(0);
        SetNewAuthorGameState(9);
        UI_SetDefaultHelp(19, 0);
        if (g_sceneId == 80) {
            g_iconItemLookScriptOpened = 1;
            g_iconItemLookLightYaw = 0;
        }
        UI_SICNSetState(11, 1);
        break;
    }
    case 1:
        if (g_sceneId == 80) {
            CAME_SetFieldOfView(4187);
            if (item == 34)
                UI_UpdateTrialItemLook();
            else
                UI_UpdateItemLookInput();
        } else {
            UI_UpdateItemLookInput();
        }
        if (g_itemLookWork.model) {
            ItemPreviewDraw object;
            object.model = g_itemLookWork.model;
            object.position = g_itemLookWork.position;
            object.rotation = g_itemLookWork.rotation;
            object.scale = g_itemLookWork.scale;
            SubmitRenderCallback(UI_DrawItemPreview, &object);
        }
        break;
    }
}

#endif
