#include "shenmue_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/cycle_file_retail_dc.h"

McirFile *g_mcirFile = nullptr;
McirCharacterGroup *g_mcirCharacterGroups = nullptr;
MnrbFile *g_mnrbFile;
MnrbRuntimeEntry *g_mnrbEntries;
MnrbReservation *g_mnrbReservations;

int32_t RelocateMcir(register McirFile *file) {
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
        register int32_t index;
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

uint32_t BeginMnrbBusStopUse(MobjCycle *cycle, const MnrbUseCommand *command, int32_t active, int32_t time);
uint32_t BeginMnrbCounterUse(MobjCycle *cycle, const MnrbUseCommand *command, int32_t active, int32_t time);
uint32_t BeginMnrbQueueUse(MobjCycle *cycle, const MnrbUseCommand *command, int32_t active, int32_t time);
uint32_t TickMnrbBusStopUse(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t TickMnrbCounterUse(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t TickMnrbQueueUse(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t InitializeMnrBOwner(MobjCycle *cycle, const uint32_t *command, int32_t unused0, int32_t unused1);
uint32_t InitializeMnrBWait(MobjCycle *cycle, const uint32_t *command, int32_t unused0, int32_t unused1);
uint32_t TickMnrbBusStopOwner(MobjCycle *cycle, int32_t unused0, int32_t time);
uint32_t TickMnrbCounterOwner(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t TickMnrbQueueOwner(MobjCycle *cycle, int32_t active, int32_t time);
void ReplayMnrBWait(MobjCycle *cycle, const uint32_t *command, int32_t time, uint32_t *keepParsing);
void ReplayMnrBReturnPath(MobjCycle *cycle, const uint32_t *command, int32_t time, uint32_t *keepParsing);

void PruneMnrbReservations(MnrbRuntimeEntry *entry) {
    MnrbReservation *reservation;
    if (!entry)
        return;
    reservation = entry->reservations;
    while (reservation) {
        MnrbReservation *const next = reservation->next;
        const MobjCycle *const owner = ((const MobjCycle *)(reservation->owner));
        if (!owner || owner->currentOpcode != CycleOpcode_UseMnrBEntry)
            RemoveMnrbReservation(entry, reservation);
        reservation = next;
    }
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t CYCLE_ReturnConst_0() {
    return 56;
}
#endif

uint32_t BeginUseMnrbEntry(MobjCycle *cycle, const MnrbUseCommand *command, int32_t active, int32_t time) {
    uint32_t skipped = 1;
    if (!cycle || !command) {
        cycle->morsCommandStatus = 0;
    } else {
        MnrbRuntimeEntry *const entry = FindMnrbRuntimeEntry(command->owner);
        cycle->morsEntry = entry;
        cycle->morsCommandArg = nullptr;
        cycle->u5.morsReservation = nullptr;
        PruneMnrbReservations(entry);
        if (!entry)
            cycle->morsCommandStatus = 0;
        else {
            cycle->morsCommandStatus = entry->line->kind << 16U;
            switch (entry->line->kind) {
            case 0:
                skipped = BeginMnrbBusStopUse(cycle, command, active, time);
                break;
            case 1:
                skipped = BeginMnrbCounterUse(cycle, command, active, time);
                break;
            case 3:
                skipped = BeginMnrbQueueUse(cycle, command, active, time);
                break;
            }
        }
    }
    if (skipped && cycle)
        cycle->currentOpcode = CycleOpcode_AdvanceScript;
    return 0x38;
}

uint32_t TickUseMnrbEntry(MobjCycle *cycle, int32_t active, int32_t time) {
    uint32_t done;
    if (cycle) {
        PruneMnrbReservations(cycle->morsEntry);
        switch (((int16_t)(cycle->morsCommandStatus >> 16U))) {
        case 0:
            done = TickMnrbBusStopUse(cycle, active, time);
            break;
        case 1:
            done = TickMnrbCounterUse(cycle, active, time);
            break;
        case 3:
            done = TickMnrbQueueUse(cycle, active, time);
            break;
        default:
            done = 1;
            break;
        }
        if (done && cycle->morsEntry && cycle->u5.morsReservation) {
            RemoveMnrbReservation(cycle->morsEntry, cycle->u5.morsReservation);
            cycle->morsEntry = nullptr;
            cycle->u5.morsReservation = nullptr;
        }
    } else
        done = 1;
    return done;
}

uint32_t ReplayUseMnrBEntry(MobjCycle *unused0, const uint32_t *unused1, int32_t unused2, uint32_t *keepParsing) {
    *keepParsing = 1;
    return 0x38;
}

uint32_t SetupMnrBSchedule(MobjCycle *cycle, const uint32_t *command, int32_t active, int32_t time) {
    uint32_t advance = 0;
    if (cycle && command) {
        MnrbRuntimeEntry *const entry = FindMnrbRuntimeEntry((shen_name)(command[1]));
        if (entry) {
            cycle->morsEntry = entry;
            PruneMnrbReservations(entry);
            if (entry && entry->line) {
                cycle->morsCommandStatus = entry->line->kind << 16U;
                cycle->morsDeadlineTime = command[2];
                cycle->u5.morsReservation = nullptr;
                switch (entry->line->kind) {
                case 0:
                    advance = InitializeMnrBOwner(cycle, command, active, time);
                    break;
                case 1:
                    advance = InitializeMnrBWait(cycle, command, active, time);
                    break;
                case 3:
                    InitializeMnrBReturnPath(cycle, command, active, time);
                    break;
                }
            } else
                advance = 1;
        } else {
            cycle->morsCommandStatus = 0;
            cycle->morsDeadlineTime = 0;
            advance = 1;
        }
    } else {
        advance = 1;
        cycle->morsCommandStatus = 0;
    }
    if (advance)
        cycle->currentOpcode = CycleOpcode_AdvanceScript;
    return 0x28;
}

uint32_t TickScheduleMnrbEntry(MobjCycle *cycle, int32_t active, int32_t time) {
    uint32_t done;
    if (cycle) {
        switch (((int16_t)(cycle->morsCommandStatus >> 16U))) {
        case 0:
            done = TickMnrbBusStopOwner(cycle, active, time);
            break;
        case 1:
            done = TickMnrbCounterOwner(cycle, active, time);
            break;
        case 3:
            done = TickMnrbQueueOwner(cycle, active, time);
            break;
        default:
            done = 1;
            break;
        }
    } else
        done = 1;
    return done;
}

uint32_t ReplayScheduleMnrBEntry(MobjCycle *cycle, const uint32_t *command, int32_t time, uint32_t *keepParsing) {
    if (cycle && command) {
        MnrbRuntimeEntry *const entry = FindMnrbRuntimeEntry((shen_name)(command[1]));
        if (entry) {
            switch (entry->line->kind) {
            case 0:
                break;
            case 1:
                ReplayMnrBWait(cycle, command, time, keepParsing);
                break;
            case 3:
                ReplayMnrBReturnPath(cycle, command, time, keepParsing);
                break;
            }
        }
    } else
        *keepParsing = 1;
    return 0x28;
}

#endif
