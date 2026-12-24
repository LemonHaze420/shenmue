#include "auto_test_dc.h"
#include "platform/dc/sdk_dc.h"
#include "common/types_dc.h"

#ifdef SHENMUE_DC_BUILD_HASH
#define CX1_DC_BUILD_HASH SHENMUE_DC_BUILD_HASH
#else
#define CX1_DC_BUILD_HASH 0
#endif

#if defined(_DEBUG) || CX1_DC_BUILD_HASH
#include "s1/debug_print_dc.h"
#endif

#if SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/model_render_dc.h"
#include "platform/dc/model_packets_dc.h"
#include "platform/dc/texture_dc.h"
#endif

#include <math.h>
#include <mathf.h>

#if SHENMUE_IS_S1 && !defined(__cplusplus)
#define g_graphicsWorkspaceFrontBase (g_modelPacketState.frontBase)
#define g_graphicsWorkspaceBackBase (g_modelPacketState.backBase)
#define g_inverseModelScale (g_modelPacketState.inverseModelScale)
#endif

#if SHENMUE_IS_S1
int32_t g_vertexBufferMode = 3;
#endif

void InitializeMatrixConstantsNullsub() {
}

static float MultiplyAdd(float first, float second, float addend) {
    return SHEN_FMA(first, second, addend);
}
static float SquareRoot(float value) {
    return SHEN_SQRT(value);
}
static uint32_t g_randomSeed = 1;
extern void njPrintC(int32_t location, const char *text);
extern void syHwInit2();
extern void syCacheOCBP(void *memory, uint32_t bytes);
extern void kmiDiscardRenderPipeline();
extern int32_t pdVibIsReady(uint32_t port);
extern int32_t kdSetSetCondition(uint32_t port, uint32_t function, const void *data, uint32_t words);

#if SHENMUE_IS_S1

static void FatalErrorNullsub() {
}
#endif

void InitializeSystem(int32_t mode, uint32_t framebufferFlags, int32_t count) {
    const int32_t display = kSystemDisplayModes[mode] | ((framebufferFlags & 0x8000U) ? 0x10000 : 0);
    njInitSystem(display, (int32_t)(framebufferFlags & 0xfU), count);
#if SHENMUE_IS_S1
    g_modelScale = 1.0f;
    g_inverseModelScale = 1.0f;
    g_modelPretransformed = 0;
    g_modelPacketState.unlitConverter = (Callback)(TransformPrecolouredModelVertices);
    g_projectionViewportOriginX = 0.0f;
    g_projectionViewportOriginY = 0.0f;
    g_projectionViewportWidth = (float)(kModelViewportModes[mode].x);
    g_projectionViewportHeight = (float)(kModelViewportModes[mode].y);
    if (framebufferFlags & 0x8000U) {
        g_projectionViewportWidth *= 2.0f;
        if (mode)
            g_projectionViewportHeight = 480.0f;
    }
    UpdateModelScreenTransform();
#endif
    syHwInit2();
#if SHENMUE_IS_S1
    g_vertexBufferMode = 3;
    kmfSetFatalErrorCallback(FatalErrorNullsub);
#endif
}

float SinFixed(int32_t angle) {
    float reduced = (float)((uint16_t)(angle)) * kFixedAngleTurnRadians;
    reduced /= 65536.0f;
    reduced /= 2.0f;
    {
    const float halfPi = 1.5707962512969971f;
    const int32_t quadrant = (int32_t)(reduced / halfPi + 0.5f);
    reduced -= (float)(quadrant) * halfPi;
    {
    const float square = reduced * reduced;
    float fraction = 0.0f;
    { int32_t divisor; for (divisor = 11; divisor >= 3; divisor -= 2)
        fraction = square / ((float)(divisor) - fraction); }
    {
    const float tangent = reduced / (1.0f - fraction);
    float denominator = 1.0f;
    denominator = MultiplyAdd(tangent, tangent, denominator);
    {
    const float result = (tangent * 2.0f) / denominator;
    return quadrant & 1 ? -result : result;
}
}
}
}
}

float CosFixed(int32_t angle) {
    int32_t folded = (uint16_t)(angle);
    if (folded > 0x8000)
        folded = 0x10000 - folded;
    return SinFixed(0x4000 - folded);
}

float TanFixed(int32_t angle) {
    const uint16_t fixed = (uint16_t)(angle);
    if ((fixed & 0x7fffU) == 0x4000U)
        return 3.4028234663852886e+38f;
    {
    float reduced = (float)(fixed) * kFixedAngleTurnRadians;
    reduced /= 65536.0f;
    {
    const float halfPi = 1.5707962512969971f;
    const int32_t quadrant = (int32_t)(reduced / halfPi + 0.5f);
    reduced -= (float)(quadrant) * halfPi;
    {
    const float square = reduced * reduced;
    float fraction = 0.0f;
    { int32_t divisor; for (divisor = 13; divisor >= 3; divisor -= 2)
        fraction = square / ((float)(divisor) - fraction); }
    {
    const float tangent = reduced / (1.0f - fraction);
    if (!(quadrant & 1))
        return tangent;
    return tangent == 0.0f ? 3.4028234e+38f : -1.0f / tangent;
}
}
}
}
}

float InverseSqrt(float value) {
    if (value == 0.0f)
        return 3.4028234e+38f;
    value = SquareRoot(value);
    return 1.0f / value;
}

#if SHENMUE_IS_S1 && SHENMUE_DC_HOST
#include <errno.h>
#define katanaMathError errno
#elif SHENMUE_IS_S1
#define katanaMathError _errno
#endif

uint32_t ArcTanFixed(float value) {
#if SHENMUE_IS_S1
    if ((value != value)) {
        katanaMathError = 0x7f;
        return 0;
    }
    {
    const float radians = atanf(value);
    katanaMathError = 0;
    {
    const float scaled = radians * 20860.755859375f;
    const int32_t integer = (int32_t)(scaled);
    const uint32_t shifted = (uint32_t)(integer) << 1;
    const uint32_t swapped = (shifted << 16) | (shifted >> 16);
    const int32_t adjustment = (int8_t)(swapped >> 8);
    return (uint16_t)(((integer & 1) ^ adjustment) - adjustment + (integer >> 1));
}
}
#else
    const float reduced = value > 1.0f || value < -1.0f ? 1.0f / value : value;
    float fraction = 0.0f;
     uint32_t angle;

    { int32_t step; for (step = 13; step > 0; --step) {
        const float index = (float)(step);
        const float numerator = ((index * index) * reduced) * reduced;
        const float denominator = ((float)(step * 2) + fraction) + 1.0f;
        fraction = numerator / denominator;
    } }
    {
const float radians = reduced / (fraction + 1.0f);
    const float scaled = ((radians + kFixedAngleTurnRadians) * 65536.0f) / kFixedAngleTurnRadians + 0.5f;
    angle = (uint32_t)((int32_t)(scaled)) & 0xffffU;
    if (value > 1.0f)
        return (0x4000U - angle) & 0xffffU;
    if (value < -1.0f)
        return (0xc000U - angle) & 0xffffU;
    return angle;
#endif

#if SHENMUE_IS_S1
#else
}
#endif
}

uint32_t ArcTan2Fixed(float y, float x) {
    if (y > x) {
        if (-y > x)
            return x == 0.0f ? 0x8000U : (ArcTanFixed(y / x) + 0x8000U) & 0xffffU;
        return y == 0.0f ? 0x4000U : (0x4000U - ArcTanFixed(x / y)) & 0xffffU;
    }
    if (-y > x)
        return y == 0.0f ? 0xc000U : (0xc000U - ArcTanFixed(x / y)) & 0xffffU;
    return x == 0.0f ? 0U : ArcTanFixed(y / x);
}

#if SHENMUE_IS_DEMO
void SDK_NoOp_4() {
}
#endif

#if SHENMUE_IS_DEMO
void SDK_NoOp_5() {
}
#endif

uint32_t ArcSinFixed(float value) {
    float magnitude = value;
    magnitude = fabsf(magnitude);
    if (magnitude > 1.0f)
        return 0;
    {
    float root = 1.0f - value * value;
    root = SquareRoot(root);
    if (root == 0.0f)
        return value > 0.0f ? 0x4000U : 0xc000U;
    return ArcTanFixed(value / root);
}
}

uint32_t RandomInt() {
    g_randomSeed = LcgStep(g_randomSeed);
    return (g_randomSeed >> 16) & 0x7fffU;
}

float RandomFloat() {
    return (float)(RandomInt()) * 0.000030517578125f;
}

void SeedRandom(uint32_t seed) {
    g_randomSeed = seed;
}

void PrintText(int32_t x, int32_t y, const char *text) {
    njPrintC((x << 16) | y, text);
}

int32_t StartVibration(uint32_t port, const uint8_t *packet) {
    if (!pdVibIsReady(port))
        return -2;
    {
    uint8_t parameters[4];
    parameters[0] = packet[0];
    parameters[1] = packet[1];
    parameters[2] = packet[2];
    parameters[3] = packet[3];
    return kdSetSetCondition(port, kVibrationDeviceFunctionIndex, parameters, 1) < 0 ? -1 : 0;
}
}

#if SHENMUE_IS_S1
void SDK_NoOp_0() {
}
#endif

void PurgeDataCache(void *memory, uint32_t blocks) {
    uintptr_t address = (uintptr_t)(memory);
    { uint32_t block; for (block = 0; block < blocks; ++block, address += 32)
        syCacheOCBP((void *)(address), 1); }
}

int32_t SDK_ReturnZero_0() {
    return 0;
}

void SDK_NoOp_1() {
}

void SDK_NoOp_2() {
}

#if !SHENMUE_IS_S1
int16_t g_graphicsWorkspaceDepth = 0;
#endif
SHEN_BYTE *g_graphicsWorkspaceStack[kGraphicsWorkspaceStackCells] = {0};
#if SHENMUE_IS_S1
#else
SHEN_BYTE *g_graphicsWorkspaceFront = 0;
SHEN_BYTE *g_graphicsWorkspaceFrontSaved = 0;
SHEN_BYTE *g_graphicsWorkspaceFrontBase = 0;
SHEN_BYTE *g_graphicsWorkspaceBack = 0;
SHEN_BYTE *g_graphicsWorkspaceBackSaved = 0;
SHEN_BYTE *g_graphicsWorkspaceBackBase = 0;
#endif
uint32_t g_lightRecords[kLightCount][kLightRecordWords] = {0};
ModelLightingMode g_modelLightingMode = Single;
uint32_t g_lightMaskByMode[2] = {0};
uint32_t g_enabledLightMask = 0;
uint32_t g_lightProcessingEnabled = 0;
Vector4 g_ambientLight = {0};
#if SHENMUE_IS_S1
#else
float g_modelScale;
float g_inverseModelScale = 0.0f;
#endif
uint32_t g_reflectedLightingEnabled = 0;
Vector3 g_reflectorLocalDirection = {0};
Vector3 g_reflectorWorldDirection = {0};
Vector3 g_reflectorViewDirection = {0};
float g_reflectedLightIntensity = 0.0f;
uint32_t g_vertexBufferBaselines[kVertexListCount] = {0};
uint32_t g_systemMetrics[kSystemMetricsWords] = {0};
volatile uint32_t g_renderSubmissionActive = 0;
uint32_t g_punchThroughBufferBytes = 0;
uint32_t g_printFlags = 0;

void EnableReflectedLighting(const Vector3 *direction, float intensity) {
    g_reflectedLightingEnabled = 1;
    g_reflectorLocalDirection.x = direction->x;
    g_reflectorLocalDirection.y = direction->y;
    g_reflectorLocalDirection.z = direction->z;
    g_reflectedLightIntensity = intensity;
    njCalcVector(0, &g_reflectorLocalDirection, &g_reflectorWorldDirection);
}

void DisableReflectedLighting() {
    g_reflectedLightingEnabled = 0;
}

void SetVertexWorkBase(void *memory) {
    const uintptr_t uncached = (uintptr_t)(memory) | 0xa0000000U;
    if (*(volatile uint32_t *)(kPvrRevisionRegister) >= 8)
        g_systemConfiguration[kConfigurationVertexBase] = uncached;
    else
        kmfSetVertexBufferBaseAddress((void *)(uncached), 0);
    g_sdkUserVertexBuffer = (uint32_t *)(uncached);
    g_sdkUserVertexBufferBytes = kVertexWorkspaceEnd - (uncached & 0x1fffffffU);
}

void SetTextureMemorySize(uint32_t bytes) {
    g_systemConfiguration[kConfigurationTextureBytes] = bytes;
#if !SHENMUE_IS_S1
    g_sdkTextureMemoryBytes = bytes;
#endif
}

void InitializeRenderingMode() {
    if (*(volatile uint32_t *)(kPvrRevisionRegister) >= 8) {
        g_systemConfiguration[kConfigurationListType] = 0x20;
        g_systemConfiguration[kConfigurationFlags] |= 0x10;
#if SHENMUE_IS_S1
        g_vertexBufferMode = 2;
#endif
    } else {
        kmChangeLatencyModel(1, 0x20);
    }
}

void SetPunchThroughBufferSize(uint32_t bytes) {
    g_punchThroughBufferBytes = bytes;
}

void SetVertexBufferSizes(
    int32_t opaque, int32_t opaqueModifier, int32_t transparent, int32_t transparentModifier, int32_t punchThrough) {
#if SHENMUE_IS_S1
    if (*(volatile uint32_t *)(kPvrRevisionRegister) >= 8) {
        int32_t total = opaqueModifier + transparent + transparentModifier + punchThrough;
        if (g_vertexBufferMode == 3)
            total = (total + opaque) * 2;
        g_systemConfiguration[kConfigurationVertexWords] = (uint32_t)(total);
        {
    int32_t counts[kVertexListCount];
    counts[0] = opaque;
    counts[1] = opaqueModifier;
    counts[2] = transparent;
    counts[3] = transparentModifier;
    counts[4] = punchThrough;
        if (g_vertexBufferMode == 3) {
            const float denominator = (float)(total / 2);
            { size_t list; for (list = 0; list < kVertexListCount; ++list)
                g_systemConfiguration[kConfigurationVertexPercentages + list] = floatAsU32((float)(counts[list]) * 100.0f / denominator); }
        } else {
            const uint32_t mode = g_systemConfiguration[kConfigurationListType];
            if (mode == 0x20 || mode == 0x22 || mode == 0x24) {
                const float denominator = (float)(total);
                { size_t list; for (list = 0; list < kVertexListCount; ++list) {
                    const float percentage = list == mode - 0x20 ? 0.0f : (float)(counts[list]) * 100.0f / denominator;
                    g_systemConfiguration[kConfigurationVertexPercentages + list] = floatAsU32(percentage);
                } }
            }
        }
        kmSetSystemConfiguration(g_systemConfiguration);
        g_renderSubmissionActive = 0;
        InitializeDefaultTextureSurface();
        g_renderSubmissionActive = 1;
        return;
    }
}
#endif
    {
    const int32_t opaqueWords = g_systemConfiguration[kConfigurationListType] == 0x20 && !opaque ? -1 : opaque / 4;
    kmiDiscardRenderPipeline();
    njInitVertexBuffer(opaqueWords, opaqueModifier / 4, transparent / 4, transparentModifier / 4, punchThrough / 4);
}
}

void SetBorderColour(uint32_t colour) {
    colour |= 0xff000000U;
    njSetBorderColor(colour);
}

void SDK_NoOp_3() {
}

void InitializePrint(void *texture) {
    g_printFlags = 0;
    {
    uint32_t *const pixels = texture ? (uint32_t *)((SHEN_BYTE *)(texture) + 0x1c) : 0;
    njInitPrint(pixels, 0x80, texture ? 0x302 : 0x300);
}
}

void EnablePrint() {
    g_printFlags |= 1;
}

void RegisterWeatherTaskCallback(Callback callback) {
    njSetWaitVSyncFunction(callback, 0);
}

void SetLightFalloff_sdk(uint32_t index, float falloff) {
    float *const record = (float *)g_lightRecords[index];
    record[0x4c / 4] = powf(falloff, 8.0f);
}

void InitializationNullsub() {
}

void InitializeLightState() {
    { size_t light; for (light = 0; light < kLightCount; ++light) {
        { size_t word; for (word = 0; word < kLightRecordWords; ++word)
            g_lightRecords[light][word] = kDefaultLightRecord[word]; }
    } }
    g_lightMaskByMode[0] = 0;
    g_lightMaskByMode[1] = 0;
    g_enabledLightMask = 0;
    g_lightProcessingEnabled = 0;
}

void InitializeGraphicsWorkspace(SHEN_BYTE *begin, SHEN_BYTE *end) {
    begin = (SHEN_BYTE *)(((uintptr_t)(begin) + 31U) & ~(uintptr_t)(31));
    g_graphicsWorkspaceFrontBase = begin;
#if SHENMUE_IS_S1
    g_modelPacketState.workspaceDepth = 0;
#else
    g_graphicsWorkspaceDepth = 0;
#endif
    end = (SHEN_BYTE *)(((uintptr_t)(end) + 31U) & ~(uintptr_t)(31));
    g_graphicsWorkspaceStack[0] = begin;
    g_graphicsWorkspaceFront = begin;
    g_graphicsWorkspaceFrontSaved = begin;
    g_graphicsWorkspaceBackBase = end;
    g_graphicsWorkspaceStack[kGraphicsWorkspaceStackDepth] = end;
    g_graphicsWorkspaceBack = end;
    g_graphicsWorkspaceBackSaved = end;
}

#if SHENMUE_IS_S1
void ResetGraphicsWorkspace() {
    SHEN_BYTE *cell;
    g_modelPacketState.workspaceDepth = 0;
    cell = g_graphicsWorkspaceStack[0];
    g_graphicsWorkspaceFront = cell;
    g_graphicsWorkspaceFrontSaved = cell;
    cell = g_graphicsWorkspaceStack[kGraphicsWorkspaceStackDepth];
    g_graphicsWorkspaceBack = cell;
    g_graphicsWorkspaceBackSaved = cell;
}

int32_t PushGraphicsWorkspace() {
    int32_t result = -1;
    int32_t depth = g_modelPacketState.workspaceDepth;
    if (depth < (int32_t)(kGraphicsWorkspaceStackDepth)) {
        ++depth;
        g_modelPacketState.workspaceDepth = depth;
        g_graphicsWorkspaceStack[depth] = g_graphicsWorkspaceFront;
        (&g_graphicsWorkspaceStack[kGraphicsWorkspaceStackDepth])[depth] = g_graphicsWorkspaceBack;
        result = 0;
    }
    return result;
}

int32_t PopGraphicsWorkspace() {
    int32_t result = -1;
    const int32_t depth = g_modelPacketState.workspaceDepth;
    if (depth > 0) {
        g_graphicsWorkspaceBack = (&g_graphicsWorkspaceStack[kGraphicsWorkspaceStackDepth])[depth];
        g_graphicsWorkspaceFront = g_graphicsWorkspaceStack[depth];
        g_modelPacketState.workspaceDepth = depth - 1;
        result = 0;
    }
    return result;
}
#else
void ResetGraphicsWorkspace() {
    g_graphicsWorkspaceDepth = 0;
    g_graphicsWorkspaceFront = g_graphicsWorkspaceStack[0];
    g_graphicsWorkspaceFrontSaved = g_graphicsWorkspaceStack[0];
    g_graphicsWorkspaceBack = g_graphicsWorkspaceStack[kGraphicsWorkspaceStackDepth];
    g_graphicsWorkspaceBackSaved = g_graphicsWorkspaceStack[kGraphicsWorkspaceStackDepth];
}

int32_t PushGraphicsWorkspace() {
    if (g_graphicsWorkspaceDepth >= (int32_t)(kGraphicsWorkspaceStackDepth))
        return -1;
    ++g_graphicsWorkspaceDepth;
    g_graphicsWorkspaceStack[g_graphicsWorkspaceDepth] = g_graphicsWorkspaceFront;
    g_graphicsWorkspaceStack[kGraphicsWorkspaceStackDepth + g_graphicsWorkspaceDepth] = g_graphicsWorkspaceBack;
    return 0;
}

int32_t PopGraphicsWorkspace() {
    if (g_graphicsWorkspaceDepth <= 0)
        return -1;
    g_graphicsWorkspaceBack = g_graphicsWorkspaceStack[kGraphicsWorkspaceStackDepth + g_graphicsWorkspaceDepth];
    g_graphicsWorkspaceFront = g_graphicsWorkspaceStack[g_graphicsWorkspaceDepth];
    --g_graphicsWorkspaceDepth;
    return 0;
}
#endif

void SetModelScale(float scale) {
    g_modelScale = scale;
    g_inverseModelScale = 1.0f / scale;
}

void SetAmbientLight(const Vector4 *colour) {
    g_ambientLight = *colour;
    {
    float intensity = g_ambientLight.z * 0.5899999737739563f;
    const float red = 0.29999998211860657f;
    const float blue = 0.11f;
    intensity = MultiplyAdd(red, g_ambientLight.y, intensity);
    intensity = MultiplyAdd(blue, g_ambientLight.w, intensity);
    g_ambientLight.x = intensity;
}
}

void SetLightColour(uint32_t index, const float *colour) {
    float *const record = (float *)g_lightRecords[index];
    ++colour;
    record[0x28 / 4] = *colour++;
    record[0x2c / 4] = *colour++;
    record[0x30 / 4] = *colour;
}

void SetLightIntensity_sdk(uint32_t index, float intensity) {
    ((float *)g_lightRecords[index])[0xac / 4] = intensity;
}

void SetLightProcessingEnabled(uint32_t enabled) {
    g_lightProcessingEnabled = enabled;
}

void SetLightType(uint32_t index, uint32_t type) {
    int16_t *const record = (int16_t *)g_lightRecords[index];
    record[1] = (int16_t)type;
    if (record[0] != 0) {
        const int32_t mode = (((int16_t *)g_lightRecords[index])[1] >> 3) & 1;
        const uint32_t clear = ~(1U << index);
        g_lightMaskByMode[1] = (g_lightMaskByMode[1] & clear) | ((uint32_t)mode << index);
        g_lightMaskByMode[0] = (g_lightMaskByMode[0] & clear) | ((uint32_t)(~mode & 1) << index);
        g_enabledLightMask = g_lightMaskByMode[0] | g_lightMaskByMode[1];
    }
}

void SetLightEnabled(uint32_t index, int32_t enabled) {
    uint32_t *word = &g_lightRecords[index][0];
    const uint32_t bit = 1U << (index & 31U);
    *word = (*word & 0xffff0000U) | (uint16_t)(enabled);
    g_lightMaskByMode[0] &= ~bit;
    {
    const uint32_t mode = (*word >> 19) & 1U;
    g_lightMaskByMode[1] &= ~bit;
    if (enabled == 1)
        g_lightMaskByMode[mode] |= bit;
    g_enabledLightMask = g_lightMaskByMode[0] | g_lightMaskByMode[1];
}
}

void SetLightPosition(uint32_t index, float x, float y, float z) {
    float *const record = (float *)g_lightRecords[index];
    record[0x34 / 4] = x;
    record[0x38 / 4] = y;
    record[0x3c / 4] = z;
}

void SetLightDirection(uint32_t index, float x, float y, float z) {
    float *const record = (float *)g_lightRecords[index];
    ((Vector3 *)&record[0x40 / 4])->x = x;
    record[0x44 / 4] = y;
    record[0x48 / 4] = z;
    Vector3_NormalizeInPlace((Vector3 *)(record + 0x40 / 4));
}

void SetLightRange(uint32_t index, float range) {
    float *const record = (float *)g_lightRecords[index];
    record[0xa0 / 4] = range;
    record[0x98 / 4] = range * range;
    record[0x90 / 4] = 1.0f / range;
}

static void SetLightConeSinCos(uint32_t index, float sine, float cosine) {
    float *const record = (float *)g_lightRecords[index];
    record[0xa4 / 4] = sine;
    record[0x58 / 4] = cosine;
    record[0x9c / 4] = 1.0f / (1.0f - cosine);
}

void SetLightAngle(uint32_t index, int32_t angle) {
    const float cosine = CosFixed(angle);
    SetLightConeSinCos(index, SinFixed(angle), cosine);
}

void CommitLightState() {
    const uint32_t count = g_lightProcessingEnabled == 0 ? 1U : kLightCount;
    { uint32_t index; for (index = 0; index < count; ++index) {
        uint32_t *const record = g_lightRecords[index];
        if (g_lightProcessingEnabled != 0 && (uint16_t)(record[0]) == 0)
            continue;
        {
    const float intensity = u32AsFloat(record[0xac / 4]);
        const float red = u32AsFloat(record[0x28 / 4]) * intensity;
        const float green = u32AsFloat(record[0x2c / 4]) * intensity;
        const float blue = u32AsFloat(record[0x30 / 4]) * intensity;
        record[0x18 / 4] = floatAsU32(red);
        record[0x1c / 4] = floatAsU32(green);
        record[0x20 / 4] = floatAsU32(blue);
        {
    float luminance = green * 0.5899999737739563f;
        const float redWeight = 0.29999998211860657f;
        const float blueWeight = 0.11f;
        luminance = MultiplyAdd(redWeight, red, luminance);
        luminance = MultiplyAdd(blueWeight, blue, luminance);
        record[0x14 / 4] = floatAsU32(luminance);
    }
}
} }
    TransformLightState();
}

void TransformLightState() {
    if ((int32_t)(g_lightProcessingEnabled) <= 0) {
        Vector3 direction;
        direction.x = u32AsFloat(g_lightRecords[0][0x40 / 4]);
        direction.y = u32AsFloat(g_lightRecords[0][0x44 / 4]);
        direction.z = u32AsFloat(g_lightRecords[0][0x48 / 4]);
        njCalcVector(0, &direction, &direction);
        g_lightRecords[0][0x68 / 4] = floatAsU32(direction.x);
        g_lightRecords[0][0x6c / 4] = floatAsU32(direction.y);
        g_lightRecords[0][0x70 / 4] = floatAsU32(direction.z);
        g_modelLightingMode = Single;
#if SHENMUE_IS_S1
        g_modelPacketState.vertexConverter = (Callback)(TransformSingleLitModelVertices);
        g_modelPacketState.lightPreparation = PrepareSingleModelLight;
        g_modelPacketState.dispatch = g_modelPacketSingleDispatch;
#endif
    } else {
        { uint32_t index; for (index = 0; index < kLightCount; ++index) {
            uint32_t *const record = g_lightRecords[index];
            if ((int32_t)(record[0]) <= 0)
                continue;
            {
    Vector3 direction;
    direction.x = u32AsFloat(record[0x40 / 4]);
    direction.y = u32AsFloat(record[0x44 / 4]);
    direction.z = u32AsFloat(record[0x48 / 4]);
            njCalcVector(0, &direction, &direction);
            record[0x68 / 4] = floatAsU32(direction.x);
            record[0x6c / 4] = floatAsU32(direction.y);
            record[0x70 / 4] = floatAsU32(direction.z);
            {
    Vector3 position;
    position.x = u32AsFloat(record[0x34 / 4]);
    position.y = u32AsFloat(record[0x38 / 4]);
    position.z = u32AsFloat(record[0x3c / 4]);
            njCalcPoint(0, &position, &position);
            record[0x5c / 4] = floatAsU32(position.x);
            record[0x60 / 4] = floatAsU32(position.y);
            record[0x64 / 4] = floatAsU32(position.z);
        }
}
} }
        g_modelLightingMode = Multiple;
#if SHENMUE_IS_S1
        g_modelPacketState.vertexConverter = (Callback)(TransformMultipleLitModelVertices);
        g_modelPacketState.lightPreparation = PrepareMultipleModelLights;
        g_modelPacketState.dispatch = g_modelPacketMultipleDispatch;
#endif
    }
}

void SnapshotVertexBufferPointers() {
    { size_t list; for (list = 0; list < kVertexListCount; ++list)
        g_vertexBufferBaselines[list] = g_sdkVertexBufferPointers[list]; }
}

void GetVertexBufferUsage(uint32_t *bytes) {
    { size_t list; for (list = 0; list < kVertexListCount; ++list)
        bytes[list] = g_sdkVertexBufferPointers[list] - g_vertexBufferBaselines[list]; }
}

void CollectSystemMetrics() {
    kmfGetInternalSystemMetrics(g_systemMetrics);
}

void SubmitFrame() {
#if !SHEN_AUTO_TEST_ENABLED && (defined(_DEBUG) || CX1_DC_BUILD_HASH)
    DrawDebugCommitHash();
#endif
    g_renderSubmissionActive = 1;
    kmRender();
    g_renderSubmissionActive = 0;
    kmFlipFrameBuffer();
#if SHEN_AUTO_TEST_ENABLED
    FinishFrame();
#endif
}

const int32_t kSystemDisplayModes[21] = {
    0x31, 0x00, 0x04, 0x10, 0x14, 0x20, 0x28, 0x24, 0x30, 0x38, 0x34, 0x02, 0x06, 0x12, 0x16, 0x22, 0x2a, 0x26, 0x32, 0x3a, 0x36};

#if (SHENMUE_IS_S1)
const Vector2i kModelViewportModes[21] = {{640, 480}, {320, 240}, {320, 240}, {640, 240}, {640, 240}, {320, 480}, {320, 480}, {320, 480},
    {640, 480}, {640, 480}, {640, 480}, {320, 240}, {320, 240}, {640, 240}, {640, 240}, {320, 480}, {320, 480}, {320, 480}, {640, 480}, {640, 480}, {640, 480}};
#endif

const uint32_t kDefaultLightRecord[kLightRecordWords] = {0, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0, 0, 0x3f800000, 0, 0, 0x3f800000, 0x3f800000, 0, 0, 0, 0, 0, 0x3f800000, 0, 0, 0x3f800000, 0,
    0, 0x3f800000, 0, 0, 0x3f800000, 0, 0x37800000, 0xff0f0f0f, 0x4f800000, 0x3f800000, 0x47800000, 0, 0, 0};
