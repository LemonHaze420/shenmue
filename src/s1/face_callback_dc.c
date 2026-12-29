#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/face_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/motion_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/kuti_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/motion_registry_dc.h"
#endif
#include <string.h>
#include <strings.h>
#if SHENMUE_IS_S1
#include "s1/task/pack_retail_dc.h"
#if defined(SHENMUE_S1_SHC)
#include "platform/dc/simm_dc.h"
#define FACE_SELECT_MODEL(prefix) \
    do { \
        if (SIMM_CompareNames(face->faceName, prefix "_F.MT5")) { \
            strcpy(face->faceName, prefix "_F.MT5"); \
            strcpy(face->faceTableName, prefix "_FTBL.BIN"); \
            facemot(face); \
        } \
    } while (0)
#else
#define FACE_SELECT_MODEL(prefix) \
    do { \
        modelName = prefix "_F.MT5"; \
        tableName = prefix "_FTBL.BIN"; \
    } while (0)
#endif
#endif

void FACE_Callback(Character *character, void *payload) {
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    register FaceWork *face = (FaceWork *)payload;
#else
#if SHENMUE_IS_S1
    char *modelName;
    char *tableName;
#endif
    FaceWork *const face = ((FaceWork *)(payload));
#endif
    register FaceClipControllerState *clip;
#if SHENMUE_IS_S1
    enum { emptyDialogueSlot = 0x81 };
#else
    enum { emptyDialogueSlot = 0x101 };
#endif
#if SHENMUE_IS_S1
#if !defined(SHENMUE_S1_SHC)
    modelName = nullptr;
    tableName = nullptr;
#endif
    switch (IMGM_GetSelectedModelName(character) & 0x00ffffffU) {
    case SHEN_NAME4('Y', 'K', 'B', '\0'):
    case SHEN_NAME4('Y', 'K', 'C', '\0'):
    case SHEN_NAME4('Y', 'K', 'E', '\0'):
        FACE_SELECT_MODEL("YKB");
        break;
    case SHEN_NAME4('Y', 'K', 'D', '\0'):
    case SHEN_NAME4('Y', 'K', 'F', '\0'):
        FACE_SELECT_MODEL("YKD");
        break;
    case SHEN_NAME4('F', 'U', 'B', '\0'):
    case SHEN_NAME4('F', 'U', 'K', '\0'):
        FACE_SELECT_MODEL("FUK");
        break;
    case SHEN_NAME4('F', 'U', 'C', '\0'):
    case SHEN_NAME4('F', 'U', 'D', '\0'):
        FACE_SELECT_MODEL("FUC");
        break;
    }
#undef FACE_SELECT_MODEL
#if !defined(SHENMUE_S1_SHC)
    if (modelName && strcasecmp(face->faceName, modelName)) {
        strcpy(face->faceName, modelName);
        strcpy(face->faceTableName, tableName);
        facemot(face);
    }
#endif
    if (face->eyeMode && face->model && g_faceModelCache[face->cacheIndex].modelRoot != face->model)
        face->eyeMode = 0;
    if (face->eyeMode && face->model && g_faceModelCache[face->cacheIndex].modelRoot == face->model)
#else
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo == character) {
        if (IMGM_GetSelectedModelName(character) == SHEN_NAME4('M', 'D', 'K', 'Y')) {
            if (!g_faceFlags) {
                g_faceFlags = 1;
                strcpy(face->faceName, g_defaultFaceModelNames[1]);
                strcpy(face->faceTableName, g_defaultFaceTableNames[1]);
                facemot(face);
            }
        } else if (g_faceFlags) {
            g_faceFlags = 0;
            strcpy(face->faceName, g_defaultFaceModelNames[0]);
            strcpy(face->faceTableName, g_defaultFaceTableNames[0]);
            facemot(face);
        }
    }
    if (!face->eyeMode || !face->model)
        return;
#endif
    {
        register FaceLookState *look = (FaceLookState *)&face->u;
        clip = ((FaceClipControllerState *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLIP))));
        switch (look->lookFlags & 0x7fU) {
        case 2:
            FACE_ComputeLookTarget(character, look);
            break;
        case 1:
            if (g_activeDialogueSlot == emptyDialogueSlot) {
                face->dialogueSlot = emptyDialogueSlot;
            } else if (face->dialogueSlot != g_activeDialogueSlot) {
                face->dialogueSlot = g_activeDialogueSlot;
                if (g_activeDialogueSlot != clip->characterSlot)
                    FACE_SetLookTarget(character, &g_activeDialoguePosition, 8, 1);
            } else {
                FACE_ComputeLookTarget(character, look);
            }
            break;
        }
        if (look->lookFlags & 0x80U)
            FACE_AdvanceLookAtState(look);
        switch (look->blink.state) {
        case 0:
            if (!look->blink.dirty) {
                if (!look->blink.shape) {
                    look->blink.frame = ((int16_t)(((uint16_t)(look->blink.frame)) + 1U));
                    if (look->blink.frame >= look->blink.interval) {
                        look->blink.interval = ((int16_t)((RandomInt() & 3U) * 10U + 60U));
                        look->blink.frame = 0;
                    }
                }
                if (!look->blink.frame) {
                    look->blink.dirty = 1;
                    look->blink.shape = (look->blink.shape + 1U) & 1U;
                    look->blink.duration = look->blink.shape ? 2 : 4;
                }
            }
            break;
        case 1:
            look->blink.state = 4;
            look->blink.dirty = 1;
            look->blink.shape = 1;
            break;
        case 2:
            look->blink.state = 4;
            look->blink.dirty = 1;
            look->blink.shape = 0;
            break;
        case 3:
            look->blink.state = 5;
            look->blink.dirty = 1;
            look->blink.shape = 1;
            break;
        }
        if (clip->faceMorphPending == 1 || look->blink.dirty == 1) {
#if !SHENMUE_IS_S1
            const FaceMotionStartupProgram *program;
#endif
            int32_t eyeFrame;
            int32_t mouthFrame;
            g_faceCalcContext.channelRigs = ((FtblChannelRigRecord *)(g_faceTableBindings[face->cacheIndex][0]));
#if SHENMUE_IS_S1
            g_faceCalcContext.program = (const SHEN_BYTE *)g_faceMotionPrograms[face->programIndex].program;
            g_faceCalcContext.eyeChannels = g_faceMotionPrograms[face->programIndex].eyeChannels;
            g_faceCalcContext.mouthChannels = g_faceMotionPrograms[face->programIndex].mouthChannels;
#else
            program = g_faceHighPolyMapChunk ? &(g_faceMapMotionPrograms[face->programIndex]) : &(g_faceMotionPrograms[face->programIndex]);
            g_faceCalcContext.program = ((const SHEN_BYTE *)(program->program));
            g_faceCalcContext.eyeChannels = program->eyeChannels;
            g_faceCalcContext.mouthChannels = program->mouthChannels;
#endif
            g_faceCalcContext.blendFrameCount = 12;
            face->frameCount = 4;
            eyeFrame = face->eyeFrame + (look->blink.shape ? look->retained0c : look->retained0a);
            mouthFrame = face->eyeFrame + (clip->alternatingShape ? clip->visemeIndex : clip->reserved1a);
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
            FACE_Calc(eyeFrame, mouthFrame, &face->channelRigs, &g_faceCalcContext, g_faceRestPositions[face->cacheIndex], g_faceEyePassPositions);
            FACE_PrecomputeBlendDeltasForVariant(&face->channelRigs, &look->blink, clip, &g_faceBlendStates[face->cacheIndex]);
#else
            FACE_Calc(eyeFrame, mouthFrame, face, &g_faceCalcContext, g_faceRestPositions[face->cacheIndex]);
            FACE_PrecomputeBlendDeltasForVariant(face, clip, ((int8_t)(look->blink.mode)));
#endif
        }
        if (
#if SHENMUE_IS_S1
            g_faceBlendStates[face->cacheIndex].vertices &&
#endif
            (look->blink.dirty == 2 || clip->faceMorphPending == 2)) {
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
            const uint8_t result = FACE_AccumulateOrFinalizeBlends(&face->channelRigs, &look->blink, clip, &g_faceBlendStates[face->cacheIndex]);
#else
            const uint8_t result = FACE_AccumulateOrFinalizeBlends(face, clip, &g_faceBlendStates[face->cacheIndex]);
#endif
            if (result & 1U)
                clip->faceMorphPending = 0;
            if (result & 2U)
                look->blink.dirty = ((int8_t)(look->blink.mode)) > 1 ? 3 : 0;
        }
    }
#if SHENMUE_IS_S1
    else {
#if defined(SHENMUE_S1_SHC)
        FaceBlinkControl *blink = &face->u.blink;
        clip = (FaceClipControllerState *)GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLIP));
        blink->dirty = 0;
#else
        face->u.u.blinkDirty = 0;
        clip = (FaceClipControllerState *)GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLIP));
#endif
        clip->faceMorphPending = 0;
    }
#endif
}

void FACE_SetLookTarget(Character *character, const Vector3 *target, int16_t frames, uint8_t mode) {
    FaceWork *face;
    FaceLookState *look;
    if (!character)
        return;
    face = ((FaceWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FACE))));
    if (!face)
        return;
    look = (FaceLookState *)&face->u;
    look->lookFlags = mode | 0x80U;
    look->lookBlendFrames = frames;
    look->lookBlendFrame = 0;
    look->lookTarget.x = target->x;
    look->lookTarget.y = target->y;
    look->lookTarget.z = target->z;
    if (!mode) {
        look->lookFlags = 0x80;
        look->lookTarget.x = 0.0f;
        look->lookTarget.y = 0.0f;
        look->lookTarget.z = 0.0f;
        look->leftEyeTargetYaw = 0;
        look->leftEyeTargetRoll = 0;
        look->rightEyeTargetYaw = 0;
        look->rightEyeTargetRoll = 0;
    }
    FACE_ComputeLookTarget(character, look);
}

void FACE_ComputeLookTarget(Character *character, FaceLookState *look) {
    int32_t frames;
#if SHENMUE_IS_S1
    if (!character || !look)
        return;
    if (!GetTransformForFACE_ForSpecificChara(character, 5) || !look->leftEye)
        return;
#else
    if (!look)
        return;
    if (!GetTransformForFACE_ForSpecificChara(character, 5))
        return;
#endif
    if (look->lookFlags & 0x7fU) {
        Vector3 delta;
        Vector3 target;
        Vector3 eye;
        Vector3 translated;
#if MATCHING
        Mt5Object *volatile eyeNode;
#else
        Mt5Object *eyeNode;
#endif
        Vector3 *position;
        Vector3 *targetPointer;
        Vector3 *deltaPointer;
        int32_t anchorYaw;
        eyeNode = look->leftEye;
        Matrix4x4_Push(nullptr);
        LoadMatrix(GetTransformForFACE_ForSpecificChara(character, 5));
        GetTranslation(&eye);
        position = &eyeNode->position;
        Matrix4x4_preTranslate(position->x, position->y, position->z);
        GetTranslation(&translated);
        Matrix4x4_Pop(1);
        eye.y = translated.y;
        anchorYaw = MOTI_GetNodeYaw(5, MOTN_getMOTM(character));
        targetPointer = &target;
        deltaPointer = &delta;
        anchorYaw = -anchorYaw;
        targetPointer->x = look->lookTarget.x;
        targetPointer->y = look->lookTarget.y;
        targetPointer->z = look->lookTarget.z;
        deltaPointer->y = eye.y - targetPointer->y;
        deltaPointer->z = targetPointer->z - eye.z < 0.0f ? eye.z - targetPointer->z : targetPointer->z - eye.z;
#if SHENMUE_IS_S1
        look->leftEyeTargetYaw = ((int32_t)(ArcTan2Fixed(deltaPointer->y, deltaPointer->z)));
        look->rightEyeTargetYaw = ((int32_t)(ArcTan2Fixed(deltaPointer->y, deltaPointer->z)));
#else
        look->leftEyeTargetYaw = Shenmue_Atan2Fixed(deltaPointer->y, deltaPointer->z);
        look->rightEyeTargetYaw = Shenmue_Atan2Fixed(deltaPointer->y, deltaPointer->z);
#endif
        deltaPointer->x = targetPointer->x - eye.x;
        deltaPointer->z = targetPointer->z - eye.z;
#if SHENMUE_IS_S1
        look->leftEyeTargetRoll = Shenmue_Atan2NegatedFixed(deltaPointer->x, deltaPointer->z) + anchorYaw;
        look->rightEyeTargetRoll = anchorYaw + Shenmue_Atan2NegatedFixed(deltaPointer->x, deltaPointer->z);
#else
        look->leftEyeTargetRoll = Shenmue_Atan2Fixed(-deltaPointer->x, -deltaPointer->z) + anchorYaw;
        look->rightEyeTargetRoll = anchorYaw + Shenmue_Atan2Fixed(-deltaPointer->x, -deltaPointer->z);
#endif
        look->leftEyeTargetRoll &= 0xffff;
        look->rightEyeTargetRoll &= 0xffff;
    }
    frames = look->lookBlendFrames - look->lookBlendFrame;
#if SHENMUE_IS_S1
    if (((int16_t)(frames)) < 1)
#else
    if (!((int16_t)(frames)))
#endif
        frames = 1;
    if (look->leftEyeTargetYaw & 0x8000) {
        look->leftEyeTargetYaw |= ((int32_t)(0xffff0000U));
        look->rightEyeTargetYaw |= ((int32_t)(0xffff0000U));
    }
    if (look->leftEyeTargetRoll & 0x8000)
        look->leftEyeTargetRoll |= ((int32_t)(0xffff0000U));
    if (look->rightEyeTargetRoll & 0x8000)
        look->rightEyeTargetRoll |= ((int32_t)(0xffff0000U));
    if (look->leftEyeTargetYaw > look->pitchLimits[0]) {
        look->leftEyeTargetYaw = look->pitchLimits[0];
        look->rightEyeTargetYaw = look->pitchLimits[0];
    } else if (look->leftEyeTargetYaw < look->pitchLimits[1]) {
        look->leftEyeTargetYaw = look->pitchLimits[1];
        look->rightEyeTargetYaw = look->pitchLimits[1];
    }
    if (look->leftEyeTargetRoll > look->leftYawMaximum)
        look->leftEyeTargetRoll = look->leftYawMaximum;
    else if (look->leftEyeTargetRoll < look->leftYawMinimum)
        look->leftEyeTargetRoll = look->leftYawMinimum;
    if (look->rightEyeTargetRoll > look->rightYawMaximum)
        look->rightEyeTargetRoll = look->rightYawMaximum;
    else if (look->rightEyeTargetRoll < look->rightYawMinimum)
        look->rightEyeTargetRoll = look->rightYawMinimum;
    look->leftEyeYawStep = (look->leftEyeTargetYaw - look->leftEyeYaw) / ((int16_t)(frames));
    look->leftEyeRollStep = (look->leftEyeTargetRoll - look->leftEyeRoll) / ((int16_t)(frames));
    look->rightEyeYawStep = (look->rightEyeTargetYaw - look->rightEyeYaw) / ((int16_t)(frames));
    look->rightEyeRollStep = (look->rightEyeTargetRoll - look->rightEyeRoll) / ((int16_t)(frames));
}

void FACE_AdvanceLookAtState(FaceLookState *look) {
    if (++look->lookBlendFrame <= look->lookBlendFrames) {
        look->leftEyeYaw = ((int32_t)(((uint32_t)(look->leftEyeYaw)) + look->leftEyeYawStep));
        look->leftEyeRoll = ((int32_t)(((uint32_t)(look->leftEyeRoll)) + look->leftEyeRollStep));
        look->rightEyeYaw = ((int32_t)(((uint32_t)(look->rightEyeYaw)) + look->rightEyeYawStep));
        look->rightEyeRoll = ((int32_t)(((uint32_t)(look->rightEyeRoll)) + look->rightEyeRollStep));
    } else {
        if ((look->lookFlags & 0x7fU) != 2)
            look->lookFlags &= 0x7fU;
        look->lookBlendFrame = look->lookBlendFrames;
        look->leftEyeYaw = look->leftEyeTargetYaw;
        look->leftEyeRoll = look->leftEyeTargetRoll;
        look->rightEyeYaw = look->rightEyeTargetYaw;
        look->rightEyeRoll = look->rightEyeTargetRoll;
    }
    if (g_faceLookLimitFlag & 1U) {
        if (look->leftEyeYaw > look->pitchLimits[0]) {
            look->leftEyeYaw = look->pitchLimits[0];
            look->rightEyeYaw = look->pitchLimits[0];
        } else if (look->leftEyeYaw < look->pitchLimits[1]) {
            look->leftEyeYaw = look->pitchLimits[1];
            look->rightEyeYaw = look->pitchLimits[1];
        }
        if (look->leftEyeRoll > look->leftYawMaximum)
            look->leftEyeRoll = look->leftYawMaximum;
        else if (look->leftEyeRoll < look->leftYawMinimum)
            look->leftEyeRoll = look->leftYawMinimum;
        if (look->rightEyeRoll > look->rightYawMaximum)
            look->rightEyeRoll = look->rightYawMaximum;
        else if (look->rightEyeRoll < look->rightYawMinimum)
            look->rightEyeRoll = look->rightYawMinimum;
    }
}

#if SHENMUE_IS_S1
static const char kDefaultFaceTable[] = "YKB_FTBL.BIN";
#endif

Mt5Object *FACE_FindModelNode(Mt5Object *node, int32_t kind) {
    Mt5Object *found;
    if (node->kind == (int16_t)kind)
        return node;
    if (node->child) {
        found = FACE_FindModelNode(node->child, kind);
        if (found->kind == (int16_t)kind)
            return found;
    }
    if (node->sibling) {
        found = FACE_FindModelNode(node->sibling, kind);
        if (found->kind == (int16_t)kind)
            return found;
    }
    return node;
}

void FACE_ReleaseTableBindings(int32_t cacheIndex, uint8_t releaseAllocation) {
    uint32_t *bindings;
    if (g_faceTableFiles[((uint8_t)(cacheIndex))]) {
        if (releaseAllocation) {
#if SHENMUE_IS_S1
            HLib_DisableTokenCheck(g_faceTableFiles[((uint8_t)(cacheIndex))]);
            HLib_FreeTaskDataDefault(((TaskData *)(g_faceTableFiles[((uint8_t)(cacheIndex))])));
#else
            UNFO_FreeMemory(g_faceTableFiles[(uint8_t)cacheIndex]);
#endif
        }
        g_faceTableFiles[((uint8_t)(cacheIndex))] = nullptr;
        bindings = ((uint32_t *)(((SHEN_BYTE *)(g_faceTableBindings)) + ((uint8_t)(((uint32_t)(cacheIndex)) * 20U))));
        bindings[0] = 0;
        bindings[1] = 0;
        bindings[2] = 0;
        bindings[3] = 0;
        bindings[4] = 0;
    }
}

#if SHENMUE_IS_S1

uint8_t facemot(FaceWork *face) {
    uint8_t index;
    FaceModelCacheSlot *slot;
    PackSlot *pack;
    const char *name;
    SHEN_BYTE *table;
    if (PACK_IsCacheEnabled())
        pack = PACK_GetReadyPack();
    else
        pack = nullptr;
    name = face->faceName;
    index = 8;
    if (!name)
        return index;
#if defined(SHENMUE_S1_SHC)
    index = FACE_FindCacheSlotByModelName(name, 0);
#else
    index = FACE_FindCacheSlotByModelName(name);
#endif
    if (index >= 8)
        return index;
    slot = &g_faceModelCache[index];
    if (!slot->state) {
        Mt5Object *head;
        const BuiltInModel *mesh;
        const FaceVertexRecord *vertices;
        FaceVertexRecord *copies;
        Vector3 *rest;
        Vector3 *targets;
        int32_t vertex;
        const FtblPrologue *header;
        FACE_AcquireModelCache(g_faceDirectory, name, index);
        FACE_SetCacheModelName(name, 0, index);
        if (!strcmp(face->faceTableName, kDefaultFaceTable)) {
            table = ((SHEN_BYTE *)(g_YKBE));
        } else {
            uint32_t bytes;
            if (pack) {
                bytes = PACK_FindFileSize(pack, face->faceTableName, SHEN_NAME_VALUE(PACK_FILE_BIN));
                table = ((SHEN_BYTE *)(LoadFileIntoHeapMem(pack, face->faceTableName, SHEN_NAME_VALUE(PACK_FILE_BIN))));
            }
            if (!pack || !bytes || !table) {
                uint32_t size = ((uint32_t)(shenOpenFile(g_faceDirectory, face->faceTableName)));
                table = ((SHEN_BYTE *)(HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(FACE_ENVIRONMENT))));
                HLib_EnableTokenCheck(table);
                shenLoadFile(g_faceDirectory, face->faceTableName, table, ((int32_t)(size)));
            }
        }
        g_faceTableFiles[index] = table;
        header = ((const FtblPrologue *)(table));
        if (header->channelBlock & 0xffff0000U)
            g_faceTableBindings[index][0] = header->channelBlock;
        else
            g_faceTableBindings[index][0] = ((uint32_t)(table + header->channelBlock));
        if (header->blendHeader & 0xffff0000U) {
            uint32_t *binding = g_faceTableBindings[index];
            binding[1] = header->blendHeader;
            binding[2] = ((const uint32_t *)(header->blendHeader))[0];
            binding[3] = ((const uint32_t *)(header->blendHeader))[1];
            binding[4] = ((const uint32_t *)(header->blendHeader))[2];
        } else {
            uint32_t *binding = g_faceTableBindings[index];
            binding[1] = ((uint32_t)(table + header->blendHeader));
            binding[2] = ((uint32_t)(table + ((const uint32_t *)(binding[1]))[0]));
            binding[3] = ((uint32_t)(table + ((const uint32_t *)(binding[1]))[1]));
            binding[4] = ((uint32_t)(table + ((const uint32_t *)(binding[1]))[2]));
        }
        head = FACE_FindModelNode(((Mt5Object *)(slot->modelRoot)), 3);
        mesh = ((const BuiltInModel *)(head->mesh));
        vertices = ((const FaceVertexRecord *)(mesh->vertices));
        copies = g_faceVertexCopies[index];
        rest = g_faceRestPositions[index];
        targets = g_faceTargetPositions[index];
        for (vertex = 0; vertex < mesh->vertexCount; ++vertex) {
            copies[vertex].position.x = vertices[vertex].position.x;
            copies[vertex].position.y = vertices[vertex].position.y;
            copies[vertex].position.z = vertices[vertex].position.z;
            copies[vertex].normal.x = vertices[vertex].normal.x;
            copies[vertex].normal.y = vertices[vertex].normal.y;
            copies[vertex].normal.z = vertices[vertex].normal.z;
            rest[vertex].x = vertices[vertex].position.x;
            rest[vertex].y = vertices[vertex].position.y;
            rest[vertex].z = vertices[vertex].position.z;
            targets[vertex].x = vertices[vertex].position.x;
            targets[vertex].y = vertices[vertex].position.y;
            targets[vertex].z = vertices[vertex].position.z;
        }
    } else {
        slot->state = 1;
    }
    if (slot->state) {
        Mt5Object *head;
        const BuiltInModel *mesh;
        FaceEyeBlock *eye;
        FaceGeometryBlock *geometry;
        uint32_t *binding;
        const FtblPrologue *header;
        int32_t model;
        face->cacheIndex = index;
        face->model = ((Mt5Object *)(slot->modelRoot));
        head = FACE_FindModelNode(((Mt5Object *)(slot->modelRoot)), 3);
        face->head = head;
        eye = ((FaceEyeBlock *)(&face->u));
        geometry = ((FaceGeometryBlock *)(&face->channelRigs));
        mesh = ((const BuiltInModel *)(head->mesh));
        binding = g_faceTableBindings[index];
        geometry->channelRigs = ((FtblChannelRigRecord *)(binding[0]));
        geometry->blendHeader = ((FtblBlendHeader *)(binding[1]));
        if (!(((uint32_t)(geometry->blendHeader->counts)) & 0xff000000U))
            geometry->blendHeader->counts = ((int32_t *)(g_faceTableBindings[index][2]));
        if (!(((uint32_t)(geometry->blendHeader->indices)) & 0xff000000U))
            geometry->blendHeader->indices = ((int32_t *)(g_faceTableBindings[index][3]));
        if (!(((uint32_t)(geometry->blendHeader->weights)) & 0xff000000U))
            geometry->blendHeader->weights = ((float *)(g_faceTableBindings[index][4]));
        header = ((const FtblPrologue *)(g_faceTableFiles[index]));
        face->programIndex = header->programIndex;
        for (model = 0; model < 8; ++model) {
            if (!strcasecmp(name, kFaceDialogueModels[model]))
                break;
        }
        if (model < 8)
            face->programIndex = 4;
        eye->pitchMaximum = header->pitchMaximum;
        eye->pitchMinimum = header->pitchMinimum;
        eye->leftYawMaximum = header->leftYawMaximum;
        eye->leftYawMinimum = header->leftYawMinimum;
        eye->rightYawMaximum = header->rightYawMaximum;
        eye->rightYawMinimum = header->rightYawMinimum;
        geometry->vertexCount = mesh->vertexCount;
        geometry->geometryState = 0;
        geometry->vertices = g_faceVertexCopies[index];
        geometry->targets = g_faceTargetPositions[index];
        geometry->deltas = g_faceBlendDeltas[index];
        geometry->eyeVertexFlags = g_faceEyeVertexFlags[index];
        eye->leftEye = FACE_FindModelNode(head, 77);
        eye->rightEye = FACE_FindModelNode(head, 78);
        eye->leftEyeTargetYaw = 0;
        eye->leftEyeTargetRoll = 0;
        eye->rightEyeTargetYaw = 0;
        eye->rightEyeTargetRoll = 0;
        face->state38 = 0;
        face->state3c = 0;
        face->state40 = 0;
    }
    return index;
}
#endif

#endif
