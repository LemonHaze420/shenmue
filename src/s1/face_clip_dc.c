#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/face_dc.h"
#include "s1/task/kuti_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"

#if SHENMUE_IS_DEMO
#include "s1/debug_print_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/initialization_dc.h"
#endif

void CLIP_Allocate(Character *character) {
    int16_t slot;
    FaceClipControllerState *const clip =
        ((FaceClipControllerState *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_CLIP), sizeof(FaceClipControllerState), CalcFACE)));
    CLIP_InitializeWork(clip);
    clip->characterFaceHandler = CHAR_SetFigurePoseCallback(character, faceEntry);
    slot = 0;
#if SHENMUE_IS_S1
    while (slot < 128) {
#else
    while (slot < 256) {
#endif
        if (!g_clipMemory[slot]) {
            g_clipMemory[slot] = character;
            clip->characterSlot = slot;
            break;
        }
        ++slot;
    }
    if (slot > g_clipSlotHighWaterIndex)
        g_clipSlotHighWaterIndex = slot;
}

void CalcFACE(Character *character, void *data) {
    Mt5Object *model;
    const FaceWork *face;
    FaceClipControllerState *clip = ((FaceClipControllerState *)(data));
    const PackModel *const image = IMGM_GetSelectedModel(character);
    if (!image)
        return;
    model = ((Mt5Object *)(image->model));
    if (MOTM_HasComponent(character)) {
        const int32_t stage = MOTM_GetPoseEvaluationStage(character);
        if ((stage == 2 || stage == 3) && !CHAR_HasMotionFlags(character, 5)) {
            FaceAttach(&((*clip)), model);
            return;
        }
    }
    face = ((FaceWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FACE))));
    if (face && face->eyeMode)
        faceUpdateStateMachine(model, clip);
    else if (!g_bIsFighting)
        FaceUpdate(model, clip);
    if (clip->rotationState == 1) {
        clip->rotationFrame = ((int16_t)(((uint16_t)(clip->rotationFrame)) + 1U));
        if (clip->rotationFrame >= clip->rotationFrames) {
            clip->rotationY = clip->targetRotationY;
            clip->rotationState = 2;
        } else {
            clip->rotationY += clip->rotationStep;
        }
    }
}

void faceEntry(Character *character) {
    g_pCurrentFaceActor = GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FACE));
    g_pFACE = GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLIP));
#if SHENMUE_IS_DEMO
    if (character->attachmentControl)
#else
    if (character->model)
#endif
        ((FaceClipControllerState *)(g_pFACE))->characterFaceHandler(character);
    g_pCurrentFaceActor = nullptr;
    g_pFACE = nullptr;
}

FaceClipControllerState *CLIP_GetWork(Character *character) {
    return ((FaceClipControllerState *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLIP))));
}

void FACE_ConfigureClip(FaceClipControllerState *clip, int8_t mode, uint8_t automatic) {
    if (mode != 77) {
        if (mode < 0)
            clip->variant = 0;
        else if (mode > 9)
            clip->variant = 9;
        else
            clip->variant = mode;
    }
    clip->automaticLipSync = automatic & 1U;
    clip->startState = 0;
}

void CLIP_InitializeWork(FaceClipControllerState *clip) {
    clip->automaticLipSync = 0;
    clip->flags = 0;
    clip->generatedLipCues = nullptr;
    clip->clip = nullptr;
    clip->startState = 0;
    clip->faceMorphPending = 0;
    clip->alternatingShape = 0;
    clip->shapeDuration = 0;
    clip->blendDuration = 2;
    clip->halfDuration = -1;
    clip->visemeIndex = 1;
    clip->reserved1a = 0;
    clip->activeSequenceState = 0;
    clip->activeLipCues = nullptr;
    clip->cueIndex = 0;
    clip->channelTag = -67;
    clip->variant = 0;
    clip->channelIndex = 3;
    clip->morphComplete = 1;
    clip->rotationState = 0;
    clip->rotationY = 0;
    clip->targetRotationY = 0;
    clip->rotationStep = 0;
    clip->rotationFrame = 0;
    clip->rotationFrames = 0;
}

void FaceBindToChannel(FaceClipControllerState *clip, Mt5Object *model) {
    Mt5Object *node;
#if SHENMUE_IS_DEMO
    MapMeshPrefix *mesh;
#else
    BuiltInModel *mesh;
#endif
    int16_t channel;
    clip->channelTag = -68;
    node = FindTaggedNode(model->child, clip->channelTag);
#if SHENMUE_IS_DEMO
    mesh = ((MapMeshPrefix *)(node->mesh));
#else
    mesh = ((BuiltInModel *)(node->mesh));
#endif
    for (channel = 0; channel < 3; ++channel) {
        if (!g_kutiScratchBanks[channel].allocated) {
            g_kutiScratchBanks[channel].allocated = 1;
            clip->channelIndex = channel;
            break;
        }
    }
    if (channel >= 3) {
        clip->channelIndex = 3;
    } else {
        int16_t vertex;
        KutiScratchBank *bank = &(g_kutiScratchBanks[channel]);
        bank->vertexCount = ((int16_t)(mesh->vertexCount));
        clip->channelVertices = ((FaceVertexRecord *)(mesh->vertices));
        for (vertex = 0; vertex < bank->vertexCount; ++vertex) {
            ((FaceVertexRecord *)(bank->pools[0]))[vertex].position.x = clip->channelVertices[vertex].position.x;
            ((FaceVertexRecord *)(bank->pools[0]))[vertex].position.y = clip->channelVertices[vertex].position.y;
            ((FaceVertexRecord *)(bank->pools[0]))[vertex].position.z = clip->channelVertices[vertex].position.z;
            ((FaceVertexRecord *)(bank->pools[0]))[vertex].normal.x = clip->channelVertices[vertex].normal.x;
            ((FaceVertexRecord *)(bank->pools[0]))[vertex].normal.y = clip->channelVertices[vertex].normal.y;
            ((FaceVertexRecord *)(bank->pools[0]))[vertex].normal.z = clip->channelVertices[vertex].normal.z;
        }
    }
}

void FaceAttach(FaceClipControllerState *clip, Mt5Object *model) {
    Mt5Object *node;
    const int16_t channel = clip->channelIndex;
    if (channel >= 3)
        return;
    clip->channelIndex = 3;
    g_kutiScratchBanks[channel].allocated = 0;
    node = FindTaggedNode(model->child, clip->channelTag);
#if SHENMUE_IS_DEMO
    ((MapMeshPrefix *)(node->mesh))->vertices = clip->channelVertices;
#else
    ((BuiltInModel *)(node->mesh))->vertices = ((BuiltInModelVertex *)(clip->channelVertices));
#endif
    clip->clip = nullptr;
    clip->morphComplete = 1;
    clip->activeLipCues = nullptr;
    clip->activeSequenceState = 0;
}

static void FaceSetupClipDeltas(KutiScratchBank *bank, int16_t frameCount, const FaceVertexRecord *source);

void FacePrecomputeDeltas(FaceClipControllerState *clip, int16_t frameCount) {
#if SHENMUE_IS_DEMO
    const MapMeshPrefix *mesh;
#else
    const BuiltInModel *mesh;
#endif
    if (clip->channelIndex >= 3)
        return;
#if SHENMUE_IS_DEMO
    mesh = ((const MapMeshPrefix *)(clip->clip->mesh));
#else
    mesh = ((const BuiltInModel *)(clip->clip->mesh));
#endif
    FaceSetupClipDeltas(&(g_kutiScratchBanks[clip->channelIndex]), frameCount, ((const FaceVertexRecord *)(mesh->vertices)));
}

static void FaceSetupClipDeltas(KutiScratchBank *bank, int16_t frameCount, const FaceVertexRecord *source) {
    int16_t vertex;
    bank->frameCount = frameCount;
    bank->frame = 0;
    for (vertex = 0; vertex < bank->vertexCount; ++vertex) {
        ((Vector3 *)(bank->pools[2]))[vertex].x = source[vertex].position.x;
        ((Vector3 *)(bank->pools[2]))[vertex].y = source[vertex].position.y;
        ((Vector3 *)(bank->pools[2]))[vertex].z = source[vertex].position.z;
        ((Vector3 *)(bank->pools[1]))[vertex].x = ((Vector3 *)(bank->pools[2]))[vertex].x - ((const FaceVertexRecord *)(bank->pools[0]))[vertex].position.x;
        ((Vector3 *)(bank->pools[1]))[vertex].y = ((Vector3 *)(bank->pools[2]))[vertex].y - ((const FaceVertexRecord *)(bank->pools[0]))[vertex].position.y;
        ((Vector3 *)(bank->pools[1]))[vertex].z = ((Vector3 *)(bank->pools[2]))[vertex].z - ((const FaceVertexRecord *)(bank->pools[0]))[vertex].position.z;
        ((Vector3 *)(bank->pools[1]))[vertex].x /= ((float)(frameCount));
        ((Vector3 *)(bank->pools[1]))[vertex].y /= ((float)(frameCount));
        ((Vector3 *)(bank->pools[1]))[vertex].z /= ((float)(frameCount));
    }
}

int32_t FaceUpdateDeltaXYZ(KutiScratchBank *bank) {
    FaceVertexRecord *current;
    const Vector3 *delta;
    const Vector3 *target;
    int32_t vertex;
    bank->frame = ((int16_t)(((uint16_t)(bank->frame)) + 1U));
    current = ((FaceVertexRecord *)(bank->pools[0]));
    delta = ((const Vector3 *)(bank->pools[1]));
    target = ((const Vector3 *)(bank->pools[2]));
    if (bank->frame < bank->frameCount) {
        for (vertex = 0; vertex < bank->vertexCount; ++vertex) {
            current[vertex].position.x += delta[vertex].x;
            current[vertex].position.y += delta[vertex].y;
            current[vertex].position.z += delta[vertex].z;
        }
        return 0;
    }
    for (vertex = 0; vertex < bank->vertexCount; ++vertex)
        current[vertex].position = target[vertex];
    return 1;
}

Mt5Object *FindTaggedNode(Mt5Object *model, int16_t tag) {
    Mt5Object *found;
    if (!model)
        return nullptr;
    if (model->kind == tag)
        return model;
    if (model->child) {
        if ((found = FindTaggedNode(model->child, tag)))
            return found;
    }
    if (model->sibling) {
        if ((found = FindTaggedNode(model->sibling, tag)))
            return found;
    }
    return nullptr;
}

void faceAdvanceSequence(FaceClipControllerState *clip) {
    clip->halfDuration = ((int16_t)(((uint16_t)(clip->halfDuration)) - 1U));
    if (clip->halfDuration <= 0) {
        const FaceLipCue *cues;
        int16_t index;
        int16_t viseme;
        clip->cueIndex = ((int16_t)(((uint16_t)(clip->cueIndex)) + 1U));
        index = clip->cueIndex;
        cues = clip->activeLipCues;
        viseme = cues[index].viseme;
        if (viseme == -1) {
            clip->activeSequenceState = 0;
            clip->activeLipCues = nullptr;
            clip->cueIndex = 0;
            clip->shapeDuration = 0;
            clip->startState = 1;
            clip->blendDuration = 8;
            clip->halfDuration = -1;
        } else {
            if (viseme >= 6)
                viseme = 0;
            clip->activeSequenceState = 1;
            clip->startState = 2;
            clip->visemeIndex = kFaceVisemeMap[viseme];
            if (viseme == 0)
                clip->blendDuration = 8;
            if (viseme >= 1)
                clip->blendDuration = 4;
            clip->halfDuration = ((int16_t)((cues[index].duration + clip->shapeDuration) / 2));
            if (clip->halfDuration <= 0)
                clip->halfDuration = 1;
            clip->shapeDuration = ((int16_t)(cues[index].duration - clip->halfDuration * 2));
        }
    } else if (clip->halfDuration <= 4 && clip->activeSequenceState != 2) {
        int16_t next;
        int16_t viseme;
        *(&next) = ((int16_t)(((uint16_t)(clip->cueIndex)) + 1U));
        viseme = clip->activeLipCues[next].viseme;
        if (viseme != -1) {
            if (viseme >= 6)
                viseme = 0;
            clip->activeSequenceState = 2;
            clip->startState = 2;
            clip->visemeIndex = kFaceVisemeMap[viseme];
            if (viseme == 0)
                clip->blendDuration = 8;
            if (viseme >= 1)
                clip->blendDuration = 4;
        }
    }
}

void faceBindNewPhoneme(FaceClipControllerState *clip) {
    FaceLipCue *const cues = clip->generatedLipCues;
    if (!cues)
        return;
    if (!clip->activeSequenceState || clip->activeLipCues != cues) {
        int16_t viseme;
        int16_t index;
        const FaceLipCue *cue;
#if SHENMUE_IS_DEMO
        if (g_bDebugLog) {
            set_debug_text_position(2, 26);
            DrawText_Debug("oOo");
        }
#endif
        clip->activeLipCues = cues;
        clip->cueIndex = 0;
        *(&index) = clip->cueIndex;
        cue = &clip->activeLipCues[index];
        viseme = cue->viseme;
        if (viseme == -1) {
            clip->activeSequenceState = 0;
            clip->activeLipCues = nullptr;
            clip->cueIndex = 0;
            clip->shapeDuration = 0;
            clip->startState = 1;
            clip->blendDuration = 8;
            clip->halfDuration = -1;
        } else {
            if (viseme >= 6)
                viseme = 0;
            clip->activeSequenceState = 1;
            clip->visemeIndex = kFaceVisemeMap[viseme];
            clip->startState = 2;
            clip->blendDuration = 4;
            clip->halfDuration = cue->duration / 2;
            if (clip->halfDuration <= 0)
                clip->halfDuration = 1;
            clip->shapeDuration = ((int16_t)(cue->duration - clip->halfDuration * 2));
        }
    }
    clip->generatedLipCues = nullptr;
}

Mt5Object *FaceFindMouthClip(Mt5Object *model, int16_t tag, int16_t siblingIndex, int16_t variantIndex) {
    Mt5Object *variant;
    int16_t index;
    if (!model || (model->kind != 62 && model->kind <= 0x7000))
        return nullptr;
    variant = model->child;
    for (index = 0; index < 10; ++index) {
        variant = FindTaggedSibling(variant, tag);
        if (!variant)
            return nullptr;
        if (index == variantIndex) {
            int16_t sibling;
            Mt5Object *clip;
            if (!variant->child)
                return nullptr;
            clip = variant->child;
            for (sibling = 0; sibling < siblingIndex; ++sibling) {
                if (!clip->sibling)
                    return clip;
                clip = clip->sibling;
            }
            return clip;
        }
        variant = variant->sibling;
        if (!variant)
            return nullptr;
    }
    return nullptr;
}

Mt5Object *FindTaggedSibling(Mt5Object *model, int16_t tag) {
    if (!model)
        return nullptr;
    if (model->kind == tag)
        return model;
    return model->sibling ? FindTaggedSibling(model->sibling, tag) : nullptr;
}

void FaceUpdate(Mt5Object *model, FaceClipControllerState *clip) {
    faceBindNewPhoneme(clip);
    if (clip->activeLipCues && clip->halfDuration != -1)
        faceAdvanceSequence(clip);
    switch (clip->startState) {
    case 0:
        if (clip->automaticLipSync && clip->morphComplete) {
            clip->alternatingShape = (clip->alternatingShape + 1U) & 1U;
            clip->blendDuration = 4;
            clip->clip = FaceFindMouthClip(model, -67, clip->alternatingShape, clip->variant);
            if (clip->clip && FindTaggedNode(model->child, -68)) {
                if (clip->channelIndex == 3)
                    FaceBindToChannel(clip, model);
                FacePrecomputeDeltas(clip, clip->blendDuration);
                clip->morphComplete = 0;
            }
        }
        break;
    case 2:
        clip->startState = 3;
        if (clip->morphComplete) {
            clip->blendDuration = 4;
            if (clip->visemeIndex == kFaceVisemeMap[0]) {
                clip->alternatingShape = 0;
                clip->blendDuration = 8;
            } else {
                clip->alternatingShape = (clip->alternatingShape + 1U) & 1U;
            }
            clip->clip = FaceFindMouthClip(model, -67, clip->alternatingShape, clip->variant);
            if (clip->clip && FindTaggedNode(model->child, -68)) {
                if (clip->channelIndex == 3)
                    FaceBindToChannel(clip, model);
                FacePrecomputeDeltas(clip, clip->blendDuration);
                clip->morphComplete = 0;
            }
        }
        break;
    case 1:
        clip->startState = 3;
        if (clip->alternatingShape) {
            clip->alternatingShape = 0;
            clip->blendDuration = 8;
            clip->clip = FaceFindMouthClip(model, -67, clip->alternatingShape, 0);
            if (clip->clip && FindTaggedNode(model->child, -68)) {
                if (clip->channelIndex == 3)
                    FaceBindToChannel(clip, model);
                FacePrecomputeDeltas(clip, clip->blendDuration);
                clip->morphComplete = 0;
            }
        }
        break;
    }
    if (clip->channelIndex < 3) {
        if (!clip->morphComplete)
            clip->morphComplete = ((uint8_t)(FaceUpdateDeltaXYZ(&(g_kutiScratchBanks[clip->channelIndex]))));
        if (!clip->automaticLipSync && !clip->activeLipCues) {
            if (clip->alternatingShape) {
                clip->blendDuration = 8;
                clip->alternatingShape = 0;
                clip->clip = FaceFindMouthClip(model, -67, clip->alternatingShape, 0);
                if (clip->clip) {
                    FacePrecomputeDeltas(clip, clip->blendDuration);
                    clip->morphComplete = 0;
                }
            } else if (clip->morphComplete) {
                if (clip->channelIndex < 3)
                    FaceAttach(clip, model);
            }
        }
    }
}

void faceUpdateStateMachine(Mt5Object *model, FaceClipControllerState *clip) {
    faceBindNewPhoneme(clip);
    if (clip->activeLipCues && clip->halfDuration != -1)
        faceAdvanceSequence(clip);
    switch (clip->startState) {
    case 0:
        if (!clip->automaticLipSync) {
            if (clip->alternatingShape) {
                clip->alternatingShape = 0;
                clip->faceMorphPending = 1;
                clip->blendDuration = 8;
            }
        } else if (!clip->faceMorphPending) {
            clip->alternatingShape = (clip->alternatingShape + 1U) & 1U;
            clip->faceMorphPending = 1;
            clip->blendDuration = 4;
        }
        break;
    case 1:
        clip->startState = 3;
        clip->faceMorphPending = 1;
        clip->alternatingShape = 0;
        break;
    case 2:
        clip->startState = 3;
        clip->faceMorphPending = 1;
        clip->alternatingShape = 1;
        break;
    }
}

void CLIP_BeginRotationTween(FaceClipControllerState *clip, uint32_t target, int32_t duration) {
    clip->targetRotationY = target;
    clip->rotationStep = clip->targetRotationY - clip->rotationY;
    clip->rotationStep = ((int32_t)(clip->rotationStep)) / duration;
    clip->rotationFrame = 0;
    clip->rotationFrames = ((int16_t)(duration));
    clip->rotationState = 1;
}

void CLIP_StopRotationTween(FaceClipControllerState *clip) {
    clip->rotationState = 0;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const uint8_t kFaceVisemeMap[6] = {0, 3, 2, 5, 4, 1};
#endif
