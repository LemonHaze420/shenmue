#include "auto_test.hpp"
#include "platform/dc/sdk.hpp"
#include "common/types.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "platform/dc/am2_vector.hpp"
#include "common/native_sqrt.hpp"
#endif

#if SHENMUE_IS_DC

#if defined(_DEBUG) || (defined(SHENMUE_DC_BUILD_HASH) && SHENMUE_DC_BUILD_HASH)
#endif


#if SHENMUE_IS_S2
#include "platform/dc/mt7.hpp"
#include "s2/debug_screen_dc.hpp"
#include "s2/texture_cache_dc.hpp"
#endif

#include <cmath>

#if SHENMUE_IS_S2
#include "common/matrix_stack.hpp"
namespace shenmue {
namespace s2 {
bool PopCurrentMatrix(std::int32_t count);
}
} // namespace shenmue
#endif

namespace shenmue {
namespace dc {
namespace sdk {


// @verified - d
void InitializeMatrixConstantsNullsub() {
}

namespace {
inline float MultiplyAdd(float first, float second, float addend) {
#if SHENMUE_IS_S2
    return first * second + addend;
#else
    return __builtin_fmaf(first, second, addend);
#endif
}
inline float SquareRoot(float value) {
#if SHENMUE_IS_S2
    return ::sqrtf(value);
#else
    return __builtin_sqrtf(value);
#endif
}
std::uint32_t g_randomSeed = 1;
extern "C" void njPrintC(std::int32_t location, const char *text);
extern "C" void syHwInit2();
extern "C" void syCacheOCBP(void *memory, std::uint32_t bytes);
extern "C" void kmiDiscardRenderPipeline();
#if SHENMUE_IS_S2
extern "C" std::int32_t kmSetPaletteData(const std::uint32_t *colours);
#endif
extern "C" std::int32_t pdVibIsReady(std::uint32_t port);
extern "C" std::int32_t kdSetSetCondition(std::uint32_t port, std::uint32_t function, const void *data, std::uint32_t words);


} // namespace

void InitializeSystem(std::int32_t mode, std::uint32_t framebufferFlags, std::int32_t count) {
    const std::int32_t display = kSystemDisplayModes[mode] | ((framebufferFlags & 0x8000U) ? 0x10000 : 0);
    njInitSystem(display, static_cast<std::int32_t>(framebufferFlags & 0xfU), count);
    syHwInit2();
#if SHENMUE_IS_S2
    g_mt7DisplayWidth = kMT7SystemDisplayModes[mode].width;
    g_mt7DisplayHeight = kMT7SystemDisplayModes[mode].height;
    g_mt7Supersampling = (framebufferFlags & 0x8000U) != 0;
    g_mt7ExtendedPAL = static_cast<std::uint32_t>(mode) - 24U < 4U;
    g_mt7FramebufferFormat = kMT7FramebufferFormats[framebufferFlags & 0xfU];
    g_graphicsState.modelScale = 1.0f;
    SetMT7Viewport(0.0f, 0.0f, static_cast<float>(g_mt7DisplayWidth), static_cast<float>(g_mt7DisplayHeight));
    *reinterpret_cast<volatile std::uint32_t *>(kStoreQueueAddressControl0) = 0x0c;
    *reinterpret_cast<volatile std::uint32_t *>(kStoreQueueAddressControl1) = 0x0c;
    s2::g_defaultTextureSurfaceInitialized = 0;
    g_mt7AlphaBlendMask = 0x68;
#endif
}

// @verified - d
float SinFixed(std::int32_t angle) {
    float reduced = static_cast<float>(static_cast<std::uint16_t>(angle)) * kFixedAngleTurnRadians;
    reduced /= 65536.0f;
    reduced /= 2.0f;
    const float halfPi = 1.5707962512969971f;
    const std::int32_t quadrant = static_cast<std::int32_t>(reduced / halfPi + 0.5f);
    reduced -= static_cast<float>(quadrant) * halfPi;
    const float square = reduced * reduced;
    float fraction = 0.0f;
    for (std::int32_t divisor = 11; divisor >= 3; divisor -= 2)
        fraction = square / (static_cast<float>(divisor) - fraction);
    const float tangent = reduced / (1.0f - fraction);
    float denominator = 1.0f;
    denominator = MultiplyAdd(tangent, tangent, denominator);
    const float result = (tangent * 2.0f) / denominator;
    return quadrant & 1 ? -result : result;
}

// @verified - d
float CosFixed(std::int32_t angle) {
    std::int32_t folded = static_cast<std::uint16_t>(angle);
    if (folded > 0x8000)
        folded = 0x10000 - folded;
    return SinFixed(0x4000 - folded);
}

// @verified - d
float TanFixed(std::int32_t angle) {
    const std::uint16_t fixed = static_cast<std::uint16_t>(angle);
    if ((fixed & 0x7fffU) == 0x4000U)
        return 3.4028234663852886e+38f;
    float reduced = static_cast<float>(fixed) * kFixedAngleTurnRadians;
    reduced /= 65536.0f;
    const float halfPi = 1.5707962512969971f;
    const std::int32_t quadrant = static_cast<std::int32_t>(reduced / halfPi + 0.5f);
    reduced -= static_cast<float>(quadrant) * halfPi;
    const float square = reduced * reduced;
    float fraction = 0.0f;
    for (std::int32_t divisor = 13; divisor >= 3; divisor -= 2)
        fraction = square / (static_cast<float>(divisor) - fraction);
    const float tangent = reduced / (1.0f - fraction);
    if (!(quadrant & 1))
        return tangent;
    return tangent == 0.0f ? 3.4028234663852886e+38f : -1.0f / tangent;
}

#if SHENMUE_IS_S2
// @verified - d
float CosecantFixed(std::int32_t angle) {
    const std::uint16_t fixed = static_cast<std::uint16_t>(angle);
    if (fixed && fixed != 0x8000)
        return 1.0f / SinFixed(fixed);
    return 3.4028234663852886e+38f;
}

// @verified - d
float SecantFixed(std::int32_t angle) {
    const std::uint16_t fixed = static_cast<std::uint16_t>(angle);
    if (fixed != 0x4000 && fixed != 0xc000)
        return 1.0f / CosFixed(fixed);
    return 3.4028234663852886e+38f;
}

float SinhFixed(std::int32_t angle) {
    float value = static_cast<float>(static_cast<std::uint16_t>(angle));
    float scale;
    value *= 6.28318548202514648f;
    value *= 1.0f / 65536.0f;
    if (!(__builtin_fabsf(value) > 0.01f)) {
        scale = value * value / 6.0f + 1.0f;
    } else {
        value = fast_expf_approx(value);
        value -= 1.0f / value;
        scale = 0.5f;
    }
    return value * scale;
}

float SignedSquareRoot(float value) {
    if (value < 0.0f)
        return -NativeSqrt(-value);
    return NativeSqrt(value);
}
#endif

// @verified - d
float InverseSqrt(float value) {
    if (value == 0.0f)
        return 3.4028234663852886e+38f;
    value = SquareRoot(value);
    return 1.0f / value;
}


// @verified - d
std::uint32_t ArcTanFixed(float value) {
    const float reduced = value > 1.0f || value < -1.0f ? 1.0f / value : value;
    float fraction = 0.0f;
    for (std::int32_t step = 13; step > 0; --step) {
        const float index = static_cast<float>(step);
#if SHENMUE_IS_S2
        const float numerator = ((index * reduced) * index) * reduced;
        const float denominator = (fraction + 1.0f) + static_cast<float>(step * 2);
#else
        const float numerator = ((index * index) * reduced) * reduced;
        const float denominator = (static_cast<float>(step * 2) + fraction) + 1.0f;
#endif
        fraction = numerator / denominator;
    }
    const float radians = reduced / (fraction + 1.0f);
    const float scaled = ((radians + kFixedAngleTurnRadians) * 65536.0f) / kFixedAngleTurnRadians + 0.5f;
#if SHENMUE_IS_S2
    const std::int32_t truncated = TruncateToInt32(scaled);
    const std::uint32_t angle = static_cast<std::uint32_t>(truncated) & 0xffffU;
#else
    const std::uint32_t angle = static_cast<std::uint32_t>(static_cast<std::int32_t>(scaled)) & 0xffffU;
#endif
    if (value > 1.0f)
        return (0x4000U - angle) & 0xffffU;
    if (value < -1.0f)
        return (0xc000U - angle) & 0xffffU;
    return angle;
}

// @verified - d
std::uint32_t ArcTan2Fixed(float y, float x) {
    if (y > x) {
        if (-y > x)
            return x == 0.0f ? 0x8000U : (ArcTanFixed(y / x) + 0x8000U) & 0xffffU;
        return y == 0.0f ? 0x4000U : (0x4000U - ArcTanFixed(x / y)) & 0xffffU;
    }
    if (-y > x)
        return y == 0.0f ? 0xc000U : (0xc000U - ArcTanFixed(x / y)) & 0xffffU;
    return x == 0.0f ? 0U : ArcTanFixed(y / x);
}

// @verified - d
std::uint32_t ArcSinFixed(float value) {
    float magnitude = value;
    magnitude = __builtin_fabsf(magnitude);
    if (magnitude > 1.0f)
        return 0;
    float root = 1.0f - value * value;
    root = SquareRoot(root);
    if (root == 0.0f)
        return value > 0.0f ? 0x4000U : 0xc000U;
    return ArcTanFixed(value / root);
}

// @verified - d
std::uint32_t RandomInt() {
    g_randomSeed = LcgStep(g_randomSeed);
    return (g_randomSeed >> 16) & 0x7fffU;
}

// @verified - d
float RandomFloat() {
    return static_cast<float>(RandomInt()) * 0.000030517578125f;
}

// @verified - d
void SeedRandom(std::uint32_t seed) {
    g_randomSeed = seed;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
float TruncateFloat(float value) {
    const float magnitude = __builtin_fabsf(value);
    if (magnitude < 8388608.0f) {
        const std::int32_t whole = static_cast<std::int32_t>(magnitude);
        const float integral = static_cast<float>(whole);
        if (magnitude - integral != 0.0f) {
            if (value > 0.0f)
                return integral;
            return static_cast<float>(-whole);
        }
    }
    return value;
}

// @verified - d
float RoundAwayFromZero(float value) {
    const float magnitude = __builtin_fabsf(value);
    if (magnitude < 8388608.0f) {
        const std::int32_t whole = static_cast<std::int32_t>(magnitude);
        if (magnitude - static_cast<float>(whole) != 0.0f) {
            if (value > 0.0f)
                return static_cast<float>(whole + 1);
            return static_cast<float>(~whole);
        }
    }
    return value;
}
#endif

void PrintText(std::int32_t x, std::int32_t y, const char *text) {
#if SHENMUE_IS_S2
    s2::SetDebugScreenTextPosition(x, y);
    s2::DrawDebugScreenString(text);
#else
    njPrintC((x << 16) | y, text);
#endif
}

// @verified - d
std::int32_t StartVibration(std::uint32_t port, const std::uint8_t *packet) {
    if (!pdVibIsReady(port))
        return -2;
    const std::uint8_t parameters[4] = {packet[0], packet[1], packet[2], packet[3]};
    return kdSetSetCondition(port, kVibrationDeviceFunctionIndex, parameters, 1) < 0 ? -1 : 0;
}

// @verified - d
void PurgeDataCache(void *memory, std::uint32_t blocks) {
    std::uintptr_t address = reinterpret_cast<std::uintptr_t>(memory);
    for (std::uint32_t block = 0; block < blocks; ++block, address += 32)
        syCacheOCBP(reinterpret_cast<void *>(address), 1);
}

#if SHENMUE_IS_S2
GraphicsState g_graphicsState;
std::uint32_t g_paletteShadow[kPaletteShadowWords];
std::byte *g_graphicsWorkspaceBackStack[kGraphicsWorkspaceStackDepth];
std::byte *g_graphicsWorkspaceFrontStack[kGraphicsWorkspaceStackDepth];
#else
std::int16_t g_graphicsWorkspaceDepth = 0;
std::byte *g_graphicsWorkspaceStack[kGraphicsWorkspaceStackCells] = {};
std::byte *g_graphicsWorkspaceFront = 0;
std::byte *g_graphicsWorkspaceFrontSaved = 0;
std::byte *g_graphicsWorkspaceFrontBase = 0;
std::byte *g_graphicsWorkspaceBack = 0;
std::byte *g_graphicsWorkspaceBackSaved = 0;
std::byte *g_graphicsWorkspaceBackBase = 0;
#endif
std::uint32_t g_lightRecords[kLightCount][kLightRecordWords] = {};
ModelLightingMode g_modelLightingMode = Single;
std::uint32_t g_lightMaskByMode[2] = {};
std::uint32_t g_enabledLightMask = 0;
std::uint32_t g_lightProcessingEnabled = 0;
Vector4 g_ambientLight = {};
#if SHENMUE_IS_S2
asm(".global _nl_global_ambient\n.set _nl_global_ambient,__Q37shenmue2dc3sdk.g_ambientLight\n"
    ".global _nl_light\n.set _nl_light,__Q37shenmue2dc3sdk.g_lightRecords\n"
    ".global _nl_lightOn\n.set _nl_lightOn,__Q37shenmue2dc3sdk.g_enabledLightMask\n"
    ".global _nl_vertex_ptr\n.set _nl_vertex_ptr,__Q37shenmue2dc3sdk.g_graphicsState+0x2c\n"
    ".global _nl_vertex_end_ptr\n.set _nl_vertex_end_ptr,__Q37shenmue2dc3sdk.g_graphicsState+0x30\n"
    ".global _nl_lit_ptr\n.set _nl_lit_ptr,__Q37shenmue2dc3sdk.g_graphicsState+0x38\n"
    ".global _nl_lit_end_ptr\n.set _nl_lit_end_ptr,__Q37shenmue2dc3sdk.g_graphicsState+0x3c");
std::int32_t g_suspendedLightEnabled[kLightCount];
Vector4 g_suspendedLightColours[kLightCount];
const Vector4 kSuspendedLightColour = {};
const Vector3 kLightViewDirection = {0.0f, 0.0f, 1.0f};
#endif
#if !SHENMUE_IS_S2
float g_modelScale;
#endif
float g_inverseModelScale = 0.0f;
std::uint32_t g_reflectedLightingEnabled = 0;
Vector3 g_reflectorLocalDirection = {};
Vector3 g_reflectorWorldDirection = {};
Vector3 g_reflectorViewDirection = {};
float g_reflectedLightIntensity = 0.0f;
std::uint32_t g_vertexBufferBaselines[kVertexListCount] = {};
std::uint32_t g_systemMetrics[kSystemMetricsWords] = {};
volatile std::uint32_t g_renderSubmissionActive = 0;
std::uint32_t g_punchThroughBufferBytes = 0;
std::uint32_t g_printFlags = 0;

// @verified - d
void EnableReflectedLighting(const Vector3 *direction, float intensity) {
    g_reflectedLightingEnabled = 1;
    g_reflectorLocalDirection.x = direction->x;
    g_reflectorLocalDirection.y = direction->y;
    g_reflectorLocalDirection.z = direction->z;
    g_reflectedLightIntensity = intensity;
    njCalcVector(0, &g_reflectorLocalDirection, &g_reflectorWorldDirection);
}

// @verified - d
void DisableReflectedLighting() {
    g_reflectedLightingEnabled = 0;
}

void SetVertexWorkBase(void *memory) {
    const std::uintptr_t uncached = reinterpret_cast<std::uintptr_t>(memory) | 0xa0000000U;
    if (*reinterpret_cast<volatile std::uint32_t *>(kPvrRevisionRegister) >= 8)
        g_systemConfiguration[kConfigurationVertexBase] = uncached;
    else
        kmfSetVertexBufferBaseAddress(reinterpret_cast<void *>(uncached), 0);
    g_sdkUserVertexBuffer = reinterpret_cast<std::uint32_t *>(uncached);
    g_sdkUserVertexBufferBytes = kVertexWorkspaceEnd - (uncached & 0x1fffffffU);
}

void SetTextureMemorySize(std::uint32_t bytes) {
    g_systemConfiguration[kConfigurationTextureBytes] = bytes;
    g_sdkTextureMemoryBytes = bytes;
}

void InitializeRenderingMode() {
    if (*reinterpret_cast<volatile std::uint32_t *>(kPvrRevisionRegister) >= 8) {
        g_systemConfiguration[kConfigurationListType] = 0x20;
        g_systemConfiguration[kConfigurationFlags] |= 0x10;
    } else {
        kmChangeLatencyModel(1, 0x20);
    }
}

// @verified - d
void SetPunchThroughBufferSize(std::uint32_t bytes) {
    g_punchThroughBufferBytes = bytes;
}

#if SHENMUE_IS_S2
void SetVertexBufferSizes(std::int32_t opaque, std::int32_t opaqueModifier, std::int32_t transparent, std::int32_t transparentModifier) {
    const std::int32_t opaqueWords = g_systemConfiguration[kConfigurationListType] == 0x20 && !opaque ? -1 : opaque;
    kmiDiscardRenderPipeline();
    njInitVertexBuffer(opaqueWords, opaqueModifier, transparent, transparentModifier, 0);
#else
void SetVertexBufferSizes(
    std::int32_t opaque, std::int32_t opaqueModifier, std::int32_t transparent, std::int32_t transparentModifier, std::int32_t punchThrough) {
    const std::int32_t opaqueWords = g_systemConfiguration[kConfigurationListType] == 0x20 && !opaque ? -1 : opaque / 4;
    kmiDiscardRenderPipeline();
    njInitVertexBuffer(opaqueWords, opaqueModifier / 4, transparent / 4, transparentModifier / 4, punchThrough / 4);
#endif
#if SHENMUE_IS_S2
    if (!s2::g_defaultTextureSurfaceInitialized) {
        s2::InitializeDefaultTextureSurface();
        s2::g_defaultTextureSurfaceInitialized = 1;
    }
#endif
}

#if SHENMUE_IS_S2
void SetFogTableColour(std::uint32_t colour) {
    kmSetFogTableColor(colour);
}

void SetFogVertexColour(std::uint32_t colour) {
    kmSetFogVertexColor(colour);
}

void SetFogTable(float *table) {
    kmSetFogTable(table);
}

const std::uint32_t kPolygonCullingModes[4] = {0, 0x08000000, 0x10000000, 0x18000000};

void SetPolygonContextCulling(std::uint32_t mode) {
    KMVERTEXCONTEXT *const context = g_ninjaCurrentContext;
    context->ISPPARAMBUFFER = (context->ISPPARAMBUFFER & 0xe7ffffffU) | kPolygonCullingModes[mode];
}

void SetCullingRegister(float value) {
    kmSetCullingRegister(value);
}
#endif

// @verified - d
void SetBorderColour(std::uint32_t colour) {
    colour |= 0xff000000U;
    njSetBorderColor(colour);
}

#if !SHENMUE_IS_S2
void InitializePrint(void *texture) {
    g_printFlags = 0;
    std::uint32_t *const pixels = texture ? reinterpret_cast<std::uint32_t *>(static_cast<std::byte *>(texture) + 0x1c) : 0;
    njInitPrint(pixels, 0x80, texture ? 0x302 : 0x300);
}
#endif

// @verified - d
void EnablePrint() {
    g_printFlags |= 1;
}

#if SHENMUE_IS_S2
// @verified - d
std::uint32_t ReadTimerCounter() {
    return *reinterpret_cast<volatile std::uint32_t *>(0xffd8000cU);
}

// @verified - d
std::uint32_t GetTimerCounterDifference(std::uint32_t start, std::uint32_t end) {
    return start - end;
}
#endif

#if SHENMUE_IS_S2
// @verified - d
void DisablePrint() {
    g_printFlags &= ~1U;
}
#endif

// @verified - d
void RegisterWeatherTaskCallback(Callback callback) {
    njSetWaitVSyncFunction(callback, 0);
}

#if SHENMUE_IS_S2
// @verified - d
void InitializeGraphicsWorkspace(std::byte *begin, std::byte *end) {
    begin = reinterpret_cast<std::byte *>((reinterpret_cast<std::uintptr_t>(begin) + 31U) & ~std::uintptr_t(31));
    g_graphicsState.workspaceFrontBase = begin;
    g_graphicsState.workspaceDepth = 0;
    g_graphicsWorkspaceFrontStack[0] = begin;
    g_graphicsState.workspaceFront = begin;
    g_graphicsState.workspaceFrontSaved = begin;
    end = reinterpret_cast<std::byte *>((reinterpret_cast<std::uintptr_t>(end) + 31U) & ~std::uintptr_t(31));
    g_graphicsState.workspaceBackBase = end;
    g_graphicsWorkspaceBackStack[0] = end;
    g_graphicsState.workspaceBack = end;
    g_graphicsState.workspaceBackSaved = end;
}

void RestoreGraphicsWorkspace() {
    g_graphicsState.workspaceFront = g_graphicsState.workspaceFrontSaved;
    g_graphicsState.workspaceBack = g_graphicsState.workspaceBackSaved;
}
#else
// @verified - d
void InitializeGraphicsWorkspace(std::byte *begin, std::byte *end) {
    begin = reinterpret_cast<std::byte *>((reinterpret_cast<std::uintptr_t>(begin) + 31U) & ~std::uintptr_t(31));
    g_graphicsWorkspaceFrontBase = begin;
    g_graphicsWorkspaceDepth = 0;
    end = reinterpret_cast<std::byte *>((reinterpret_cast<std::uintptr_t>(end) + 31U) & ~std::uintptr_t(31));
    g_graphicsWorkspaceStack[0] = begin;
    g_graphicsWorkspaceFront = begin;
    g_graphicsWorkspaceFrontSaved = begin;
    g_graphicsWorkspaceBackBase = end;
    g_graphicsWorkspaceStack[kGraphicsWorkspaceStackDepth] = end;
    g_graphicsWorkspaceBack = end;
    g_graphicsWorkspaceBackSaved = end;
}
#endif

// @verified - d
void InitializationNullsub() {
}

// @verified - d
void InitializeLightState() {
    for (std::size_t light = 0; light < kLightCount; ++light) {
        for (std::size_t word = 0; word < kLightRecordWords; ++word)
            g_lightRecords[light][word] = kDefaultLightRecord[word];
    }
#if !SHENMUE_IS_S2
    g_lightMaskByMode[0] = 0;
    g_lightMaskByMode[1] = 0;
#endif
    g_enabledLightMask = 0;
#if !SHENMUE_IS_S2
    g_lightProcessingEnabled = 0;
#endif
}

#if SHENMUE_IS_S2
// @verified - d
void ResetGraphicsWorkspace() {
    g_graphicsState.workspaceDepth = 0;
    std::byte *workspace = g_graphicsWorkspaceFrontStack[0];
    g_graphicsState.workspaceFront = workspace;
    g_graphicsState.workspaceFrontSaved = workspace;
    workspace = g_graphicsWorkspaceBackStack[0];
    g_graphicsState.workspaceBack = workspace;
    g_graphicsState.workspaceBackSaved = workspace;
}

// @verified - d
std::int32_t PushGraphicsWorkspace() {
    std::int32_t result = -1;
    const std::int32_t depth = g_graphicsState.workspaceDepth;
    if (depth < static_cast<std::int32_t>(kGraphicsWorkspaceStackDepth)) {
        const std::int32_t next = depth + 1;
        g_graphicsState.workspaceDepth = next;
        g_graphicsWorkspaceFrontStack[next] = g_graphicsState.workspaceFront;
        g_graphicsWorkspaceBackStack[next] = g_graphicsState.workspaceBack;
        result = 0;
    }
    return result;
}

// @verified - d
std::int32_t PopGraphicsWorkspace() {
    std::int32_t result = -1;
    const std::int32_t depth = g_graphicsState.workspaceDepth;
    if (depth > 0) {
        g_graphicsState.workspaceBack = g_graphicsWorkspaceBackStack[depth];
        g_graphicsState.workspaceFront = g_graphicsWorkspaceFrontStack[depth];
        g_graphicsState.workspaceDepth = depth - 1;
        result = 0;
    }
    return result;
}
#else
// @verified - d
void ResetGraphicsWorkspace() {
    g_graphicsWorkspaceDepth = 0;
    g_graphicsWorkspaceFront = g_graphicsWorkspaceStack[0];
    g_graphicsWorkspaceFrontSaved = g_graphicsWorkspaceStack[0];
    g_graphicsWorkspaceBack = g_graphicsWorkspaceStack[kGraphicsWorkspaceStackDepth];
    g_graphicsWorkspaceBackSaved = g_graphicsWorkspaceStack[kGraphicsWorkspaceStackDepth];
}

// @verified - d
std::int32_t PushGraphicsWorkspace() {
    if (g_graphicsWorkspaceDepth >= static_cast<std::int32_t>(kGraphicsWorkspaceStackDepth))
        return -1;
    ++g_graphicsWorkspaceDepth;
    g_graphicsWorkspaceStack[g_graphicsWorkspaceDepth] = g_graphicsWorkspaceFront;
    g_graphicsWorkspaceStack[kGraphicsWorkspaceStackDepth + g_graphicsWorkspaceDepth] = g_graphicsWorkspaceBack;
    return 0;
}

// @verified - d
std::int32_t PopGraphicsWorkspace() {
    if (g_graphicsWorkspaceDepth <= 0)
        return -1;
    g_graphicsWorkspaceBack = g_graphicsWorkspaceStack[kGraphicsWorkspaceStackDepth + g_graphicsWorkspaceDepth];
    g_graphicsWorkspaceFront = g_graphicsWorkspaceStack[g_graphicsWorkspaceDepth];
    --g_graphicsWorkspaceDepth;
    return 0;
}
#endif

// @verified - d
void SetModelScale(float scale) {
#if SHENMUE_IS_S2
    g_graphicsState.modelScale = scale;
#else
    g_modelScale = scale;
    g_inverseModelScale = 1.0f / scale;
#endif
}

// @verified - d
void SetAmbientLight(const Vector4 *colour) {
#if SHENMUE_IS_S2
    const float *channels = &colour->x;
    g_ambientLight.x = *channels++;
    g_ambientLight.y = *channels++;
    g_ambientLight.z = *channels++;
    g_ambientLight.w = *channels;
    g_ambientLight.x = (0.3f * g_ambientLight.y + g_ambientLight.z * 0.5899999737739563f) + 0.10999999940395355f * g_ambientLight.w;
#else
    g_ambientLight = *colour;
    float intensity = g_ambientLight.z * 0.5899999737739563f;
    const float red = 0.29999998211860657f;
    const float blue = 0.10999999940395355f;
    intensity = MultiplyAdd(red, g_ambientLight.y, intensity);
    intensity = MultiplyAdd(blue, g_ambientLight.w, intensity);
    g_ambientLight.x = intensity;
#endif
}

// @verified - d
void SetLightColour(std::uint32_t index, const float *colour) {
    g_lightRecords[index][0x28 / 4] = floatAsU32(colour[1]);
    g_lightRecords[index][0x2c / 4] = floatAsU32(colour[2]);
    g_lightRecords[index][0x30 / 4] = floatAsU32(colour[3]);
}

// @verified - d
void SetLightIntensity(std::uint32_t index, float intensity) {
    g_lightRecords[index][0xac / 4] = floatAsU32(intensity);
}

// @verified - d
void SetLightProcessingEnabled(std::uint32_t enabled) {
    g_lightProcessingEnabled = enabled;
}

// @verified - d
void SetLightType(std::uint32_t index, std::uint32_t type) {
#if SHENMUE_IS_S2
    reinterpret_cast<std::int16_t *>(g_lightRecords[index])[1] = type;
#else
    std::uint32_t &word = g_lightRecords[index][0];
    word = (word & 0xffffU) | ((type & 0xffffU) << 16);
    if (word & 0xffffU) {
        const std::uint32_t bit = 1U << (index & 31U);
        const std::uint32_t mode = (type >> 3) & 1U;
        g_lightMaskByMode[1] = (g_lightMaskByMode[1] & ~bit) | (mode ? bit : 0U);
        g_lightMaskByMode[0] = (g_lightMaskByMode[0] & ~bit) | (mode ? 0U : bit);
        g_enabledLightMask = g_lightMaskByMode[0] | g_lightMaskByMode[1];
    }
#endif
}

void SetLightEnabled(std::uint32_t index, std::int32_t enabled) {
#if SHENMUE_IS_S2
    *reinterpret_cast<std::int16_t *>(g_lightRecords[index]) = enabled;
    index = 1U << index;
    g_enabledLightMask |= index;
    if (!enabled)
        g_enabledLightMask ^= index;
#else
    std::uint32_t &word = g_lightRecords[index][0];
    const std::uint32_t bit = 1U << (index & 31U);
    word = (word & 0xffff0000U) | static_cast<std::uint16_t>(enabled);
    g_lightMaskByMode[0] &= ~bit;
    const std::uint32_t mode = (word >> 19) & 1U;
    g_lightMaskByMode[1] &= ~bit;
    if (enabled == 1)
        g_lightMaskByMode[mode] |= bit;
    g_enabledLightMask = g_lightMaskByMode[0] | g_lightMaskByMode[1];
#endif
}

#if SHENMUE_IS_S2
void SuspendLights() {
    for (std::int32_t index = 0; index <= 15; ++index) {
        g_suspendedLightEnabled[index] = *reinterpret_cast<std::int16_t *>(g_lightRecords[index]);
        g_suspendedLightColours[index].x = reinterpret_cast<float *>(g_lightRecords[index])[0x14 / 4];
        g_suspendedLightColours[index].y = reinterpret_cast<float *>(g_lightRecords[index])[0x18 / 4];
        g_suspendedLightColours[index].z = reinterpret_cast<float *>(g_lightRecords[index])[0x1c / 4];
        g_suspendedLightColours[index].w = reinterpret_cast<float *>(g_lightRecords[index])[0x20 / 4];
        SetLightModelColour(index, &kSuspendedLightColour);
        *reinterpret_cast<std::int16_t *>(g_lightRecords[index]) = 0;
    }
    g_enabledLightMask = 0;
}

void ResumeLights() {
    g_enabledLightMask = 0;
    std::uint32_t bit = 1;
    for (std::int32_t index = 0; index <= 15; ++index) {
        reinterpret_cast<float *>(g_lightRecords[index])[0x14 / 4] = g_suspendedLightColours[index].x;
        reinterpret_cast<float *>(g_lightRecords[index])[0x18 / 4] = g_suspendedLightColours[index].y;
        reinterpret_cast<float *>(g_lightRecords[index])[0x1c / 4] = g_suspendedLightColours[index].z;
        reinterpret_cast<float *>(g_lightRecords[index])[0x20 / 4] = g_suspendedLightColours[index].w;
        *reinterpret_cast<std::int16_t *>(g_lightRecords[index]) = g_suspendedLightEnabled[index];
        if (*reinterpret_cast<std::int16_t *>(g_lightRecords[index]) == 1)
            g_enabledLightMask |= bit;
        bit += bit;
    }
}

void GetAmbientLight(Vector4 *colour) {
    float *channels = &colour->x;
    *channels++ = g_ambientLight.x;
    *channels++ = g_ambientLight.y;
    *channels++ = g_ambientLight.z;
    *channels = g_ambientLight.w;
}

void SetAmbientLightValue(const Vector4 *colour) {
    const float *channels = &colour->x;
    g_ambientLight.x = *channels++;
    g_ambientLight.y = *channels++;
    g_ambientLight.z = *channels++;
    g_ambientLight.w = *channels;
}
#endif

// @verified - d
void SetLightPosition(std::uint32_t index, float x, float y, float z) {
#if SHENMUE_IS_S2
    float *const light = reinterpret_cast<float *>(g_lightRecords[index]);
    light[0x34 / 4] = x;
    light[0x38 / 4] = y;
    light[0x3c / 4] = z;
#else
    g_lightRecords[index][0x34 / 4] = floatAsU32(x);
    g_lightRecords[index][0x38 / 4] = floatAsU32(y);
    g_lightRecords[index][0x3c / 4] = floatAsU32(z);
#endif
}

// @verified - d
void SetLightDirection(std::uint32_t index, float x, float y, float z) {
#if SHENMUE_IS_S2
    std::uint32_t *const light = g_lightRecords[index];
    *reinterpret_cast<float *>(light + 0x40 / 4) = x;
    *reinterpret_cast<float *>(light + 0x44 / 4) = y;
    *reinterpret_cast<float *>(light + 0x48 / 4) = z;
    am2Vector3NormalizeInPlace(reinterpret_cast<Vector3 *>(light + 0x40 / 4));
#else
    Vector3 direction = {x, y, z};
    Vector3::NormalizeInPlace(direction);
    g_lightRecords[index][0x40 / 4] = floatAsU32(direction.x);
    g_lightRecords[index][0x44 / 4] = floatAsU32(direction.y);
    g_lightRecords[index][0x48 / 4] = floatAsU32(direction.z);
#endif
}

#if SHENMUE_IS_S2
void SetLightRange(std::uint32_t index, float range) {
    reinterpret_cast<float &>(g_lightRecords[index][0xa0 / 4]) = range;
    reinterpret_cast<float &>(g_lightRecords[index][0x98 / 4]) = range * range;
    reinterpret_cast<float &>(g_lightRecords[index][0x90 / 4]) = 1.0f / range;
}
#else
void SetLightRange(std::uint32_t index, float range) {
    g_lightRecords[index][0xa0 / 4] = floatAsU32(range);
    g_lightRecords[index][0x98 / 4] = floatAsU32(range * range);
    g_lightRecords[index][0x90 / 4] = floatAsU32(1.0f / range);
}
#endif


void SetLightFalloff(std::uint32_t index, float falloff) {
    g_lightRecords[index][0x4c / 4] = floatAsU32(std::pow(falloff, 8.0f));
}

#if SHENMUE_IS_S2
void SetLightAngleSinCos(std::uint32_t index, float sine, float cosine) {
    reinterpret_cast<float &>(g_lightRecords[index][0xa4 / 4]) = sine;
    reinterpret_cast<float &>(g_lightRecords[index][0x58 / 4]) = cosine;
    reinterpret_cast<float &>(g_lightRecords[index][0x9c / 4]) = 1.0f / (1.0f - cosine);
}

// @verified - d
void SetLightAngleCosine(std::uint32_t index, float cosine) {
    SetLightAngleSinCos(index, NativeSqrt(1.0f - cosine * cosine), cosine);
}

// @verified - d
void SetLightAngle(std::uint32_t index, std::int32_t angle) {
    const float sine = SinFixed(angle);
    SetLightAngleSinCos(index, sine, CosFixed(angle));
}
#else
void SetLightAngle(std::uint32_t index, std::int32_t angle) {
    const float cosine = CosFixed(angle);
    const float sine = SinFixed(angle);
    g_lightRecords[index][0xa4 / 4] = floatAsU32(sine);
    g_lightRecords[index][0x58 / 4] = floatAsU32(cosine);
    g_lightRecords[index][0x9c / 4] = floatAsU32(1.0f / (1.0f - cosine));
}
#endif

void CommitLightState() {
    const std::uint32_t count = g_lightProcessingEnabled == 0 ? 1U : kLightCount;
    for (std::uint32_t index = 0; index < count; ++index) {
        std::uint32_t *const record = g_lightRecords[index];
        if (g_lightProcessingEnabled != 0 && static_cast<std::uint16_t>(record[0]) == 0)
            continue;
        const float intensity = u32AsFloat(record[0xac / 4]);
        const float red = u32AsFloat(record[0x28 / 4]) * intensity;
        const float green = u32AsFloat(record[0x2c / 4]) * intensity;
        const float blue = u32AsFloat(record[0x30 / 4]) * intensity;
        record[0x18 / 4] = floatAsU32(red);
        record[0x1c / 4] = floatAsU32(green);
        record[0x20 / 4] = floatAsU32(blue);
        float luminance = green * 0.5899999737739563f;
        const float redWeight = 0.29999998211860657f;
        const float blueWeight = 0.10999999940395355f;
        luminance = MultiplyAdd(redWeight, red, luminance);
        luminance = MultiplyAdd(blueWeight, blue, luminance);
        record[0x14 / 4] = floatAsU32(luminance);
    }
    TransformLightState();
}

#if !SHENMUE_IS_S2
void TransformLightState() {
    if (static_cast<std::int32_t>(g_lightProcessingEnabled) <= 0) {
        Vector3 direction = {u32AsFloat(g_lightRecords[0][0x40 / 4]), u32AsFloat(g_lightRecords[0][0x44 / 4]), u32AsFloat(g_lightRecords[0][0x48 / 4])};
        njCalcVector(0, &direction, &direction);
        g_lightRecords[0][0x68 / 4] = floatAsU32(direction.x);
        g_lightRecords[0][0x6c / 4] = floatAsU32(direction.y);
        g_lightRecords[0][0x70 / 4] = floatAsU32(direction.z);
        g_modelLightingMode = Single;
    } else {
        for (std::uint32_t index = 0; index < kLightCount; ++index) {
            std::uint32_t *const record = g_lightRecords[index];
            if (static_cast<std::int32_t>(record[0]) <= 0)
                continue;
            Vector3 direction = {u32AsFloat(record[0x40 / 4]), u32AsFloat(record[0x44 / 4]), u32AsFloat(record[0x48 / 4])};
            njCalcVector(0, &direction, &direction);
            record[0x68 / 4] = floatAsU32(direction.x);
            record[0x6c / 4] = floatAsU32(direction.y);
            record[0x70 / 4] = floatAsU32(direction.z);
            Vector3 position = {u32AsFloat(record[0x34 / 4]), u32AsFloat(record[0x38 / 4]), u32AsFloat(record[0x3c / 4])};
            njCalcPoint(0, &position, &position);
            record[0x5c / 4] = floatAsU32(position.x);
            record[0x60 / 4] = floatAsU32(position.y);
            record[0x64 / 4] = floatAsU32(position.z);
        }
        g_modelLightingMode = Multiple;
    }
}
#endif

void SnapshotVertexBufferPointers() {
    for (std::size_t list = 0; list < kVertexListCount; ++list)
        g_vertexBufferBaselines[list] = g_sdkVertexBufferPointers[list];
}

void GetVertexBufferUsage(std::uint32_t *bytes) {
    for (std::size_t list = 0; list < kVertexListCount; ++list)
        bytes[list] = g_sdkVertexBufferPointers[list] - g_vertexBufferBaselines[list];
}

void CollectSystemMetrics() {
    kmfGetInternalSystemMetrics(g_systemMetrics);
}

#if SHENMUE_IS_S2
// @verified - d
extern "C" void FlushPaletteData() {
    if (g_graphicsState.paletteDirty) {
        g_graphicsState.paletteDirty = 0;
        kmSetPaletteData(g_paletteShadow);
    }
}
#endif

void SubmitFrame() {
#if !SHEN_AUTO_TEST_ENABLED && (defined(_DEBUG) || (defined(SHENMUE_DC_BUILD_HASH) && SHENMUE_DC_BUILD_HASH))
#if SHENMUE_IS_S2
    s2::DrawDebugCommitHash();
#else
    s1::DrawDebugCommitHash();
#endif
#endif
    g_renderSubmissionActive = 1;
    kmRender();
    g_renderSubmissionActive = 0;
    kmFlipFrameBuffer();
#if SHEN_AUTO_TEST_ENABLED
    auto_test::FinishFrame();
#endif
}

#if SHENMUE_IS_S2
struct PolygonContextMode {
    std::uint32_t listType;
    std::uint32_t colourType;
    std::uint32_t shadingMode;
    std::uint32_t useAlpha;
    std::uint32_t useSpecular;
};

const PolygonContextMode kPolygonContextModes[48] = {
    {0, 1, 1, 0, 0}, {2, 1, 1, 0, 0}, {0, 0, 1, 0, 0}, {2, 0, 1, 0, 0}, {0, 1, 1, 1, 0}, {2, 1, 1, 1, 0}, {0, 0, 1, 1, 0}, {2, 0, 1, 1, 0},
    {0, 1, 1, 0, 1}, {2, 1, 1, 0, 1}, {0, 0, 1, 0, 1}, {2, 0, 1, 0, 1}, {0, 1, 1, 1, 1}, {2, 1, 1, 1, 1}, {0, 0, 1, 1, 1}, {2, 0, 1, 1, 1},
    {0, 1, 3, 0, 0}, {2, 1, 3, 0, 0}, {0, 0, 3, 0, 0}, {2, 0, 3, 0, 0}, {0, 1, 3, 1, 0}, {2, 1, 3, 1, 0}, {0, 0, 3, 1, 0}, {2, 0, 3, 1, 0},
    {0, 1, 3, 0, 1}, {2, 1, 3, 0, 1}, {0, 0, 3, 0, 1}, {2, 0, 3, 0, 1}, {0, 1, 3, 1, 1}, {2, 1, 3, 1, 1}, {0, 0, 3, 1, 1}, {2, 0, 3, 1, 1},
    {0, 1, 2, 0, 0}, {2, 1, 2, 0, 0}, {0, 0, 2, 0, 0}, {2, 0, 2, 0, 0}, {0, 1, 2, 1, 0}, {2, 1, 2, 1, 0}, {0, 0, 2, 1, 0}, {2, 0, 2, 1, 0},
    {0, 1, 2, 0, 1}, {2, 1, 2, 0, 1}, {0, 0, 2, 0, 1}, {2, 0, 2, 0, 1}, {0, 1, 2, 1, 1}, {2, 1, 2, 1, 1}, {0, 0, 2, 1, 1}, {2, 0, 2, 1, 1}
};
PolygonContextMode g_polygonContextState;

// @verified - d
void SetPolygonContextMode(std::uint32_t mode) {
    KMVERTEXCONTEXT *const context = g_ninjaCurrentContext;
    context->RenderState = KM_LISTTYPE | KM_COLORTYPE | KM_SHADINGMODE | KM_USEALPHA | KM_USESPECULAR;
    std::uint32_t listType;
    std::uint32_t colourType;
    std::uint32_t shadingMode;
    std::uint32_t useAlpha;
    std::uint32_t useSpecular;
    context->ListType = static_cast<KMLISTTYPE>(listType = kPolygonContextModes[mode].listType);
    context->ColorType = static_cast<KMCOLORTYPE>(colourType = kPolygonContextModes[mode].colourType);
    context->ShadingMode = static_cast<KMSHADINGMODE>(shadingMode = kPolygonContextModes[mode].shadingMode);
    context->bUseAlpha = useAlpha = kPolygonContextModes[mode].useAlpha;
    context->bUseSpecular = useSpecular = kPolygonContextModes[mode].useSpecular;
    g_polygonContextState.listType = listType;
    g_polygonContextState.colourType = colourType;
    g_polygonContextState.shadingMode = shadingMode;
    g_polygonContextState.useAlpha = useAlpha;
    g_polygonContextState.useSpecular = useSpecular;
    kmProcessVertexRenderState(context);
}

// @verified - d
void SetPolygonContextShading(std::uint32_t mode) {
    KMVERTEXCONTEXT *const context = g_ninjaCurrentContext;
    const KMDWORD isp = context->ISPPARAMBUFFER;
    const std::uint32_t shadingMode = kPolygonContextModes[mode].shadingMode;
    context->ShadingMode = static_cast<KMSHADINGMODE>(shadingMode);
    context->ISPPARAMBUFFER = (isp & 0xfcffffffU) | (shadingMode << 24);
}

// @verified - d
void UpdatePolygonContextSpecular(KMFILTERMODE filterMode) {
    KMVERTEXCONTEXT *const context = g_ninjaCurrentContext;
    const KMDWORD tsp = context->TSPPARAMBUFFER;
    context->FilterMode = filterMode;
    context->TSPPARAMBUFFER = (tsp & 0xffdfffffU) | (context->bUseSpecular << 21);
}

// @verified - d
void UpdatePolygonContextAlpha(KMFILTERMODE filterMode) {
    KMVERTEXCONTEXT *const context = g_ninjaCurrentContext;
    const KMDWORD tsp = context->TSPPARAMBUFFER;
    context->FilterMode = filterMode;
    context->TSPPARAMBUFFER = (tsp & 0xffefffffU) | (context->bUseAlpha << 20);
}

// @verified - d
void InitializePolygonContext(KMVERTEXCONTEXT *context) {
    context->RenderState = 0x03f3ffff;
    context->ParamType = KM_POLYGON;
    context->ListType = KM_OPAQUE_POLYGON;
    context->ColorType = KM_FLOATINGCOLOR;
    context->bUseSpecular = FALSE;
    context->UVFormat = KM_32BITUV;
    context->DepthMode = KM_GREATER;
    context->CullingMode = KM_NOCULLING;
    context->reserved00 = 0;
    context->ShadingMode = KM_NOTEXTUREGOURAUD;
    context->SelectModifier = KM_NOMODIFIER;
    context->bZWriteDisable = FALSE;
    context->SRCBlendingMode = KM_SRCALPHA;
    context->DSTBlendingMode = KM_INVSRCALPHA;
    context->bSRCSel = FALSE;
    context->bDSTSel = FALSE;
    context->FogMode = KM_NOFOG;
    context->bUseSpecular = FALSE;
    context->bUseAlpha = FALSE;
    context->bIgnoreTextureAlpha = FALSE;
    context->ClampUV = KM_NOCLAMP;
    context->FlipUV = KM_NOFLIP;
    context->FilterMode = KM_POINT_SAMPLE;
    context->bSuperSample = FALSE;
    context->MipMapAdjust = KM_MIPMAP_D_ADJUST_1_00;
    context->TextureShadingMode = KM_MODULATE_ALPHA;
    context->pTextureSurfaceDesc = 0;
    context->bColorClamp = FALSE;
    context->PaletteBank = 0;
    context->fFaceColorAlpha = 1.0f;
    context->fFaceColorRed = 1.0f;
    context->fFaceColorGreen = 1.0f;
    context->fFaceColorBlue = 1.0f;
    context->fOffsetColorAlpha = 1.0f;
    context->fOffsetColorRed = 1.0f;
    context->fOffsetColorGreen = 1.0f;
    context->fOffsetColorBlue = 1.0f;
    kmProcessVertexRenderState(context);
    kmSetVertexRenderState(context);
}

// @verified - d
void HaltWithErrorBorder(std::int32_t error) {
    std::uint32_t colour;
    switch (error) {
    case 1:
        colour = 0xff0000ffU;
        break;
    case 2:
        colour = 0xffff0000U;
        break;
    case 3:
        colour = 0xff00ff00U;
        break;
    case 4:
        colour = 0xffff00ffU;
        break;
    }
    njSetBorderColor(colour);
    for (;;) {
    }
}

// @verified - d
void FatalErrorNullsub() {
}

// @verified - d
void EnableAnotherModifier() {
    kmUseAnotherModifier(1);
}

// @verified - d
void SetPunchThroughAlphaReference(std::uint32_t reference) {
    *reinterpret_cast<volatile std::uint32_t *>(0xa05f811cU) = reference;
}
#endif

#if SHENMUE_IS_S2
void TransformLightRecords() {
    ::shenmue::matrix_stack::Matrix4x4_Push(0);
    Matrix4x4::NormalizeAndSetTransformMatrix();
    for (std::int32_t index = 0; index <= 15; ++index) {
        std::uint32_t *const record = g_lightRecords[index];
        if (static_cast<std::int16_t>(record[0])) {
            Matrix4x4::Transform(*reinterpret_cast<const Vector3 *>(record + 0x68 / 4), *reinterpret_cast<Vector3 *>(record + 0x80 / 4));
            Matrix4x4::TransformPoint(*reinterpret_cast<const Vector3 *>(record + 0x5c / 4), *reinterpret_cast<Vector3 *>(record + 0x74 / 4));
        }
    }
    s2::PopCurrentMatrix(1);
}

void TransformSingleLightRecord() {
    Matrix4x4::AffineProjectionSwap();
    Matrix4x4::Transform(*reinterpret_cast<const Vector3 *>(g_lightRecords[0] + 0x68 / 4), *reinterpret_cast<Vector3 *>(g_lightRecords[0] + 0x80 / 4));
    Matrix4x4::Transform(kLightViewDirection, g_lightViewDirection);
    Matrix4x4::AffineProjectionSwap();
}
#endif

} // namespace sdk
} // namespace dc
} // namespace shenmue

#endif
