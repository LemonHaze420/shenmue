#include "shenmue_dc.h"
#define SYSTEM_MODULE_VALUE(name) name
#include "s1/task/save_retail_dc.h"
#include "s1/task/save_display_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/boot_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/texture_retail_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/task/hplg_retail_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/input_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/warn_dc.h"
#include "s1/task/wind_dc.h"
#include <mathf.h>
#include <string.h>
#include "s1/task/sond_dc.h"

void SAVE_SetTemporarySceneInfo(int32_t scene, uint32_t area, uint32_t entry) {
    g_temporarySaveSceneId = scene;
    g_temporarySaveAreaId = area;
    g_temporarySaveEntryPoint = entry;
}

#endif
