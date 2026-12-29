#include "shenmue_dc.h"
#include "s1/motion_manager_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/fight_pose_dc.h"
#include "s1/motion_events_dc.h"
#include "s1/motion_model_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_image_dc.h"

uint32_t g_motnIsRyo = 1;
int32_t MOTI_Update(MotionInformationPrefix *motion);
void SNDWrapper(uint32_t command, uint32_t mode, Character *character);

void MOTM_Callback(Character *character, void *payload) {
    Vector3 position;
    Vector3i rotation;
    int32_t evaluated;
    int32_t index;
    int32_t occurrence;
    MotionManagerWork *const work = ((MotionManagerWork *)(payload));
    MotionInformationPrefix *const motion = &work->motion;
    ManageMotionAnimations(character);

    CHAR_GetPosition(character, &position);
    motion->rootReferencePosition = position;

    CHAR_GetWorldRotation(character, &rotation);
    MOTI_SetRootRotation(motion, &rotation);
    evaluated = 0;
    if (character->attachmentControl) {
        uint32_t imageName;
        const ImageModuleWork *const image = ((const ImageModuleWork *)(GetHeapMemoryForMODL(character, COMPONENT_IMGM)));
        motion->basePoseTemplateIndex = ((int16_t)(image->basePoseId));
        motion->clothModelWork = character->attachmentControl->flags;
        g_pMotion = motion;
        g_motnIsRyo = 0;
        imageName = IMGM_GetSelectedModelName(character);
        {
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(kRyoMotionModels) / sizeof(kRyoMotionModels[0]); ++arrayIndex0) {
        const shen_name name = kRyoMotionModels[arrayIndex0];

            if (imageName == name) {
                g_motnIsRyo = 1;
                break;
            }
        
    }
}
        evaluated = MOTI_Update(motion);
    }
    CHAR_SetMotionFlags(character, 5, evaluated);
    FIGP_UpdateFromMotion(character, motion);
    MOTM_UpdateChannels(character);
    for (index = 0; index < 10; ++index) {
        motion->localTargets[index] = nullptr;
        motion->worldTargets[index] = nullptr;
    }
    if (work->flags & 1U) {
        position = motion->rootDisplacement;
        CHAR_AddAccumulatedDisplacement(character, &position);
    }
    if (motion->soundCommand)
        SNDWrapper(((uint32_t)(motion->soundCommand)), ((uint32_t)(g_motionSoundMode)), character);
    occurrence = 1;
    for (;;) {
        const SHEN_BYTE *const event = MOTN_FindHandCommand(motion, occurrence++);
        if (!event)
            break;
        {
const int32_t encodedSide = ((int8_t)(event[3]));
        const int32_t side = motion->motionFlags & 0x80U ? encodedSide : 1 - encodedSide;
        const int32_t pose = ((int8_t)(event[4]));
        const int32_t frames = ((int8_t)(event[7])) * 256 + ((int8_t)(event[6]));
        const SHEN_BYTE *const poses = ((const SHEN_BYTE *)(kHandPoses));
        const HandPoseRecord *const target = ((const HandPoseRecord *)(poses + pose * 80 + ((int8_t)(side * 40))));
        mhndApplyCharaHandTarget(character, side, target, frames);
    
}
}
    {
Mt5Object *const model = ((Mt5Object *)(character->attachmentControl));
    MOTI_PublishModelPose(motion, model);
    Matrix4x4_TransformPoint(&motion->currentRootPosition, &character->cachedViewPosition);
    Vector3_CalcMagnitude(&character->cachedViewPosition);

    character->cachedCullDistance = model ? -1.0f : 0.0f;

}
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const shen_name kRyoMotionModels[6] = {SHEN_NAME4('Y', 'K', 'A', 'M'), SHEN_NAME4('Y', 'K', 'B', 'M'), SHEN_NAME4('Y', 'K', 'C', 'M'),
    SHEN_NAME4('Y', 'K', 'D', 'M'), SHEN_NAME4('Y', 'K', 'E', 'M'), SHEN_NAME4('Y', 'K', 'F', 'M')};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
#include "s1/boot_dc.h"
#include "s1/model_loader_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/motion_manager_figure_dc.inc"
#endif
