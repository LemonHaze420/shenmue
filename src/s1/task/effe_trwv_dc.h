#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_TRWV_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_TRWV_DC_HPP
#include "shenmue_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/hlib_dc.h"
#include "common/math_dc.h"
struct TrwvRippleRecord {
    uint8_t alpha;
    uint8_t step, limit, gridIndex;
    float x;
    SHEN_BYTE retained08[4];
    float z;
    SHEN_BYTE retained10[0xc];
    void (*handler)(TrwvRippleRecord *);
};
struct TrwvRippleList {
    int32_t retained00;
    uint32_t count;
    TrwvRippleRecord *records;
    SHEN_BYTE retained0c[0x10];
    void (*initialHandler)(TrwvRippleRecord *);
};

extern const int32_t kTrwvFloatingVertices[12];
#define kTrwvAllocationToken ((shen_name)(SHEN_NAME4('T', 'R', 'W', 'V')))
struct TransformedWaveform {
    int16_t phaseX, phaseY, phaseStepX, phaseStepY;
    uint32_t flags, rippleActive;
    int32_t terrainSlot, textureSlot, auxiliaryTextureSlot;
    float scale, amplitude, frequency, velocityX, velocityZ;
    int32_t retained30;
    float retained34;
    int32_t stripOffsetU, stripOffsetV, activeStripOffsetU, activeStripOffsetV;
    int32_t gridDivisionsX, gridDivisionsZ;
    int32_t shoreOffsetU, shoreOffsetV, activeShoreOffsetU, activeShoreOffsetV;
    uint32_t colour;
    Mt5Object *model;
    void *modelFile;
    Mt5Object *rippleModel;
    void *rippleModelFile;
    uint8_t *shoreAlphaTables;
    void *velocityFile, *vertexFile;
    TrwvRippleRecord *rippleRecords;
    int32_t yaw;
    Vector3 position, localOffset, lightDirection;
    float patchSizeX, patchSizeZ;
    int32_t positiveExtentX, negativeExtentX, positiveExtentZ, negativeExtentZ;
    uint32_t emitterColour;
    Mt5Object *attachedNode;
};





#if SHENMUE_IS_S1
extern SHEN_ARRAY(TransformedWaveform *, 2, g_transformedWaveforms);
#else
extern TransformedWaveform *g_transformedWaveforms[2];
#endif
extern Task *g_trwvTask;
extern float *g_trwvDistanceTable, *g_trwvVelocityTable;
extern TrwvRippleList *g_trwvActiveRipples;
extern int32_t g_trwvRippleFrame;
void EFFE_InitializeTextureTasks();
void TRWV_Callback(TaskData *);
void SetupTRWave(TransformedWaveform *waveform);
void CalcTRWave(TransformedWaveform *waveform);
void TRWV_DrawSurface(void *waveform);
void TRWV_DrawModel(void *waveform);
void TRWV_UpdateRipples(TransformedWaveform *waveform);
void TRWV_FloatAttachedNode(const TransformedWaveform *waveform);
void TRWV_StartWaveform(int32_t index);
void TRWV_StopWaveform(int32_t index);
void FreeEffects(int32_t index);
void TRWV_SetWavePosition(int32_t index, const Vector3 *position);
void TRWV_SetWaveShapeAndVelocity(int32_t index, float amplitude, float frequency, float velocity);
void TRWV_SetWaveShape(int32_t index, float amplitude, float frequency);
void TRWV_SetWaveVelocity(int32_t index, float x, float z);
void TRWV_SetVelocityFile(int32_t index, const char *root, const char *filename);
void TRWV_SetStripOffsets(int32_t index, int32_t u, int32_t v);
void TRWV_SetTilingExtents(int32_t index, float x, float z, int32_t positiveX, int32_t negativeX, int32_t positiveZ, int32_t negativeZ);
void TRWV_SetStripDivisions(int32_t index, int32_t x, int32_t z);
void TRWV_SetLightDirection(int32_t index, int32_t unused, float x, float y, float z);
void TRWV_SetVertexFile(int32_t index, const char *root, const char *filename);
void TRWV_SetYaw(int32_t index, int32_t yaw);
void TRWV_SetLocalOffset(int32_t index, const Vector3 *offset);
void TRWV_RelocateModelPointers(Mt5Object *node, void *file);
int32_t InitTransformedWaveform(
    const Vector3 *origin, const char *textureRoot, const char *textureFile, const char *modelRoot, const char *modelFile, float scale, uint32_t flags);
int32_t TRWV_UpdateWaveFlag(int32_t index, uint32_t flag, int32_t operation);
void TRWV_AttachNode(int32_t index, Mt5Object *model);
void TRWV_SetColour(int32_t index, uint32_t alpha, uint32_t red, uint32_t green, uint32_t blue);

#endif

#endif
