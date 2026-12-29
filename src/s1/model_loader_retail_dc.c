#include "shenmue_dc.h"
#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include "s1/texture_loader_dc.h"

void FreePVR(void *modelPointer) {
    int32_t index;
    PackModel *const model = ((PackModel *)(modelPointer));
    const int32_t *textures;
    if (!HLib_GetAllocationToken(model))
        return;
    textures = ((const int32_t *)(model + 1));
    for (index = 0; index < ((int32_t)(model->textureCount)); ++index)
        ReleaseSpriteTexture(textures[index]);
    HLib_FreeTaskDataDefault(((TaskData *)(model->pakf)));
    HLib_FreeTaskDataDefault(((TaskData *)(model)));
}

#endif
