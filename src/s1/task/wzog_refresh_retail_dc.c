#include "s1/task/moves_state_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/came_dc.h"
#include "s1/ui_state_retail_dc.h"

void shenRefreshUI() {
    if (!(g_wzogTransitionFlags & 0x10U))
        return;
    if (g_wzogTask) {
        if (((int16_t)(g_wzogRefreshState)) < 2) {
            g_wzogRefreshState = 2;
            UI_SICNClearAll();
            UI_SetDefaultHelp(((int8_t)(g_wzogSavedHelpToken)), 0);
        }
        return;
    }
    WZOG_FreeHelpSurfaces(1);
    DestroyForMovesScreen();
    SetNewAuthorGameState(g_wzogSavedCameraState);
    CAME_SetEyePosition(&g_wzogSavedEye);
    CAME_SetTargetPosition(&g_wzogSavedTarget);
    WZOG_ClosePresentation();
    UI_SetDefaultHelp(((int8_t)(g_wzogSavedHelpToken)), 0);
    g_wzogRefreshState = 0;
}

#endif
