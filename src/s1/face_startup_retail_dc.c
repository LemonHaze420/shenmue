#include "shenmue_dc.h"
#include "s1/face_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/startup_assets_dc.h"
#include "s1/task/ctrl_dc.h"
#include <stdio.h>
#include "s1/cold_storage_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/motion_dc.h"
#include "s1/model_loader_dc.h"

char g_faceDirectory[32] = SHEN_ZERO;
FaceCalcContext g_faceCalcContext = SHEN_ZERO;
uint8_t g_faceLookLimitFlag = 0;
void *g_faceHighPolyMapChunk = nullptr;
FaceVertexRecord *g_faceVertexCopies[8] = SHEN_ZERO;
Vector3 *g_faceRestPositions[8] = SHEN_ZERO;
Vector3 *g_faceTargetPositions[8] = SHEN_ZERO;
Vector3 *g_faceBlendDeltas[8] = SHEN_ZERO;
uint8_t *g_faceEyeVertexFlags[8] = SHEN_ZERO;
Vector3 *g_faceEyePassPositions = nullptr;
SHEN_BYTE *g_faceTableFiles[8] = SHEN_ZERO;
uint32_t g_faceTableBindings[8][5] = SHEN_ZERO;
FaceBlendState g_faceBlendStates[8] = SHEN_ZERO;
FaceMotionStartupProgram g_faceMotionPrograms[5] = SHEN_ZERO;
int16_t g_faceMotionProgramCount = 0;


void AllocateFMOTandYKBE() {
    g_FMOT = AllocateColdStorageAsset(FaceMotion, 0, ((shen_name)(SHEN_NAME4('F', 'M', 'O', 'T'))));
    g_YKBE = AllocateColdStorageAsset(YukawaFaceTable, 0, ((shen_name)(SHEN_NAME4('Y', 'K', 'B', 'E'))));
    HLib_EnableTokenCheck(g_YKBE);
}

void FACE_Init() {
    int32_t index;
    bool talkBankArea;
    sprintf(g_faceDirectory, "scene/%02d/model/face", ((int)(g_sceneId)));
    g_faceCalcContext.channelRigs = nullptr;
    g_faceCalcContext.blendFrameCount = 12;
    g_faceCalcContext.channelCount = 25;
    g_faceCalcContext.eyeChannels = nullptr;
    g_faceCalcContext.mouthChannels = nullptr;
    g_faceLookLimitFlag = 1;
    g_faceHighPolyMapChunk = MAPINFO_FindNativeChunk(&MAPINFO_HGML, MAPCTRL_GetMapInfo());
    if (g_faceHighPolyMapChunk) {
        for (index = 0; index < 2; ++index) {
            g_faceVertexCopies[index] = ((FaceVertexRecord *)(HLib_AllocHeapMemBlock(120000, SHEN_NAME4('F', 'F', '0' + index, '0'))));
            g_faceRestPositions[index] = ((Vector3 *)(HLib_AllocHeapMemBlock(60000, SHEN_NAME4('F', 'F', '0' + index, '1'))));
            g_faceTargetPositions[index] = ((Vector3 *)(HLib_AllocHeapMemBlock(60000, SHEN_NAME4('F', 'F', '0' + index, '2'))));
            g_faceBlendDeltas[index] = ((Vector3 *)(HLib_AllocHeapMemBlock(60000, SHEN_NAME4('F', 'F', '0' + index, '3'))));
            g_faceEyeVertexFlags[index] = ((uint8_t *)(HLib_AllocHeapMemBlock(5000, SHEN_NAME4('F', 'F', '0' + index, '4'))));
            HLib_EnableTokenCheck(g_faceBlendDeltas[index]);
            HLib_EnableTokenCheck(g_faceVertexCopies[index]);
            HLib_EnableTokenCheck(g_faceRestPositions[index]);
            HLib_EnableTokenCheck(g_faceTargetPositions[index]);
            HLib_EnableTokenCheck(g_faceEyeVertexFlags[index]);
        }
        g_faceEyePassPositions = ((Vector3 *)(HLib_AllocHeapMemBlock(90000, SHEN_NAME_VALUE(TASK_FF80))));
    } else {
        for (index = 0; index < 8; ++index) {
            g_faceVertexCopies[index] = ((FaceVertexRecord *)(HLib_AllocHeapMemBlock(9600, SHEN_NAME4('F', 'F', '0' + index, '0'))));
            g_faceRestPositions[index] = ((Vector3 *)(HLib_AllocHeapMemBlock(4800, SHEN_NAME4('F', 'F', '0' + index, '1'))));
            g_faceTargetPositions[index] = ((Vector3 *)(HLib_AllocHeapMemBlock(4800, SHEN_NAME4('F', 'F', '0' + index, '2'))));
            g_faceBlendDeltas[index] = ((Vector3 *)(HLib_AllocHeapMemBlock(4800, SHEN_NAME4('F', 'F', '0' + index, '3'))));
            g_faceEyeVertexFlags[index] = ((uint8_t *)(HLib_AllocHeapMemBlock(400, SHEN_NAME4('F', 'F', '0' + index, '4'))));
            HLib_EnableTokenCheck(g_faceVertexCopies[index]);
            HLib_EnableTokenCheck(g_faceRestPositions[index]);
            HLib_EnableTokenCheck(g_faceTargetPositions[index]);
            HLib_EnableTokenCheck(g_faceBlendDeltas[index]);
            HLib_EnableTokenCheck(g_faceEyeVertexFlags[index]);
        }
        g_faceEyePassPositions = ((Vector3 *)(HLib_AllocHeapMemBlock(7200, SHEN_NAME_VALUE(TASK_FF80))));
    }
    HLib_EnableTokenCheck(g_faceEyePassPositions);
    {
    uint8_t index = 0;
    for (; index < 8; ++index) {
        FaceBlendState *blend;
        uint32_t binding;
        g_faceTableFiles[index] = nullptr;
        for (binding = 0; binding < sizeof(g_faceTableBindings[index]) / sizeof(g_faceTableBindings[index][0]); ++binding)
            g_faceTableBindings[index][binding] = 0;
        blend = &(g_faceBlendStates[index]);
        blend->vertices = nullptr;
        blend->deltas = nullptr;
        blend->targets = nullptr;
        blend->vertexCount = 0;
        blend->eyeBlendFrame = 0;
        blend->eyeBlendFrames = 0;
        blend->mouthBlendFrame = 0;
        blend->mouthBlendFrames = 0;
    }
    }
    talkBankArea = g_areaId == AREA_JU00;
    g_faceMotionProgramCount = 4;
    {
    SHEN_BYTE *program = ((SHEN_BYTE *)(g_FMOT));
    index = 0;
    for (; index < g_faceMotionProgramCount; ++index) {
        FaceMotionStartupProgram *entry;
        const FmotProgramHeader *const header = ((const FmotProgramHeader *)(program));
        entry = &(g_faceMotionPrograms[index]);
        entry->program = program;
        entry->eyeChannels = program + header->eyeChannelTableOffset;
        entry->mouthChannels = program + header->mouthChannelTableOffset;
        entry->keyRecordCount = header->keyRecordCount;
        program += header->nextProgramOffset;
    }
    if (g_faceHighPolyMapChunk || talkBankArea) {
        void *const data = HLib_AllocHeapMemBlock(0xbc00, SHEN_NAME_VALUE(TASK_FMOT));
        if (data) {
            HLib_EnableTokenCheck(data);
            g_faceMotionPrograms[index].program = data;
        }
    }
}
}

#endif
