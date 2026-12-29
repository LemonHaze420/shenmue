#include "shenmue_dc.h"
#include "s1/motion_primary_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_registry_dc.h"
#define MOTN_UNSIZED_RIG_TABLE
#include "s1/motion_rigs_dc.h"
#undef MOTN_UNSIZED_RIG_TABLE

#if defined(SHENMUE_S1_SHC)
void MOTN_AssignRawChannelSlots(MotionNodeRuntime *nodes, int32_t id) {
#else
void MOTN_AssignRawChannelSlots(MotionNodeRuntime *nodes, uint16_t animationId) {
#endif
    uint32_t allChannels[2] = {0xffffffffU, 0xffffffffU};
    uint8_t slots[80];
    const uint16_t *masks;
    const MotnAnimationHeader *animation;
    const MotionRigNodeSource *source;
    MotionNodeRuntime *node;
    uint8_t index;
    uint8_t bit;
    uint8_t next;
#if defined(SHENMUE_S1_SHC)
    uint16_t animationId = (uint16_t)id;
#endif
    next = 3;
    bit = 0;
#if defined(SHENMUE_S1_SHC)
    if ((animation = MOTN_GetDataForAnimId(animationId)) != nullptr) {
#else
    animation = MOTN_GetDataForAnimId(animationId);
    if (animation) {
#endif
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
        const int8_t partnerIndex = ((int8_t)(node->channelSet));
        if (partnerIndex) {
            if (node->translationKeys || nodes[partnerIndex].translationKeys) {
                MotnKeyframeChannel **const slot = &node->translationKeys;
                MotnKeyframeChannel *const translation = *slot;
                *slot = nodes[partnerIndex].translationKeys;
                nodes[partnerIndex].translationKeys = translation;
            }
            if (node->rotationKeys || nodes[partnerIndex].rotationKeys) {
                MotnKeyframeChannel **const slot = &node->rotationKeys;
                MotnKeyframeChannel *const rotation = *slot;
                *slot = nodes[partnerIndex].rotationKeys;
                nodes[partnerIndex].rotationKeys = rotation;
            }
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
    size_t matrixOffset = 0;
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
            destination->u.u.bindFlags = 1U;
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
        destination->transform = (Matrix4x4 *)((SHEN_BYTE *)g_pMotion->nodeMatrixPool + matrixOffset);
        matrixOffset += sizeof(Matrix4x4);
        destination->pairedSourceNode = previousNodes;
        previousNodes = ((MotionNodeRuntime *)(((uintptr_t)(previousNodes)) + sizeof(MotionNodeRuntime)));
    }
    destination->nodeId = -1;
}

#endif
