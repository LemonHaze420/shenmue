#if !defined(__cplusplus) && !defined(SHENMUE_S1_LIGHTING_HPP)
#define SHENMUE_S1_LIGHTING_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "common/math_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#pragma pack(push, 1)
struct ShenmueLightSlot {
    int32_t enabled;
    uint32_t modeFlags;
    float colourScale;
    float colourR;
    float colourG;
    float colourB;
    float intensity;
    float range;
    float falloff;
    uint32_t reserved_24;
    Vector3 position;
    Vector3 direction;
    int32_t coneAngle;
};

struct EffectLightRenderSlot {
    int16_t enabled;
    int16_t modeFlags;
    float shaderConstants04[9];
    float colourR;
    float colourG;
    float colourB;
    Vector3 position;
    Vector3 negativeNormalizedDirection;
    float attenuationShape;
    float reserved50[2];
    float coneCos;
    Vector3 transformedPosition;
    Vector3 transformedDirection;
    float shaderConstants5C[9];
    float inverseRange;
    uint32_t packedConstant9C;
    float rangeSquared;
    float inverseOneMinusConeCos;
    float range;
    float coneSin;
    uint32_t reservedB0;
    float intensity;
};
#pragma pack(pop)

struct LightStorage {
    ShenmueLightSlot slots[128];
    ShenmueLightSlot renderSlots[32];
    SHEN_BYTE reserved_2a80[0x800];
};

struct LightDateTime {
    int32_t month SHEN_DEFAULT(1);
    int32_t day SHEN_DEFAULT(1);
    int32_t hour SHEN_DEFAULT(12);
    int32_t minutes SHEN_DEFAULT(0);
    int32_t seconds SHEN_DEFAULT(0);
};

Vector3 UpdateSunForDateTime(SHEN_CREF(LightDateTime) dateTime, float tiltAngle, int32_t clampAngle);

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
extern const ShenmueLightSlot kDefaultLightSlot;
void LGHT_ApplyLightRecord(uint32_t index, ShenmueLightSlot *record);
int32_t GetLightSpecialFlag(uint32_t index);
void ResetGlobalSceneLighting();
float GetLightRange(uint32_t index);
float GetLightFalloff(uint32_t index);
int32_t FindFreeLightSlot();
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
SHEN_INLINE constexpr shen_name MAPINFO_LGHT = SHEN_NAME4('L', 'G', 'H', 'T');
#define TASK_LGHT ((shen_name)(SHEN_NAME4('L', 'G', 'H', 'T')))
struct PackedLightTableHeader {
    shen_name tag;
    uint32_t bytes;
#if defined(SHENMUE_S1_SHC)
    float version;
#else
    uint32_t retained08;
#endif
    int16_t count;
    int16_t mode;
    int16_t ambient[4];
};
struct PackedLightRecord {
    int16_t index;
    int16_t enabled;
    int16_t mode;
    int16_t colour[3];
    int16_t intensity;
    int16_t range;
    int16_t falloff;
    int16_t position[3];
    int16_t direction[3];
    int16_t angle;
};
struct LegacyLightTable {
    int32_t mode;
    Vector4 ambient;
    ShenmueLightSlot lights[16];
};
struct LightCandidate {
    int32_t index;
    float distance;
};

#if SHENMUE_IS_DEMO
extern void *g_lightTables[10];
#else
extern void *g_lightTables[24];
void LGHT_SetSelectionCapacity(uint32_t capacity);
extern SHEN_ARRAY(uint8_t, 32, g_renderLightSourceIndices);
void LGHT_ApplyRenderLight(uint32_t index, ShenmueLightSlot *record);
#endif
extern int32_t g_lightingDynamicSelectionEnabled;
extern float g_lightSelectionRadius;
extern uint32_t g_lightSelectionCapacity;
#if SHENMUE_IS_DEMO
void lightEnableMaskBit(Character *character, uint32_t bit);
void lightDisableMaskBit(Character *character, uint32_t bit);
#else
int32_t lightEnableMaskBit(Character *character, uint32_t bit);
int32_t lightDisableMaskBit(Character *character, uint32_t bit);
#endif
void lightSetMaskCount(Character *character, int32_t count);
void lightSetShadowMode(int32_t mode);
void LGHT_Init();
#if SHENMUE_IS_DEMO
void LGHT_ApplyRenderLight(uint32_t index, const ShenmueLightSlot *record);
#endif
void SetLightProcessingMode(int32_t mode);
#endif

extern SHEN_ARRAY(EffectLightRenderSlot, 32, g_effectLightRenderSlots);
extern uint32_t g_effectEnabledSpotLightMask;
extern uint32_t g_effectEnabledStandardLightMask;
extern uint32_t g_defaultLightMask;
extern float g_defaultLightRadius;
extern int32_t g_shadowFlag;
extern int32_t g_hasSetupLightFlags;
extern float g_shadowBlackness;
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/shadow_volume_dc.h"
#define g_shadowStrength (g_moveShadow.strength)
#endif

extern float g_inverseShadowRange;

extern int32_t g_prevCachedGlobalLightingAdjustFlag;
extern Vector4 g_sceneLightingActiveColour;
extern float g_sceneObjectMaxScale;
extern Vector4 g_sceneLightingBaseColour;
extern int32_t g_cachedGlobalLightingAdjustFlag;
extern int32_t g_effectsNeedInitialization;
extern LightStorage *g_lightDataStatics;
extern LightStorage *g_LightData;
extern ShenmueLightSlot *g_lightRenderSlots;
const ShenmueLightSlot *LGHT_GetDataSlot(uint32_t lightIndex);
int32_t BuildActiveSpotLightRenderParams(EffectLightRenderSlot *lights);
const ShenmueLightSlot *LGHT_GetRenderSlot(uint32_t lightIndex);
uint32_t LGHT_GetShadowSourceIndex(uint32_t rank) noexcept;
void LGHT_SetRenderIntensity(uint32_t lightIndex, float intensity);

void shenSetLightingMode(int32_t index);
void lightEnableDirLight(uint32_t lightIndex, const Vector3 *direction);
void lightEnablePointLightAt(uint32_t lightIndex, const Vector3 *position);
void lightEnableSpotLight(uint32_t lightIndex, const Vector3 *position, const Vector3 *direction);
void lightSetGlobalSceneLighting(const Vector4 *colour);
void SetRGBStruct(uint32_t lightIndex, const Vector4 *colour);
void SetLightIntensity(uint32_t lightIndex, float intensity);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
enum { kPrelightBatchLightCount = 28 };
void LGHT_PrepareModelVertexColours(BuiltInModel *model, uint32_t *colours);
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
extern Vector4 g_savedSceneLighting;
#if SHENMUE_IS_DEMO
extern Vector4 g_savedLightColours[128];
#else
extern Vector4 g_savedLightColours[32];
int32_t GetRenderLightEnabled(uint32_t index);
uint32_t GetRenderLightBaseType(uint32_t index);
void GetRenderLightPosition(uint32_t index, Vector3 *position);
void GetRenderLightDirection(uint32_t index, Vector3 *direction);
void GetRenderLightColour(uint32_t index, Vector4 *colour);
void SetRenderLightColour(uint32_t lightIndex, const Vector4 *colour);
float GetRenderLightIntensity(uint32_t lightIndex);
float GetRenderLightRange(uint32_t index);
float GetRenderLightFalloff(uint32_t index);
void SetRenderLightDirection(uint32_t index, const Vector3 *direction);
#endif
void DisableLightingForShadow();
void RestoreLightingAfterShadow();
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void UpdateEffectLightsForCamera();
void LGHT_TrialColourModeNullsub(uint32_t index, uint32_t mode);
void LGHT_TrialIntensityModeNullsub(uint32_t index, uint32_t mode);
void LGHT_TrialDirectionModeNullsub(uint32_t index, uint32_t mode);
void SetLightFalloffByRef(uint32_t lightIndex, const float *falloff);
void lightEnableSlot(uint32_t index);
void lightDisableSlot(uint32_t index);
float GetLightIntensity(uint32_t lightIndex);
#if SHENMUE_IS_DEMO
extern int32_t g_lightStateMode;
extern ShenmueLightSlot g_lightSlots[128];
extern ShenmueLightSlot g_renderLightSlots[32];
#else
#define g_lightStateMode g_cachedGlobalLightingAdjustFlag
extern LightStorage g_startupLightStorage;
#define g_lightSlots ((ShenmueLightSlot *)(g_LightData))
#define g_renderLightSlots (g_lightRenderSlots)
#endif
int32_t GetLightEnabled(uint32_t lightIndex);
uint32_t GetLightBaseType(uint32_t lightIndex);
void GetLightDirection(uint32_t lightIndex, Vector3 *direction);
void GetLightColour(uint32_t lightIndex, Vector4 *colour);
void GetGlobalSceneLighting(Vector4 *colour);
#endif
void SetLightFalloffRangeByIndex(uint32_t lightIndex, float range);
void SetLightFalloff(uint32_t lightIndex, float falloff);
void SetLightDirectionVectorByIndex(uint32_t lightIndex, const Vector3 *position);
void SetEffectTransformByIndex(uint32_t lightIndex, const Vector3 *direction);
void SetLightAngleByIndex(uint32_t lightIndex, int32_t angle);
void SetLightTypeOrFlagsByIndex(uint32_t lightIndex, uint32_t modeFlags);
void SetLightBaseType(uint32_t lightIndex, uint32_t type);
void SetLightSpecialFlag(uint32_t lightIndex, uint32_t enabled);
void lightSetGlobalLightAndKey(const float *parameters);
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void lightSetSlotEnabled(uint32_t lightIndex, uint32_t enabled);
#endif
void lightResetSlotToDefaults(uint32_t lightIndex);
void lightEnableDefaultSlot(uint32_t lightIndex);
void lightSetShadowRange(float range);
float lightGetShadowRange() noexcept;
float lightGetInverseShadowRange() noexcept;
bool lightSetMaskBit(Character *character, uint32_t bit, bool enabled);
void lightSetMask(Character *character, uint32_t mask);
void lightSetRadius(Character *character, float radius);
void lightSetGlobalShadowEnabled(bool enabled);
void lightSetShadowBlackness(float blackness);
void PrepareSceneLightingForRendering();
void LGHT_Initialize(const void *mapInfo, uint32_t mapInfoSize);
void LGHT_Parse(uint32_t index);
void LGHT_Update();
void LGHT_SetLightIntensityRadius(float radius) noexcept;
void LGHT_SetDateTime(SHEN_CREF(LightDateTime) dateTime);
void LGHT_ResetRuntime();
bool LGHT_ValidateParsing();
int32_t LGHT_GetMode();

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void GetLightPosition(uint32_t lightIndex, Vector3 *output);
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
typedef struct {
    float current;
    float target;
    float step;
} WeatherColourChannel;

typedef struct {
    WeatherColourChannel alpha, red, green, blue;
    int32_t currentStep, maxStepCount;
} WeatherPackedColourInterpolation;
#endif

#endif
