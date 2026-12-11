#include "shenmue_dc.h"
#include "s1/task/char_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

int32_t CHAR_SetClipComponent(Character *character, const void *clip) {
    if (CHAR_IsComponentActive(character, SHEN_NAME_VALUE(COMPONENT_CLIP))) {
        const void **const payload = ((const void **)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLIP))));
        if (payload) {
            *payload = clip;
            return 1;
        }
    }
    return 0;
}

#endif
