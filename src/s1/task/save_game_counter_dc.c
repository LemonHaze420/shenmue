#include "shenmue_dc.h"
#include "s1/task/save_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/mmtk_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/time_dc.h"
#include <string.h>

extern SHEN_ARRAY(uint32_t, 5, g_saveDataRelated);
void SetNotebookPersistence(uint16_t page, uint16_t word);

void SAVE_SetGameCounter(int32_t index, uint32_t value) {
    if (index < 5)
        g_saveDataRelated[index] = value;
}
#endif
