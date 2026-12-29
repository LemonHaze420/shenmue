#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/metk_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/padc_dc.h"

PadCaptureEntry *g_notebookPadEntry[2] = {nullptr, nullptr};
int32_t g_notebookLinesHidden = 0;

#if SHENMUE_DC_HOST
bool EnqueueMETK() {
    MMTK_ResetForEnqueue();
    HLib_EnqueueTaskWithoutParameter(MMTK_Callback, 14, 0);
    return HLib_EnqueueTaskWithoutParameter(METK_Callback, 15, 0) != nullptr;
}
#endif

#endif
