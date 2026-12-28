#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/QES3/src/qes3.h"
void Qes3Main(void *data) __attribute__((section(".text.entry")));
void Qes3Main(void *data) {
    FTBL.SetLoadingBusy();
    if (g_currentMap == QES3_AREA) {
        FTBL.SetMapControlStatusFlag(0, 0);
        FTBL.EV_SetWeatherInstruction(15, 0);
        FTBL.EV_SetWeatherInstruction(0x780, 0);
        FTBL.EV_SetWeatherInstruction(0x1800, 0);
        FTBL.EV_lightLoad(0);
        FTBL.PushGlobalLightingProgram();
        FTBL.SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    }
    FTBL.SetPlayerControlEnabled(0);
    QueueClearNpcs(Qes3Enqueue, 0);
}
#endif
