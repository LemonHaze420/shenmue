#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CYCLE_FILE_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_CYCLE_FILE_RETAIL_DC_HPP
#include "common/types_dc.h"
#include "s1/task/cycle_types_dc.h"
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct FileSection {
    shen_name name;
    void *data;
};

struct MoveObjectFile {
    shen_name name;
    uint32_t sectionCount;
    FileSection sections[1];
};

struct ProgramTable {
    uint32_t count;
    uint32_t programOffsets[1];
};

struct DebugIdentifierEntry {
    uint32_t identifier;
    uint32_t retained04;
};





#define CYCLE_FILE ((shen_name)(SHEN_NAME4('M', 'O', 'B', 'J')))
#define CYCLE_PROGRAMS ((shen_name)(SHEN_NAME4('M', 'S', 'C', 'R')))

extern MoveObjectFile *g_currentCycleFile;
extern MoveObjectFile *g_cycleFileBuffer;
extern uint32_t g_cycleFileBufferBytes;
extern char g_tmp_cm_path[32];
extern ProgramTable *g_cyclePrograms;
extern int32_t g_MOBJ_needs_new_update;
extern DebugIdentifierEntry g_cycleDebugIdentifiers[10];
extern int32_t g_cycleDebugIdentifierIndex;

void *FindSortedFileSection(FileSection *entries, shen_name name, int32_t first, int32_t last);
void *FindFileSection(MoveObjectFile *file, shen_name name);
MoveObjectFile *ReadCycleFile(const char *directory, const char *filename);
int32_t MoveObj_FindEntry_MSCR(const char *directory, const char *filename);
void ReloadCycleFileIntoBuffer(MoveObjectFile *buffer, const char *directory, const char *filename, uint32_t capacity);
uint32_t *RecordDebugIdentifier(uint32_t identifier);
uint32_t RelinkUseMnrBEntry(void *entry);
uint32_t RelinkScheduleMnrBEntry(void *entry);
uint32_t RelinkEntryStateAnimPool(MobjData *program, uint32_t *command);
int32_t GetType(MobjData *program, uint32_t **cursor);
void RelinkCycleProgram(MobjData *program, int32_t timeOffset);
int32_t ReadCyclemanForScene(const char *directory, const char *filename);

#endif

#endif
