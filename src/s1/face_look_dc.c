#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/face_dc.h"
#include "platform/dc/sdk_dc.h"

void FACE_ApplyScriptMorph(character, channel, morph, timing)
Character *character;
int16_t channel;
int16_t morph;
int32_t timing;
{
    FaceWork *face;
    FaceClipControllerState *clip;
    FaceBlinkControl *blink;
    if (!character)
        return;
    face = ((FaceWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FACE))));
    clip = ((FaceClipControllerState *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLIP))));
#if SHENMUE_IS_S1
    if (((int16_t)(timing)) < 1)
        timing = 1;
#endif
    if (!face || !clip)
        return;
    face->frameCount = ((int16_t)(timing));
    face->eyeFrame = ((int16_t)(((uint32_t)(channel)) * 6U));
    clip->blendDuration = ((int16_t)(timing));
    if (morph == -1) {
        clip->startState = 1;
        clip->visemeIndex = 1;
    } else {
        clip->startState = 2;
        clip->visemeIndex = morph;
    }
    blink = &face->u.blink;
    if (((int8_t)(blink->mode)) > 1)
        return;
    if (!blink->dirty)
        blink->duration = ((int16_t)(timing));
    blink->dirty = 1;
}

void FACE_SetBlinkState(FaceBlinkControl *blink, uint8_t mode, int16_t duration, uint8_t flags) {
    int16_t interval;
    if (!blink)
        return;
#if SHENMUE_IS_S1
    if (duration < 1)
        duration = 1;
#endif
    blink->state = mode;
    blink->dirty = 1;
    blink->frame = 0;
    blink->duration = duration;
    interval = (int16_t)((RandomInt() & 3U) * 10U + 60U);
    blink->interval = interval;
    blink->mode = flags;
    if (!mode)
        blink->duration = 3;
}

#endif
