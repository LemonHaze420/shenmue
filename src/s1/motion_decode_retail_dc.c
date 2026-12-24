#include "shenmue_dc.h"
#include "s1/motion_primary_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/motion_rigs_dc.h"

void MOTN_AssignRawChannelSlots(MotionNodeRuntime *nodes, uint16_t animationId) {
    uint32_t allChannels[2] = {0xffffffffU, 0xffffffffU};
    uint8_t slots[80];
    const uint16_t *masks;
    const MotnAnimationHeader *animation;
    const MotionRigNodeSource *source;
    MotionNodeRuntime *node;
    uint8_t index;
    uint8_t bit;
    uint8_t next;
    next = 3;
    bit = 0;
    animation = MOTN_GetDataForAnimId(animationId);
    if (animation) {
        masks = ((const uint16_t *)(((const SHEN_BYTE *)(animation)) + 6));
        animationId = animation->sourceRig & 0xffU;
    } else {
        masks = ((const uint16_t *)(allChannels));
    }
    source = kMotionRigData[animationId].nodes;
    for (index = 0; index < *kMotionRigData[animationId].nodeCount; ++index, ++bit, ++source) {
        if (masks[(uint8_t)(bit >> 4)] & (1U << (uint8_t)(((int32_t)(bit)) % 16))) {
            slots[index] = next;
            if (source->nodeId == 10 || source->nodeId == 16 || source->nodeId == 25 || source->nodeId == 32 || source->nodeId == 41)
                next += 1;
            else
                next += 3;
        } else {
            slots[index] = 0;
        }
    }
    for (node = nodes; node->nodeId != -1; ++node) {
        node->keyframeSlot = 0;
        node->u.u.pairedKeyframeSlot = 0;
        source = kMotionRigData[animationId].nodes;
        for (index = 0; index < *kMotionRigData[animationId].nodeCount; ++index, ++source) {
            if (node->nodeId == source->nodeId) {
                node->keyframeSlot = slots[index];
                node->u.u.pairedKeyframeSlot = slots[index];
                break;
            }
        }
    }
    for (node = nodes; node->nodeId != -1; ++node) {
        if (node->channelSet) {
            nodes[node->channelSet].u.u.pairedKeyframeSlot = node->keyframeSlot;
            node->u.u.pairedKeyframeSlot = nodes[node->channelSet].keyframeSlot;
        }
    }
}

void MOTN_BindChannelsFromRig(int32_t count, const MotionRigNodeSource *source, MotionNodeRuntime *nodes, MotnKeyframeChannel *channels) {
    int32_t index;
    for (index = 0; index < count; ++index, ++source) {
        uint16_t instruction;
        MotionNodeRuntime *node;
        if ((*g_motnDecodeInstructions >> 9U) != ((uint32_t)(index)))
            continue;
        node = MOTN_FindNode(source->nodeId, nodes);
        instruction = *g_motnDecodeInstructions++;
        if (!node) {
            MotnKeyframeChannel discarded;
            if (instruction & 0x100U)
                MOTN_ReadKeyframeData(&discarded);
            if (instruction & 0x80U)
                MOTN_ReadKeyframeData(&discarded);
            if (instruction & 0x40U)
                MOTN_ReadKeyframeData(&discarded);
            if (instruction & 0x20U)
                MOTN_ReadKeyframeData(&discarded);
            if (instruction & 0x10U)
                MOTN_ReadKeyframeData(&discarded);
            if (instruction & 8U)
                MOTN_ReadKeyframeData(&discarded);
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

void MOTN_MirrorRigChannels(MotionNodeRuntime *nodes) {
    MotionNodeRuntime *node;
    for (node = nodes; node->nodeId != -1; ++node) {
        MotionNodeRuntime *partner;
        const int8_t partnerIndex = ((int8_t)(node->channelSet));
        if (!partnerIndex)
            continue;
        partner = &(nodes[partnerIndex]);
        if (node->translationKeys || partner->translationKeys) {
            MotnKeyframeChannel *const translation = node->translationKeys;
            node->translationKeys = partner->translationKeys;
            partner->translationKeys = translation;
        }
        if (node->rotationKeys || partner->rotationKeys) {
            MotnKeyframeChannel *const rotation = node->rotationKeys;
            node->rotationKeys = partner->rotationKeys;
            partner->rotationKeys = rotation;
        }
    }
}

void MOTN_BindAnimationChannels(
    MotionNodeRuntime *nodes, SHEN_CONST MotnAnimationHeader *animation, int32_t rig, MotnKeyframeChannel *channels, MotionNodeRuntime *previousNodes) {
    g_motnDecodeFrameCount = animation->attribute & 0x7fffU;
    g_motnDecodeInstructions = ((const uint16_t *)(animation + 1));
    g_motnDecodeBlock2Words = ((const uint16_t *)(((const SHEN_BYTE *)(animation)) + animation->block2Offset));
    g_motnDecodeBlock3Words = ((const uint16_t *)(((const SHEN_BYTE *)(animation)) + animation->block3Offset));
    if (animation->attribute & ~0x7fff) {
        g_motnDecodeBlock2Bytes = nullptr;
    } else {
        g_motnDecodeBlock2Bytes = ((const uint8_t *)(g_motnDecodeBlock2Words));
        g_motnDecodeBlock2Words = nullptr;
    }
    if (g_motnDecodeFrameCount > 255) {
        g_motnDecodeBlock3Bytes = nullptr;
    } else {
        g_motnDecodeBlock3Bytes = ((const uint8_t *)(g_motnDecodeBlock3Words));
        g_motnDecodeBlock3Words = nullptr;
    }
    g_motnDecodeBlock4 = ((const uint8_t *)(((const SHEN_BYTE *)(animation)) + animation->block4Offset));
    g_motnDecodeBlock5 = ((const uint16_t *)(((const SHEN_BYTE *)(animation)) + animation->block5Offset));
    MOTN_InitializeRigNodes(nodes, rig, previousNodes, kMotionRigData[rig].nodes[0].position.y / kMotionRigData[animation->sourceRig].nodes[0].position.y);
    MOTN_BindChannelsFromRig(*kMotionRigData[animation->sourceRig].nodeCount, kMotionRigData[animation->sourceRig].nodes, nodes, channels);
}

void MOTN_InitializeRigNodes(MotionNodeRuntime *nodes, int32_t rig, MotionNodeRuntime *previousNodes, float scale) {
    int32_t index;
    const MotionRigNodeSource *source = kMotionRigData[rig].nodes;
    MotionNodeRuntime *destination = nodes;
    const int32_t count = *kMotionRigData[rig].nodeCount;
    for (index = 0; index < count; ++index, ++source, ++destination) {
        int32_t child;
        destination->nodeId = source->nodeId;
        destination->templateParentOrMode = source->templateParentOrMode;
        destination->flipFlags = source->flipFlags;
        destination->flags = source->flags;
        destination->channelSet = ((uint8_t)(source->pairedNode));
        destination->nodeKind = source->kind;
        destination->u.u.bindFlags = 0;
        if (source->hasBindTranslation)
            destination->u.u.bindFlags |= 1U;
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
        destination->childCount = ((uint8_t)(source->childCount));
        for (child = 0; child < ((int8_t)(destination->childCount)); ++child)
            destination->children[child] = &nodes[source->children[child]];
        destination->transform = ((Matrix4x4 *)(g_pMotion->nodeMatrixPool)) + index;
        destination->pairedSourceNode = previousNodes;
        previousNodes = ((MotionNodeRuntime *)(((uintptr_t)(previousNodes)) + sizeof(MotionNodeRuntime)));
    }
    destination->nodeId = -1;
}

#endif
