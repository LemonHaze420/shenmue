#include "shenmue_dc.h"
#include "s1/inventory_retail_dc.h"
#include "s1/task/move_skill_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_item_menu_dc.h"
#include "s1/ui_collection_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/item_catalog_dc.h"
#include "s1/player_control_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/ewzo_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/initialization_dc.h"
#include "s1/render_callbacks_dc.h"
#include "platform/dc/sdk_dc.h"
#include <stdio.h>
#include <mathf.h>

uint8_t g_ownedItemMenuFlags[67] = SHEN_ZERO;

uint8_t g_batteryDecrementMask = 0;

static CassetteTapeState *FindCassetteTape(int16_t id);
static void CompactCassetteTapes();

uint32_t ConsumeCassetteUtilityResult() {
    uint32_t result;
    if (!shenGetPlayerGameState())
        return 0;
    result = g_inventoryGridState.pendingAction;
    g_inventoryGridState.pendingAction = 0;
    return result;
}

#pragma inline(IsUncountedInventoryItem)
static int32_t IsUncountedInventoryItem(int16_t item) {
    if (item >= 67)
        return 1;
    return 0;
}

uint8_t RemoveInventoryItemCount(uint16_t itemId, uint8_t amount) {
    uint8_t *count;
    int32_t remove;
    uint8_t result;
    const int32_t item = ((int16_t)(itemId));
    if (item < 0 || item >= 235)
        return 2;
    if (IsUncountedInventoryItem(itemId))
        count = &g_playerStats.inventoryItemCounts67To234[item - 67];
    else
        count = &g_playerStats.inventoryItemCounts0To66[((int16_t)(itemId))];
    if (!*count)
        return 2;
    if (amount && ((int16_t)(*count - amount)) > 0)
        remove = 0;
    else
        remove = 1;
    if (remove) {
        SetOwnedItemMenuAttribute(itemId, 0);
        *count = 0;
        result = 1;
    } else {
        *count -= amount;
        result = 0;
    }
    UI_ICONRecomputeInventoryGrid();
    return result;
}

uint8_t SetOwnedItemMenuAttribute(int16_t item, int32_t enabled) {
    if (item < 0 || item >= 235)
        return 0;
    if (IsUncountedInventoryItem(item))
        return 0;
    if (g_playerStats.inventoryItemCounts0To66[item] > 0) {
        if (enabled)
            g_ownedItemMenuFlags[item] |= 2U;
        else
            g_ownedItemMenuFlags[item] &= 0xfdU;
        return 1;
    }
    g_ownedItemMenuFlags[item] &= 0xfdU;
    return 0;
}

uint8_t GetInventoryItemCount(uint16_t itemId) {
    if (((int16_t)(itemId)) < 0 || ((int16_t)(itemId)) >= 235)
        return 0;
    if (IsUncountedInventoryItem(itemId))
        return g_playerStats.inventoryItemCounts67To234[((int16_t)(itemId)) - 67];
    return g_playerStats.inventoryItemCounts0To66[((int16_t)(itemId))];
}

bool AddInventoryItemCount(uint16_t itemId, uint8_t amount) {
    uint8_t *count;
    bool success;
    const int32_t item = ((int16_t)(itemId));
    if (item < 0 || item >= 235)
        return false;
    if (IsUncountedInventoryItem(itemId)) {
        count = &g_playerStats.inventoryItemCounts67To234[item - 67];
    } else {
        count = &g_playerStats.inventoryItemCounts0To66[((int16_t)(itemId))];
        UnlockMoveSkillFromInventoryItem(item);
    }
    switch (item) {
    case 89:
    case 90:
        RegisterInventoryItem(800);
        break;
    case 85:
        RegisterInventoryItem(801);
        break;
    case 51:
        SetBatteryLife(0, 28800);
        break;
    }
    if (((int16_t)(*count + amount)) > 255) {
        *count = 0xff;
        success = false;
    } else {
        *count += amount;
        success = true;
    }
    UI_ICONRecomputeInventoryGrid();
    return success;
}

bool HasOwnedItemMenuAttribute(int16_t item) {
    if (item < 0 || item >= 235)
        return 0;
    if (IsUncountedInventoryItem(item))
        return 0;
    if (((int8_t)(g_ownedItemMenuFlags[item])) & 2)
        return 1;
    return 0;
}

void RefreshBatteryLifeForCassettes() {
    if ((((int8_t)(g_batteryDecrementMask)) & 1) && shenGetPlayerGameState()) {
        if (g_batteryLives[0] - 1 <= 0)
            g_batteryLives[0] = 0;
        else
            --g_batteryLives[0];
    }
    if (((int8_t)(g_batteryDecrementMask)) & 2) {
        if (g_batteryLives[1] - 1 <= 0)
            g_batteryLives[1] = 0;
        else
            --g_batteryLives[1];
    }
}

void ResetBatteryConsumption() {
    g_batteryDecrementMask = 0;
}

void SetBatteryConsumption(int32_t index, int32_t enabled) {
    if (enabled)
        g_batteryDecrementMask |= 1 << index;
    else
        g_batteryDecrementMask &= ~(1 << index);
}

int32_t GetBatteryLifePercentage(int8_t index) {
    int32_t scaled;
    if (!g_batteryLives[index])
        return 0;
    if (g_batteryLives[index] > 28800)
        g_batteryLives[index] = 28800;
    scaled = g_batteryLives[index] * 100;
    return scaled / 28800;
}

void SetBatteryLife(int32_t index, uint16_t value) {
    g_batteryLives[index] = value;
}

bool AddCassetteTapeCount(tapeId, amount)
uint8_t tapeId;
uint8_t amount;
{
    CassetteTapeState *tape;
    if (((int8_t)(tapeId)) < 0 || ((int8_t)(tapeId)) >= 28)
        return false;
    if (!(tape = FindCassetteTape(((int8_t)(tapeId))))) {
        if (!(tape = FindCassetteTape(-1)))
            return false;
    }
    if (tape) {
        tape->id = tapeId;
        if (tape->count + amount >= 255)
            tape->count = 0xff;
        else
            tape->count += amount;
    }
    CompactCassetteTapes();
    return true;
}

static CassetteTapeState *FindCassetteTape(int16_t id) {
    CassetteTapeState *tape = g_playerStats.cassetteTapes;
    int16_t count;
    if (id < 32) {
        count = 32;
        do {
            if (((int8_t)(tape->id)) == id)
                return tape;
            ++tape;
        } while (--count);
    }
    return nullptr;
}

uint8_t RemoveCassetteTapeCount(tapeId, amount)
uint8_t tapeId;
uint8_t amount;
{
    CassetteTapeState *tape;
    if (((int8_t)(tapeId)) >= 28)
        return 2;
    if (!(tape = FindCassetteTape(((int8_t)(tapeId)))))
        return 2;
    if (tape->count - amount <= 0) {
        tape->count = 0;
        *((int8_t *)(&tape->id)) = -1;
    } else {
        tape->count -= amount;
    }
    CompactCassetteTapes();
    if (tape->count)
        return 1;
    return 0;
}

int16_t GetCassetteTapeCount(tapeId)
uint8_t tapeId;
{
    CassetteTapeState *tape;
    if (((int8_t)tapeId) < 0 || ((int8_t)tapeId) > 28)
        return 0;
    if ((tape = FindCassetteTape((int8_t)tapeId)))
        return tape->count;
    return 0;
}

static void CompactCassetteTapes() {
    CassetteTapeState *tapes = g_playerStats.cassetteTapes;
    int32_t input;
    int32_t output;
    input = 0;
    output = 0;
    for (; input < 32; ++input) {
        if (tapes[input].count > 0) {
            tapes[output] = tapes[input];
            ++output;
        }
    }
    for (input = output; input < 32; ++input) {
        tapes[input].count = 0;
        *((int8_t *)(&tapes[input].id)) = -1;
    }
}

#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))

const char *const kInventoryMenuLabels[8] = {
    "\xa5\xec\xa5\xb8\xa5\xe5\xa1\xbc\xa5\xe0", "\xc0\xdf\xc4\xea", "\xc1\xb4\xb5\xbb\xb4\xac\xca\xaa", "\xa5\xe1\xa5\xe2\xc4\xa2",
    "\xa5\xb3\xa5\xec\xa5\xaf\xa5\xb7\xa5\xe7\xa5\xf3", "\xa5\xab\xa5\xbb\xa5\xc3\xa5\xc8", "\xa5\xb3\xa5\xa4\xa5\xf3", "\xa1\xa9\xa1\xa9\xa1\xa9\xa1\xa9"
};
const char *const kInventoryMenuReadings[7] = {
    nullptr, "\xa5\xbb\xa5\xc3\xa5\xc6\xa5\xa4", "\xa5\xbc\xa5\xf3\xa5\xef\xa5\xb6\xa5\xde\xa5\xad\xa5\xe2\xa5\xce", "\xa5\xe1\xa5\xe2\xa5\xc1\xa5\xe7\xa5\xa6",
    nullptr, nullptr, nullptr
};
const char *const kInventoryMenuWeekdays[7] = {
    "\xc6\xfc", "\xb7\xee", "\xb2\xd0", "\xbf\xe5",
    "\xcc\xda", "\xb6\xe2", "\xc5\xda"
};
const char *const kInventoryMenuDayReadings[7] = {
    "\xa5\xcb\xa5\xc1", "\xa5\xb2\xa5\xc4", "\xa5\xab", "\xa5\xb9\xa5\xa4",
    "\xa5\xe2\xa5\xaf", "\xa5\xad\xa5\xf3", "\xa5\xc9"
};
const char *const kInventoryMenuDigits[10] = {
    "\xa3\xb0", "\xa3\xb1", "\xa3\xb2", "\xa3\xb3",
    "\xa3\xb4", "\xa3\xb5", "\xa3\xb6", "\xa3\xb7",
    "\xa3\xb8", "\xa3\xb9"
};
#endif

const InventoryMoveUnlockRecord *FindInventoryMoveUnlockRecord(int16_t item) {
    const InventoryMoveUnlockRecord *record = kInventoryMoveUnlockRecords;
    int32_t count = sizeof(kInventoryMoveUnlockRecords) / sizeof(kInventoryMoveUnlockRecords[0]);
    do {
        if (record->item == item)
            return record;
        ++record;
    } while (--count);
    return nullptr;
}

const char *GetSharedItemRemark(SharedItemLookState *work, int16_t *move) {
    int32_t flag;
    float random;
    const char *line = nullptr;
    int32_t teach = 0;
    uint8_t row;
    const InventoryMoveUnlockRecord *record;
    static const char *const remarks[8][3] = {{"E1060A001", "E1060A002", "E1060A003"}, {"E1060A004", "E1060A005", "E1060A006"},
        {"E1060A007", "E1060A008", "E1060A009"}, {"E1060A013", "E1060A014", "E1060A014"}, {"E1060A017", "E1060A018", "E1060A019"},
        {"E1060A016", "E1060A010", "E1060A012"}, {"E1060A010", "E1060A011", "E1060A012"}, {"E1060A013", "E1060A014", "E1060A013"}};
    if ((record = FindInventoryMoveUnlockRecord(work->item))) {
        DecodeInventoryMoveId(record->move, ((uint16_t *)(move)));
        if (record->move == -1 || ((int16_t)(UpdateMoveSkill(2, move[0], move[1], 1))) < 12) {
            const int32_t none = -1;
            flag = none;
            if (record->item == 35)
                flag = 0x223;
            else if (record->item == 21)
                flag = 0x225;
            else if (record->item == 36)
                flag = 0x104;
            random = RandomFloat();
            if (flag != none) {
                if (GetFlag(flag)) {
                    row = record->remarkAfterFlag;
                    teach = 1;
                } else {
                    row = record->remarkBeforeFlag;
                }
            } else {
                teach = 1;
                row = record->remarkBeforeFlag;
            }
            if (random <= 0.33f)
                line = remarks[row][0];
            else if (random <= 0.66f)
                line = remarks[row][1];
            else
                line = remarks[row][2];
            if (teach && record->move != none)
                UpdateMoveSkill(0, move[0], move[1], 12);
            else
                move[0] = move[1] = none;
        }
    }
    return line;
}

#pragma inline(LearnInventoryRecordMove)
static void LearnInventoryRecordMove(const InventoryMoveUnlockRecord *record) {
    uint16_t move[2];
    DecodeInventoryMoveId(record->move, move);
    UpdateMoveSkill(0, move[0], move[1], 0);
}

void UnlockMoveSkillFromInventoryItem(int16_t item) {
    const InventoryMoveUnlockRecord *record;
    if (item == 35 || item == 36 || item == 21)
        return;
    if ((record = FindInventoryMoveUnlockRecord(item)))
        LearnInventoryRecordMove(record);
}

void DecodeInventoryMoveId(int32_t move, uint16_t *result) {
    int16_t value;
    uint16_t set;
    int16_t base;
    if (move == -1) {
        *result = 0;
        value = -1;
    }
    else {
        if (move < 0x20) {
            set = 1;
            base = 0;
        }
        else if (move < 0x40) {
            set = 2;
            base = 0x20;
        }
        else {
            set = 3;
            base = 0x40;
        }
        value = move - base;
        *result = set;
    }
    result[1] = value;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const InventoryMoveUnlockRecord kInventoryMoveUnlockRecords[] = {{17, 17, 0, 0}, {19, 49, 1, 1}, {21, 18, 3, 5}, {23, 48, 6, 6}, {25, 47, 1, 1},
    {27, 16, 0, 0}, {29, 46, 1, 1}, {31, 75, 2, 2}, {35, -1, 4, 4}, {33, 74, 2, 2}, {36, -1, 7, 3}};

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
    PadCaptureEntry *input;
    switch ((int8_t)work->state) {
    case 0:
        break;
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
        work->ownedCount = (int16_t)CountOwnedCassetteTapes();
        g_cassetteVisibleCount = ((uint8_t)(work->ownedCount));
        if (((int8_t)(g_cassetteVisibleCount)) >= 9)
            g_cassetteVisibleCount = 9;
        if ((input = g_icmcInput) && !PADC_IsEntryCaptured(input))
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
    const int16_t pressed = PADC_GetInput(g_icmcInput)->pressedPriority;
    const uint16_t repeat = PADC_GetInput(g_icmcInput)->repeatedPresses;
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
    } else if (repeat & 0x1000U) {
        work->selection = ((int8_t)(work->selection - 1));
        if (work->selection < 0) {
            work->selection = 0;
            work->first = ((int8_t)(work->first - 1));
            if (work->first < 0)
                work->first = 0;
        }
    } else if (repeat & 0x2000U) {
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
    ScreenSpaceParams *sprite;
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
    sprite = &g_collectionCassetteSprite;
    surface = &g_cassetteSurfaces[0];
    for (index = 0; index < 9; ++index, ++surface, ++tape) {
        if ((*surface) != -1) {
            const uint32_t color = index == work->selection ? 0xffffff00U : 0xff000000U;
            const int8_t id = ((int8_t)(tape->id));
            if (id == work->playingTape && ((int16_t)(GetCassetteTapeCount(((uint8_t)(id)))))) {
                sprite->pvrSurfaceIndex = 251;
                sprite->halfScreenY = SHEN_FMA(10.0f, SinFixed(cassetteNotePhase), rowY);
                sprite->halfScreenX = noteX;
                if (!PAUS_GetMenuPauseState())
                    cassetteNotePhase = ((uint16_t)(cassetteNotePhase + 2184U));
                if (work->playing)
                    AdjustDefaultScreenSpace(sprite);
            }
            sprite->halfScreenX = iconX;
            sprite->halfScreenY = rowY;
            sprite->pvrSurfaceIndex = catalog[((int8_t)(tape->id))].entry.iconIndex;
            AdjustDefaultScreenSpace(sprite);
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
        if ((id = ((int8_t)(tape->id))) != -1) {
            sprintf(label, "%s", ((const CassetteCatalogEntry *)(((const char *)(g_cassetteCatalog)) + id * sizeof(CassetteCatalogEntry)))->entry.cassetteNameId);
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
            CollectionGrid_RefreshLabelSurface(surface, label, 0);
#else
            CollectionGrid_RefreshLabelSurface(surface, label);
#endif
        }
        ++surface;
        ++tape;
    } while (--index);
}

#endif
