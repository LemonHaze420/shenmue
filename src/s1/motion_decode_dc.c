#include "shenmue_dc.h"
#include "s1/motion_decode_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

MotionInformationPrefix *g_pMotion = nullptr;

void MOTN_InitializeRigNodes(int32_t count, MotionNodeRuntime *nodes, int32_t rig, float scale) {
    int32_t index;
    const MotionRigNodeSource *source = kMotionRigData[rig].nodes;
    MotionNodeRuntime *destination = nodes;
    for (index = 0; index < count; ++index, ++source, ++destination) {
        int32_t child;
        destination->nodeId = source->nodeId;
        destination->templateParentOrMode = source->templateParentOrMode;
        destination->flipFlags = source->flipFlags;
        destination->flags = source->flags;
        destination->pairedNode = source->pairedNode;
        destination->kind = source->kind;
        destination->bindFlags = 0;
        if (source->hasBindTranslation)
            destination->bindFlags |= 1U;
        destination->bindPosition = &source->position;
        destination->bindEulerSource = &source->rotation;
        destination->effectorPosition.x = source->position.x;
        destination->effectorPosition.y = source->position.y;
        destination->effectorPosition.z = source->position.z;
        destination->bindEuler.x = ((int16_t)(source->rotation.x));
        destination->bindEuler.y = ((int16_t)(source->rotation.y));
        destination->bindEuler.z = ((int16_t)(source->rotation.z));
        destination->translationKeys = nullptr;
        destination->rotationKeys = nullptr;
        destination->timeScale = scale;
        destination->interpolationAmount = 0.0f;
        destination->childCount = source->childCount;
        for (child = 0; child < destination->childCount; ++child)
            destination->children[child] = &nodes[source->children[child]];
        destination->transform = &g_pMotion->nodeMatrixPool[index];
    }
    destination->nodeId = -1;
}

void MOTN_BindAnimationChannels(MotionNodeRuntime *nodes, SHEN_CONST MotnAnimationHeader *animation, int32_t rig, MotnKeyframeChannel *channels) {
    float targetHeight;
    float sourceHeight;
    const MotionRigData *sourceRig;
    uint32_t index;
    const SHEN_BYTE *const bytes = ((const SHEN_BYTE *)(animation));
    g_motnDecodeFrameCount = animation->attribute & 0x7fffU;
    g_motnDecodeInstructions = ((const uint16_t *)(animation + 1));
    g_motnDecodeBlock2Bytes = animation->attribute & 0x8000U ? nullptr : ((const uint8_t *)(bytes + animation->block2Offset));
    g_motnDecodeBlock2Words = animation->attribute & 0x8000U ? ((const uint16_t *)(bytes + animation->block2Offset)) : nullptr;
    g_motnDecodeBlock3Bytes = g_motnDecodeFrameCount < 256 ? ((const uint8_t *)(bytes + animation->block3Offset)) : nullptr;
    g_motnDecodeBlock3Words = g_motnDecodeFrameCount < 256 ? nullptr : ((const uint16_t *)(bytes + animation->block3Offset));
    g_motnDecodeBlock4 = ((const uint8_t *)(bytes + animation->block4Offset));
    g_motnDecodeBlock5 = ((const uint16_t *)(bytes + animation->block5Offset));
    targetHeight = kMotionRigData[rig].nodes[0].position.y;
    sourceHeight = kMotionRigData[animation->sourceRig].nodes[0].position.y;
    MOTN_InitializeRigNodes(*kMotionRigData[rig].nodeCount, nodes, rig, targetHeight / sourceHeight);
    sourceRig = &(kMotionRigData[animation->sourceRig]);
    for (index = 0; index < *sourceRig->nodeCount; ++index) {
        uint16_t instruction;
        if ((*g_motnDecodeInstructions >> 9U) != index)
            continue;
        {
MotionNodeRuntime *const node = MOTN_FindNode(sourceRig->nodes[index].nodeId, nodes);
        instruction = *g_motnDecodeInstructions++;
        if (!node) {
            MotnKeyframeChannel discarded;
            static const uint16_t masks[6] = {0x100U, 0x80U, 0x40U, 0x20U, 0x10U, 8U};
            uint32_t maskIndex;
            for (maskIndex = 0; maskIndex < 6; ++maskIndex) {
                if (instruction & masks[maskIndex])
                    MOTN_ReadKeyframeData(&discarded);
            }
            continue;
        }
        if (instruction & 0x1c0U) {
            node->translationKeys = channels;
            if (instruction & 0x100U)
                MOTN_ReadKeyframeData(channels);
            else
                channels->present = 0;
            if (instruction & 0x80U)
                MOTN_ReadKeyframeData(channels + 1);
            else
                channels[1].present = 0;
            if (instruction & 0x40U)
                MOTN_ReadKeyframeData(channels + 2);
            else
                channels[2].present = 0;
            channels += 3;
        }
        if (instruction & 0x38U) {
            node->rotationKeys = channels;
            if (instruction & 0x20U)
                MOTN_ReadKeyframeData(channels);
            else
                channels->present = 0;
            if (instruction & 0x10U)
                MOTN_ReadKeyframeData(channels + 1);
            else
                channels[1].present = 0;
            if (instruction & 8U)
                MOTN_ReadKeyframeData(channels + 2);
            else
                channels[2].present = 0;
            channels += 3;
        }
    
}
}
}

void MOTN_MirrorRigChannels(int32_t count, MotionNodeRuntime *nodes) {
    int32_t index;
    for (index = 0; index < count; ++index) {
        MotionNodeRuntime *paired;
        MotionNodeRuntime *node = &(nodes[index]);
        if (!node->pairedNode)
            continue;
        paired = &(nodes[node->pairedNode]);
        if (node->translationKeys || paired->translationKeys) {
            MotnKeyframeChannel *const saved = node->translationKeys;
            node->translationKeys = paired->translationKeys;
            paired->translationKeys = saved;
        }
        if (node->rotationKeys || paired->rotationKeys) {
            MotnKeyframeChannel *const saved = node->rotationKeys;
            node->rotationKeys = paired->rotationKeys;
            paired->rotationKeys = saved;
        }
    }
}

void MOTN_AssignRawChannelSlots(MotionNodeRuntime *nodes, uint16_t animationId) {
    uint16_t *masks;
    uint16_t sourceRig;
    const MotionRigData *rig;
    uint8_t slots[80];
    uint8_t next;
    uint32_t index;
    const MotnAnimationHeader *const animation = MOTN_GetDataForAnimId(animationId);
    uint32_t allChannels[2] = {0xffffffffU, 0xffffffffU};

    if (!animation) {
        masks = ((const uint16_t *)(allChannels));
        sourceRig = animationId;
    } else {
        masks = ((const uint16_t *)(((const SHEN_BYTE *)(animation)) + 6));
        sourceRig = animation->sourceRig & 0xffU;
    }
    rig = &(kMotionRigData[sourceRig]);

    next = 3;
    for (index = 0; index < *rig->nodeCount; ++index) {
        int8_t node;
        if (!(masks[index >> 4U] & (1U << (index % 16U)))) {
            slots[index] = 0;
            continue;
        }
        slots[index] = next;
        node = rig->nodes[index].nodeId;
        next = ((uint8_t)(next + (node == 10 || node == 16 || node == 25 || node == 32 || node == 41 ? 1U : 3U)));
    }
    { MotionNodeRuntime *node = nodes;
for (; node->nodeId != -1; ++node) {
        node->keyframeSlot = 0;
        node->pairedKeyframeSlot = 0;
        { uint32_t index = 0;
for (; index < *rig->nodeCount; ++index) {
            if (rig->nodes[index].nodeId == node->nodeId) {
                node->keyframeSlot = slots[index];
                node->pairedKeyframeSlot = slots[index];
                break;
            }
        }
}
    }
}
    { MotionNodeRuntime *node = nodes;
for (; node->nodeId != -1; ++node) {
        const uint8_t paired = ((uint8_t)(node->pairedNode));
        if (paired) {
            nodes[paired].pairedKeyframeSlot = node->keyframeSlot;
            node->pairedKeyframeSlot = nodes[paired].keyframeSlot;
        }
    }
}
}

#endif
