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
        UnlockMoveSkillFromInventoryItem(itemId);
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
    int32_t output = 0;
    for (input = 0; input < 32; ++input) {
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
    int32_t teach = 0;
    uint8_t row;
    const InventoryMoveUnlockRecord *record;
    const char *line = nullptr;
    static const char *const remarks[8][3] = {{"E1060A001", "E1060A002", "E1060A003"}, {"E1060A004", "E1060A005", "E1060A006"},
        {"E1060A007", "E1060A008", "E1060A009"}, {"E1060A013", "E1060A014", "E1060A014"}, {"E1060A017", "E1060A018", "E1060A019"},
        {"E1060A016", "E1060A010", "E1060A012"}, {"E1060A010", "E1060A011", "E1060A012"}, {"E1060A013", "E1060A014", "E1060A013"}};
    if ((record = FindInventoryMoveUnlockRecord(work->item))) {
        DecodeInventoryMoveId(record->move, ((uint16_t *)(move)));
        if (record->move == -1 || ((int16_t)(UpdateMoveSkill(2, move[0], move[1], 1))) < 12) {
            flag = -1;
            if (record->item == 35)
                flag = 0x223;
            else if (record->item == 21)
                flag = 0x225;
            else if (record->item == 36)
                flag = 0x104;
            random = RandomFloat();
            if (flag != -1) {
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
            if (teach && record->move != -1)
                UpdateMoveSkill(0, move[0], move[1], 12);
            else
                move[0] = move[1] = -1;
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
            base = 0x40;
            set = 3;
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
#endif
