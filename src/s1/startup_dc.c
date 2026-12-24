#include "s1/boot_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

    int
    shenmue_dc_entry() {
    Initialization();
    ExecuteTasks();
}

#endif
