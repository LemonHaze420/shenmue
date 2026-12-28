#include "wbbk_event_dc.h"

void EnterBookArea(shen_name arg) {
    if (arg == SHEN_NAME4('b', 'u', 'r', 'n')) {
        FTBL.EV_stepSetFlags(43, 0);
        BookBurn();
    } else {
        PlaceBookActor(BOOK_RYO, 349.10001f, 127.42f, 232.59f, 8192);
        FTBL.shenUpdateFlagEvaluation(1);
        if (FTBL.EV_GetShenmueFlag(58))
            FTBL.spmFadeOut(0);
        FTBL.SetPlayerControlEnabled(0);
        FTBL.FinishLoading();
        FTBL.EV_SetCanDoAreaJumpTo(0);
        FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(BookStartCallback, 6, 13, BOOK_TASK), 32);
    }
}
