#include "shenmue_dc.h"
#include "s1/task/cycle_file_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"

#include <string.h>

MoveObjectFile *g_currentCycleFile = nullptr;
MoveObjectFile *g_cycleFileBuffer = nullptr;
uint32_t g_cycleFileBufferBytes = 0;
char g_tmp_cm_path[32] = SHEN_ZERO;
ProgramTable *g_cyclePrograms = nullptr;
int32_t g_MOBJ_needs_new_update = 0;
DebugIdentifierEntry g_cycleDebugIdentifiers[10] = SHEN_ZERO;
int32_t g_cycleDebugIdentifierIndex = 0;

void RelinkCycleProgram(MobjData *program, int32_t timeOffset) {
    uint32_t *cursor;
    CycleTimetableRow *row = ((CycleTimetableRow *)(((uintptr_t)(program)) + ((uint32_t)(program->currentBranchOfs))));
    for (; row->timeOrEndMarker != -1; ++row) {
        cursor = ((uint32_t *)(row->commandStreamOffset));
        if (((uintptr_t)(program)) > ((uintptr_t)(cursor))) {
            cursor = ((uint32_t *)(((uintptr_t)(cursor)) + ((uintptr_t)(program))));
            row->commandStreamOffset = ((int32_t)(cursor));
        }
        row->timeOrEndMarker += timeOffset;
        while (*cursor != CycleOpcode_RemoveCharacter && *cursor != CycleOpcode_ScheduleBoundary && *cursor != CycleOpcode_WaitHold &&
            ((int32_t)(*cursor)) < 0x3e) {
            if (GetType(program, &cursor))
                continue;
            switch (*cursor) {
            case CycleOpcode_InitTimedPath:
            case CycleOpcode_InitTimedPathIfAreaMatches:
                if (cursor[3] < ((uintptr_t)(program)))
                    cursor[3] += ((uintptr_t)(program));
                cursor += 4;
                break;
            case CycleOpcode_WalkPath3D:
            case CycleOpcode_WalkPath3DIfAreaMatches:
                if (cursor[2] < ((uintptr_t)(program)))
                    cursor[2] += ((uintptr_t)(program));
                cursor += 3;
                break;
            case CycleOpcode_SetActiveAnimAndMotionVariant:
                cursor += 2;
                break;
            case CycleOpcode_SetPositionAndHeading:
                cursor += 5;
                break;
            case CycleOpcode_ScheduleBoundary:
            case CycleOpcode_WaitSeconds:
            case CycleOpcode_WaitSecondsIfAreaMatches:
                cursor += 2;
                break;
            case CycleOpcode_RideVehiclePath2D:
                if (cursor[4] < ((uintptr_t)(program)))
                    cursor[4] += ((uintptr_t)(program));
                cursor += 6;
                break;
            case CycleOpcode_DriveForkliftPath2D:
                if (cursor[4] < ((uintptr_t)(program)))
                    cursor[4] += ((uintptr_t)(program));
                cursor += 7;
                break;
            case CycleOpcode_SetAreaTag:
                cursor += 2;
                break;
            case CycleOpcode_SetActionMode:
                cursor += 2;
                break;
            case CycleOpcode_SetCollisionSection:
                cursor += 2;
                break;
            case CycleOpcode_BeginTalkMoveToTaggedPosition:
                cursor += 6;
                break;
            case CycleOpcode_WaitForTaggedCycleInRadius:
            case CycleOpcode_WaitForTaggedTalkMoveInRadius:
                cursor += 3;
                break;
            case CycleOpcode_SetTalkStatus:
                cursor += 2;
                break;
            case CycleOpcode_BeginObjectInteraction:
            case CycleOpcode_BeginLinkedObjectInteraction:
                cursor += 12;
                break;
            case CycleOpcode_EndObjectInteraction:
            case CycleOpcode_EndLinkedObjectInteraction:
                cursor += 2;
                break;
            case CycleOpcode_Transform:
                cursor += 3;
                break;
            case CycleOpcode_PayloadYield:
                cursor += 5;
                break;
            case CycleOpcode_StartLinkedCycle:
                cursor += 5;
                break;
            case CycleOpcode_PlayRootedAnim:
                cursor += 6;
                break;
            case CycleOpcode_SetAuxiliaryAnim:
                cursor += 4;
                break;
            case CycleOpcode_SetAnimationState:
                cursor += 4;
                break;
            case CycleOpcode_FollowStairPath2D:
                if (cursor[3] < ((uintptr_t)(program)))
                    cursor[3] += ((uintptr_t)(program));
                cursor += 5;
                break;
            case CycleOpcode_DriveVehiclePath2D:
                if (cursor[3] < ((uintptr_t)(program)))
                    cursor[3] += ((uintptr_t)(program));
                cursor += 5;
                break;
            case CycleOpcode_ArmOutsideRadiusFallback:
                cursor += 9;
                break;
            case CycleOpcode_SetVehicleActiveState:
                cursor += 7;
                break;
            case CycleOpcode_SetShopShutterState:
                cursor += 9;
                break;
            case CycleOpcode_GetOtherChara:
                cursor += 2;
                break;
            case CycleOpcode_CreateCharacter:
                cursor += 5;
                break;
            case CycleOpcode_SetPositionAndHeadingImmediate:
                cursor += 5;
                break;
            case CycleOpcode_SetForcedMotionToken:
                cursor += 2;
                break;
            case CycleOpcode_SetSteeringProfile:
                cursor += 2;
                break;
            default:
                RecordDebugIdentifier(SHEN_NAME_VALUE(program->obj_id));
                SHEN_ATTR(fallthrough);
            case CycleOpcode_RequestNearestDoorTransition:
            case CycleOpcode_SavePointerMarker:
            case CycleOpcode_EndLinkedCycle:
            case CycleOpcode_FalseReturnMarker:
                ++cursor;
                break;
            case CycleOpcode_Reserved3A:
            case CycleOpcode_Reserved3B:
                ++cursor;
                break;
            }
        }
    }
}

int32_t MoveObj_FindEntry_MSCR(const char *directory, const char *filename) {
    MoveObjectFile *const file = ReadCycleFile(directory, filename);
    g_cycleFileBuffer = file;
    HLib_KeepMemBlockOnReset(file);
    g_cycleFileBufferBytes = HLib_GetAllocationSize(file);
    strcpy(g_tmp_cm_path, directory);
    g_cyclePrograms = ((ProgramTable *)(FindFileSection(nullptr, CYCLE_PROGRAMS)));
    g_MOBJ_needs_new_update = 1;
    return ((int32_t)(g_cyclePrograms->count));
}

int32_t ReadCyclemanForScene(const char *directory, const char *unused0) {
    int32_t count;
    ProgramTable *table;
    MoveObjectFile *const buffer = g_cycleFileBuffer;
    if (strcmp(g_tmp_cm_path, directory)) {
        strcpy(g_tmp_cm_path, directory);
        if (strstr(directory, "D000"))
            ReloadCycleFileIntoBuffer(buffer, "misc", "CM_D000.BIN", g_cycleFileBufferBytes);
        else if (strstr(directory, "MFSY"))
            ReloadCycleFileIntoBuffer(buffer, "misc", "CM_MFSY.BIN", g_cycleFileBufferBytes);

        else
            ReloadCycleFileIntoBuffer(buffer, "misc", "CM_JOMO.BIN", g_cycleFileBufferBytes);
        LoadMCIR();
        g_MOBJ_needs_new_update = 1;
    }
    table = ((ProgramTable *)(FindFileSection(nullptr, CYCLE_PROGRAMS)));
    g_cyclePrograms = table;
    count = ((int32_t)(table->count));
    if (g_MOBJ_needs_new_update) {
        int32_t index;
        for (index = 0; index < count; ++index)
            RelinkCycleProgram(((MobjData *)(table->programOffsets[index] + ((uintptr_t)(table)))), 0);
    }
    return count;
}

uint32_t *RecordDebugIdentifier(uint32_t identifier) {
    DebugIdentifierEntry *entry;
    if (g_cycleDebugIdentifierIndex > 9)
        g_cycleDebugIdentifierIndex = 0;
    entry = &(g_cycleDebugIdentifiers[g_cycleDebugIdentifierIndex]);
    entry->identifier = identifier;
    g_cycleDebugIdentifierIndex = ((int32_t)(((uint32_t)(g_cycleDebugIdentifierIndex)) + 1U));
    return &entry->identifier;
}

void *FindSortedFileSection(FileSection *entries, shen_name name, int32_t first, int32_t last) {
    int32_t middle;
    void *result = nullptr;
    if (first >= 0 && first <= last) {
        middle = (first + last) / 2;
        if (entries[middle].name < name) {
            ++middle;
            last -= middle;
            entries += middle;
            result = FindSortedFileSection(entries, name, 0, last);
        } else if (entries[middle].name > name) {
            middle = middle - 1 - first;
            entries += first;
            result = FindSortedFileSection(entries, name, 0, middle);
        } else
            result = entries[middle].data;
    }
    return result;
}

void *FindFileSection(MoveObjectFile *file, shen_name name) {
    void *pvVar1;
    if ((file == (MoveObjectFile *)0x0) && (g_currentCycleFile != (uint8_t *)0x0)) {
        file = (MoveObjectFile *)g_currentCycleFile;
    }
    if (file && file->name == 0x4a424f4d) {
        pvVar1 = FindSortedFileSection(file->sections,name,0,file->sectionCount - 1);
    } else {
        pvVar1 = (void *)0x0;
    }
    return pvVar1;
}

MoveObjectFile *ReadCycleFile(const char *directory, const char *filename) {
    MoveObjectFile *const file = ((MoveObjectFile *)(ReadFile(directory, filename, SHEN_NAME_VALUE(CYCLE_FILE))));
    if (file) {
        uint32_t index;
        for (index = 0; index < file->sectionCount; ++index) {
            FileSection *section = &(file->sections[index]);
            section->data = ((void *)(((uintptr_t)(section->data)) + ((uintptr_t)(file))));
        }
    }
    g_currentCycleFile = file;
    return file;
}

void ReloadCycleFileIntoBuffer(MoveObjectFile *buffer, const char *directory, const char *filename, uint32_t capacity) {
    shenLoadFile(directory, filename, buffer, ((int32_t)(capacity)));
    if (buffer) {
        uint32_t index;
        for (index = 0; index < buffer->sectionCount; ++index) {
            FileSection *section = &(buffer->sections[index]);
            section->data = ((void *)(((uintptr_t)(section->data)) + ((uintptr_t)(buffer))));
        }
    }
    g_currentCycleFile = buffer;
}

#endif
