#include "shenmue_dc.h"
#include "s1/task/kdan_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include "s1/task/cycle_types_dc.h"

int32_t g_temporaryKaidanId = -1;
int32_t g_playerKaidanGuideActive = 0;

KaidanOccupancyEntry *g_kaidanOccupancyHead = nullptr;
KaidanOccupancyEntry *g_kaidanFreeListHead = nullptr;
KaidanOccupancyEntry *g_kaidanData = nullptr;
KaidanOccupancyEntry *g_kaidanIterator = nullptr;

void KDAN_ResetOccupancy() {
    KaidanOccupancyEntry *entry;
    int32_t count;
    entry = g_kaidanData;
    g_kaidanFreeListHead = nullptr;
    if (entry) {
        for (count = 0; count < kKaidanOccupancyCapacity; ++count) {
            entry->freeNext = g_kaidanFreeListHead;
            g_kaidanFreeListHead = entry;
            ++entry;
        }
    }
    entry = g_kaidanFreeListHead;
    if (entry)
        g_kaidanFreeListHead = entry->freeNext;
    g_kaidanOccupancyHead = entry;
    if (entry) {
        entry->stairGuideEntryId = -1;
        g_kaidanOccupancyHead->charaId = KAIDAN_EMPTY_CHARACTER;
        g_kaidanOccupancyHead->cycle = nullptr;
        g_kaidanOccupancyHead->activeNext = nullptr;
        g_kaidanOccupancyHead->freeNext = nullptr;
    }
}

void KDAN_AddOccupancy(int32_t guideEntryId, MobjCycle *cycle) {
    KaidanOccupancyEntry *entry;
    for (entry = g_kaidanOccupancyHead; entry; entry = entry->activeNext) {
        if (entry->stairGuideEntryId == guideEntryId && entry->charaId == cycle->moveConfig->obj_id)
            return;
    }
    entry = g_kaidanFreeListHead;
    if (entry)
        g_kaidanFreeListHead = entry->freeNext;
    if (entry) {
        entry->stairGuideEntryId = guideEntryId;
        entry->charaId = cycle->moveConfig->obj_id;
        entry->cycle = cycle;
        entry->activeNext = g_kaidanOccupancyHead;
        g_kaidanOccupancyHead->freeNext = entry;
        g_kaidanOccupancyHead = g_kaidanOccupancyHead->freeNext;
    }
}

void KDAN_RemoveOccupancy(int32_t guideEntryId, shen_name characterId) {
    KaidanOccupancyEntry *entry;
    KaidanOccupancyEntry *other;
    int32_t match;
    for (entry = g_kaidanOccupancyHead; entry; entry = entry->activeNext) {
        match = 0;
        if (guideEntryId == -1) {
            if (entry->charaId == characterId)
                match = 1;
        } else {
            if (entry->charaId == characterId && entry->stairGuideEntryId == guideEntryId)
                match = 1;
        }
        if (match) {
            if (entry == g_kaidanOccupancyHead) {
                other = entry->activeNext;
                other->freeNext = nullptr;
                g_kaidanOccupancyHead = other;
                other = entry;
                other->freeNext = g_kaidanFreeListHead;
                g_kaidanFreeListHead = other;
            } else {
                other = entry->freeNext;
                entry->activeNext->freeNext = other;
                other->activeNext = entry->activeNext;
                other = entry;
                other->freeNext = g_kaidanFreeListHead;
                g_kaidanFreeListHead = other;
            }
        }
    }
}

KaidanOccupancyEntry *KDAN_BeginOccupancy() {
    g_kaidanIterator = g_kaidanOccupancyHead;
    if (g_kaidanOccupancyHead && g_kaidanOccupancyHead->stairGuideEntryId == -1)
        g_kaidanIterator = nullptr;
    return g_kaidanIterator;
}

KaidanOccupancyEntry *KDAN_NextOccupancy() {
    g_kaidanIterator = g_kaidanIterator->activeNext;
    if (g_kaidanIterator && g_kaidanIterator->stairGuideEntryId == -1)
        g_kaidanIterator = nullptr;
    return g_kaidanIterator;
}

#endif
