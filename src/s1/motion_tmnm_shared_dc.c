#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_tmnm_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/char_dc.h"
#if SHENMUE_IS_S1
#include "s1/motion_registry_dc.h"
#endif
#endif


void TMNM_SetParameters(Character *character, uint32_t animationId, float startFrame, float endFrame, float currentFrame, float frameStep, int32_t flags) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    TmnmWork *const work = ((TmnmWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_TMNM))));
#endif
    if (animationId != 0) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
        const TmnmSequenceHeader *const sequence = ((const TmnmSequenceHeader *)(MOTN_GetDataForAnimId(((uint16_t)(animationId)))));
#if SHENMUE_IS_S1
        TMNM_BindSequence(work, ((Mt5Object *)(character->model)), sequence);
#else
        TMNM_BindSequence(work, ((Mt5Object *)(character->attachmentControl)), sequence);
#endif
#endif
    }
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    if (!(startFrame < 0.0F))
#endif
        work->startFrame = startFrame;
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    if (!(endFrame < 0.0F))
#endif
        work->endFrame = endFrame;
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    if (!(currentFrame < 0.0F))
#endif
        work->frame = currentFrame;
    if (frameStep < 32767.0F)
        work->frameStep = frameStep;
    if (flags >= 0) {
        if (flags == 0)
            work->flags = 0;
        else
            work->flags |= ((uint16_t)(flags));
    }
}


