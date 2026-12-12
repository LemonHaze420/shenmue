#include "shenmue_dc.h"
#include "s1/task/cycle_file_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"

#include <string.h>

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

#endif
