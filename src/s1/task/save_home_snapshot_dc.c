#include "shenmue_dc.h"
#include "s1/task/save_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/startup_assets_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/scen/sleep_retail_dc.h"
#include "s1/task/time_dc.h"
#include <string.h>

    uint32_t
    syRtcGetDate(void *date);

void SAVE_CaptureHomeSnapshot(SaveHomeSnapshot *snapshot, void *auxiliary) {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const character = control->ryo;
    if (!character) {
        memset(snapshot, 0, sizeof(*snapshot));
        return;
    }
    CHAR_GetPosition(character, &snapshot->position);
    snapshot->yaw = charaGetWorldYaw(character);
    snapshot->eventGroup = ((uint8_t)(CHAR_GetEventGroup(character)));
    snapshot->stairGuideEntry = ((uint8_t)(g_temporaryKaidanId));
    snapshot->stairGuideActive = ((uint8_t)(g_playerKaidanGuideActive));
    snapshot->shouldSleep = g_shouldSleep;
    snapshot->sleepPromptStartMinutes = g_sleepPromptWindowStartMinutes;
    snapshot->sleepPromptEndMinutes = g_sleepPromptWindowEndMinutes;
    snapshot->forcedSleepStartMinutes = g_forcedSleepWindowStartMinutes;
    snapshot->forcedSleepEndMinutes = g_forcedSleepWindowEndMinutes;
    snapshot->homeArea = g_homeAreaId;
    snapshot->homeScene = ((uint8_t)(g_homeSceneId));
    snapshot->requestedEntryPoint = ((int16_t)(g_requestedEntryPoint));
    memcpy(&snapshot->temporaryDateTime, &g_temporaryDateTime, sizeof(snapshot->temporaryDateTime));
    memcpy(auxiliary, g_savedHomeAuxiliary, sizeof(g_savedHomeAuxiliary));
}

void SAVE_GetTemporarySceneInfo(int32_t *scene, uint32_t *area, uint32_t *entry) {
    *scene = g_temporarySaveSceneId;
    *area = g_temporarySaveAreaId;
    *entry = g_temporarySaveEntryPoint;
}

#endif
