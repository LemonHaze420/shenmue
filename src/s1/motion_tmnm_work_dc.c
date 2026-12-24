#include "shenmue_dc.h"
#include "s1/motion_tmnm_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"

void TMNM_Allocate(Character *character) {
    TmnmWork *const work = ((TmnmWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_TMNM), sizeof(TmnmWork), TMNM_Callback)));
    work->state = 0;
    work->flags = 0;
    CHAR_SetDrawCallback(character, MT5_DrawAnimatedOpaque);
    CHAR_SetAlphaDrawCallback(character, MT5_DrawAnimatedTransparent);
}

TmnmWork *TMNM_GetWork(Character *character) {
    return ((TmnmWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_TMNM))));
}

#endif
