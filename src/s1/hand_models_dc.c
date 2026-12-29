#include "shenmue_dc.h"

#include "s1/task/char_hand_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/cach_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include <mathf.h>
#if SHENMUE_IS_S1
#include "s1/startup_assets_dc.h"
#endif
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#if SHENMUE_IS_S1
#include "s1/character_models_retail_dc.h"
#include "s1/task/pack_retail_dc.h"
#else
#include "s1/task/pack_base_dc.h"
#endif
#include "s1/initialization_dc.h"
#include <stdio.h>
#include <string.h>
#if SHENMUE_IS_S1
SHEN_INLINE constexpr char kHandModelSuffixes[4][8] = {"_TL.MT5", "_TR.MT5", "_UL.MT5", "_UR.MT5"};
#endif

extern HandFingerProbe g_handFingerProbes[5];
extern const int16_t kHandJointMatrixIndices[71];
extern const int16_t kHandJointProbeIndices[71];
extern const HandFingerProbe kHandFingerProbes[5];
void HND_CaptureRootTransform(Character *character, HandModelWork *hand);
void HND_TransformJointOutputs(const Matrix4x4 *root, Vector3 *positions, Matrix4x4 *extraMatrices, const HandFingerNode *hierarchy);

void HND_UpdateArmShadow(Character *character) {
#if SHENMUE_IS_S1 && (!defined(SHENMUE_S1_SHC) || SHENMUE_DC_HOST || (!defined(SHENMUE_TARGET_S1_DC_JP) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)))
    if (!g_framePresentationPermission)
        return;
#endif
    {
        const HandModelWork *const hand = HND_GetRightWork(character);
        if (hand && hand->primaryRoot && hand->renderMode > 0)
            HND_DrawArmShadow(character, 2);
    }
}

#if SHENMUE_IS_S1
int32_t HND_AcquireMotionModel(const char *filename, int32_t kind) {
    int32_t index;
    PackSlot *pack;
    int32_t tableIndex;
    if (PACK_IsCacheEnabled())
        pack = PACK_GetActiveReader();
    else
        pack = nullptr;
    tableIndex = -1;
    if (!SIMM_CompareNames(filename + 3, kHandModelSuffixes[kind])) {
        for (index = 0; g_handMotionTable[index].name[0] && tableIndex < 0; ++index) {
            if (!memcmp(filename, g_handMotionTable[index].name, 3))
                tableIndex = index;
        }
    }
    if (tableIndex < 0)
        return tableIndex;
    if (!g_handMotionTable[tableIndex].motion) {
        void *data;
        char motionName[20];
        char directory[32];
        strcpy(motionName, g_handMotionTable[tableIndex].name);
        strcat(motionName, "_HM.BIN");

        if (!strcmp(motionName, "YKB_HM.BIN")) {
            data = g_hndb;
            g_handMotionTable[tableIndex].borrowed = 1;
        } else {
            if (pack) {
                data = LoadFileIntoHeapMem(pack, motionName, SHEN_NAME_VALUE(PACK_FILE_BIN));
                if (!data)
                    pack = nullptr;
            } else {
                data = nullptr;
            }
            if (!data) {
                sprintf(directory, "scene/%02d/model/hand", ((int)(g_sceneId)));
                data = ReadLooseFile(directory, motionName, SHEN_NAME_VALUE(HAND_MODEL_DATA));
            }
        }
        if (!data)
            return -2;
        if (pack)
            g_handMotionTable[tableIndex].borrowed = 1;
        g_handMotionTable[tableIndex].motion = data;
        if (!(*((uintptr_t *)(data)) & 0xff000000U)) {
            const uintptr_t base = ((uintptr_t)(data));
            uintptr_t *fields = ((uintptr_t *)(data));
            *fields++ += base;
            *fields++ += base;
            *fields++ += base;
            *fields++ += base;
            *fields++ += base;
            *fields += base;
        }
    }
    g_handMotionTable[tableIndex].references = ((int16_t)(((uint16_t)(((uint16_t)(g_handMotionTable[tableIndex].references)) + 1U))));
    return tableIndex;
}

#else
void *HND_AcquireMotionModel(const char *filename, int32_t kind) {
    int32_t tableIndex;
    PackSlot *const pack = PACK_IsCacheEnabled() ? PACK_GetActiveReader() : nullptr;
    tableIndex = -1;
    if (!SIMM_CompareNames(filename + 3, kHandModelSuffixes[kind])) {
        int32_t index;
        for (index = 0; g_handMotionTable[index].name[0] && tableIndex < 0; ++index)
            if (!memcmp(filename, g_handMotionTable[index].name, 3))
                tableIndex = index;
    }
    if (tableIndex < 0)
        return nullptr;
    if (!g_handMotionTable[tableIndex].motion) {
        void *data;
        int32_t index;
        char directory[32];
        char motionName[24];
    uintptr_t * fields;

        strcpy(motionName, g_handMotionTable[tableIndex].name);
        strcat(motionName, "_HM.BIN");

        if (!pack) {
            sprintf(directory, "scene/%02d/model/hand", g_sceneId);
            data = ReadFile(directory, motionName, RESOURCE_HAND);
        } else {
            data = PACK_FindChunk(pack, motionName, PACK_BIN);
        }
        if (!data)
            return nullptr;
        g_handMotionTable[tableIndex].motion = data;
        fields = ((uintptr_t *)(data));
        for (index = 0; index < 6; ++index)
            fields[index] += ((uintptr_t)(data));
    }
    return g_handMotionTable[tableIndex].motion;
}
#endif

void HND_Allocate(Character *character, const char *left, const char *right, int32_t flags) {
    HandModelWork *hand;
    CharacterPoseCallback previous;
    char leftName[16];
    char rightName[16];
    int32_t kind;
    int8_t side;
    if (!g_handNodePoolPrimary || !g_handCollisionPool)
        return;

#if SHENMUE_IS_S1
    if (left || right) {
        strncpy(leftName, left, 15);
        strncpy(rightName, right, 15);
    } else {
#else
    if (!left && !right) {
#endif
        int32_t tableIndex;
        int32_t index;
        const int32_t name = IMGM_GetSelectedModelName(character);
        leftName[0] = ((char)(name));
        leftName[1] = ((char)(name >> 8));
        leftName[2] = ((char)(name >> 16));
        leftName[3] = 0;
        tableIndex = -1;
        for (index = 0; g_handMotionTable[index].name[0] && tableIndex < 0; ++index)
            if (!memcmp(leftName, g_handMotionTable[index].name, 3))
                tableIndex = index;
        if (tableIndex < 0)
            return;
        strcpy(leftName, g_handMotionTable[tableIndex].name);
        strcat(leftName, kHandModelSuffixes[0]);
        strcpy(rightName, g_handMotionTable[tableIndex].name);
        strcat(rightName, kHandModelSuffixes[1]);
#if SHENMUE_IS_S1
    }
#else
    } else {
        strncpy(leftName, left, 15);
        strncpy(rightName, right, 15);
    }
#endif
    rightName[15] = 0;
    leftName[15] = 0;
    previous = nullptr;
    if (SIMM_CompareNames(leftName, rightName)) {
        if (leftName[0] || rightName[0])
            previous = CHAR_SetFigurePoseCallback(character, HND_UpdateBodyHands);
        if (leftName[0]) {
            HandModelWork *const hand =
                ((HandModelWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_HNDL), sizeof(HandModelWork), HND_Callback)));
            SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_HNDL), HND_Cleanup);
            if (hand) {
                HND_InitializeWork(hand);
                strcpy(hand->filename, leftName);
                hand->animation.side = 1;
#if SHENMUE_IS_S1
                if ((hand->motionCacheIndex = HND_AcquireMotionModel(leftName, 0)) >= 0)
                    hand->animation.motionDescriptor = ((HandMotionModelHeader *)(g_handMotionTable[hand->motionCacheIndex].motion));
#else
                hand->animation.motionDescriptor = ((HandMotionModelHeader *)(HND_AcquireMotionModel(leftName, 0)));
#endif
                hand->previousPoseCallback = previous;
                if (flags & 1)
                    hand->extraMatrixPool = ((Matrix4x4 *)(HLib_AllocHeapMemBlock(0x400, SHEN_NAME_VALUE(HAND_JOINT_MATRICES))));
                if (flags & 2)
                    hand->alternateModelEnabled = 1;
            }
        }
        if (rightName[0]) {
            HandModelWork *const hand =
                ((HandModelWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_HNDR), sizeof(HandModelWork), HND_Callback)));
            SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_HNDR), HND_Cleanup);
            if (hand) {
                HND_InitializeWork(hand);
                strcpy(hand->filename, rightName);
                hand->animation.side = 2;
#if SHENMUE_IS_S1
                if ((hand->motionCacheIndex = HND_AcquireMotionModel(rightName, 1)) >= 0)
                    hand->animation.motionDescriptor = ((HandMotionModelHeader *)(g_handMotionTable[hand->motionCacheIndex].motion));
#else
                hand->animation.motionDescriptor = ((HandMotionModelHeader *)(HND_AcquireMotionModel(rightName, 1)));
#endif
                hand->previousPoseCallback = previous;
                if (flags & 1)
                    hand->extraMatrixPool = ((Matrix4x4 *)(HLib_AllocHeapMemBlock(0x400, SHEN_NAME_VALUE(HAND_JOINT_MATRICES))));
                if (flags & 2)
                    hand->alternateModelEnabled = 1;
            }
        }
        return;
    }
    if (!leftName[0])
        return;
    kind = 0;
    side = 0;
    if (!SIMM_CompareNames(leftName + 3, kHandModelSuffixes[2])) {
        side = 3;
        hand = ((HandModelWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_HNDL), sizeof(HandModelWork), HND_Callback)));
        SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_HNDL), HND_Cleanup);
        kind = 2;
    } else if (!SIMM_CompareNames(leftName + 3, kHandModelSuffixes[3])) {
        side = 4;
        hand = ((HandModelWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_HNDR), sizeof(HandModelWork), HND_Callback)));
        SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_HNDR), HND_Cleanup);
        kind = 3;
    } else {
        hand = nullptr;
    }
    if (!hand)
        return;
    HND_InitializeWork(hand);
    strcpy(hand->filename, leftName);
    hand->animation.side = side;
#if SHENMUE_IS_S1
    if ((hand->motionCacheIndex = HND_AcquireMotionModel(leftName, kind)) >= 0)
        hand->animation.motionDescriptor = ((HandMotionModelHeader *)(g_handMotionTable[hand->motionCacheIndex].motion));
#else
    hand->animation.motionDescriptor = ((HandMotionModelHeader *)(HND_AcquireMotionModel(leftName, kind)));
#endif
    hand->previousPoseCallback = CHAR_SetFigurePoseCallback(character, HND_UpdateArmPose);
    CHAR_SetShadowCallback(character, HND_UpdateArmShadow);
    if (flags & 1)
        hand->extraMatrixPool = ((Matrix4x4 *)(HLib_AllocHeapMemBlock(0x400, SHEN_NAME_VALUE(HAND_JOINT_MATRICES))));
}

void HND_TransformJointOutputs(const Matrix4x4 *root, Vector3 *positions, Matrix4x4 *extraMatrices, const HandFingerNode *hierarchy) {
    int32_t count = 71;
    const int8_t *joints = &hierarchy->jointIndex;
    const Matrix4x4 *matrix = ((const Matrix4x4 *)(g_handNodePoolPrimary));
    do {
        int32_t joint;
        int32_t index;
        MATRIX_CALL(preTranslate)(positions->x, positions->y, positions->z);
        GetTranslation(positions++);
        LoadMatrix(root);
        joint = *joints++;
        MATRIX_CALL(Multiply)(matrix);
        if (extraMatrices && (index = kHandJointMatrixIndices[joint]) >= 0)
            GetMatrix(extraMatrices + index);
        index = kHandJointProbeIndices[joint];
        if (index >= 0) {
            const HandProbePoint *authored = &kHandFingerProbes[index].start;
            HandProbePoint *probe = &g_handFingerProbes[index].start;
            Matrix4x4_Push(nullptr);
            MATRIX_CALL(preTranslate)(authored->position.x, authored->position.y, authored->position.z);
            GetTranslation(&probe->position);
            probe->radius = authored->radius;
            ++authored;
            ++probe;
            MATRIX_CALL(Pop)(1);
            MATRIX_CALL(preTranslate)(authored->position.x, authored->position.y, authored->position.z);
            GetTranslation(&probe->position);
            probe->radius = authored->radius;
        }
        LoadMatrix(root);
        ++matrix;
    } while (--count);
}

void HND_Callback(Character *character, void *payload) {
    Matrix4x4 root;
    HandModelWork *const hand = ((HandModelWork *)(payload));
    if (hand->renderMode > 0
#if SHENMUE_IS_S1
        && hand->motionCacheIndex >= 0
#endif
    ) {
    HandAnimationState *const animation = &hand->animation;
    hand->previousFrameIndex = hand->frameIndex;
    HND_UpdateFingers(hand->frameIndex, animation, ((Matrix4x4 *)(g_handNodePoolPrimary)));
    Matrix4x4_Push(nullptr);
    HND_CaptureRootTransform(character, hand);
    MATRIX_CALL(RotateAroundZ_Wrapper)(0x4000);
    if (animation->side == 1 || animation->side == 3)
        MATRIX_CALL(Scale)(1.0f, 1.0f, -1.0f);

    GetMatrix(&root);
    HND_TransformJointOutputs(&root, animation->jointPositions, hand->extraMatrixPool, animation->motionDescriptor->hierarchy);
    MATRIX_CALL(Pop)(1);
    if (hand->gripTarget && animation->animationFlags)
        HND_ClassifyTargetGrip(hand);
    hand->control &= ~8U;
    if (!animation->animationFlags) {
        if (!(hand->control & 4U)) {
            int16_t sampledFrame;
            if (hand->control & 2U) {
                hand->frame -= hand->frameStep * 2.0f;
            } else {
                hand->frame = SHEN_FMA(2.0f, hand->frameStep, hand->frame);
            }
            sampledFrame = ((int16_t)(((int32_t)(hand->frame + 0.5f))));
            hand->frameIndex = sampledFrame;
            if (hand->control & 1U) {
                const int32_t length = hand->endFrame - hand->startFrame + 1;
                while (hand->frameIndex < hand->startFrame)
                    hand->frameIndex = ((int16_t)(hand->frameIndex + length));
                while (hand->frameIndex > hand->endFrame)
                    hand->frameIndex = ((int16_t)(hand->frameIndex - length));
            } else {
                if (hand->frameIndex < hand->startFrame)
                    hand->frameIndex = hand->startFrame;
                if (hand->frameIndex > hand->endFrame)
                    hand->frameIndex = hand->endFrame;
            }
            if (hand->frameIndex != sampledFrame)
                hand->frame = ((float)(hand->frameIndex));
        }
        if (hand->control & 2U) {
            if (hand->frameIndex <= hand->startFrame || hand->frameIndex > hand->previousFrameIndex)
                hand->control |= 8U;
        } else if (hand->frameIndex >= hand->endFrame || hand->frameIndex < hand->previousFrameIndex) {
            hand->control |= 8U;
        }
    }
    if (animation->animationFlags && animation->blendFrames > 0) {
        bool complete;
        int32_t joint;
        int16_t steps = animation->blendFrames / 2;
        if (steps < 1)
            steps = 1;
        animation->blendFrames = ((int16_t)(animation->blendFrames - 2));
        complete = animation->blendFrames < 1;
        if (complete)
            animation->blendFrames = 1;
        for (joint = 0; joint < 71; ++joint) {
            Vector3i step;
            int32_t difference;
            difference = animation->targetAngleDeltas[joint].x - animation->angleDeltas[joint].x;
            step.x = ((int32_t)((difference & 0x8000) ? difference | 0xffff0000 : (uint16_t)difference)) / steps;
            difference = animation->targetAngleDeltas[joint].y - animation->angleDeltas[joint].y;
            step.y = ((int32_t)((difference & 0x8000) ? difference | 0xffff0000 : (uint16_t)difference)) / steps;
            difference = animation->targetAngleDeltas[joint].z - animation->angleDeltas[joint].z;
            step.z = ((int32_t)((difference & 0x8000) ? difference | 0xffff0000 : (uint16_t)difference)) / steps;
            if (hand->gripTarget && kHandJointFingerGroups[joint] >= 0) {
                const int32_t grip = hand->fingerBlendLimits[kHandJointFingerGroups[joint]];
                if (grip < 0) {
                    step.z = 0;
                    step.y = 0;
                    step.x = 0;
                } else {
                    int32_t maximum;
                    int32_t minimum;
                    if (grip == 1)
                        maximum = 182;
                    else if (grip == 2)
                        maximum = 72;
                    else
                        maximum = 455;
                    minimum = -maximum;
                    if (step.x < 0) {
                        if (step.x < minimum)
                            step.x = minimum;
                    } else if (step.x > maximum) {
                        step.x = maximum;
                    }
                    if (step.y < 0) {
                        if (step.y < minimum)
                            step.y = minimum;
                    } else if (step.y > maximum) {
                        step.y = maximum;
                    }
                    if (step.z < 0) {
                        if (step.z < minimum)
                            step.z = minimum;
                    } else if (step.z > maximum) {
                        step.z = maximum;
                    }
                }
            }
            animation->angleDeltas[joint].x += step.x;
            animation->angleDeltas[joint].y += step.y;
            animation->angleDeltas[joint].z += step.z;
            if (!step.x && !step.y && !step.z)
                continue;
            complete = false;
        }
        if (complete) {
            animation->animationFlags &= 9U;
            animation->blendFrames = 0;
        }
    }
    if (animation->animationFlags && animation->blendFrames < 1)
        hand->control |= 8U;
    } else {
        hand->control |= 8U;
    }
}

void HND_Cleanup(Character *character, void *payload) {
    HandModelWork *const hand = ((HandModelWork *)(payload));
    HandAnimationState *const animation = &hand->animation;
#if SHENMUE_IS_S1
    int32_t index;
#endif
    if (hand->primaryRoot && animation->deformedVertices && animation->sourceVertices) {
        HLib_FreeTaskDataDefault(((TaskData *)(animation->deformedVertices)));
        ((BuiltInModel *)(hand->primaryRoot->mesh))->vertices = animation->sourceVertices;
        animation->sourceVertices = nullptr;
        animation->deformedVertices = nullptr;
    }
    if (animation->side == 1 || animation->side == 2) {
        if (hand->primaryPack && hand->primaryModelData)
            PAKF_ReleaseCharacterModel(((PackModel *)(hand->primaryModelData)));
        if (hand->secondaryPack && hand->secondaryModelData)
            PAKF_ReleaseCharacterModel(((PackModel *)(hand->secondaryModelData)));
    }
    hand->primaryRoot = nullptr;
    hand->primaryModelData = nullptr;
    hand->primaryPack = nullptr;
    hand->secondaryRoot = nullptr;
    hand->secondaryModelData = nullptr;
    hand->secondaryPack = nullptr;
    if (hand->extraMatrixPool) {
        HLib_FreeTaskDataDefault(((TaskData *)(hand->extraMatrixPool)));
        hand->extraMatrixPool = nullptr;
    }
#if SHENMUE_IS_S1
    index = hand->motionCacheIndex;
    if (index >= 0) {
        if (--g_handMotionTable[index].references <= 0) {
            if (g_handMotionTable[index].motion && !g_handMotionTable[index].borrowed)
                HLib_FreeTaskDataDefault(((TaskData *)(g_handMotionTable[index].motion)));
            g_handMotionTable[index].motion = nullptr;
            g_handMotionTable[index].borrowed = 0;
            g_handMotionTable[index].references = 0;
        }
    }
#endif
}

void HND_UpdateBodyHands(Character *character) {
    HandModelWork *hand = HND_GetLeftWork(character);
    g_handNodeLeft = hand;
    if ((g_handNodeRight = HND_GetRightWork(character)))
        hand = ((HandModelWork *)(g_handNodeRight));
#if SHENMUE_IS_S1
    if (character->model && hand && hand->previousPoseCallback)
#else
    if (character->attachmentControl && hand && hand->previousPoseCallback)
#endif
        hand->previousPoseCallback(character);
    g_handNodeRight = nullptr;
    g_handNodeLeft = nullptr;
}

void HND_UpdateArmPose(Character *character) {
    HandModelWork *hand;
    if (!(hand = HND_GetLeftWork(character)))
        hand = HND_GetRightWork(character);
    if (!hand)
        return;
    {
        Mt5Object *const root = hand->primaryRoot;
        if (root) {
            BuiltInModel *const model = ((BuiltInModel *)(root->mesh));
            HandAnimationState *const animation = &hand->animation;
            if (hand->renderMode)
                model->vertices = animation->deformedVertices;
            else
                model->vertices = animation->sourceVertices;
        }
    }
    if (hand->previousPoseCallback)
        hand->previousPoseCallback(character);
}

HandModelWork *HND_GetLeftWork(Character *character) {
    return ((HandModelWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_HNDL))));
}

HandModelWork *HND_GetRightWork(Character *character) {
    return ((HandModelWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_HNDR))));
}

void HND_CaptureRootTransform(Character *character, HandModelWork *hand) {
    HandAnimationState *const animation = &hand->animation;
    if (animation->side == 1 || animation->side == 2) {
        const int16_t face = animation->side == 1 ? 12 : 18;
        LoadMatrix(GetTransformForFACE_ForSpecificChara(character, face));
        {
        Mt5Object *const root = hand->primaryRoot;
        if (root) {
            MATRIX_CALL(preTranslate)(root->position.x, root->position.y, root->position.z);
            Matrix4x4_SetViewMatrixFromEuler(root->rotation.x, root->rotation.y, root->rotation.z);
        }
    }
    } else {
        Vector3 position;
        Vector3i rotation;
        const int16_t nodeKind = animation->side == 3 ? 13 : 8;
#if defined(SHENMUE_S1_SHC)
        UnitCurrentMatrix();
#else
        njUnitMatrix(nullptr);
#endif

        CHAR_GetLocalPosition(character, &position);
        CHAR_GetLocalRotation(character, &rotation);
        MATRIX_CALL(preTranslate)(position.x, position.y, position.z);
        Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
#if SHENMUE_IS_S1
        {
        Mt5Object *node = ((Mt5Object *)(character->model));
        for (; node; node = node->child) {
#else
        {
        Mt5Object *node = ((Mt5Object *)(character->attachmentControl));
        for (; node; node = node->child) {
#endif
            MATRIX_CALL(preTranslate)(node->position.x, node->position.y, node->position.z);
            Matrix4x4_SetViewMatrixFromEuler(node->rotation.x, node->rotation.y, node->rotation.z);
            if (node->kind == nodeKind)
                break;
        }
        }
    }
}

void HND_WalkGripGeometry(int8_t *limits, Mt5Object *node) {
    if (node->sibling)
        Matrix4x4_Push(nullptr);
    MATRIX_CALL(preTranslate)(node->position.x, node->position.y, node->position.z);
    Matrix4x4_SetViewMatrixFromEuler(node->rotation.x, node->rotation.y, node->rotation.z);
#if SHENMUE_IS_DEMO
    if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f)
#endif
        MATRIX_CALL(Scale)(node->scale.x, node->scale.y, node->scale.z);
    if (node->mesh) {
        const BuiltInModel *const model = ((const BuiltInModel *)(node->mesh));
        if (g_handGripProbeIndex + model->vertexCount < 800) {
            Matrix4x4 matrix;
            GetMatrix(&matrix);
            {
            Vector3 *const vertices = ((Vector3 *)(g_handCollisionPool)) + g_handGripProbeIndex;
            HND_TransformGripVertices(&matrix, model->vertices, vertices, model->vertexCount);
            HND_ClassifyGripPolygons(limits, ((const int16_t *)(model->polygons)), vertices, g_handFingerProbes);
        }
        }
        g_handGripProbeIndex = ((int16_t)(g_handGripProbeIndex + model->vertexCount));
    }
    if (node->child)
        HND_WalkGripGeometry(limits, node->child);
    if (node->mesh)
        g_handGripProbeIndex = ((int16_t)(g_handGripProbeIndex - ((BuiltInModel *)(node->mesh))->vertexCount));
    if (node->sibling) {
        MATRIX_CALL(Pop)(1);
        HND_WalkGripGeometry(limits, node->sibling);
    }
}

void HND_ClassifyTargetGrip(HandModelWork *hand) {
    int32_t index;
    Vector3 position;
#if SHENMUE_IS_S1
    Vector3 scale;
    Vector3i *angles;
#endif
    Vector3i rotation;
    for (index = 0; index < 5; ++index)
        if (hand->fingerBlendLimits[index] > 0)
            hand->fingerBlendLimits[index] = 0;
    Matrix4x4_Push(nullptr);
#if SHENMUE_IS_S1
    UnitCurrentMatrix();
    CHAR_GetPosition(hand->gripTarget, &position);
    angles = &rotation;
    CHAR_GetWorldRotation(hand->gripTarget, angles);
    CHAR_GetScale(hand->gripTarget, &scale);
    MATRIX_CALL(preTranslate)(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
    MATRIX_CALL(Scale)(scale.x, scale.y, scale.z);
    g_handGripProbeIndex = 0;
    {
    Mt5Object *const model = ((Mt5Object *)(hand->gripTarget->model));
    if (!model) {
        float margin;
        float x;
        float y;
        float z;
        float radius;
        int32_t finger;
        GetTranslation(&position);
        margin = 0.0019999999f;
        for (finger = 0; finger < 5; ++finger) {
            x = position.x - g_handFingerProbes[finger].start.position.x;
            y = position.y - g_handFingerProbes[finger].start.position.y;
            z = position.z - g_handFingerProbes[finger].start.position.z;
            radius = g_handFingerProbes[finger].start.radius + margin;
            if (radius * radius > SHEN_FMA(z, z, SHEN_FMA(x, x, y * y)))
                hand->fingerBlendLimits[finger] = -1;
        }
    } else {
        HND_WalkGripGeometry(hand->fingerBlendLimits, model);
    }
#else
    njUnitMatrix(nullptr);
    CHAR_GetLocalPosition(hand->gripTarget, &position);
    CHAR_GetLocalRotation(hand->gripTarget, &rotation);
    MATRIX_CALL(preTranslate)(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
    g_handGripProbeIndex = 0;
    {
    Mt5Object *const model = ((Mt5Object *)(hand->gripTarget->attachmentControl));
    if (model)
        HND_WalkGripGeometry(hand->fingerBlendLimits, model);
#endif
    MATRIX_CALL(Pop)(1);
}
}

void HND_InitializeWork(HandModelWork *hand) {
    int32_t index;
    hand->primaryRoot = nullptr;
    hand->primaryPack = nullptr;
    hand->primaryModelData = nullptr;
    hand->secondaryRoot = nullptr;
    hand->secondaryPack = nullptr;
    hand->secondaryModelData = nullptr;
    hand->extraMatrixPool = nullptr;
    hand->gripTarget = nullptr;
    for (index = 0; index < 16; ++index)
        hand->fingerBlendLimits[index] = 0;
    hand->renderMode = 0;
    hand->frameIndex = 0;
    hand->previousFrameIndex = 0;
    hand->startFrame = 0;
    hand->endFrame = 0;
    hand->control = 8;
    hand->alternateModelEnabled = 0;
    hand->playbackMode = 1;
    hand->activeMotionRecord = nullptr;
#if SHENMUE_IS_S1
    hand->animation.motionDescriptor = nullptr;
#endif
    hand->animation.sequenceDuration = 0;
    hand->animation.jointCount = 0;
    hand->animation.animationCurves = nullptr;
    hand->animation.sourceVertices = nullptr;
    hand->animation.deformedVertices = nullptr;
    hand->animation.animationFlags = 0;
    hand->animation.blendFrames = 0;
    hand->frame = 0.0f;
    hand->frameStep = 0.0f;
}

void HND_ResetMotion(HandModelWork *hand, int8_t mode, int16_t sequenceId, uint8_t playbackMode) {
    if ((hand->primaryRoot && mode >= 0) || (hand->secondaryRoot && mode <= 0)) {
        hand->renderMode = mode;
        hand->playbackMode = playbackMode;
        HND_SetNewData(hand, sequenceId, 0, 0, 0, 1, 1.0f, 0);
    }
}

void HND_GetRootRotation(HandModelWork *hand, Vector3i *rotation) {
    int32_t *const y = &rotation->y;
    int32_t *const z = &rotation->z;
    Mt5Object *const root = hand->primaryRoot;
    if (!root) {
        rotation->x = *y = *z = 0;
    } else {
        rotation->x = root->rotation.x;
        *y = root->rotation.y;
        *z = root->rotation.z;
    }
}

void HND_SetRootRotation(HandModelWork *hand, int32_t x, int32_t y, int32_t z) {
    Mt5Object *root;
    if ((root = hand->primaryRoot)) {
        root->rotation.x = x;
        root->rotation.y = y;
        root->rotation.z = z;
    }
}

void HND_SetNewData(HandModelWork *hand, int16_t sequenceId, int16_t startFrame, int16_t endFrame, int16_t initialFrame, uint8_t control, float frameStep,
    int16_t blendFrames) {
    HandMotionAllocation *allocation;
    HandAnimationState *const animation = &hand->animation;
    startFrame = ((int16_t)(startFrame - 1));
    endFrame = ((int16_t)(endFrame - 1));
    initialFrame = ((int16_t)(initialFrame - 1));
    hand->control = control & 0xf7U;
    for (allocation = g_handMotionRoot.next; allocation; allocation = allocation->next) {
        if (sequenceId >= allocation->firstSequence && sequenceId <= allocation->lastSequence)
            break;
    }
    if (allocation) {
        HandMotionSequence *const record = ((HandMotionSequence *)(((const uintptr_t *)(allocation->data))[sequenceId - allocation->firstSequence + 1]));
        hand->activeMotionRecord = record;
        animation->sequenceDuration = record->duration;
        animation->jointCount = ((int16_t)(record->jointCount));
        animation->animationCurves = ((const HandFingerCurveSet *)(record + 1));
    } else {
        hand->activeMotionRecord = nullptr;
        animation->sequenceDuration = 0;
        animation->jointCount = 0;
        animation->animationCurves = nullptr;
    }
    if (startFrame < 0) {
        hand->startFrame = 0;
    } else {
        hand->startFrame = startFrame;
        if (startFrame >= ((int32_t)(animation->sequenceDuration)))
            hand->startFrame = ((int16_t)(animation->sequenceDuration - 1U));
    }
    hand->endFrame = endFrame;
    if (endFrame >= ((int32_t)(animation->sequenceDuration)) || endFrame < 0)
        hand->endFrame = ((int16_t)(animation->sequenceDuration - 1U));
    if (hand->startFrame > hand->endFrame)
        hand->startFrame = hand->endFrame = 0;
    hand->frameIndex = initialFrame;
    if (initialFrame < hand->startFrame || initialFrame > hand->endFrame) {
        if (hand->control & 2U)
            hand->frameIndex = hand->endFrame;
        else
            hand->frameIndex = hand->startFrame;
    }
    hand->previousFrameIndex = hand->frameIndex;
    hand->frame = ((float)(hand->frameIndex));
    if (frameStep > 0.0f)
        hand->frameStep = frameStep;
    animation->animationFlags = 0;
    animation->blendFrames = blendFrames;
    if (blendFrames > 0) {
        animation->animationFlags = 2;
        HND_SetTargetFrame(hand->frameIndex, animation, (Matrix4x4 *)g_handNodePoolPrimary);
    }
    hand->gripTarget = nullptr;
}

int32_t HND_IsPlaybackComplete(HandModelWork *hand) {
    return (int8_t)hand->control & 8 ? 1 : 0;
}

void HND_SetControlFlags(HandModelWork *hand, int16_t enabled, uint8_t mask) {
    uint16_t changed;
    const uint16_t previousReverse = hand->control & 2U;
    if (enabled)
        hand->control |= mask;
    else
        hand->control &= ~mask;
    changed = false;
    if ((hand->control & 2U) && !previousReverse && hand->frameIndex <= hand->startFrame) {
        hand->frameIndex = hand->endFrame;
        changed = true;
    }
    if (!(hand->control & 2U) && previousReverse && hand->frameIndex >= hand->endFrame) {
        hand->frameIndex = hand->startFrame;
        changed = true;
    }
    if (changed) {
        hand->previousFrameIndex = hand->frameIndex;
        hand->frame = ((float)(hand->frameIndex));
    }
}

void HND_SetFrameStep(HandModelWork *hand, float rate) {
    if (rate > 0.0f)
        hand->frameStep = rate;
}

void HND_GetJointPosition(HandModelWork *hand, int32_t joint, Vector3 *position) {
    const Vector3 *const source = &hand->animation.jointPositions[kHandPositionJointIndices[joint]];
    position->x = source->x;
    position->y = source->y;
    position->z = source->z;
}

void HND_SetJointAngles(HandModelWork *hand, const Vector3i *angles, int16_t blendFrames) {
    HandAnimationState *const animation = &hand->animation;
    Vector3i *delta;
    const int16_t *index;
    int32_t joint;
    animation->animationFlags = 1;
    delta = animation->targetAngleDeltas;
    joint = 71;
    do {
        delta->z = 0;
        delta->y = 0;
        delta->x = 0;
        ++delta;
    } while (--joint);
    index = kHandPoseJointIndices;
    for (joint = 0; joint < 19; ++joint, ++angles) {
        delta = &animation->targetAngleDeltas[*index++];
        delta->x = angles->x;
        delta->y = angles->y;
        delta->z = angles->z;
    }
    animation->blendFrames = blendFrames;
    if (blendFrames < 1)
        animation->blendFrames = 1;
}

#if SHENMUE_IS_S1

void HND_SetJointAnglesDegrees(HandModelWork *hand, SHEN_CONST int8_t *angles, float blendFrames) {
    HandAnimationState *const animation = &hand->animation;
    Vector3i *delta;
    int32_t joint;
    animation->animationFlags = 1;
    delta = animation->targetAngleDeltas;
    for (joint = 71; joint; --joint) {
        delta->x = delta->y = delta->z = 0;
        ++delta;
    }
    for (joint = 0; joint < 19; ++joint) {
        delta = &animation->targetAngleDeltas[kHandPoseJointIndices[joint]];
        delta->x = (((int32_t)(*angles++)) * 8192) / 45;
        delta->y = (((int32_t)(*angles++)) * 8192) / 45;
        delta->z = (((int32_t)(*angles++)) * 8192) / 45;
    }
    if ((animation->blendFrames = (int16_t)(int32_t)blendFrames) < 1)
        animation->blendFrames = 1;
}

#endif

int32_t HND_GetFrame(HandModelWork *hand) {
    return hand->animation.animationFlags ? -hand->animation.blendFrames : hand->frameIndex + 1;
}

void HND_SetGripTarget(HandModelWork *hand, Character *target) {
    hand->gripTarget = target;
    if (!target) {
        int32_t index;
        for (index = 0; index < 16; ++index)
            hand->fingerBlendLimits[index] = 0;
    }
}

Matrix4x4 *HND_GetJointMatrices(Character *character, int32_t side) {
    HandModelWork *hand;
    if (side == 1 || side == 3)
        hand = HND_GetLeftWork(character);
    else
        hand = HND_GetRightWork(character);
    if (hand)
        return hand->extraMatrixPool;
    return nullptr;
}

int32_t HND_LoadOneModel(Character *character, HandModelWork *hand) {
    int32_t result;
    PackSlot *pack;
    HandAnimationState *animation;
    if (PACK_IsCacheEnabled())
        pack = PACK_GetReadyPack();
    else
        pack = nullptr;
    animation = &hand->animation;
    result = 2;
    if (!hand->primaryRoot && !hand->secondaryRoot) {
        animation->vertexCount = 0;
        animation->sourceVertices = nullptr;
        animation->deformedVertices = nullptr;
        if (animation->side == 3 || animation->side == 4) {
            const int32_t nodeKind = animation->side == 3 ? 13 : 8;
#if SHENMUE_IS_S1
            for (hand->primaryRoot = ((Mt5Object *)(character->model)); hand->primaryRoot; hand->primaryRoot = hand->primaryRoot->child)
#else
            for (hand->primaryRoot = ((Mt5Object *)(character->attachmentControl)); hand->primaryRoot; hand->primaryRoot = hand->primaryRoot->child)
#endif
                if (hand->primaryRoot->kind == nodeKind)
                    break;
        } else {
            char directory[32];
            char filename[16];
            PackModel *model;
            sprintf(directory, "scene/%02d/model/hand", ((int)(g_sceneId)));
            strcpy(filename, hand->filename);
#if SHENMUE_IS_S1
            if ((model = FindBuiltInCharacterModel(filename)) != nullptr ||
                (pack && (model = PACK_FindCharacterModel(pack, filename)) != nullptr)) {
                hand->primaryPack = nullptr;
                hand->primaryModelData = model;
            } else {
                hand->primaryPack = ReadFile(directory, filename, SHEN_NAME_VALUE(RESOURCE_HAND));
                hand->primaryModelData = PAKF_ReadStandalone(((PakChunkHeader *)(hand->primaryPack)));
            }
            if (hand->primaryModelData)
                hand->primaryRoot = ((Mt5Object *)(((PackModel *)(hand->primaryModelData))->model));
            if (hand->alternateModelEnabled) {
                filename[4] = 'X';
                if ((model = FindBuiltInCharacterModel(filename)) != nullptr ||
                    (pack && (model = PACK_FindCharacterModel(pack, filename)) != nullptr)) {
                    hand->secondaryPack = nullptr;
                    hand->secondaryModelData = model;
                } else {
                    hand->secondaryPack = ReadFile(directory, filename, SHEN_NAME_VALUE(HAND_ALTERNATE_MODEL));
                    hand->secondaryModelData = PAKF_ReadStandalone(((PakChunkHeader *)(hand->secondaryPack)));
                }
                if (hand->secondaryModelData)
                    hand->secondaryRoot = ((Mt5Object *)(((PackModel *)(hand->secondaryModelData))->model));
            }
#else
            if (!pack) {
                hand->primaryPack = ReadFile(directory, filename, SHEN_NAME_VALUE(RESOURCE_HAND));
                model = PAKF_ReadStandalone(((PakChunkHeader *)(hand->primaryPack)));
            } else {
                hand->primaryPack = nullptr;
                model = PACK_FindModel(pack, filename);
            }
            hand->primaryModelData = model;
            if (model)
                hand->primaryRoot = ((Mt5Object *)(model->model));
            if (hand->alternateModelEnabled) {
                filename[4] = 'X';
                if (!pack) {
                    hand->secondaryPack = ReadFile(directory, filename, RESOURCE_HAND);
                    model = PAKF_ReadStandalone(((PakChunkHeader *)(hand->secondaryPack)));
                } else {
                    hand->secondaryPack = nullptr;
                    model = PACK_FindModel(pack, filename);
                }
                hand->secondaryModelData = model;
                if (model)
                    hand->secondaryRoot = ((Mt5Object *)(model->model));
            }
#endif
        }
        if (hand->primaryRoot && hand->primaryRoot->mesh) {
            animation->vertexCount = ((int16_t)(((const BuiltInModel *)(hand->primaryRoot->mesh))->vertexCount));
            animation->sourceVertices = ((const BuiltInModel *)(hand->primaryRoot->mesh))->vertices;
            animation->deformedVertices = ((BuiltInModelVertex *)(
#if SHENMUE_IS_S1
                HLib_AllocHeapMemBlock(animation->vertexCount * sizeof(BuiltInModelVertex), SHEN_NAME_VALUE(HAND_DEFORMED_VERTICES))));
#else
                HLib_AllocHeapMemBlock(animation->vertexCount * sizeof(BuiltInModelVertex), RESOURCE_HAND)));
#endif
            if (animation->sourceVertices && animation->deformedVertices)
                result = 1;
        }
    }
    if (animation->vertexCount > 0 && animation->sourceVertices && animation->deformedVertices) {
        int32_t index;
        const BuiltInModelVertex *source = animation->sourceVertices;
        BuiltInModelVertex *deformed = animation->deformedVertices;
        for (index = 0; index < animation->vertexCount; ++index)
            *deformed++ = *source++;
    }
    HND_ResetMotion(hand, 0, 0, 1);
    HND_SetRootRotation(hand, 0, 0, 0);
    return result;
}

int32_t HND_LoadModels(Character *character) {
    int32_t result = 0;
    HandModelWork *hand = HND_GetLeftWork(character);
#if SHENMUE_IS_S1
    if (hand && hand->motionCacheIndex >= 0)
        result = HND_LoadOneModel(character, hand);
#else
    if (hand && hand->animation.motionDescriptor)
        result = HND_LoadOneModel(character, hand);
#endif
    hand = HND_GetRightWork(character);
#if SHENMUE_IS_S1
    if (hand && hand->motionCacheIndex >= 0)
        result = HND_LoadOneModel(character, hand);
#else
    if (hand && hand->animation.motionDescriptor)
        result = HND_LoadOneModel(character, hand);
#endif
    return result;
}

int32_t HND_ReleaseOneModel(Character *unused0, HandModelWork *hand) {
    int32_t result;
    HandAnimationState *animation;
    HND_ResetMotion(hand, 0, 0, 1);
    HND_SetRootRotation(hand, 0, 0, 0);
#if SHENMUE_IS_S1
    if (!memcmp(hand->filename, "YKB", 3))
        return 1;
#endif
    animation = &hand->animation;
    result = 2;
    if (hand->primaryRoot) {
        result = 1;
        if (animation->deformedVertices && animation->sourceVertices) {
            HLib_FreeTaskDataDefault(((TaskData *)(animation->deformedVertices)));
            ((BuiltInModel *)(hand->primaryRoot->mesh))->vertices = animation->sourceVertices;
            animation->sourceVertices = nullptr;
            animation->deformedVertices = nullptr;
        }
        if ((animation->side == 1 || animation->side == 2) && hand->primaryPack && hand->primaryModelData)
            PAKF_ReleaseCharacterModel(((PackModel *)(hand->primaryModelData)));
    }
    hand->primaryRoot = nullptr;
    hand->primaryModelData = nullptr;
    hand->primaryPack = nullptr;
    if (hand->secondaryRoot && hand->secondaryPack && hand->secondaryModelData)
        PAKF_ReleaseCharacterModel(((PackModel *)(hand->secondaryModelData)));
    hand->secondaryRoot = nullptr;
    hand->secondaryModelData = nullptr;
    hand->secondaryPack = nullptr;
    return result;
}

int32_t HND_ReleaseModels(Character *character) {
    int32_t result = 0;
    HandModelWork *hand = HND_GetLeftWork(character);
    if (hand)
        result = HND_ReleaseOneModel(character, hand);
    hand = HND_GetRightWork(character);
    if (hand)
        result = HND_ReleaseOneModel(character, hand);
    return result;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int16_t kHandPoseJointIndices[19] = {31, 30, 29, 35, 34, 33, 32, 39, 38, 37, 36, 43, 42, 41, 40, 47, 46, 45, 44};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int16_t kHandPositionJointIndices[19] = {52, 51, 50, 56, 55, 54, 53, 60, 59, 58, 57, 64, 63, 62, 61, 68, 67, 66, 65};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int16_t kHandJointFingerGroups[71] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1};
#endif
