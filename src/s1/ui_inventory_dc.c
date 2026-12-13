#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/mmtk_dc.h"
#include "s1/lighting_dc.h"
#include "s1/initialization_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/came_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#define UIINV_MATRIX(name) Matrix4x4_##name

void UI_AimObjectLight(UIDrawObject *object, uint32_t light) {
    Vector3 eye;
    Vector3 position;
    GetLightDirection(light, &g_refBoardSavedDirection);
    GetLightColour(light, &g_refBoardSavedColour);
    position.x = object->position.x;
    position.y = object->position.y;
    position.z = object->position.z;

    CAME_GetEyePosition(&eye);
    REFB_AimOrbitLight(&position, &eye, object->lightYaw, light);
    SetRGBStruct(light, &g_refBoardDefaultColour);
    UpdateEffectLightsForCamera();
}

void UI_DrawObjectModel(UIDrawObject *object) {
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    UIINV_MATRIX(preTranslate)(object->position.x, object->position.y, object->position.z);
    UIINV_MATRIX(RotateAroundZ_Wrapper)(object->rotation.z);
    UIINV_MATRIX(RotateAroundY_Wrapper)(object->rotation.y);
    UIINV_MATRIX(RotateAroundX_Wrapper)(object->rotation.x);
    UIINV_MATRIX(Scale)(object->scale, object->scale, object->scale);
    SetModelScale(object->scale);
    MT5_DrawAnimatedSingleOpaque(object->model);
    SetModelScale(1.0f);
    UIINV_MATRIX(Pop)(1);
    PopGraphicsWorkspace();
    DrawMiddleOfScreenStretchedAdjusted(0x76000000U, -0.5f);
}

void DrawObjectForUI(void *data) {
    Vector4 savedColour;
    int32_t mode;
    UIDrawObject *object;
    if (!g_framePresentationPermission)
        return;
    object = ((UIDrawObject *)(data));
    savedColour = g_refBoardDefaultColour;
    g_refBoardDefaultColour = object->lightColour;
    mode = LGHT_GetMode();
    if (mode == 1)
        SetLightProcessingMode(2);
    if (!GetLightEnabled(31)) {
        lightResetSlotToDefaults(31);
        SetLightBaseType(31, 2);
        lightSetSlotEnabled(31, 1);
        UI_AimObjectLight(object, 31);
        UI_DrawObjectModel(object);
        lightSetSlotEnabled(31, 0);
        REFB_RestoreLight(31);
    } else {
        UI_DrawObjectModel(object);
    }
    if (mode == 1)
        SetLightProcessingMode(mode);
    g_refBoardDefaultColour = savedColour;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void UI_NoOp_9() {
}
#endif
#include "s1/ui_collection_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/item_catalog_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/inventory_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include <mathf.h>
#include <stdio.h>

static uint32_t cassetteNotePhase = 0;
static void UpdateCassettePlayer(TaskData *task);
static void CloseCassettePlayer();
static void CassetteBatteriesAreDead();
static int32_t UpdateCassettePlayback();
static void DrawCassettePlayer(void *context);
static void RefreshCassetteLabels();
void CollectionGrid_ReleaseLabelSurface(int16_t *surface);
void CollectionGrid_DrawLabelSurface(const int16_t *surface, uint32_t color, float x, float y, float depth);

void UI_ICMCCallback(TaskData *task) {
    CassettePlayerState *work;
    int32_t index;
    int16_t *surface = g_cassetteSurfaces;
    PadCaptureEntry **input;
    work = &(g_cassettePlayerState);
    for (index = 9; index; --index)
        *surface++ = -1;
    work->selection = 0;
    work->state = 0;
    work->playingTape = -1;
    work->playing = 0;
    work->ownedCount = 0;
    work->dialogue = nullptr;
    g_cassettePlayFlag = 0;
    g_cassettePanelPosition.x = -660.0f;
    g_cassettePanelPosition.y = 55.0f;
    g_cassettePanelPosition.speed = 1.0f;
    g_cassettePanelPosition.retained0c = 0.0f;
    g_cassettePanelPosition.depth = 0.0f;
    g_cassettePanelPosition.retained16 = 0;
    g_cassetteVisibleCount = 1;
    input = &g_icmcInput;
    *input = nullptr;
    *input = AllocateClearedPADCEntry();

    HLib_SetCurrentTaskMainCallback(UpdateCassettePlayer);
}

static void UpdateCassettePlayer(TaskData *task) {
    CassettePlayerState *work = &(g_cassettePlayerState);
    uint32_t tapeIndex;
    switch (work->state) {
    case 1:
        work->active = 1;
        work->first = 0;
        work->selection = 0;
        work->dialogue = nullptr;
        work->playing = 0;
        work->savedHelpToken = ((uint8_t)(UI_GetDefaultHelp(1)));
        work->savedHelpButton = ((int8_t)(UI_GetDefaultHelp(0)));
        UI_SetDefaultHelp(64, 0);
        RefreshCassetteLabels();
        work->state = 2;
        work->ownedCount = 0;
        for (tapeIndex = 0; tapeIndex < 32; ++tapeIndex)
            if (g_playerStats.cassetteTapes[tapeIndex].id != 0xff)
                ++work->ownedCount;
        g_cassetteVisibleCount = ((uint8_t)(work->ownedCount));
        if (((int8_t)(g_cassetteVisibleCount)) >= 9)
            g_cassetteVisibleCount = 9;
        if (g_icmcInput && !PADC_IsEntryCaptured(g_icmcInput))
            g_cassetteUiCachedInput = shenUpdateInputsInto(g_icmcInput);
        break;
    case 2:
        if (UI_IconSlideIn(&g_cassettePanelPosition, 20.0f))
            work->state = 3;

        break;
    case 3:
        if (!g_cassettePlayFlag && work->playing && !((int16_t)(GetBatteryLifePercentage(1)))) {
            CassetteBatteriesAreDead();
        } else if (UpdateCassettePlayback()) {
            shenExecuteAICACommand(0x400ab, 0, 0);
        }
        break;
    case 4:
        if (work->dialogue && !CVWK_IsSlotActive(work->dialogue)) {
            work->state = 3;
            work->dialogue = nullptr;
        }
        break;
    case 5:
        if (!g_cassettePlayFlag && (PADC_GetInput(g_icmcInput)->pressedPriority & 0x200U)) {
            CloseCassettePlayer();
            g_iconMenuCloseRequested = 1;
            shenExecuteAICACommand(0x100ab, 0, 0);
        } else if (UI_IconSlideOut(&g_cassettePanelPosition, -660.0f)) {
            CloseCassettePlayer();
        }
        break;
    }
    if (work->active)
        SubmitRenderCallback(DrawCassettePlayer, nullptr);
}

static void CloseCassettePlayer() {
    CassettePlayerState *work = &(g_cassettePlayerState);
    PadCaptureEntry *input;
    UI_ICMCFreeLabelSurfaces();
    input = g_icmcInput;
    if (input && PADC_IsEntryCaptured(input) && g_cassetteUiCachedInput)
        shenUpdateInputsInto(g_cassetteUiCachedInput);
    g_cassettePanelPosition.x = -660.0f;
    work->state = 0;

    work->active = 0;
    work->playing = 0;
    g_cassettePlayFlag = 0;
    UI_SetDefaultHelp(((int8_t)(work->savedHelpToken)), ((uint8_t)(work->savedHelpButton)));
}

static void CassetteBatteriesAreDead() {
    if (g_cassettePlaying) {
        ExecuteCassetteSND(&g_cassetteSound);
        g_cassettePlaying = 0;
        g_batteryDecrementMask &= 0xfdU;
    }
    CVRS_BankUtility(1, "E1079");
    g_currentCassetteDialogue = CVWK_OpenVoice("E1079A005", 0, 0);
    CVRS_BankUtility(0, "E1079");
    g_cassetteCollectionUiState = 4;
}

static int32_t UpdateCassettePlayback() {
    SHEN_ARRAY(const char *, 8, filenames) = SHEN_ZERO;
    CassettePlayerState *work = &(g_cassettePlayerState);
    const int8_t previousFirst = work->first;
    const int8_t previousSelection = work->selection;
    const uint16_t pressed = PADC_GetInput(g_icmcInput)->pressedPriority;
    const InputSlot *const repeat = PADC_GetInput(g_icmcInput);
    if (pressed & 0x200U) {
        work->state = 5;
        shenExecuteAICACommand(0x100ab, 0, 0);
        if (work->playing) {
            ExecuteCassetteSND(&g_cassetteSound);
            work->playing = 0;
            g_batteryDecrementMask &= 0xfdU;
        }
    } else if (pressed & 0x402U) {
        const CassetteTapeState *tape = &(g_playerStats.cassetteTapes[work->selection + work->first]);
        if (((int8_t)(tape->id)) == -1) {
            shenExecuteAICACommand(0x800ab, 0, 0);
        } else {
            if (!((int16_t)(GetBatteryLifePercentage(1))) && !g_cassettePlayFlag) {
                CassetteBatteriesAreDead();
            } else {
                int8_t id;
                char filename[68];
                if (!work->playing)
                    ResetAICA(&(g_cassetteSound), 2U);
                if (!g_cassettePlayFlag)
                    g_batteryDecrementMask |= 2U;
                id = ((int8_t)(tape->id));
                sprintf(filename, "%s.snd", g_cassetteCatalog[id].streamName);
                filenames[2] = filename;
                SND_LoadSND(g_sceneId, filenames);
                shenExecuteAICACommand(g_cassetteCatalog[id].soundCommand, 0, 0);
                work->playingTape = tape->id;
                work->playing = 1;
            }
            return 0;
        }
    } else if (repeat->repeatedPresses & 0x1000U) {
        work->selection = ((int8_t)(work->selection - 1));
        if (work->selection < 0) {
            work->selection = 0;
            work->first = ((int8_t)(work->first - 1));
            if (work->first < 0)
                work->first = 0;
        }
    } else if (repeat->repeatedPresses & 0x2000U) {
        work->selection = ((int8_t)(work->selection + 1));
        if (((int8_t)(g_cassetteVisibleCount)) <= work->selection) {
            work->selection = ((int8_t)(g_cassetteVisibleCount - 1));
            work->first = ((int8_t)(work->first + 1));
            if (work->ownedCount - ((int8_t)(g_cassetteVisibleCount)) <= work->first)
                work->first = ((int8_t)(work->ownedCount - ((int8_t)(g_cassetteVisibleCount))));
        }
    }
    if (previousFirst != work->first)
        RefreshCassetteLabels();
    else if (previousSelection == work->selection)
        return 0;
    return 1;
}

static void DrawCassettePlayer(void *context) {
    CassettePlayerState *work;
    CassetteTapeState *tape;
    float panelX;
    float panelY;
    int32_t left;
    float rowY;
    float textX;
    float iconX;
    float noteX;
    int32_t index;
    float top;
    int16_t *surface;
    const CassetteCatalogEntry *catalog;
    if (!g_framePresentationPermission)
        return;
    work = &(g_cassettePlayerState);
    tape = &g_playerStats.cassetteTapes[0] + work->first;
    catalog = &g_cassetteCatalog[0];
    panelX = g_cassettePanelPosition.x;
    panelY = g_cassettePanelPosition.y;
    left = ((int32_t)(panelX + 11.0f));
    textX = ((float)(left + 220));
    top = panelY + 24.0f;
    rowY = top;
    noteX = ((float)(left + 424));
    iconX = ((float)(left + 35));
    surface = &g_cassetteSurfaces[0];
    for (index = 0; index < 9; ++index, ++surface, ++tape) {
        if ((*surface) != -1) {
            const uint32_t color = index == work->selection ? 0xffffff00U : 0xff000000U;
            const int8_t id = ((int8_t)(tape->id));
            if (id == work->playingTape && ((int16_t)(GetCassetteTapeCount(((uint8_t)(id)))))) {
                g_collectionCassetteSprite.pvrSurfaceIndex = 251;
                g_collectionCassetteSprite.halfScreenY = SHEN_FMA(10.0f, SinFixed(cassetteNotePhase), rowY);
                g_collectionCassetteSprite.halfScreenX = noteX;
                if (!PAUS_GetMenuPauseState())
                    cassetteNotePhase = ((uint16_t)(cassetteNotePhase + 2184U));
                if (work->playing)
                    AdjustDefaultScreenSpace(&g_collectionCassetteSprite);
            }
            g_collectionCassetteSprite.halfScreenX = iconX;
            g_collectionCassetteSprite.halfScreenY = rowY;
            g_collectionCassetteSprite.pvrSurfaceIndex = catalog[((int8_t)(tape->id))].entry.iconIndex;
            AdjustDefaultScreenSpace(&g_collectionCassetteSprite);
            CollectionGrid_DrawLabelSurface(surface, color, textX, rowY, 6.0f);
        }
        rowY += 40.0f;
    }
    CollectionGrid_DrawEdges(((float)(left)), panelY + 27.0f, 4.0f, ((int8_t)(g_cassetteVisibleCount)) - 1, 11);
    CollectionGrid_DrawTiles(((float)(left + 24)), top, 1.0f, 11, ((int8_t)(g_cassetteVisibleCount)));
    CollectionGrid_DrawFrameFade(((float)(left + 4)), panelY + 4.0f, 440.0f, ((float)(40 * ((int8_t)(g_cassetteVisibleCount)))), 2.0f);
    CollectionGrid_DrawBorderRow(panelX, panelY, 5.0f, 11, 1, 0);
    panelY += ((float)(40 * ((int8_t)(g_cassetteVisibleCount)) + 8));
    CollectionGrid_DrawBorderRow(panelX, panelY, 5.0f, 11, 1, 1);
}

static void RefreshCassetteLabels() {
    char label[32];
    int16_t *surface = &g_cassetteSurfaces[0];
    const CassetteTapeState *tape = &g_playerStats.cassetteTapes[0] + (&g_cassettePlayerState)->first;
    int32_t index = 9;
    int32_t id;
    do {
        CollectionGrid_ReleaseLabelSurface(surface);
        id = ((int8_t)(tape->id));
        if (id != -1) {
            sprintf(label, "%s", ((const CassetteCatalogEntry *)(((const char *)(g_cassetteCatalog)) + id * sizeof(CassetteCatalogEntry)))->entry.cassetteNameId);
            CollectionGrid_RefreshLabelSurface(surface, label);
        }
        ++surface;
        ++tape;
    } while (--index);
}

#endif
