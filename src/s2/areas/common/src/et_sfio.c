#if defined(SHENMUE_EVENT_OVERLAY)

#include "s2/areas/common/et_street_watch.h"

void SelectStreetWatchFight(shen_name area, StreetFightStartParameters *selection) {
    int scene = 99;
    int subScene = 0;
    shen_name event = 0;
    switch (area) {
    case SHEN_NAME4('A', 'B', '0', '0'):
        event = SHEN_NAME4('S', 'F', 'B', 'R');
        scene = 0;
        subScene = 0;
        break;
    case SHEN_NAME4('Q', 'G', 'B', 'T'):
        event = SHEN_NAME4('S', 'F', 'W', 'F');
        scene = 0;
        subScene = 0;
        break;
    case SHEN_NAME4('Q', 'K', 'B', 'T'):
        event = SHEN_NAME4('S', 'F', 'L', 'U');
        scene = 0;
        subScene = 0;
        break;
    case SHEN_NAME4('Q', 'L', 'B', 'T'):
        event = SHEN_NAME4('S', 'F', 'S', 'R');
        scene = 0;
        subScene = 0;
        break;
    case SHEN_NAME4('Q', 'J', 'B', 'T'):
        event = SHEN_NAME4('S', 'F', 'J', 'F');
        scene = 0;
        subScene = 0;
        break;
    case SHEN_NAME4('Q', 'S', 'F', 'A'):
        if (!FTBL.EV_GetPlayerFlag(11, 731)) {
            event = SHEN_NAME4('S', 'F', 'M', '2');
            scene = 0;
            subScene = 0;
        } else {
            event = SHEN_NAME4('S', 'F', 'M', '2');
            scene = 0;
            subScene = 0;
        }
        break;
    case SHEN_NAME4('Q', 'S', 'F', 'B'):
        if (!FTBL.EV_GetPlayerFlag(11, 715)) {
            event = SHEN_NAME4('S', 'F', 'S', '2');
            scene = 0;
            subScene = 0;
        } else {
            event = SHEN_NAME4('S', 'F', 'S', '2');
            scene = 0;
            subScene = 0;
        }
        break;
    case SHEN_NAME4('Q', 'S', 'F', 'C'):
        if (!FTBL.EV_GetPlayerFlag(11, 741)) {
            event = SHEN_NAME4('S', 'F', 'K', 'M');
            scene = 0;
            subScene = 0;
        } else {
            event = SHEN_NAME4('S', 'F', 'K', 'M');
            scene = 0;
            subScene = 0;
        }
        break;
    case SHEN_NAME4('Q', 'S', 'F', 'D'):
        if (!FTBL.EV_GetPlayerFlag(11, 719)) {
            event = SHEN_NAME4('S', 'F', 'T', 'C');
            scene = 0;
            subScene = 0;
        } else {
            event = SHEN_NAME4('S', 'F', 'T', 'C');
            scene = 0;
            subScene = 0;
        }
        break;
    case SHEN_NAME4('Q', '1', '0', '0'):
        event = SHEN_NAME4('S', 'F', 'K', 'K');
        scene = FTBL.vfmDispatchControl(14, 66, 0, -1);
        subScene = 0;
        break;
    case SHEN_NAME4('Q', 'T', 'B', '1'):
        event = SHEN_NAME4('S', 'F', 'T', 'S');
        scene = 0;
        subScene = 0;
        break;
    default:
        break;
    }
    selection->area = event;
    selection->scene = scene;
    selection->subScene = subScene;
}

void StartStreetWatchFight(StreetFightStartParameters *selection, int *signal) {
    shen_name area = selection->area;
    if (area) {
        char eventName[9];
        FTBL.SetPlayerControlEnabled(0);
        selection->signal = signal;
        selection->reserved10 = 0;
        selection->flags = 0;
        if (FTBL.GetFightModeFlags() & 8)
            selection->flags |= 0x10;
        selection->flags |= 1;
        eventName[0] = area;
        {
            char *cursor = eventName + 1;
            *cursor++ = area >> 8;
            *cursor++ = area >> 16;
            *cursor++ = area >> 24;
            *cursor++ = '.';
            *cursor++ = 'E';
            *cursor++ = 'V';
            *cursor++ = '3';
            *cursor++ = 0;
        }
        FTBL.DebugLogToFileRemoved("sfio: %x %d %d\n", selection, selection->scene, selection->subScene);
        FTBL.LoadAreaFunc_Wrapper_0(eventName, 0);
        FTBL.ExecuteCurrAreaMainFunc(eventName, selection);
    }
}

#endif
