#include "s1/task/ctrl_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "shenmue_dc.h"

void HLTaskFunc_MapControlTask_Callback(TaskData *data) {
    const MapControlData *const control = ((const MapControlData *)(data));
    if (control->pendingCharacterRetirements)
        MapControlInternal();
}

uint8_t *MAPCTRL_GetCollisionMask() {
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    return ((uint8_t *)(control->cycleMask));
}

void MAPCTRL_SetCollisionMaskBit(int32_t index, int32_t enabled) {
#if SHENMUE_IS_S1
    int32_t offset;
    int32_t bit;
    uint8_t *entry;
    if (index < 0 || index >= 256)
        return;
    offset = index / 8;
    bit = 1 << (index & 7);
    if (enabled) {
        entry = MAPCTRL_GetCollisionMask() + offset;
        *entry |= bit;
    } else {
        entry = MAPCTRL_GetCollisionMask() + offset;
        *entry &= ~bit;
    }
#else
    uint8_t bit;
    uint8_t *mask;
    mask = MAPCTRL_GetCollisionMask();
    bit = ((uint8_t)(1U << (((uint32_t)(index)) & 7U)));
    if (enabled)
        mask[index / 8] |= bit;
    else
        mask[index / 8] &= ((uint8_t)(~bit));
#endif
}

MapQuerySet *MAPCTRL_GetMapQuerySet(int32_t section) {
    return ((MapQuerySet *)(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQuerySetsBySection[section]));
}

int32_t IsDeveloperCameraEnabled();
void DeveloperCamera_RetireCharacter(Character *character);


Task *CHAR_GetOwnerTask(Character *character) {
    const CharacterBucketNode *node;
#if SHENMUE_IS_S1
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    for (node = ((const CharacterBucketNode *)(control->characterBuckets[((uintptr_t)(character)) % 13U])); node; node = node->next) {
#else
    const uint32_t bucket = ((uintptr_t)(character)) % 13U;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    for (node = ((const CharacterBucketNode *)(control->characterBuckets[bucket])); node; node = node->next) {
#endif
        if (node->character == character)
            return node->task;
    }
    return nullptr;
}

void MapControl_UnlinkCharacter(MapControlData *control, Character *character) {
    SCEN_UnlinkCharacterIndexNode(control->scenarioTask, character);
    if (IsDeveloperCameraEnabled())
        DeveloperCamera_RetireCharacter(character);
}

void MAPCTRL_RequestCharacterRetirement() {
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    ++control->pendingCharacterRetirements;
}

void MapControlInternal() {
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    int32_t bucket;
    for (bucket = 0; bucket < 13; ++bucket) {
        CharacterBucketNode **link = ((CharacterBucketNode **)(&control->characterBuckets[bucket]));
        while (*link) {
            CharacterBucketNode *const node = *link;
            if (!CHAR_IsActive(node->character)) {
                MapControl_UnlinkCharacter(control, node->character);
                if (node->character == control->ryo)
                    control->ryo = nullptr;
                CHAR_DestroyAndFreeComponents(node->character);
                HLib_DestroyTask(node->task);
                *link = node->next;
                HLib_FreeTaskDataDefault(((TaskData *)(node)));
                --control->pendingCharacterRetirements;
            } else
                link = &node->next;
        }
    }
}

#if SHENMUE_IS_S1

int32_t cewpGetFlag(Character *character) {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (character) {
        int32_t bucket;
        for (bucket = 0; bucket < 13; ++bucket) {
            CharacterBucketNode *node;
            for (node = ((CharacterBucketNode *)(control->characterBuckets[bucket])); node; node = node->next) {
                if (CHAR_IsActive(node->character) && character == node->character)
                    return 1;
            }
        }
    }
    return 0;
}

#endif

uint32_t MAPCTRL_GetDirection() {
    return ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->direction;
}

#endif
