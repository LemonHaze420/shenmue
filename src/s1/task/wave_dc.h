#pragma once
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/math_dc.h"
#include "s1/hlib_dc.h"
#include "s1/model_loader_dc.h"
#include <stddef.h>
#include <stdint.h>



struct TrwvWaveRecord {
    Mt5Object *primary;
    Mt5Object *secondary;
    void *vertices;
    TrwvWaveRecord *next;
    int32_t columns;
    int32_t rows;
    float amplitude;
    int32_t phaseStep;
    uint32_t phase;
    Mt5Object *primarySource;
    Mt5Object *secondarySource;
    WaveUvLayer *primaryLayer;
    union {
        Mt5Object primaryStorage;
        WaveUvLayer *secondaryLayer;
    } u;
    Mt5Object secondaryStorage;
    uint8_t modelStorage[0x80];
};
typedef char wave_dc_check0[((sizeof(TrwvWaveRecord) == 0x130) ? 1 : -1)];
SHEN_CHECK_LAYOUT(wave_dc_check1, ((offsetof(TrwvWaveRecord, amplitude) == 0x18) ? 1 : -1));
SHEN_CHECK_LAYOUT(wave_dc_check2, ((offsetof(TrwvWaveRecord, phaseStep) == 0x1c) ? 1 : -1));
SHEN_CHECK_LAYOUT(wave_dc_check3, ((offsetof(TrwvWaveRecord, u.primaryStorage) == 0x30) ? 1 : -1));
SHEN_CHECK_LAYOUT(wave_dc_check4, ((offsetof(TrwvWaveRecord, secondaryStorage) == 0x70) ? 1 : -1));

static const shen_name WAVE_RESOURCE = SHEN_NAME4('W', 'A', 'V', 'E');
static const shen_name WAVE_TEST_SCENE = SHEN_NAME4('R', 'V', '0', '0');
static const char kWaveTestDirectory[] = "scene/04/model";
static const char kWaveTestPrimary[] = "MIZR001G.MT5";
static const char kWaveTestSecondary[] = "MIZR002G.MT5";

struct WaveRuntimeState {
    Mt5Object *allocation;
    BuiltInModel *model;
    void *mesh;
    int32_t gridSize;
    int32_t requestedGridSize;
    Mt5Object *drawRoot;
    Mt5Object *primarySource;
    Mt5Object *secondarySource;
    uint32_t uvReferenceCount;
    uint16_t polygonContext[10];
    float *heightTable;
    void *uvReferences;
    void *rowOffsets;
    float minimumHeight;
    Vector3 origin;
    Vector2 extent;
    int32_t enabled;
    uint32_t phase;
    int16_t uvBounds[4];
    int16_t materialParameters[3];
    int16_t periodU;
    int16_t periodV;
    uint8_t retained76[2];
    int32_t placementCountX;
    int32_t placementCountZ;
    Vector3 placementPosition;
    int32_t mode;
    int32_t transitionMode;
    Vector3 *transitionTarget;
    Vector3 targetStorage;
    uint8_t retaineda4[4];
    TrwvWaveRecord *records;
    WaveUvLayer *layers;
    WaveUvLayer *newLayer;
};
typedef char wave_dc_check5[((sizeof(WaveRuntimeState) == 0xb4) ? 1 : -1)];
SHEN_CHECK_LAYOUT(wave_dc_check6, ((offsetof(WaveRuntimeState, mesh) == 8) ? 1 : -1));
SHEN_CHECK_LAYOUT(wave_dc_check7, ((offsetof(WaveRuntimeState, polygonContext) == 0x24) ? 1 : -1));
SHEN_CHECK_LAYOUT(wave_dc_check8, ((offsetof(WaveRuntimeState, heightTable) == 0x38) ? 1 : -1));
SHEN_CHECK_LAYOUT(wave_dc_check9, ((offsetof(WaveRuntimeState, enabled) == 0x5c) ? 1 : -1));
SHEN_CHECK_LAYOUT(wave_dc_check10, ((offsetof(WaveRuntimeState, placementPosition) == 0x80) ? 1 : -1));
SHEN_CHECK_LAYOUT(wave_dc_check11, ((offsetof(WaveRuntimeState, records) == 0xa8) ? 1 : -1));

extern WaveRuntimeState g_waveRuntime ;
extern float g_waveTestAmplitude;
extern int32_t g_waveTestPhaseStep;
extern int32_t g_waveTestUvStep;
extern Vector3 g_waveLayerOrigin;
extern float g_waveLayerYaw;
extern Task *g_waveLayerTask;

Task *Wave_LoadGrid(const char *directory, const char *primary, const char *secondary, int32_t mode);
void Wave_InitializeForScene(int32_t mode, shen_name scene);
void Wave_UpdateGrid(float amplitude, int32_t phaseStep, int32_t uOffset, int32_t vOffset) 
    ;
void Wave_DrawGrid(const Vector3 *position) ;
void Wave_SetPlacement(const Vector3 *position, int32_t countX, int32_t countZ);
float Wave_GetHeight(const Vector3 *position) ;
void Wave_SetEnabled(int32_t enabled);
int32_t Wave_LoadOverlay(const char *directory, const char *filename, float height, int16_t mode, int16_t uAmplitude,
    int16_t vAmplitude)  ;
void Wave_SetTransition(int32_t mode, const Vector3 *target);
TrwvWaveRecord *Wave_CreateRecord(const char *directory, const char *primary, const char *secondary, int32_t columns, int32_t rows,
    int32_t flags, float amplitude, int32_t phaseStep, float height, int16_t primaryMode, int16_t primaryU, int16_t primaryV,
    int16_t secondaryMode, int16_t secondaryU, int16_t secondaryV)  ;
void Wave_ReleaseRecord(TrwvWaveRecord *record) ;
int32_t Wave_GetMode();
void Wave_SetMode(int32_t mode);



#endif
