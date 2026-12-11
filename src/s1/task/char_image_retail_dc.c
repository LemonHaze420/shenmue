#include "shenmue_dc.h"
#include "s1/task/char_image_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

void IMGM_Cleanup(Character *character, void *data) {
    IMGM_ReleaseImages(((ImageModuleWork *)(data)));
    character->model = nullptr;
}

#endif
