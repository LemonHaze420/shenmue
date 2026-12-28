#if SHENMUE_DC_HOST
#include "platform/dc/host/math/host_math.hpp"
#endif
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
#include "platform/dc/mt7_display.hpp"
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
#if (!SHENMUE_S2_GCC295 || SHENMUE_DC_HOST)
extern "C" std::int32_t pdVibIsReady(std::uint32_t port);
extern "C" std::int32_t kdSetSetCondition(std::uint32_t port, std::uint32_t function, const void *data, std::uint32_t words);
#endif


} // namespace

#if SHENMUE_IS_S2
const MT7SystemDisplayMode kMT7SystemDisplayModes[28] = {
    {SHEN_FIELD(videoStandard) 1, SHEN_FIELD(hardwareMode) 1, SHEN_FIELD(width) 640, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 0, SHEN_FIELD(hardwareMode) 0, SHEN_FIELD(width) 320, SHEN_FIELD(height) 240},
    {SHEN_FIELD(videoStandard) 0, SHEN_FIELD(hardwareMode) 4, SHEN_FIELD(width) 320, SHEN_FIELD(height) 240},
    {SHEN_FIELD(videoStandard) 0, SHEN_FIELD(hardwareMode) 0x10, SHEN_FIELD(width) 640, SHEN_FIELD(height) 240},
    {SHEN_FIELD(videoStandard) 0, SHEN_FIELD(hardwareMode) 0x14, SHEN_FIELD(width) 640, SHEN_FIELD(height) 240},
    {SHEN_FIELD(videoStandard) 0, SHEN_FIELD(hardwareMode) 0x20, SHEN_FIELD(width) 320, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 0, SHEN_FIELD(hardwareMode) 0x28, SHEN_FIELD(width) 320, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 0, SHEN_FIELD(hardwareMode) 0x24, SHEN_FIELD(width) 320, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 0, SHEN_FIELD(hardwareMode) 0x30, SHEN_FIELD(width) 640, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 0, SHEN_FIELD(hardwareMode) 0x38, SHEN_FIELD(width) 640, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 0, SHEN_FIELD(hardwareMode) 0x34, SHEN_FIELD(width) 640, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 2, SHEN_FIELD(width) 320, SHEN_FIELD(height) 240},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 6, SHEN_FIELD(width) 320, SHEN_FIELD(height) 240},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 0x12, SHEN_FIELD(width) 640, SHEN_FIELD(height) 240},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 0x16, SHEN_FIELD(width) 640, SHEN_FIELD(height) 240},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 0x22, SHEN_FIELD(width) 320, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 0x2a, SHEN_FIELD(width) 320, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 0x26, SHEN_FIELD(width) 320, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 0x32, SHEN_FIELD(width) 640, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 0x3a, SHEN_FIELD(width) 640, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 0x36, SHEN_FIELD(width) 640, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 1, SHEN_FIELD(hardwareMode) 1, SHEN_FIELD(width) 640, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 1, SHEN_FIELD(hardwareMode) 1, SHEN_FIELD(width) 640, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 1, SHEN_FIELD(hardwareMode) 1, SHEN_FIELD(width) 640, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 0x7a, SHEN_FIELD(width) 640, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 0x52, SHEN_FIELD(width) 640, SHEN_FIELD(height) 240},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 0x7a, SHEN_FIELD(width) 640, SHEN_FIELD(height) 480},
    {SHEN_FIELD(videoStandard) 2, SHEN_FIELD(hardwareMode) 0x76, SHEN_FIELD(width) 640, SHEN_FIELD(height) 480},
};
const std::int32_t kMT7FramebufferFormats[6] = {0, 1, -1, 3, 4, 5};
#endif

#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
extern "C" {
int kmInitDevice(std::uint32_t standard);
int kmfSetFatalErrorCallback(void (*callback)(std::int32_t));
int kmSetBackGroundRenderState(KMVERTEXCONTEXT *context);
int kmSetWaitVsyncCount(std::int32_t count);
}

void InitializePolygonContext(KMVERTEXCONTEXT *context);
void InitializeBackgroundContext(KMVERTEXCONTEXT *context);
void HaltWithErrorBorder(std::int32_t error);
void FatalErrorNullsub();

extern std::int32_t g_newPvrRevision, g_renderBufferCount;
void ConfigureRenderingBuffers(std::uint32_t bytes);
std::int32_t g_waitVsyncCount;
KMVERTEXCONTEXT g_backgroundContext, g_defaultContext;
std::int32_t g_contextFlags, g_textureFlags, g_displayFlags;
float g_backgroundColour[4];
std::int32_t g_backgroundParameters[4];

// @verified - d
void ApplyExtendedPAL(KMPALEXTINFO *info) {
    info->nPALExtMode = g_mt7PALHeightRatio;
}

void InitializeVertexDma() {
    volatile std::int32_t retry, status;
    volatile std::uint32_t *const channel = reinterpret_cast<volatile std::uint32_t *>(0xffa00020);
    channel[0] = 0;
    channel[3] = 0x1201;
    *reinterpret_cast<volatile std::uint32_t *>(0xffa00040) = 0x8201;
    status = *reinterpret_cast<std::uint32_t *>(0xffa00040);
    while (status != 0x8201) {
        for (retry = 0; retry <= 0xffff; ++retry) {
        }
        *reinterpret_cast<volatile std::uint32_t *>(0xffa00040) = 0x8201;
        status = *reinterpret_cast<std::uint32_t *>(0xffa00040);
    }
}

void SetFatalErrorHandler(std::int32_t ignore) {
    if (ignore == 0)
        kmfSetFatalErrorCallback(HaltWithErrorBorder);
    else
        kmfSetFatalErrorCallback(reinterpret_cast<void (*)(std::int32_t)>(FatalErrorNullsub));
}

void InitializeGraphicsDevice(std::int32_t mode, std::uint32_t framebufferFlags, std::int32_t count, std::int32_t) {
    g_vgaMode = 0;
    if (mode == 0)
        g_vgaMode = 1;
    g_mt7ExtendedPAL = 0;
    if (static_cast<std::uint32_t>(mode) - 24U < 4U)
        g_mt7ExtendedPAL = 1;

    std::uint32_t sr;
#if SHENMUE_DC_HOST
    sr = s2_host_get_status();
#else
    asm volatile("stc sr,%0" : "=r"(sr));
#endif
    sr = (sr & ~0xf0U) | 0xe0U;
#if SHENMUE_DC_HOST
    s2_host_set_status(sr);
#else
    asm volatile("ldc %0,sr" : : "r"(sr) : "memory");
#endif
    if (*reinterpret_cast<volatile std::int32_t *>(kPvrRevisionRegister) > 7)
        g_newPvrRevision = 1;
    else
        g_newPvrRevision = 0;
#if !SHENMUE_DC_HOST
    asm volatile("ldc %0,gbr" : : "r"(&g_graphicsState) : "memory");
#endif
    InitializeVertexDma();

    g_display.dither = 0;
    g_display.supersampling = 0;
    if (framebufferFlags & 0x80U)
        g_display.dither = 1;
    if (framebufferFlags & 0x8000U)
        g_display.supersampling = 1;
    g_mt7FramebufferFormat = kMT7FramebufferFormats[framebufferFlags & 0xfU];
    kmInitDevice(kMT7SystemDisplayModes[mode].videoStandard);
    if (g_mt7ExtendedPAL == 1)
        kmSetPALEXTCallback(ApplyExtendedPAL, 0);
    kmSetDisplayMode(kMT7SystemDisplayModes[mode].hardwareMode, g_mt7FramebufferFormat, g_display.dither, g_display.supersampling);
    const MT7SystemDisplayMode *display;
    g_display.width = (display = &kMT7SystemDisplayModes[mode])->width;
    g_display.height = display->height;

    InitializeBackgroundContext(&g_backgroundContext);
    InitializePolygonContext(&g_defaultContext);
    g_ninjaCurrentContext = &g_defaultContext;
    g_contextFlags = 0;
    s2::g_boundTextureCacheSurface = -1;
    g_textureFlags = 0;
    g_displayFlags = 0;
    s2::g_textureCreationCount = 0;
    g_backgroundColour[0] = 0.0f;
    g_backgroundColour[1] = 0.0f;
    g_backgroundColour[2] = 0.0f;
    g_backgroundColour[3] = 0.0f;
    g_backgroundParameters[0] = 0;
    g_backgroundParameters[1] = 0;
    g_backgroundParameters[2] = 0;
    g_backgroundParameters[3] = 0;
    g_graphicsState.modelScale = 1.0f;
    g_graphicsState.unknown44 = 0;
    SetMT7Viewport(0.0f, 0.0f, static_cast<float>(g_display.width), static_cast<float>(g_display.height));
    kmSetCullingRegister(0.2f);
    struct QueueAddressControl {
        volatile std::uint32_t address0, address1;
    };
    QueueAddressControl *const queue = reinterpret_cast<QueueAddressControl *>(kStoreQueueAddressControl0);
    queue->address0 = 0x0c;
    queue->address1 = 0x0c;
    g_waitVsyncCount = count;
    kmSetWaitVsyncCount(count);
    ConfigureRenderingBuffers(0x200000);
    SetFatalErrorHandler(0);
    s2::g_defaultTextureSurfaceInitialized = 0;
    g_mt7AlphaBlendMask = 0x68;
    std::uint32_t current;
#if SHENMUE_DC_HOST
    current = s2_host_get_status();
#else
    asm volatile("stc sr,%0" : "=r"(current));
#endif
    current &= ~0xf0U;
#if SHENMUE_DC_HOST
    s2_host_set_status(current);
#else
    asm volatile("ldc %0,sr" : : "r"(current) : "memory");
#endif
}

void InitializeSystem(std::int32_t mode, std::uint32_t framebufferFlags, std::int32_t count) {
    InitializeGraphicsDevice(mode, framebufferFlags, count, 1);
}

void InitializeAlternateSystem(std::int32_t mode, std::uint32_t framebufferFlags, std::int32_t count) {
    InitializeGraphicsDevice(mode, framebufferFlags, count, 0);
}

void SetWaitVsyncCount(std::int32_t count) {
    g_waitVsyncCount = count;
    kmSetWaitVsyncCount(count);
}

extern "C" {
std::int32_t kmCreateVertexBuffer(KMVERTEXBUFFDESC *buffer, std::int32_t opaque, std::int32_t opaqueModifier,
    std::int32_t transparent, std::int32_t transparentModifier);
std::int32_t kmActivateFrameBuffer(KMSURFACEDESC *front, KMSURFACEDESC *back, std::uint32_t flags, std::uint32_t clear);
std::int32_t CreateFrameBuffer(KMSURFACEDESC *surface, std::int32_t width, std::int32_t height,
    std::int32_t format, std::int32_t flags) asm("_kmCreateFrameBufferSurface");
}

extern KMSURFACEDESC g_frontBuffer, g_backBuffer;

void SetBackgroundColours(std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    SetBackgroundPlane(first, second, third, 100000.0f);
}

extern "C" std::int32_t kmChangeDisplayFilterMode(std::int32_t dither, std::int32_t supersampling);
extern "C" std::int32_t kmGetCurrentScanline(std::int32_t *line);

void SetUserClipMode(std::uint32_t mode) {
    mode &= 3;
    if (mode == 1)
        mode = 0;
    g_userClipMode = mode;
}

// @verified - d
void ChangeDisplayFilterMode(std::uint32_t flags) {
    g_display.dither = 0;
    if (flags & 0x80U)
        g_display.dither = 1;
    g_display.supersampling = 0;
    if (flags & 0x8000U)
        g_display.supersampling = 1;
    kmChangeDisplayFilterMode(g_display.dither, g_display.supersampling);
    SetBackgroundColours(g_backgroundPlaneColours[0], g_backgroundPlaneColours[1], g_backgroundPlaneColours[2]);
    SetMT7Viewport(g_mt7ViewportX, g_mt7ViewportY, g_mt7ViewportWidth, g_mt7ViewportHeight);
}

// @verified - d
std::int32_t GetCurrentScanline() {
    std::int32_t line;
    kmGetCurrentScanline(&line);
    return line;
}

static inline void EnsureDefaultTexture() {
    if (!s2::g_defaultTextureSurfaceInitialized) {
        s2::InitializeDefaultTextureSurface();
        s2::g_defaultTextureSurfaceInitialized = 1;
    }
}

std::int32_t InitializeVertexBuffer(std::int32_t opaque, std::int32_t opaqueModifier, std::int32_t transparent, std::int32_t transparentModifier) {
    if (g_renderBufferCount == 2) {
        kmCreateVertexBuffer(&g_vertexBuffer, opaque, opaqueModifier, transparent, transparentModifier);
        CreateFrameBuffer(&g_frontBuffer, 0, 0, 0, 0);
        CreateFrameBuffer(&g_backBuffer, 0, 0, 0, 0);
        kmActivateFrameBuffer(&g_frontBuffer, &g_backBuffer, 0, 1);
    } else {
        kmCreateVertexBuffer(&g_vertexBuffer, opaque, opaqueModifier, transparent, transparentModifier);
        CreateFrameBuffer(&g_frontBuffer, 0, 0, 0, 0);
        CreateFrameBuffer(&g_backBuffer, 0, 0, 0, 0);
        kmActivateFrameBuffer(&g_frontBuffer, &g_backBuffer, 0, 1);
    }
    EnsureDefaultTexture();
    return 1;
}

struct VertexConfiguration {
    std::uint32_t size, flags;
    KMSURFACEDESC **surfaces;
    std::uint32_t surfaceCount, stripBufferWidth, stripBufferHeight, stripBufferFormat, textureBytes;
    KMVERTEXBUFFDESC *vertexDescriptor;
    std::uint32_t vertexBuffer;
    std::int32_t total;
    float percent[kVertexListCount];
    std::uint32_t reserved[kConfigurationListType - kConfigurationVertexPercentages - kVertexListCount];
    std::uint32_t listType;
};

std::int32_t ConfigureVertexBuffer(std::int32_t opaque, std::int32_t opaqueModifier, std::int32_t transparent, std::int32_t transparentModifier) {
    VertexConfiguration *config = reinterpret_cast<VertexConfiguration *>(g_systemConfiguration);
    std::int32_t punchThrough = g_punchThroughBufferBytes;
    // Non-triple-buffer modes select exactly one of the three direct lists below.
    std::int32_t total;
    if (g_renderBufferCount == 3)
        total = (opaque + opaqueModifier + transparent + transparentModifier + punchThrough) * 2;
    else if (config->listType == 0x20)
        total = opaqueModifier + transparent + transparentModifier + punchThrough;
    else if (config->listType == 0x22)
        total = opaque + opaqueModifier + transparentModifier + punchThrough;
    else if (config->listType == 0x24)
        total = opaque + opaqueModifier + transparent + transparentModifier;
    config->total = total;
    if (g_renderBufferCount == 3) {
        total /= 2;
        config->percent[0] = opaque * 100.0f / total;
        config->percent[1] = opaqueModifier * 100.0f / total;
        config->percent[2] = transparent * 100.0f / total;
        config->percent[3] = transparentModifier * 100.0f / total;
        config->percent[4] = punchThrough * 100.0f / total;
    } else if (config->listType == 0x20) {
        config->percent[0] = 0.0f;
        config->percent[1] = opaqueModifier * 100.0f / total;
        config->percent[2] = transparent * 100.0f / total;
        config->percent[3] = transparentModifier * 100.0f / total;
        config->percent[4] = punchThrough * 100.0f / total;
    } else if (config->listType == 0x22) {
        config->percent[0] = opaque * 100.0f / total;
        config->percent[1] = opaqueModifier * 100.0f / total;
        config->percent[2] = 0.0f;
        config->percent[3] = transparentModifier * 100.0f / total;
        config->percent[4] = punchThrough * 100.0f / total;
    } else if (config->listType == 0x24) {
        config->percent[0] = opaque * 100.0f / total;
        config->percent[1] = opaqueModifier * 100.0f / total;
        config->percent[2] = transparent * 100.0f / total;
        config->percent[3] = transparentModifier * 100.0f / total;
        config->percent[4] = 0.0f;
    }
    const std::int32_t result = kmSetSystemConfiguration(g_systemConfiguration);
    if (result)
#if SHENMUE_DC_HOST
        __builtin_trap();
#else
        asm volatile("trapa #65");
#endif
    *g_vertexBuffer.pGlobalParam = 0x00800000;
    EnsureDefaultTexture();
    return result;
}
#else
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
#endif

// @verified - d
float SinFixed(std::int32_t angle) {
    float reduced = static_cast<float>(static_cast<std::uint16_t>(angle)) * kFixedAngleTurnRadians;
    reduced /= 65536.0f;
    reduced /= 2.0f;
#if SHENMUE_S2_GCC295
    const float halfPi = 1.5707963705062866f;
#else
    const float halfPi = 1.5707962512969971f;
#endif
    const std::int32_t quadrant = static_cast<std::int32_t>(reduced / halfPi + 0.5f);
    reduced -= static_cast<float>(quadrant) * halfPi;
    const float square = reduced * reduced;
    float fraction = 0.0f;
    for (std::int32_t divisor = 11; divisor >= 3; divisor -= 2)
        fraction = square / (static_cast<float>(divisor) - fraction);
#if SHENMUE_S2_GCC295
    fraction = reduced / (1.0f - fraction);
    const float numerator = fraction + fraction;
    float denominator = 1.0f;
#if SHENMUE_DC_HOST
    denominator = shenmue::host_math::Fmac(fraction, fraction, denominator);
#else
    asm("fmac fr0,%1,%0" : "+f"(denominator) : "f"(fraction), "w"(fraction));
#endif
    const float result = numerator / denominator;
#else
    const float tangent = reduced / (1.0f - fraction);
    float denominator = 1.0f;
    denominator = MultiplyAdd(tangent, tangent, denominator);
    const float result = (tangent * 2.0f) / denominator;
#endif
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
#if SHENMUE_S2_GCC295
    const float halfPi = 1.5707963705062866f;
#else
    const float halfPi = 1.5707962512969971f;
#endif
    const std::int32_t quadrant = static_cast<std::int32_t>(reduced / halfPi + 0.5f);
    reduced -= static_cast<float>(quadrant) * halfPi;
    const float square = reduced * reduced;
    float fraction = 0.0f;
    for (std::int32_t divisor = 13; divisor >= 3; divisor -= 2)
        fraction = square / (static_cast<float>(divisor) - fraction);
#if SHENMUE_S2_GCC295
    fraction = reduced / (1.0f - fraction);
    if (quadrant & 1) {
        if (fraction == 0.0f)
            return 3.4028234663852886e+38f;
        return -1.0f / fraction;
    }
    return fraction;
#else
    const float tangent = reduced / (1.0f - fraction);
    if (!(quadrant & 1))
        return tangent;
    return tangent == 0.0f ? 3.4028234663852886e+38f : -1.0f / tangent;
#endif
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

#if SHENMUE_S2_GCC295
float CoshFixed(std::int32_t angle) {
    float value = static_cast<float>(static_cast<std::uint16_t>(angle)) * kFixedAngleTurnRadians;
    value = fast_expf_approx(value / 65536.0f);
    return (value + 1.0f / value) * 0.5f;
}

float CotangentFixed(std::int32_t angle) {
    const std::uint16_t fixed = static_cast<std::uint16_t>(angle);
    if (fixed == 0)
        return 3.4028234663852886e+38f;
    if (fixed == 0x4000)
        return 0.0f;
    if (fixed == 0x8000)
        return 3.4028234663852886e+38f;
    if (fixed == 0xc000)
        return 0.0f;
    return 1.0f / TanFixed(fixed);
}

float TanhFixed(std::int32_t angle) {
    float value = static_cast<float>(static_cast<std::uint16_t>(angle)) * kFixedAngleTurnRadians;
    value /= 65536.0f;
    // The library compares both branches against the same positive threshold.
    if (value > 0.001f)
        return 2.0f / (fast_expf_approx(-2.0f * value) + 1.0f) - 1.0f;
    if (value < 0.001f)
        return 1.0f - 2.0f / (fast_expf_approx(2.0f * value) + 1.0f);
    return value * (1.0f - value * value / 3.0f);
}
#endif

float SinhFixed(std::int32_t angle) {
    float value = static_cast<float>(static_cast<std::uint16_t>(angle));
#if SHENMUE_S2_GCC295
    value *= kFixedAngleTurnRadians;
    value /= 65536.0f;
    if (__builtin_fabsf(value) > 0.01f) {
        value = fast_expf_approx(value);
        return (value - 1.0f / value) * 0.5f;
    }
    return value * (1.0f + value * value / 6.0f);
#else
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
#endif
}

float SignedSquareRoot(float value) {
    if (value < 0.0f)
        return -NativeSqrt(-value);
    return NativeSqrt(value);
}

#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
// @verified - d
extern "C" float floorf(float value) {
    float fraction = __builtin_fabsf(value);
    if (fraction < 8388608.0f) {
        std::int32_t whole = static_cast<std::int32_t>(fraction);
        if (value < 0.0f) {
            float remainder = static_cast<float>(whole);
            remainder = fraction - remainder;
            if (remainder == 0.0f)
                return value;
            whole = ~whole;
        }
        return static_cast<float>(whole);
    }
    return value;
}

// @verified - d
float FractionalPart(float value) {
    float fraction = __builtin_fabsf(value);
    if (!(fraction < 8388608.0f))
        return 0.0f;
    fraction -= static_cast<float>(static_cast<std::int32_t>(fraction));
    return value < 0.0f ? -fraction : fraction;
}

// @verified - d
float ReciprocalSignedSquareRoot(float value) {
    if (value == 0.0f)
        return 3.4028234663852886e+38f;
    return 1.0f / SignedSquareRoot(value);
}
#endif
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
#if SHENMUE_S2_GCC295
    std::int32_t step;
    float reduced, fraction = 0.0f;
    if (!(__builtin_fabsf(value) > 1.0f))
        reduced = value;
    else
        reduced = 1.0f / value;
    for (step = 13; step > 0; --step) {
        const float index = static_cast<float>(step);
        fraction = ((index * reduced) * index) * reduced / (fraction + 1.0f + static_cast<float>(step * 2));
    }
    reduced /= fraction + 1.0f;
    const float scaled = ((reduced + kFixedAngleTurnRadians) * 65536.0f) / kFixedAngleTurnRadians + 0.5f;
    step = static_cast<std::int32_t>(scaled);
    step &= 0xffffU;
    if (value > 1.0f)
        return (0x4000U - step) & 0xffffU;
    if (value < -1.0f)
        return (0xc000U - step) & 0xffffU;
    return step;
#else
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
#endif
}

// @verified - d
std::uint32_t ArcTan2Fixed(float y, float x) {
    if (!(y > x)) {
        if (!(-y > x)) {
            if (x == 0.0f)
                return 0U;
            return ArcTanFixed(y / x);
        }
        if (y == 0.0f)
            return 0xc000U;
        return (0xc000U - ArcTanFixed(x / y)) & 0xffffU;
    }
    if (!(-y > x)) {
        if (y == 0.0f)
            return 0x4000U;
        return (0x4000U - ArcTanFixed(x / y)) & 0xffffU;
    }
    if (x == 0.0f)
        return 0x8000U;
    return (ArcTanFixed(y / x) + 0x8000U) & 0xffffU;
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
#if SHENMUE_S2_GCC295
    return static_cast<float>(static_cast<std::int32_t>(RandomInt())) * 0.000030517578125f;
#else
    return static_cast<float>(RandomInt()) * 0.000030517578125f;
#endif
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

#if (!SHENMUE_S2_GCC295 || SHENMUE_DC_HOST)
// @verified - d
std::int32_t StartVibration(std::uint32_t port, const std::uint8_t *packet) {
    if (!pdVibIsReady(port))
        return -2;
    const std::uint8_t parameters[4] = {packet[0], packet[1], packet[2], packet[3]};
    return kdSetSetCondition(port, kVibrationDeviceFunctionIndex, parameters, 1) < 0 ? -1 : 0;
}
#endif

#if (!SHENMUE_S2_GCC295 || SHENMUE_DC_HOST)
// @verified - d
void PurgeDataCache(void *memory, std::uint32_t blocks) {
    std::uintptr_t address = reinterpret_cast<std::uintptr_t>(memory);
    for (std::uint32_t block = 0; block < blocks; ++block, address += 32)
        syCacheOCBP(reinterpret_cast<void *>(address), 1);
}
#endif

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
#if !SHENMUE_DC_HOST
asm(".global _nl_global_ambient\n.set _nl_global_ambient,__Q37shenmue2dc3sdk.g_ambientLight\n"
    ".global _nl_light\n.set _nl_light,__Q37shenmue2dc3sdk.g_lightRecords\n"
    ".global _nl_lightOn\n.set _nl_lightOn,__Q37shenmue2dc3sdk.g_enabledLightMask\n"
    ".global _nl_vertex_ptr\n.set _nl_vertex_ptr,__Q37shenmue2dc3sdk.g_graphicsState+0x2c\n"
    ".global _nl_vertex_end_ptr\n.set _nl_vertex_end_ptr,__Q37shenmue2dc3sdk.g_graphicsState+0x30\n"
    ".global _nl_lit_ptr\n.set _nl_lit_ptr,__Q37shenmue2dc3sdk.g_graphicsState+0x38\n"
    ".global _nl_lit_end_ptr\n.set _nl_lit_end_ptr,__Q37shenmue2dc3sdk.g_graphicsState+0x3c");
#endif
std::int32_t g_suspendedLightEnabled[kLightCount];
Vector4 g_suspendedLightColours[kLightCount];
const Vector4 kSuspendedLightColour = {};
const Vector3 kLightViewDirection = {0.0f, 0.0f, 1.0f};
#if SHENMUE_DC_HOST
Vector3 g_lightViewDirection = {0.0f, 0.0f, 1.0f};
#endif
#if SHENMUE_S2_GCC295
extern const float kIdentityMatrix[4][4] = {
    {1.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
};
#endif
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
#if SHENMUE_S2_GCC295
std::uint32_t g_renderSubmissionActive = 0;
#else
volatile std::uint32_t g_renderSubmissionActive = 0;
#endif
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

#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
extern KMSURFACEDESC *g_frameBufferSurfaces[2];

// @verified - d
void ConfigureRenderingBuffers(std::uint32_t bytes) {
    VertexConfiguration *config = reinterpret_cast<VertexConfiguration *>(g_systemConfiguration);
    config->size = sizeof(VertexConfiguration);
    config->flags = 0;
    g_frameBufferSurfaces[0] = &g_frontBuffer;
    g_frameBufferSurfaces[1] = &g_backBuffer;
    config->surfaces = g_frameBufferSurfaces;
    config->surfaceCount = 2;
    config->stripBufferWidth = 640;
    config->stripBufferHeight = 0;
    config->stripBufferFormat = 0;
    config->textureBytes = bytes;
    config->vertexDescriptor = &g_vertexBuffer;
    config->vertexBuffer = 0xacc00000U;
    config->total = 0x00100000;
    config->percent[0] = 70.0f;
    config->percent[1] = 5.0f;
    config->percent[2] = 25.0f;
    config->percent[3] = 0.0f;
    config->percent[4] = 0.0f;
    config->listType = 0;
    g_renderBufferCount = 3;
    g_punchThroughBufferBytes = 0;
}
#endif

void SetVertexWorkBase(void *memory) {
#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
    if (g_newPvrRevision == 1)
        g_systemConfiguration[kConfigurationVertexBase] = reinterpret_cast<std::uintptr_t>(memory) | 0xa0000000U;
    else
        kmfSetVertexBufferBaseAddress(reinterpret_cast<void *>(reinterpret_cast<std::uintptr_t>(memory) | 0xa0000000U), 0);
#else
    const std::uintptr_t uncached = reinterpret_cast<std::uintptr_t>(memory) | 0xa0000000U;
    if (*reinterpret_cast<volatile std::uint32_t *>(kPvrRevisionRegister) >= 8)
        g_systemConfiguration[kConfigurationVertexBase] = uncached;
    else
        kmfSetVertexBufferBaseAddress(reinterpret_cast<void *>(uncached), 0);
    g_sdkUserVertexBuffer = reinterpret_cast<std::uint32_t *>(uncached);
    g_sdkUserVertexBufferBytes = kVertexWorkspaceEnd - (uncached & 0x1fffffffU);
#endif
}

void SetTextureMemorySize(std::uint32_t bytes) {
    g_systemConfiguration[kConfigurationTextureBytes] = bytes;
#if (!SHENMUE_S2_GCC295 || SHENMUE_DC_HOST)
    g_sdkTextureMemoryBytes = bytes;
#endif
}

void InitializeRenderingMode() {
#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
    if (g_newPvrRevision == 1)
#else
    if (*reinterpret_cast<volatile std::uint32_t *>(kPvrRevisionRegister) >= 8)
#endif
    {
        g_systemConfiguration[kConfigurationListType] = 0x20;
        g_systemConfiguration[kConfigurationFlags] |= 0x10;
#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
        g_renderBufferCount = 2;
#endif
    } else {
        kmChangeLatencyModel(1, 0x20);
    }
}

#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
void SetTripleBufferMode() {
    if (g_newPvrRevision == 1) {
        g_systemConfiguration[kConfigurationListType] = KM_VERTEXBUFMODEL_NORMAL;
        g_systemConfiguration[kConfigurationFlags] &= ~KM_CONFIGFLAG_ENABLE_2V_LATENCY;
        g_renderBufferCount = 3;
    } else {
        kmChangeLatencyModel(0, 0);
    }
}

void SetDirectTransferList(std::int32_t list) {
    std::uint32_t mode = KM_VERTEXBUFMODEL_NOBUF_OPAQUE_POLYGON;
    switch (list) {
    case KM_OPAQUE_POLYGON:
        mode = KM_VERTEXBUFMODEL_NOBUF_OPAQUE_POLYGON;
        break;
    case KM_TRANS_POLYGON:
        mode = KM_VERTEXBUFMODEL_NOBUF_TRANS_POLYGON;
        break;
    case KM_PUNCHTHROUGH_POLYGON:
        mode = KM_VERTEXBUFMODEL_NOBUF_PUNCH_THROUGH;
        break;
    }
    if (g_newPvrRevision == 1)
        g_systemConfiguration[kConfigurationListType] = mode;
    else
        kmChangeLatencyModel(1, mode);
}

// @verified - d
void EnableTextureTransferWait() {
    g_systemConfiguration[kConfigurationFlags] &= ~KM_CONFIGFLAG_NOWAIT_FINISH_TEXTUREDMA;
}

// @verified - d
void DisableTextureTransferWait() {
    g_systemConfiguration[kConfigurationFlags] |= KM_CONFIGFLAG_NOWAIT_FINISH_TEXTUREDMA;
}

void EnableStripBuffer(std::uint32_t height) {
    g_systemConfiguration[kConfigurationFlags] |= KM_CONFIGFLAG_ENABLE_STRIPBUFFER;
    g_systemConfiguration[4] = 640;
    g_systemConfiguration[5] = height;
    g_systemConfiguration[6] = g_mt7FramebufferFormat;
}

void DisableStripBuffer() {
    g_systemConfiguration[kConfigurationFlags] &= ~KM_CONFIGFLAG_ENABLE_STRIPBUFFER;
}

void DisableRenderWait() {
    kmfSetTimeOutCount(10, 0);
}

void EnableRenderWait() {
    kmfSetTimeOutCount(10, 10);
}
#endif

// @verified - d
void SetPunchThroughBufferSize(std::uint32_t bytes) {
    g_punchThroughBufferBytes = bytes;
}

#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
// @verified - d
void SetVertexBufferSizes(std::int32_t opaque, std::int32_t opaqueModifier, std::int32_t transparent, std::int32_t transparentModifier) {
    if (g_newPvrRevision == 1)
        ConfigureVertexBuffer(opaque, opaqueModifier, transparent, transparentModifier);
    else
        InitializeVertexBuffer(opaque, opaqueModifier, transparent, transparentModifier);
#elif SHENMUE_IS_S2
// @verified - d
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
#if SHENMUE_IS_S2 && (!SHENMUE_S2_GCC295 || SHENMUE_DC_HOST)
    if (!s2::g_defaultTextureSurfaceInitialized) {
        s2::InitializeDefaultTextureSurface();
        s2::g_defaultTextureSurfaceInitialized = 1;
    }
#endif
}

#if SHENMUE_IS_S2
void SetFogTableColour(std::uint32_t colour) {
#if SHENMUE_DC_HOST
    njSetFogColor(colour);
#else
    kmSetFogTableColor(colour);
#endif
}

void SetFogVertexColour(std::uint32_t colour) {
#if SHENMUE_DC_HOST
    static_cast<void>(colour);
#else
    kmSetFogVertexColor(colour);
#endif
}

void SetFogTable(float *table) {
#if SHENMUE_DC_HOST
    njSetFogTable(table);
#else
    kmSetFogTable(table);
#endif
}

const std::uint32_t kPolygonCullingModes[4] = {0, 0x08000000, 0x10000000, 0x18000000};

void SetPolygonContextCulling(std::uint32_t mode) {
    KMVERTEXCONTEXT *const context = g_ninjaCurrentContext;
    context->ISPPARAMBUFFER = (context->ISPPARAMBUFFER & 0xe7ffffffU) | kPolygonCullingModes[mode];
}

void SetCullingRegister(float value) {
#if SHENMUE_DC_HOST
    static_cast<void>(value);
#else
    kmSetCullingRegister(value);
#endif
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
#if SHENMUE_S2_GCC295
extern std::uint32_t g_timerStart;
float g_timerMicrosecondsPerTick;

std::uint32_t GetVertexBufferDelta() {
    std::int32_t delta = g_systemMetrics[0];
    delta -= g_systemMetrics[3];
    if (delta < 0)
        delta = -delta;
    return delta;
}

void CopyFramebuffer(std::uint32_t *destination) {
    std::int32_t width = g_display.width;
    std::uint32_t *source = reinterpret_cast<std::uint32_t *>(0xa5000000U + g_systemMetrics[12]);
    if (g_mt7FramebufferFormat <= 3)
        width *= 2;
    else if (g_mt7FramebufferFormat <= 4)
        width *= 3;
    else if (g_mt7FramebufferFormat <= 5)
        width *= 4;
    else {
        // The native capture path stops on unsupported framebuffer formats.
        for (;;) {}
    }
    width /= 4;
    for (std::int32_t y = 0; y < g_display.height; ++y) {
        for (std::int32_t x = 0; x < width; ++x)
            *destination++ = *source++;
    }
}

void CopyFramebufferThumbnail(std::uint16_t *destination) {
    std::int32_t width = g_display.width;
    std::uint16_t *source = reinterpret_cast<std::uint16_t *>(0xa5000000U + g_systemMetrics[12]);
    if (g_mt7FramebufferFormat <= 3)
        width *= 2;
    else if (g_mt7FramebufferFormat <= 4)
        width *= 3;
    else if (g_mt7FramebufferFormat <= 5)
        width *= 4;
    else {
        // The native capture path stops on unsupported framebuffer formats.
        for (;;) {}
    }
    width /= 2;
    // Skip the first 4 KiB and sample every fifth pixel of the 640-wide frame.
    destination += 0x800;
    for (std::int32_t y = 0; y < g_display.height; y += 5) {
        for (std::int32_t x = 0; x < width; x += 5) {
            *destination++ = *source;
            source += 5;
        }
        source += 640 * 4;
    }
}
#endif

// @verified - d
std::uint32_t ReadTimerCounter() {
    return *reinterpret_cast<volatile std::uint32_t *>(0xffd8000cU);
}

// @verified - d
std::uint32_t GetTimerCounterDifference(std::uint32_t start, std::uint32_t end) {
    return start - end;
}

#if SHENMUE_S2_GCC295
std::int32_t TimerTicksToMicroseconds(std::int32_t ticks) {
    return static_cast<std::int32_t>(ticks * g_timerMicrosecondsPerTick);
}

void StartTimer() {
    std::uint32_t *start = &g_timerStart;
    *start = ReadTimerCounter();
}

std::int32_t GetElapsedMicroseconds() {
    return TimerTicksToMicroseconds(GetTimerCounterDifference(g_timerStart, ReadTimerCounter()));
}

std::int32_t StopTimer() {
    return TimerTicksToMicroseconds(GetTimerCounterDifference(g_timerStart, ReadTimerCounter()));
}

extern "C" int kmSetColorClampValue(unsigned int maximum, unsigned int minimum);

extern "C" void njSetColorClamp(std::uint32_t maximum, std::uint32_t minimum) {
    kmSetColorClampValue(maximum, minimum);
}
#endif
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

#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
extern "C" {
std::int32_t kmSetEndOfVertexCallback(void (*callback)(void *), void *parameter);
std::int32_t kmSetVSyncCallback(void (*callback)(void *), void *parameter);
std::int32_t kmSetHSyncCallback(void (*callback)(void *), void *parameter);
std::int32_t kmSetHSyncLine(std::int32_t line);
std::int32_t kmSetTexOverflowCallback(void (*callback)(void *), void *parameter);
std::int32_t kmSetStripOverRunCallback(void (*callback)(void *), void *parameter);
}

void SetEndOfVertexCallback(void (*callback)(void *)) {
    kmSetEndOfVertexCallback(callback, 0);
}

void SetVSyncCallback(void (*callback)(void *)) {
    kmSetVSyncCallback(callback, 0);
}

void SetHSyncCallback(void (*callback)(void *)) {
    kmSetHSyncCallback(callback, 0);
}

void SetHSyncLine(std::int32_t line) {
    kmSetHSyncLine(line);
}

void SetTexOverflowCallback(void (*callback)(void *)) {
    kmSetTexOverflowCallback(callback, 0);
}

void SetStripOverRunCallback(void (*callback)(void *)) {
    kmSetStripOverRunCallback(callback, 0);
}

extern const char kGraphicsCopyright[] = "COPYRIGHT (C) SEGA ENTERPRISES,LTD.";
extern const char kGraphicsVersion[] = "NAOMI LIBRARY Ver 0.8 AM R&D";
extern const char kGraphicsBuild[] = "NAOMI LIBRARY Ver 0.8 AM R&D Build:Apr 19 2000 15:12:50";
const char kGraphicsBuildDate[] = "Apr 19 2000 15:12:50";

const char *GetGraphicsBuildDate() {
    return kGraphicsBuildDate;
}
#endif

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

#if SHENMUE_S2_GCC295
struct LightRecord {
    std::int16_t enabled, type;
    Vector4 ambient, colour, baseColour;
    Vector3 position, direction;
    float constant, linear, quadratic, cosine;
    Vector3 worldPosition, worldDirection, viewPosition, viewDirection;
    std::uint32_t reserved8c;
    float inverseRange;
    std::uint32_t reserved94;
    float rangeSquared, coneScale, range, sine;
    std::uint32_t reserveda8;
    float intensity;
};
typedef char LightRecordSizeCheck[sizeof(LightRecord) == sizeof(kDefaultLightRecord) ? 1 : -1];
typedef char LightRecordColourCheck[offsetof(LightRecord, colour) == 0x14 ? 1 : -1];
typedef char LightRecordRangeCheck[offsetof(LightRecord, range) == 0xa0 ? 1 : -1];
#endif

// @verified - d
void InitializeLightState() {
#if SHENMUE_S2_GCC295
    for (std::int32_t light = 0; light < static_cast<std::int32_t>(kLightCount); ++light) {
        LightRecord *lights = reinterpret_cast<LightRecord *>(g_lightRecords);
        __builtin_memcpy(&lights[light], kDefaultLightRecord, sizeof(kDefaultLightRecord));
    }
#else
    for (std::size_t light = 0; light < kLightCount; ++light) {
        for (std::size_t word = 0; word < kLightRecordWords; ++word)
            g_lightRecords[light][word] = kDefaultLightRecord[word];
    }
#endif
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
#if SHENMUE_S2_GCC295
    LightRecord *lights = reinterpret_cast<LightRecord *>(g_lightRecords);
    lights[index].enabled = enabled;
#else
    *reinterpret_cast<std::int16_t *>(g_lightRecords[index]) = enabled;
#endif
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
#if SHENMUE_S2_GCC295
        LightRecord *lights = reinterpret_cast<LightRecord *>(g_lightRecords);
        g_suspendedLightEnabled[index] = lights[index].enabled;
#else
        g_suspendedLightEnabled[index] = *reinterpret_cast<std::int16_t *>(g_lightRecords[index]);
#endif
        g_suspendedLightColours[index].x = reinterpret_cast<float *>(g_lightRecords[index])[0x14 / 4];
        g_suspendedLightColours[index].y = reinterpret_cast<float *>(g_lightRecords[index])[0x18 / 4];
        g_suspendedLightColours[index].z = reinterpret_cast<float *>(g_lightRecords[index])[0x1c / 4];
        g_suspendedLightColours[index].w = reinterpret_cast<float *>(g_lightRecords[index])[0x20 / 4];
        SetLightModelColour(index, &kSuspendedLightColour);
#if SHENMUE_S2_GCC295
        lights[index].enabled = 0;
#else
        *reinterpret_cast<std::int16_t *>(g_lightRecords[index]) = 0;
#endif
    }
    g_enabledLightMask = 0;
}

#if SHENMUE_S2_GCC295
extern "C" LightRecord nl_light[kLightCount];

static inline bool IsLightEnabled(const LightRecord &light) {
    return light.enabled == 1;
}

// @verified - d
void ResumeLights() {
    g_enabledLightMask = 0;
    std::uint32_t bit = 1;
    for (std::int32_t index = 0; index <= 15; ++index) {
        nl_light[index].colour.x = g_suspendedLightColours[index].x;
        nl_light[index].colour.y = g_suspendedLightColours[index].y;
        nl_light[index].colour.z = g_suspendedLightColours[index].z;
        nl_light[index].colour.w = g_suspendedLightColours[index].w;
        nl_light[index].enabled = g_suspendedLightEnabled[index];
        if (IsLightEnabled(nl_light[index]))
            g_enabledLightMask |= bit;
        bit <<= 1;
    }
}
#else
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
#endif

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
#if SHENMUE_S2_GCC295
    LightRecord *light = reinterpret_cast<LightRecord *>(g_lightRecords[index]);
    light->range = range;
    light->rangeSquared = range * range;
    light->inverseRange = 1.0f / range;
#else
    reinterpret_cast<float &>(g_lightRecords[index][0xa0 / 4]) = range;
    reinterpret_cast<float &>(g_lightRecords[index][0x98 / 4]) = range * range;
    reinterpret_cast<float &>(g_lightRecords[index][0x90 / 4]) = 1.0f / range;
#endif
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
#if SHENMUE_S2_GCC295
    LightRecord *light = reinterpret_cast<LightRecord *>(g_lightRecords[index]);
    light->sine = sine;
    light->cosine = cosine;
    light->coneScale = 1.0f / (1.0f - cosine);
#else
    reinterpret_cast<float &>(g_lightRecords[index][0xa4 / 4]) = sine;
    reinterpret_cast<float &>(g_lightRecords[index][0x58 / 4]) = cosine;
    reinterpret_cast<float &>(g_lightRecords[index][0x9c / 4]) = 1.0f / (1.0f - cosine);
#endif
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

#if SHENMUE_S2_GCC295
void SetLightAngleRadians(std::uint32_t index, float angle) {
    const float sine = SinRadians(angle);
    SetLightAngleSinCos(index, sine, CosRadians(angle));
}
#endif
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

#if !SHENMUE_IS_S2 || SHENMUE_DC_HOST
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
#if SHENMUE_S2_GCC295
    const std::uint32_t *current = g_sdkVertexBufferPointers;
    std::uint32_t *baseline = g_vertexBufferBaselines;
    for (std::int32_t list = 0; list < static_cast<std::int32_t>(kVertexListCount); ++list)
        *baseline++ = *current++;
#else
    for (std::size_t list = 0; list < kVertexListCount; ++list)
        g_vertexBufferBaselines[list] = g_sdkVertexBufferPointers[list];
#endif
}

void GetVertexBufferUsage(std::uint32_t *bytes) {
#if SHENMUE_S2_GCC295
    const std::uint32_t *current = g_sdkVertexBufferPointers;
    const std::uint32_t *baseline = g_vertexBufferBaselines;
    for (std::int32_t list = 0; list < static_cast<std::int32_t>(kVertexListCount); ++list)
        *bytes++ = *current++ - *baseline++;
#else
    for (std::size_t list = 0; list < kVertexListCount; ++list)
        bytes[list] = g_sdkVertexBufferPointers[list] - g_vertexBufferBaselines[list];
#endif
}

void CollectSystemMetrics() {
    kmfGetInternalSystemMetrics(g_systemMetrics);
}

#if SHENMUE_S2_GCC295
std::int32_t GetRenderMicroseconds() {
    return static_cast<std::int32_t>(g_timerMicrosecondsPerTick * g_systemMetrics[42]);
}

std::int32_t GetDmaMicroseconds() {
    return static_cast<std::int32_t>(g_timerMicrosecondsPerTick * g_systemMetrics[43]);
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

const KMFILTERMODE kTextureFilters[4] = {KM_POINT_SAMPLE, KM_TRILINEAR_A, KM_BILINEAR, KM_TRILINEAR_B};
std::uint8_t g_retainedMatrixFlags[200];
Matrix4x4 g_retainedMatrices[200];
Matrix4x4 *g_retainedMatrixBase = g_retainedMatrices;
std::uint8_t *g_retainedMatrixFlagBase = g_retainedMatrixFlags;
extern const KMFILTERMODE kPolygonContextFilters[4] = {KM_POINT_SAMPLE, KM_TRILINEAR_A, KM_BILINEAR, KM_TRILINEAR_B};

#if !SHENMUE_DC_HOST
extern "C" void njTextureFilterMode(std::int32_t mode) {
    KMVERTEXCONTEXT *const context = g_ninjaCurrentContext;
    const KMDWORD tsp = context->TSPPARAMBUFFER;
    context->FilterMode = kTextureFilters[mode];
    context->TSPPARAMBUFFER = (tsp & 0xffff9fffU) | (context->FilterMode << 13);
}
#endif

template <bool background>
static inline void InitializeRenderContext(KMVERTEXCONTEXT *context) {
    context->RenderState = 0x03f3ffff;
    context->ParamType = KM_POLYGON;
    context->ListType = KM_OPAQUE_POLYGON;
    context->ColorType = background ? KM_PACKEDCOLOR : KM_FLOATINGCOLOR;
    context->bUseSpecular = FALSE;
    context->UVFormat = KM_32BITUV;
    context->DepthMode = KM_GREATER;
    context->CullingMode = KM_NOCULLING;
    context->reserved00 = 0;
    context->ShadingMode = KM_NOTEXTUREGOURAUD;
    context->SelectModifier = KM_NOMODIFIER;
    context->bZWriteDisable = FALSE;
    context->SRCBlendingMode = background ? KM_ONE : KM_SRCALPHA;
    context->DSTBlendingMode = background ? KM_ZERO : KM_INVSRCALPHA;
    context->bSRCSel = FALSE;
    context->bDSTSel = FALSE;
    context->FogMode = KM_NOFOG;
    context->bUseSpecular = FALSE;
    context->bUseAlpha = FALSE;
    context->bIgnoreTextureAlpha = background ? TRUE : FALSE;
    context->ClampUV = KM_NOCLAMP;
    context->FlipUV = KM_NOFLIP;
    context->FilterMode = KM_POINT_SAMPLE;
    context->bSuperSample = FALSE;
    context->MipMapAdjust = KM_MIPMAP_D_ADJUST_1_00;
    context->TextureShadingMode = background ? KM_MODULATE : KM_MODULATE_ALPHA;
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
#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
    if (background)
        kmSetBackGroundRenderState(context);
    else
#endif
        kmSetVertexRenderState(context);
}

// @verified - d
void InitializePolygonContext(KMVERTEXCONTEXT *context) {
    InitializeRenderContext<false>(context);
}

#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
void InitializeBackgroundContext(KMVERTEXCONTEXT *context) {
    InitializeRenderContext<true>(context);
}
#endif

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
#if SHENMUE_S2_GCC295
    LightRecord *record = reinterpret_cast<LightRecord *>(g_lightRecords);
    for (std::int32_t index = 0; index <= 15; ++index, ++record) {
        if (record->enabled) {
            Matrix4x4::Transform(record->worldDirection, record->viewDirection);
            Matrix4x4::TransformPoint(record->worldPosition, record->viewPosition);
        }
    }
#else
    for (std::int32_t index = 0; index <= 15; ++index) {
        std::uint32_t *const record = g_lightRecords[index];
        if (static_cast<std::int16_t>(record[0])) {
            Matrix4x4::Transform(*reinterpret_cast<const Vector3 *>(record + 0x68 / 4), *reinterpret_cast<Vector3 *>(record + 0x80 / 4));
            Matrix4x4::TransformPoint(*reinterpret_cast<const Vector3 *>(record + 0x5c / 4), *reinterpret_cast<Vector3 *>(record + 0x74 / 4));
        }
    }
#endif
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
