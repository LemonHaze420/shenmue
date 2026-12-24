#if !defined(__cplusplus) && !defined(SHENMUE_S1_INVENTORY_RETAIL_DC_HPP)
#define SHENMUE_S1_INVENTORY_RETAIL_DC_HPP
#include "shenmue_dc.h"
#include "s1/player_stats_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

struct InventoryMoveUnlockRecord {
    uint8_t item;
    int8_t move;
    uint8_t remarkBeforeFlag;
    uint8_t remarkAfterFlag;
};

extern const InventoryMoveUnlockRecord kInventoryMoveUnlockRecords[11];

const InventoryMoveUnlockRecord *FindInventoryMoveUnlockRecord(int16_t item);
void DecodeInventoryMoveId(int32_t move, uint16_t *result);
void UnlockMoveSkillFromInventoryItem(int16_t item);
void SetBatteryLife(int32_t index, uint16_t value);
void ResetBatteryConsumption();
void RefreshBatteryLifeForCassettes();
void SetBatteryConsumption(int32_t index, int32_t enabled);
int32_t GetBatteryLifePercentage(int8_t index);
extern uint8_t g_batteryDecrementMask;
extern uint8_t g_ownedItemMenuFlags[67];
uint8_t SetOwnedItemMenuAttribute(int16_t item, int32_t enabled);
bool HasOwnedItemMenuAttribute(int16_t item);

#endif

#endif
