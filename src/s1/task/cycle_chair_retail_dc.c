#include "shenmue_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include "s1/task/cycle_file_retail_dc.h"

McirFile *g_mcirFile = nullptr;
McirCharacterGroup *g_mcirCharacterGroups = nullptr;
MnrbFile *g_mnrbFile = nullptr;
MnrbRuntimeEntry *g_mnrbEntries = nullptr;
MnrbReservation *g_mnrbReservations = nullptr;

void RemoveMnrbReservation(MnrbRuntimeEntry *entry, MnrbReservation *reservation) {
    if (!reservation || !entry || entry->reservationCount <= 0)
        return;
    if (reservation->previous)
        reservation->previous->next = reservation->next;
    else
        entry->reservations = reservation->next;
    if (reservation->next)
        reservation->next->previous = reservation->previous;
    --entry->reservationCount;
    reservation->previous = nullptr;
    reservation->next = nullptr;
    reservation->owner = nullptr;
    reservation->seatOrderKey = 0;
}

int32_t RelocateMcir(McirFile *file) {
    const int32_t chairGroupCount = file->chairGroupCount;
    const int32_t characterGroupCount = file->characterGroupCount;
    const int32_t chairCount = file->chairCount;
    const int32_t positionCount = file->positionCount;
    int32_t groupOffset;
    int32_t chairOffset;
    int32_t positionOffset;
    if (file->name != CHAIR_FILE || file->version != CHAIR_VERSION)
        return 0;
    groupOffset = characterGroupCount * ((int32_t)(sizeof(McirCharacterGroup))) + 28;
    chairOffset = chairGroupCount * ((int32_t)(sizeof(McirChairGroup))) + groupOffset;
    positionOffset = chairCount * ((int32_t)(sizeof(McirChair))) + chairOffset;
    {
        McirCharacterGroup *character = file->characterGroups;
        int32_t index;
        for (index = 0; index < characterGroupCount; ++index) {
            character->groups = ((McirChairGroup *)(((uintptr_t)(character->groups)) + ((uintptr_t)(file))));
            ++character;
        }
    }
    {
        McirChairGroup *group = ((McirChairGroup *)(((SHEN_BYTE *)(file)) + groupOffset));
        int32_t index;
        for (index = 0; index < chairGroupCount; ++index) {
            group->returnPath = ((Vector3 *)(((uintptr_t)(group->returnPath)) + ((uintptr_t)(file))));
            group->chairs = ((McirChair *)(((uintptr_t)(group->chairs)) + ((uintptr_t)(file))));
            ++group;
        }
    }
    {
        McirChair *chair = ((McirChair *)(((SHEN_BYTE *)(file)) + chairOffset));
        int32_t index;
        for (index = 0; index < chairCount; ++index) {
            chair->positions = ((McirPosition *)(((uintptr_t)(chair->positions)) + ((uintptr_t)(file))));
            ++chair;
        }
    }
    {
        McirPosition *position = ((McirPosition *)(((SHEN_BYTE *)(file)) + positionOffset));
        int32_t index;
        for (index = 0; index < positionCount; ++index) {
            position->approach = ((Vector3 *)(((uintptr_t)(position->approach)) + ((uintptr_t)(file))));
            position->returnPath = ((Vector3 *)(((uintptr_t)(position->returnPath)) + ((uintptr_t)(file))));
            ++position;
        }
    }
    return 1;
}

int32_t LoadMCIR() {
    g_mcirCharacterGroups = nullptr;
    g_mcirFile = nullptr;
    g_mcirFile = ((McirFile *)(FindFileSection(nullptr, CYCLE_MCIR)));
    if (g_mcirFile && RelocateMcir(g_mcirFile))
        g_mcirCharacterGroups = g_mcirFile->characterGroups;
    return 1;
}

void InitializeMNRB() {
    uintptr_t base;
    g_mnrbFile = ((MnrbFile *)(FindFileSection(nullptr, CYCLE_MNRB)));
    if (!g_mnrbFile)
        return;
    base = ((uintptr_t)(g_mnrbFile));
    if (((uintptr_t)(g_mnrbFile->entries)) < base) {
        uint32_t index;
        g_mnrbFile->entries = ((MnrbIndex *)(((uintptr_t)(g_mnrbFile->entries)) + base));
        for (index = 0; index < g_mnrbFile->entryCount; ++index) {
            MnrbIndex *entry = &(g_mnrbFile->entries[index]);
            if (entry->line)
                entry->line = ((MnrbLine *)(((uintptr_t)(entry->line)) + base));
            {
            MnrbLine *const line = entry->line;
            if (line->ownerTokens)
                line->ownerTokens = ((shen_name *)(((uintptr_t)(line->ownerTokens)) + base));
            if (line->areaPoints)
                line->areaPoints = ((Vector3 *)(((uintptr_t)(line->areaPoints)) + base));
            if (line->ownerPoints)
                line->ownerPoints = ((Vector3 *)(((uintptr_t)(line->ownerPoints)) + base));
        }
        }
    }
    {
    uint32_t index = 0;
    for (; index < g_mnrbFile->entryCount; ++index) {
        MnrbRuntimeEntry *runtime;
        const MnrbIndex *entry = &(g_mnrbFile->entries[index]);
        if (!entry->line)
            continue;
        runtime = &(g_mnrbEntries[index]);
        runtime->name = entry->name;
        runtime->line = entry->line;
        runtime->reservationCount = 0;
        runtime->reservations = nullptr;
        runtime->unknown10 = 0.0f;
        runtime->unknown14 = 0.0f;
    }
    }
    {
    size_t index = 0;
    for (; index < kMnrbReservationCount; ++index) {
        MnrbReservation *reservation = &(g_mnrbReservations[index]);
        reservation->previous = nullptr;
        reservation->next = nullptr;
        reservation->owner = nullptr;
        reservation->seatOrderKey = 0;
    }
    }
}

MnrbRuntimeEntry *FindMnrbRuntimeEntry(shen_name name) {
    MnrbRuntimeEntry *result;
    uint32_t index;
    if (g_mnrbEntries && g_mnrbFile) {
        result = g_mnrbEntries;
        for (index = 0; index < g_mnrbFile->entryCount; ++index) {
            result = &g_mnrbEntries[index];
            if (result->name == name)
                break;
            if (index == g_mnrbFile->entryCount - 1U)
                result = nullptr;
        }
    } else {
        result = nullptr;
    }
    return result;
}

#endif
