#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_SDK_HPP)
#define SHENMUE_PLATFORM_DC_SDK_HPP

#include "shenmue_dc.h"
#include "common/legacy_types_dc.h"
#define SHENMUE_SDK_CONSTANT static const
#include "common/math_dc.h"

typedef void (*Callback)();

void ScaleFogIntensity(float *table, float intensity);
void ComputeFogAttenuation(float *table, float nearDistance, float farDistance);

enum { kSystemConfigurationWords = 24 };
SHENMUE_SDK_CONSTANT uintptr_t kPvrRevisionRegister = 0xa05f689c;
SHENMUE_SDK_CONSTANT uintptr_t kVertexWorkspaceEnd = 0x0d000000;
enum { kConfigurationFlags = 1 };
enum { kConfigurationTextureBytes = 7 };
enum { kConfigurationVertexBase = 9 };
enum { kConfigurationVertexWords = 10 };
enum { kConfigurationVertexPercentages = 11 };
enum { kConfigurationListType = 23 };
enum { kVertexListCount = 5 };
enum { kSystemMetricsWords = 50 };
enum { kGraphicsWorkspaceStackDepth = 48 };
enum { kGraphicsWorkspaceStackCells = kGraphicsWorkspaceStackDepth * 2 + 1 };
enum { kLightCount = SHENMUE_IS_S2 ? 16 : 32 };
enum { kTextureSlots = SHENMUE_IS_S2 || SHENMUE_IS_S1 ? 0x280 : 0x600 };
enum { kVibrationDeviceFunctionIndex = 8 };
extern const int32_t kSystemDisplayModes[21];
#if SHENMUE_IS_S1
extern const Vector2i kModelViewportModes[21];
#endif
SHENMUE_SDK_CONSTANT float kFixedAngleTurnRadians = 6.283185f;
enum { kLightRecordWords = 0xb0 / sizeof(uint32_t) };
extern const uint32_t kDefaultLightRecord[kLightRecordWords];

    int32_t
    syCblCheckCable();
    void
    njInitSystem(int32_t mode, int32_t frame, int32_t count);
    void
    njSetBackColor(uint32_t first, uint32_t second, uint32_t third);
    void
    njGetMatrix(Matrix4x4 *memory);
    void
    njGetTranslation(const Matrix4x4 *matrix, Vector3 *position);
    void
    njSetMatrix(Matrix4x4 *destination, const Matrix4x4 *source);
    void
    njMultiMatrix(Matrix4x4 *destination, const Matrix4x4 *source);
    void
    njMirror(Matrix4x4 *matrix, const void *plane);
    void
    njUnitMatrix(Matrix4x4 *matrix);
    int32_t
    njInvertMatrix(Matrix4x4 *matrix);
    void
    njTransposeMatrix(Matrix4x4 *matrix);
    void
    njTranslate(Matrix4x4 *matrix, float x, float y, float z);
    void
    njScale(Matrix4x4 *matrix, float x, float y, float z);
    void
    njRotateX(Matrix4x4 *matrix, int32_t angle);
    void
    njRotateY(Matrix4x4 *matrix, int32_t angle);
    void
    njRotateZ(Matrix4x4 *matrix, int32_t angle);
    void
    njCalcPoint(Matrix4x4 *matrix, Vector3 *source, Vector3 *destination);
    void
    njCalcVector(Matrix4x4 *matrix, Vector3 *source, Vector3 *destination);
    float
    njScalor(const Vector3 *vector);
    float
    njInvertSqrt(float value);
    float
    njUnitVector(Vector3 *vector);
    float
    njSqrt(float value);
    float
    njInnerProduct(const Vector3 *first, const Vector3 *second);
    float
    njOuterProduct(const Vector3 *first, const Vector3 *second, Vector3 *output);
    float
    njSin(int32_t angle);
    float
    njCos(int32_t angle);
    float
    njTan(int32_t angle);
    void
    njInitVertexBuffer(int32_t opaque, int32_t opaqueModifier, int32_t transparent, int32_t transparentModifier, int32_t punchThrough);
    void
    njInitPrint(uint32_t *texture, uint32_t size, uint32_t attributes);
    void
    njSetBorderColor(uint32_t colour);
    void
    njTextureFilterMode(int32_t mode);
    void
    njSetWaitVSyncFunction(Callback callback, void *parameter);
    void
    pdExecPeripheralServer();
#if SHENMUE_DC_HOST
int32_t gdFsGetDrvStat(void);
#else
long gdFsGetDrvStat(void);
#endif
    void
    syBtExit();
#if SHENMUE_IS_S1
    void
    pdLcdInit(void);
    void
    pdLcdExit(void);
    int32_t
    buExit();
    void
    syRtcFinish();
    void
    gdFsFinish(void);
#endif
    int32_t
    kmChangeLatencyModel(uint32_t model, uint32_t flags);
    int32_t
    kmfSetVertexBufferBaseAddress(void *memory, uint32_t offset);
#if SHENMUE_IS_S1
    int32_t
    kmfSetFatalErrorCallback(Callback callback);
    int32_t
    kmSetSystemConfiguration(uint32_t *configuration);
extern int32_t g_vertexBufferMode;
#endif
    int32_t
    kmFlipFrameBuffer();
    int32_t
    kmRender();
    int32_t
    kmfGetInternalSystemMetrics(uint32_t *metrics);
#define g_systemConfiguration _nj_SystemConfigStruct_
extern
    uint32_t g_systemConfiguration[kSystemConfigurationWords];
#define g_sdkVertexBufferPointers _nj_vertex_buffer_
extern
    uint32_t *g_sdkVertexBufferPointers;
#define g_sdkTextureMemoryBytes _nj_texture_memory_size
extern
    uint32_t g_sdkTextureMemoryBytes;
#define g_sdkUserVertexBuffer _nj_usr_vertex_buffer_ptr_
extern
    uint32_t *g_sdkUserVertexBuffer;
#define g_sdkUserVertexBufferBytes _nj_usr_vertex_buffer_size_
extern
    uint32_t g_sdkUserVertexBufferBytes;

extern int16_t g_graphicsWorkspaceDepth;
extern SHEN_BYTE *g_graphicsWorkspaceStack[kGraphicsWorkspaceStackCells];
#if SHENMUE_IS_S1
#define g_graphicsWorkspaceFront (g_modelPacketState.front)
#define g_graphicsWorkspaceFrontSaved (g_modelPacketState.frontSaved)
extern SHEN_BYTE *g_graphicsWorkspaceFrontBase;
#define g_graphicsWorkspaceBack (g_modelPacketState.back)
#define g_graphicsWorkspaceBackSaved (g_modelPacketState.backSaved)
extern SHEN_BYTE *g_graphicsWorkspaceBackBase;
#else
extern SHEN_BYTE *g_graphicsWorkspaceFront;
extern SHEN_BYTE *g_graphicsWorkspaceFrontSaved;
extern SHEN_BYTE *g_graphicsWorkspaceFrontBase;
extern SHEN_BYTE *g_graphicsWorkspaceBack;
extern SHEN_BYTE *g_graphicsWorkspaceBackSaved;
extern SHEN_BYTE *g_graphicsWorkspaceBackBase;
#endif
extern uint32_t g_lightRecords[kLightCount][kLightRecordWords];
extern uint32_t g_lightMaskByMode[2];
extern uint32_t g_enabledLightMask;
extern uint32_t g_lightProcessingEnabled;
enum ModelLightingMode { Single, Multiple };
extern ModelLightingMode g_modelLightingMode;
extern Vector4 g_ambientLight;
#if SHENMUE_IS_S1
#define g_modelScale (g_modelPacketState.modelScale)
extern float g_inverseModelScale;
#else
extern float g_modelScale;
extern float g_inverseModelScale;
#endif
extern uint32_t g_reflectedLightingEnabled;
extern Vector3 g_reflectorLocalDirection;
extern Vector3 g_reflectorWorldDirection;
extern Vector3 g_reflectorViewDirection;
extern float g_reflectedLightIntensity;
extern uint32_t g_vertexBufferBaselines[kVertexListCount];
extern uint32_t g_systemMetrics[kSystemMetricsWords];
extern volatile uint32_t g_renderSubmissionActive;
extern uint32_t g_punchThroughBufferBytes;
extern uint32_t g_printFlags;
extern int32_t g_modelTextureIds[kTextureSlots];
extern uint32_t g_polygonContextMode;
extern uint32_t g_modelTextureIdBase;

struct ModelPolygonContext {
    uint32_t flags;
    uint32_t isp;
    uint32_t tsp;
    uint32_t texture;
};
typedef char ModelPolygonContextSizeCheck[sizeof(ModelPolygonContext) == 0x10 ? 1 : -1];
typedef char ModelLightingModeSizeCheck[sizeof(ModelLightingMode) == 4 ? 1 : -1];

void InitializeSystem(int32_t mode, uint32_t framebufferFlags, int32_t count);
void SetVertexWorkBase(void *memory);
void SetTextureMemorySize(uint32_t bytes);
void InitializeRenderingMode();
void UpdateModelScreenTransform();
void SetModelScale(float scale);
#if SHENMUE_IS_DEMO || SHENMUE_IS_S1
extern uint32_t g_modelCullXor;
void SetModelCullMode(int32_t mode);
#endif
void DrawBuiltInModel(void *model);
void DrawBuiltInModelWithContext(void *model, void *context);
void DrawBuiltInModelAlpha(void *model, float opacity);
void DrawLitModel(void *model);
void DrawLitModelAlpha(void *model, float opacity);
void TransformLitModel(void *model);
void InitializeParticleChannels();
void InitializeFftEffects();
void InitializeTerrainEffects();
void UpdateFftEffects();
void UpdateParticleChannel(int32_t index);
void DrawParticleChannel(int32_t index);
void SetParticleChannelEnabled(int32_t index, int32_t enabled);
void DrawShadowVolumes(ShadowVolume *SHEN_CONST *volumes, SHEN_CONST MoveShadowSettings *settings);
void SetAmbientLight(const Vector4 *colour);
void SetLightColour(uint32_t index, const float *colour);
void SetLightIntensity_sdk(uint32_t index, float intensity);
void SetLightProcessingEnabled(uint32_t enabled);
void SetLightType(uint32_t index, uint32_t type);
void SetLightEnabled(uint32_t index, int32_t enabled);
void SetLightPosition(uint32_t index, float x, float y, float z);
void SetLightDirection(uint32_t index, float x, float y, float z);
void SetLightRange(uint32_t index, float range);
void SetLightFalloff_sdk(uint32_t index, float falloff);
void SetLightAngle(uint32_t index, int32_t angle);
void CommitLightState();
void TransformLightState();
void EnableReflectedLighting(const Vector3 *direction, float intensity);
void DisableReflectedLighting();
void SetPunchThroughBufferSize(uint32_t bytes);
#if defined(SHENMUE_S1_SHC)
void SetVertexBufferSizes(int32_t opaque, int32_t opaqueModifier, int32_t transparent, int32_t transparentModifier);
#else
void SetVertexBufferSizes(int32_t opaque, int32_t opaqueModifier, int32_t transparent, int32_t transparentModifier, int32_t punchThrough);
#endif
void SetBorderColour(uint32_t colour);
void InitializePrint(void *texture);
void EnablePrint();
void SetPrintSize(uint16_t size);
void RegisterWeatherTaskCallback(Callback callback);
void InitializeGraphicsWorkspace(SHEN_BYTE *begin, SHEN_BYTE *end);
void InitializationNullsub();
void InitializeMatrixConstantsNullsub();
void InitializeTransformConstants();
void InitializeLightState();
void SetModelTextureIds(void *textures, int32_t count);
#if SHENMUE_IS_S1
void SetPackageModelTextureIds(const int32_t *packageTextures, void *textures, int32_t count, int32_t *output);
#endif
void BindModelTexture(ModelPolygonContext *context, int32_t texture);
void SetPolygonContextMode(uint32_t mode);
#if defined(__cplusplus) || !SHENMUE_IS_S1
void PrepareTexturedModel(void *model);
#endif
#if SHENMUE_IS_S1
void PrepareTexturedModel(void *model, const int32_t *textureIds);
#endif
int32_t PrepareUntexturedModel(void *model, void *textureIds, void *materialIds);
#if SHENMUE_IS_DEMO || SHENMUE_IS_S1
#define RegisterInterruptCallback njSetVSyncFunction
void RegisterInterruptCallback(Callback callback);
#endif
void ResetGraphicsWorkspace();
int32_t PushGraphicsWorkspace();
int32_t PopGraphicsWorkspace();
void SnapshotVertexBufferPointers();
void GetVertexBufferUsage(uint32_t *bytes);
void CollectSystemMetrics();
void SubmitFrame();
#define ResetAudioMiddleware ADXT_ResetLibrary
void ResetAudioMiddleware(void);
#define ExecuteAudioMiddleware ADXT_ExecServer
void ExecuteAudioMiddleware(void);
uint32_t RandomInt();
float RandomFloat();
void SeedRandom(uint32_t seed);
float SinFixed(int32_t angle);
float CosFixed(int32_t angle);
float TanFixed(int32_t angle);
float InverseSqrt(float value);
uint32_t ArcTanFixed(float value);
uint32_t ArcTan2Fixed(float y, float x);
uint32_t ArcSinFixed(float value);
void PrintText(int32_t x, int32_t y, const char *text);
int32_t StartVibration(uint32_t port, const uint8_t *packet);
void PurgeDataCache(void *memory, uint32_t blocks);

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
float Vector3_Magnitude(const Vector3 *vector);
float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second);
void Vector3_OuterProduct(const Vector3 *first, const Vector3 *second, Vector3 *output);
float InvertMatrix(Matrix4x4 *matrix);
Matrix4x4 *GetMatrix(Matrix4x4 *memory);
#define njInvertMatrix InvertMatrix
#define njSin SinFixed
#define njCos CosFixed
#define njTan CalculateFixedTangent
#define njScalor Vector3_Magnitude
#define njInnerProduct Vector3_InnerProduct
#define njOuterProduct Vector3_OuterProduct
#define RotateCurrentX Matrix4x4_RotateAroundX_Wrapper
#define RotateCurrentY Matrix4x4_RotateAroundY_Wrapper
#define RotateCurrentZ Matrix4x4_RotateAroundZ_Wrapper
#define njGetMatrix GetMatrix
#define TransformCurrentPoint Matrix4x4_TransformPoint
#define TransformCurrentVector Matrix4x4_Transform
#define TranslateCurrent Matrix4x4_preTranslate
#define ScaleCurrent Matrix4x4_Scale
#define MultiplyCurrentMatrix Matrix4x4_Multiply
#else
#define TransformCurrentPoint(source, output) njCalcPoint(0, (source), (output))
#define TransformCurrentVector(source, output) njCalcVector(0, (source), (output))
#define TranslateCurrent(x, y, z) njTranslate(0, (x), (y), (z))
#define ScaleCurrent(x, y, z) njScale(0, (x), (y), (z))
#define MultiplyCurrentMatrix(source) njMultiMatrix(0, (source))
#define RotateCurrentX(angle) njRotateX(0, (angle))
#define RotateCurrentY(angle) njRotateY(0, (angle))
#define RotateCurrentZ(angle) njRotateZ(0, (angle))
#endif

#undef SHENMUE_SDK_CONSTANT

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
typedef struct SdkLight {
    int16_t enabled;
    int16_t type;
    Vector4 retained04;
    Vector4 scaled;
    Vector4 colour;
    Vector3 position;
    Vector3 direction;
    float falloffPower;
    float retained50[2];
    float coneCosine;
    Vector3 viewPosition;
    Vector3 viewDirection;
    Vector3 localPosition;
    Vector3 localDirection;
    float retained8c;
    float inverseRange;
    uint32_t retained94;
    float rangeSquared;
    float coneScale;
    float range;
    float coneSine;
    uint32_t retaineda8;
    float intensity;
} SdkLight;
#endif

#endif
