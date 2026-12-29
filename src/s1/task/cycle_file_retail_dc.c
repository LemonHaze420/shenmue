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

uint32_t *RecordDebugIdentifier(uint32_t identifier) {
    DebugIdentifierEntry *entry;
    if (g_cycleDebugIdentifierIndex >= 10)
        g_cycleDebugIdentifierIndex = 0;
    entry = &(g_cycleDebugIdentifiers[g_cycleDebugIdentifierIndex]);
    entry->identifier = identifier;
    g_cycleDebugIdentifierIndex = ((int32_t)(((uint32_t)(g_cycleDebugIdentifierIndex)) + 1U));
    return &entry->identifier;
}

#if defined(SHENMUE_S1_SHC)

#include "common/math_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/hlib_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/initialization_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/cycle_file_retail_dc.h"
#include "s1/task/cycle_human_packages_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/sond_dc.h"
#include <stdio.h>

extern void *g_MOBJ_TaskData_5;

static int32_t s_cycleDebugMenuSelection = 0;
static Character *s_cycleDebugCharacter = NULL;
static int32_t s_cycleDebugHumanIndex;

#define DebugPositions ((Vector3 *)g_MOBJ_TaskData_5)
#define DebugRootEnds ((int32_t *)g_MOBJ_TaskData_6)
#define DebugControl ((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))

void UpdateCycleDebugPoints(void) {
    register Character *ryo = DebugControl->ryo;
    int32_t i;

    if (!ryo)
        return;
    if (g_inputState.slots[0].pressedPriority & 0x400) {
        if (g_debugCycleSelection < 100) {
            CHAR_GetPosition(ryo, &DebugPositions[g_debugCycleSelection]);
            SOND_ExecuteAICACommand(0x500ab, 0, 0);
            ++g_debugCycleSelection;
        }
    } else if (g_inputState.slots[0].pressedPriority & 0x200) {
        if (g_inputState.slots[0].held & 0x80) {
            g_debugCycleSelection = g_debugCycleCount;
        } else if (g_debugCycleSelection > g_debugCycleCount) {
            SOND_ExecuteAICACommand(0x500ab, 0, 0);
            --g_debugCycleSelection;
        }
    } else if (g_inputState.slots[1].pressedPriority & 0x400) {
        if (g_debugCycleSelection > g_debugCycleCount) {
            SOND_ExecuteAICACommand(0x500ab, 0, 0);
            g_debugCycleCount = g_debugCycleSelection;
            DebugRootEnds[g_debugCycleEnabled++] = g_debugCycleCount;
        }
    }

    set_debug_text_position(1, 5);
    DrawText_Debug("NEW POINT:%d", g_debugCycleSelection - g_debugCycleCount);
    for (i = 1; i < g_debugCycleEnabled; ++i) {
        set_debug_text_position(1, i + 6);
        DrawText_Debug("ROOT%02d:%d", i - 1, DebugRootEnds[i] - DebugRootEnds[i - 1]);
    }
}

void OutputCycleDebugPoints3D(void) {
    int32_t i, j;
    Vector3 *position;

    SOND_ExecuteAICACommand(0x500ab, 0, 0);
    position = DebugPositions;
    for (i = 1, j = 0; i < g_debugCycleEnabled; ++i)
        for (; j < DebugRootEnds[i]; ++j)
            ++position;
}

void OutputCycleDebugPoints2D(void) {
    int32_t i, j;
    Vector3 *position;

    SOND_ExecuteAICACommand(0x500ab, 0, 0);
    position = DebugPositions;
    for (i = 1, j = 0; i < g_debugCycleEnabled; ++i)
        for (; j < DebugRootEnds[i]; ++j)
            ++position;
}

void DrawCycleDebugPoints(void) {
    int32_t i;

    if (!g_framePresentationPermission)
        return;
    for (i = g_debugCycleCount; i < g_debugCycleSelection; ++i) {
        if (MT5_TestPrimaryClipSphere(&DebugPositions[i], 0.2f)) {
            Matrix4x4_Push(NULL);
            TranslateVector(&DebugPositions[i]);
            DrawBuiltInModel(g_debugCycleModel);
            Matrix4x4_Pop(1);
        }
    }
}

void DrawCycleDebugPointList(const Vector3 *points, int32_t count) {
    int32_t i;

    if (!g_framePresentationPermission)
        return;
    for (i = 0; i < count; ++i, ++points) {
        if (MT5_TestPrimaryClipSphere(points, 0.2f)) {
            Matrix4x4_Push(NULL);
            TranslateVector(points);
            DrawBuiltInModel(g_debugCycleModel);
            Matrix4x4_Pop(1);
        }
    }
}

void LoadCycleDebugHuman(void);

void UpdateCycleDebugMenu(void) {
    s_cycleDebugMenuSelection %= 10;
    set_debug_text_position(1, s_cycleDebugMenuSelection + 5);
    DrawText_Debug("->");
    set_debug_text_position(4, 5);
    DrawText_Debug("PLAY");
    set_debug_text_position(4, 6);
    DrawText_Debug("ROOT POINT SET");
    set_debug_text_position(4, 7);
    DrawText_Debug("CHARA TEST");
    set_debug_text_position(4, 8);
    DrawText_Debug("JUMP CHARA(Now Dead)");
    set_debug_text_position(4, 9);
    DrawText_Debug("WALKTEST");
    set_debug_text_position(4, 10);
    DrawText_Debug("OUTPUT POINT LIST(3D)");
    set_debug_text_position(4, 11);
    DrawText_Debug("OUTPUT POINT LIST(2D)");
    set_debug_text_position(4, 12);
    DrawText_Debug("CLEAR");
    set_debug_text_position(4, 13);
    DrawText_Debug("DISPLAY CHAIR ROOT(off on compiled)");
    set_debug_text_position(4, 14);
    DrawText_Debug("FREETALK STATUS SETTING(Now Dead)");

    if (g_inputState.slots[1].pressedPriority & 0x400) {
        g_bProcessCharaCycles = s_cycleDebugMenuSelection;
        SOND_ExecuteAICACommand(0x400ab, 0, 0);
        SOND_ExecuteAICACommand(0x500ab, 0, 0);
    } else if (g_inputState.slots[1].pressedPriority & 0x1000) {
        s_cycleDebugMenuSelection = (s_cycleDebugMenuSelection + 9) % 10;
        SOND_ExecuteAICACommand(0x500ab, 0, 0);
    } else if (g_inputState.slots[1].pressedPriority & 0x2000) {
        s_cycleDebugMenuSelection = (s_cycleDebugMenuSelection + 1) % 10;
        SOND_ExecuteAICACommand(0x500ab, 0, 0);
    }
    switch (g_bProcessCharaCycles) {
    case 0:
        g_MOBJ_needs_new_update = 1;
        Init();
        break;
    case 2:
        CHAR_SetMotionFlags(DebugControl->ryo, 3, 0);
        LoadCycleDebugHuman();
        break;
    case 4:
        break;
    }
}

void LoadCycleDebugHuman(void) {
    char directory[32];
    const shen_name *ids = (const shen_name *)HumansIndexTable;
    int32_t count = (int32_t)*ids++;

    s_cycleDebugHumanIndex %= count;
    sprintf(directory, "scene/%02d/stream", g_sceneId);
    HUMANS_AFS_Ptr = PACK_ReadAFS(directory, "HUMANS.afs");
    while (CHID_Find(DebugControl->scenarioTask, ids[s_cycleDebugHumanIndex])) {
        ++s_cycleDebugHumanIndex;
        if (s_cycleDebugHumanIndex >= count)
            s_cycleDebugHumanIndex %= count;
    }
    g_pszTempLoadedHumanSched = PACK_LoadHumanByIndex(HUMANS_AFS_Ptr, s_cycleDebugHumanIndex * 2, s_cycleDebugHumanIndex * 2 + 1);
    g_bHasLoadedHuman = 2;
}

void UpdateCycleDebugHuman(void) {
    const shen_name *ids = (const shen_name *)HumansIndexTable;
    int32_t count = (int32_t)*ids++;
    uint32_t id = ids[s_cycleDebugHumanIndex];
    Vector3 position;

    set_debug_text_position(30, 4);
    DrawText_Debug("%s", (const char *)RecordDebugIdentifier(id));
    if (g_bHasLoadedHuman == 0) {
        if (g_inputState.slots[1].pressedPriority & 0x4000) {
            if (s_cycleDebugHumanIndex > 0)
                --s_cycleDebugHumanIndex;
            else
                s_cycleDebugHumanIndex = count - 1;
        } else if (g_inputState.slots[1].pressedPriority & 0x8000) {
            if (s_cycleDebugHumanIndex < count - 1)
                ++s_cycleDebugHumanIndex;
            else
                s_cycleDebugHumanIndex = 0;
        } else if (g_inputState.slots[1].pressedPriority & 0x2000) {
            uint32_t first = id & 0xff;
            uint32_t next = first;
            while (next == first) {
                if (s_cycleDebugHumanIndex < count - 1)
                    ++s_cycleDebugHumanIndex;
                else
                    s_cycleDebugHumanIndex = 0;
                next = ids[s_cycleDebugHumanIndex] & 0xff;
            }
        } else if (g_inputState.slots[1].pressedPriority & 0x1000) {
            uint32_t first = id & 0xff;
            uint32_t previous = first;
            while (previous == first) {
                if (s_cycleDebugHumanIndex > 0)
                    --s_cycleDebugHumanIndex;
                else
                    s_cycleDebugHumanIndex = count - 1;
                previous = ids[s_cycleDebugHumanIndex] & 0xff;
            }
        } else if (g_inputState.slots[1].pressedPriority & 0x400) {
            if (s_cycleDebugCharacter)
                CHAR_SetMotionFlags(s_cycleDebugCharacter, 0, 0);
            g_bHasLoadedHuman = 1;
        }
    } else {
        switch (g_bHasLoadedHuman) {
        case 1:
            PACK_LoadFile(g_pszTempLoadedHumanSched);
            s_cycleDebugHumanIndex %= count;
            while (CHID_Find(DebugControl->scenarioTask, ids[s_cycleDebugHumanIndex])) {
                ++s_cycleDebugHumanIndex;
                if (s_cycleDebugHumanIndex >= count)
                    s_cycleDebugHumanIndex %= count;
            }
            SOND_ExecuteAICACommand(0x500ab, 0, 0);
            g_pszTempLoadedHumanSched = PACK_LoadHumanByIndex(HUMANS_AFS_Ptr, s_cycleDebugHumanIndex * 2, s_cycleDebugHumanIndex * 2 + 1);
            g_bHasLoadedHuman = 2;
            break;
        case 2:
            if (PACK_IsValidSlot(g_pszTempLoadedHumanSched)) {
                SOND_ExecuteAICACommand(0x500ab, 0, 0);
                s_cycleDebugCharacter = CHID_Find(DebugControl->scenarioTask, ids[s_cycleDebugHumanIndex]);
                if (s_cycleDebugCharacter) {
                    HLib_ResumeTask(CHAR_GetOwnerTask(s_cycleDebugCharacter));
                    CHAR_SetMotionFlags(s_cycleDebugCharacter, 0, 1);
                    CHAR_GetLocalPosition(DebugControl->ryo, &position);
                    CHAR_SetLocalPosition(s_cycleDebugCharacter, &position);
                }
                g_bHasLoadedHuman = 0;
            }
            break;
        }
    }
}

int32_t ReleaseCycleDebugHuman(void) {
    int32_t released = 0;

    if (!g_bHasLoadedHuman) {
        PACK_LoadFile(g_pszTempLoadedHumanSched);
        PACK_FreeOwnerADFSData(HUMANS_AFS_Ptr);
        released = 1;
    }
    return released;
}

void ReleaseCycleDebugPoints(void) {
    HLib_FreeTaskDataDefault((TaskData *)g_MOBJ_TaskData_6);
    HLib_FreeTaskDataDefault((TaskData *)g_MOBJ_TaskData_5);
}

#undef DebugControl
#undef DebugRootEnds
#undef DebugPositions

#endif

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
