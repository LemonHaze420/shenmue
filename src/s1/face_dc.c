#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/face_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/kuti_dc.h"
#include "s1/model_types_dc.h"
#include <stdio.h>
#include <string.h>

FaceCalcContext g_faceCalcContext = SHEN_ZERO;
uint8_t g_faceFlags = 0;

void Clipper_SetGlobalFlag(int32_t value) {
    g_clipperGlobalFlag = value;
}

int32_t Clipper_GetGlobalFlag() {
    return g_clipperGlobalFlag;
}
void *g_faceHighPolyMapChunk = nullptr;
char g_defaultFaceModelNames[2][16] = {0};
char g_defaultFaceTableNames[2][16] = {0};
FaceVertexRecord *g_faceVertexCopies[8] = {0};
Vector3 *g_faceRestPositions[8] = {0};
Vector3 *g_faceTargetPositions[8] = {0};
Vector3 *g_faceBlendDeltas[8] = {0};
uint8_t *g_faceEyeVertexFlags[8] = {0};
Vector3 *g_faceEyePassPositions = nullptr;
SHEN_BYTE *g_faceTableFiles[8] = {0};
uint32_t g_faceTableBindings[8][5] = {0};
FaceMotionStartupProgram g_faceMapMotionPrograms[8] = {0};

void FACE_InitializeMap() {
    int32_t slots;
    uint32_t vertexCount;
    int32_t index;
    sprintf(g_faceDirectory, "scene/%02d/model/face", g_sceneId);
    g_faceCalcContext.channelRigs = nullptr;
    g_faceCalcContext.blendFrameCount = 12;
    g_faceCalcContext.channelCount = 25;
    g_faceCalcContext.eyeChannels = nullptr;
    g_faceCalcContext.mouthChannels = nullptr;
    g_faceLookLimitFlag = 1;
    strcpy(g_defaultFaceModelNames[0], "YKB_F.MT5");
    strcpy(g_defaultFaceTableNames[0], "YKB_FTBL.BIN");
    strcpy(g_defaultFaceModelNames[1], "YKD_F.MT5");
    strcpy(g_defaultFaceTableNames[1], "YKD_FTBL.BIN");
    g_faceFlags = 0;
    {
const MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    g_faceHighPolyMapChunk = MAPINFO_FindNativeChunk(&MAPINFO_HGML, control->mapInfo);
    slots = g_faceHighPolyMapChunk ? 1 : 8;
    vertexCount = g_faceHighPolyMapChunk ? 5000 : 400;
    for (index = 0; index < slots; ++index) {
        const char slot = ((char)('0' + index));
        g_faceVertexCopies[index] = ((FaceVertexRecord *)(HLib_AllocHeapMemBlock(vertexCount * 24, make_shen_name('F', 'F', slot, '0'))));
        g_faceRestPositions[index] = ((Vector3 *)(HLib_AllocHeapMemBlock(vertexCount * 12, make_shen_name('F', 'F', slot, '1'))));
        g_faceTargetPositions[index] = ((Vector3 *)(HLib_AllocHeapMemBlock(vertexCount * 12, make_shen_name('F', 'F', slot, '2'))));
        g_faceBlendDeltas[index] = ((Vector3 *)(HLib_AllocHeapMemBlock(vertexCount * 12, make_shen_name('F', 'F', slot, '3'))));
        g_faceEyeVertexFlags[index] = ((uint8_t *)(HLib_AllocHeapMemBlock(vertexCount, make_shen_name('F', 'F', slot, index == 6 ? '3' : '4'))));
    }
    g_faceEyePassPositions = ((Vector3 *)(HLib_AllocHeapMemBlock(g_faceHighPolyMapChunk ? 90000 : 7200, TASK_FF80)));
    { int32_t index = 0;
for (; index < 8; ++index) {
        g_faceTableFiles[index] = nullptr;
        {
            uint32_t field;
            for (field = 0; field < 5; ++field)
                g_faceTableBindings[index][field] = 0;
        }
    }
}
    if (g_faceHighPolyMapChunk) {
        { int32_t index = 0;
for (; index < 8; ++index) {
            uint32_t bytes;
            FaceMotionStartupProgram *program;
            const char *const filename = kTrialFaceDemoPrograms[index];
    SHEN_BYTE * data;

            bytes = shenOpenFile(g_faceDirectory, filename);
            data = ((SHEN_BYTE *)(HLib_AllocHeapMemBlock(bytes, TASK_FMOT)));
            shenLoadFile(g_faceDirectory, filename, data, bytes);
            program = &(g_faceMapMotionPrograms[index]);
            program->program = data;
            {
const uint32_t *const header = ((const uint32_t *)(data));
            program->eyeChannels = data + header[0];
            program->mouthChannels = data + header[1];
            program->keyRecordCount = header[2];
        
}
}
}
    }

}
}

#endif
