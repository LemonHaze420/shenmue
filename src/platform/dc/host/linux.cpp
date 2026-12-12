#if defined(SHENMUE_GFX_OPENGL)
#include "render/gl/client.hpp"
#else
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <vkd3d_shader.h>
#endif
#include <sys/mman.h>
#include <unistd.h>
#include <atomic>
#include <algorithm>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <sched.h>
#include <vector>
#if !defined(SHENMUE_GFX_OPENGL)
#include "api/render.h"
#include "d3t/dx11_renderer.hpp"
#include "d3t/ui_renderer.hpp"
#endif
#include "d3t/archive_data.hpp"
#include "platform/host.hpp"
#include <zlib.h>
#if !defined(SHENMUE_GFX_OPENGL)
#include "gfx/standalone.h"
#include "native_present.h"
#endif
#if SHEN_AUTO_TEST_ENABLED
#include "auto_test_dc.h"
#endif

extern "C" const wchar_t shenmue_dc_build_label[];

namespace {
bool rendererReady;
void *window;
bool memoryInitialized;

#if !defined(SHENMUE_GFX_OPENGL)
unsigned Shader(const char *path, bool vertex) {
    const void *bytes;
    std::size_t size;
    if (!std::strcmp(path, "native_present")) {
        bytes = native_present_ps;
        size = sizeof(native_present_ps);
    } else if (!gfxGetShader(path, vertex ? 0 : 1, &bytes, &size)) {
        return 0;
    }
    const unsigned shader = shen_render_create_shader(vertex ? 0 : 1);
    return shader && shen_render_load_shader(shader, bytes, size, vertex ? 0 : 1) ? shader : 0;
}

unsigned Layout(bool colour) {
    ShenRenderVertexLayout description = {};
    description.elementCount = colour ? 3 : 2;
    description.elements[0] = {"POSITION", 0, 20, 0, 0, 0, 0, 0, 0};
    description.elements[1] = {"TEXCOORD", 0, 20, 0, 0, 0, 0, 0, 0};
    if (colour)
        description.elements[2] = {"COLOR", 0, 2, 0, 0, 0, 0, 0, 0};
    for (unsigned index = 0; index < description.elementCount; ++index) {
        description.elements[index].semanticHash =
            shenmue::d3t::d3t_HashData(description.elements[index].semanticName, static_cast<unsigned>(std::strlen(description.elements[index].semanticName)));
    }
    return shen_render_create_layout(&description);
}

#endif
bool MappingRange(std::uintptr_t address, std::uintptr_t &begin, std::uintptr_t &end, bool &readable) {
    FILE *maps = std::fopen("/proc/self/maps", "r");
    if (!maps)
        return false;
    char line[512];
    bool found = false;
    while (std::fgets(line, sizeof(line), maps)) {
        unsigned long long first = 0, last = 0;
        char permissions[8] = {};
        if (std::sscanf(line, "%llx-%llx %7s", &first, &last, permissions) != 3)
            continue;
        if (address >= first && address < last) {
            begin = static_cast<std::uintptr_t>(first);
            end = static_cast<std::uintptr_t>(last);
            readable = permissions[0] == 'r';
            found = true;
            break;
        }
    }
    std::fclose(maps);
    return found;
}

void *MapFixed(std::uintptr_t address, std::size_t bytes, int file) {
    const int flags = (file >= 0 ? MAP_SHARED : MAP_PRIVATE | MAP_ANONYMOUS) | MAP_FIXED_NOREPLACE;
    void *const mapped = mmap(reinterpret_cast<void *>(address), bytes, PROT_READ | PROT_WRITE, flags, file, 0);
    return mapped == reinterpret_cast<void *>(address) ? mapped : nullptr;
}

double Seconds() {
    timespec now = {};
    clock_gettime(CLOCK_MONOTONIC, &now);
    return static_cast<double>(now.tv_sec) + static_cast<double>(now.tv_nsec) / 1e9;
}

#if !defined(SHENMUE_GFX_OPENGL)
struct HostBlob : ID3DBlob {
    std::vector<unsigned char> bytes;
    ULONG references = 1;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void **object) override {
        *object = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return ++references;
    }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG remaining = --references;
        if (!remaining)
            delete this;
        return remaining;
    }
    LPVOID STDMETHODCALLTYPE GetBufferPointer() override {
        return bytes.data();
    }
    SIZE_T STDMETHODCALLTYPE GetBufferSize() override {
        return bytes.size();
    }
};

HostBlob *Blob(const void *data, std::size_t size) {
    HostBlob *const blob = new HostBlob;
    blob->bytes.assign(static_cast<const unsigned char *>(data), static_cast<const unsigned char *>(data) + size);
    return blob;
}
#endif
} // namespace

#if !defined(SHENMUE_GFX_OPENGL)
extern "C" HRESULT WINAPI D3DCompile(const void *data, SIZE_T bytes, const char *filename, const D3D_SHADER_MACRO *, ID3DInclude *, const char *entrypoint,
    const char *target, UINT, UINT, ID3DBlob **shader, ID3DBlob **errors) {
    vkd3d_shader_hlsl_source_info hlsl = {};
    hlsl.type = VKD3D_SHADER_STRUCTURE_TYPE_HLSL_SOURCE_INFO;
    hlsl.entry_point = entrypoint;
    hlsl.profile = target;
    vkd3d_shader_compile_info info = {};
    info.type = VKD3D_SHADER_STRUCTURE_TYPE_COMPILE_INFO;
    info.next = &hlsl;
    info.source = {data, bytes};
    info.source_type = VKD3D_SHADER_SOURCE_HLSL;
    info.target_type = VKD3D_SHADER_TARGET_DXBC_TPF;
    info.log_level = VKD3D_SHADER_LOG_WARNING;
    info.source_name = filename;
    vkd3d_shader_code compiled = {};
    char *messages = nullptr;
    const int result = vkd3d_shader_compile(&info, &compiled, &messages);
    if (shader)
        *shader = nullptr;
    if (errors)
        *errors = messages && *messages ? Blob(messages, std::strlen(messages)) : nullptr;
    vkd3d_shader_free_messages(messages);
    if (result < 0)
        return E_FAIL;
    if (shader)
        *shader = Blob(compiled.code, compiled.size);
    vkd3d_shader_free_shader_code(&compiled);
    return S_OK;
}

#endif
extern "C" int dc_host_readable(const void *memory, std::size_t bytes) {
    std::uintptr_t begin = 0, end = 0;
    bool readable = false;
    const std::uintptr_t start = reinterpret_cast<std::uintptr_t>(memory);
    return MappingRange(start, begin, end, readable) && readable && bytes <= end - start;
}

extern "C" int s2_host_set_display_mode(unsigned, unsigned, unsigned, unsigned) {
    if (rendererReady)
        return 0;
    char title[256] = {};
    std::snprintf(title, sizeof(title), "%ls", shenmue_dc_build_label);
#if defined(SHENMUE_GFX_OPENGL)
    if (!shenmue::host::gl::OpenRenderer(title))
        return -1;
#else
    window = shenmue::host::CreateWindow(640, 480, title);
    const ShenRenderDisplayMode display{640, 480, 60, 1, {}};
    if (!window || !shen_render_open(&display, window))
        return -1;
    const unsigned vs = Shader("/engine/assets/shaders/nuklear_vs.hlsl", true), ps = Shader("/engine/assets/shaders/nuklear_ps.hlsl", false);
    const unsigned gammaVs = Shader("/engine/assets/shaders/texturedquad_vs.hlsl", true), gammaPs = Shader("native_present", false);
    if (!shenmue::d3t::InitializeUIRenderer(Layout(true), vs, ps, Layout(false), gammaVs, gammaPs))
        return -1;
    shenmue::d3t::DX11::g_ppD3DDeviceContext = shenmue::d3t::DXGetPipelineContext(0);
    if (!shenmue::d3t::BeginUIFrame())
        return -1;
    const float depth[4] = {0, 0, 0, 0};
    shenmue::d3t::UnmapAndClearViews(shenmue::d3t::DX11::g_ppD3DDeviceContext, shenmue::d3t::g_sceneDepthTexture, 0, depth);
#endif
    rendererReady = true;
    return 0;
}

extern "C" void s2_host_initialize_memory() {
    if (memoryInitialized)
        return;
    const int memory = memfd_create("dreamcast-ram", 0);
    if (memory < 0 || ftruncate(memory, 0x02000000) != 0)
        std::abort();
    for (const std::uintptr_t address : {0x0c000000U, 0x8c000000U, 0xac000000U}) {
        if (!MapFixed(address, 0x02000000, memory)) {
            std::fprintf(stderr, "RAM mapping failed: %08llx error=%d\n", static_cast<unsigned long long>(address), errno);
            std::abort();
        }
    }
    for (const auto region : {std::pair<std::uintptr_t, std::size_t>{0xe0000000U, 0x04000000U}, {0xff000000U, 0x00200000U}, {0xffd80000U, 0x10000U},
             {0xa05f0000U, 0x10000U}, {0x18000000U, 0x400000U}}) {
        if (!MapFixed(region.first, region.second, -1)) {
            std::fprintf(stderr, "MMIO mapping failed: %08llx error=%d\n", static_cast<unsigned long long>(region.first), errno);
            std::abort();
        }
    }
    *reinterpret_cast<volatile unsigned *>(0xa05f689c) = 8;
    *reinterpret_cast<volatile unsigned *>(0xa05f811c) = 0xff;
    *reinterpret_cast<volatile unsigned *>(0xa05f80bc) = 0xffffffffU;
    *reinterpret_cast<volatile unsigned *>(0xa05f80c0) = 0;
    memoryInitialized = true;
}

extern "C" void s2_host_vblank();

extern "C" void s2_host_update_timer() {
    static double origin = Seconds();
    const unsigned ticks = static_cast<unsigned>(static_cast<unsigned long long>((Seconds() - origin) * 12500000.0));
    *reinterpret_cast<volatile unsigned *>(0xffd8000c) = UINT32_MAX - ticks;
    *reinterpret_cast<volatile unsigned *>(0xff100008) = UINT32_MAX - ticks;
}

extern "C" void s2_host_wait_vblank() {
    static double next = Seconds();
    next += 1.0 / 60.0;
    double now;
    for (;;) {
        now = Seconds();
        if (now >= next)
            break;
        if (next - now > 0.002)
            usleep(1000);
        else
            sched_yield();
    }
    if (now - next > 0.25)
        next = now;
    s2_host_update_timer();
    s2_host_vblank();
}

extern "C" void am2Inflate(const void *source, void *destination, void *, void *, unsigned outputBytes) {
    if (!source || !destination || !outputBytes)
        std::abort();
    std::uintptr_t begin = 0, end = 0;
    bool readable = false;
    if (!MappingRange(reinterpret_cast<std::uintptr_t>(source), begin, end, readable) || !readable)
        std::abort();
    const std::uintptr_t start = reinterpret_cast<std::uintptr_t>(source);
    z_stream stream = {};
    stream.next_in = static_cast<Bytef *>(const_cast<void *>(source));
    stream.avail_in = static_cast<unsigned>(std::min(end - start, static_cast<std::uintptr_t>(UINT32_MAX)));
    stream.next_out = static_cast<Bytef *>(destination);
    stream.avail_out = outputBytes;
    if (inflateInit2(&stream, 47) != Z_OK)
        std::abort();
    const int result = inflate(&stream, Z_FINISH);
    inflateEnd(&stream);
    if (result != Z_STREAM_END)
        std::abort();
}

#if SHEN_AUTO_TEST_ENABLED
extern "C" unsigned char *stbi_write_png_to_mem(const unsigned char *pixels, int strideBytes, int width, int height, int components, int *length);
#if SHENMUE_DC_HOST_S1
extern "C" unsigned g_mapControlTask;
extern "C" int SCNC_GetCurrentActionType();
extern "C" int CAME_GetAuthorGameState();
#endif

namespace {
unsigned autoTestFrames;
unsigned autoTestControlledFrames;
bool autoTestControlReached;
unsigned autoTestPromptFrame;
int autoTestPrompt;
int autoTestPromptYes = -1;

bool AutoTestSceneIs(const char *name) {
    const char *const scene = std::getenv("SHEN_AUTO_TEST_SCENE");
    const std::size_t length = std::strlen(name);
    return scene && std::strncmp(scene, name, length) == 0 && (scene[length] == 0 || scene[length] == ':');
}

int AutoTestWorldButtons() {
#if SHENMUE_DC_HOST_S1
    static constexpr int notebookInputs[4] = {8, 8, 4, 2};
    if (!g_mapControlTask)
        return -1;
    if (autoTestFrames % 30 >= 2)
        return 0;
    if (SCNC_GetCurrentActionType() == 1)
        return 4;
    return CAME_GetAuthorGameState() == 9 ? notebookInputs[autoTestFrames / 30 % 4] : 0;
#else
    return -1;
#endif
}

const char *AutoTestCapturePath() {
    const char *const path = std::getenv("SHEN_AUTO_TEST_CAPTURE");
    return path && *path ? path : "auto-test.png";
}

bool WriteAutoTestCapture(const char *path) {
#if defined(SHENMUE_GFX_OPENGL)
    unsigned width, height;
    const auto &pixels = shenmue::host::gl::CapturedPixels(width, height);
    int bytes = 0;
    unsigned char *png = stbi_write_png_to_mem(pixels.data(), width * 4, width, height, 4, &bytes);
    FILE *file = png ? std::fopen(path, "wb") : nullptr;
    const bool written = file && std::fwrite(png, 1, bytes, file) == static_cast<unsigned>(bytes);
    if (file)
        std::fclose(file);
    std::free(png);
    return written;
#else
    IDXGISwapChain *const chain = static_cast<IDXGISwapChain *>(shenmue::d3t::GetNativeSwapChain());
    ID3D11Texture2D *buffer = nullptr;
    if (!chain || FAILED(chain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void **>(&buffer))))
        return false;
    ID3D11Device *device = nullptr;
    buffer->GetDevice(&device);
    ID3D11DeviceContext *context = nullptr;
    device->GetImmediateContext(&context);
    D3D11_TEXTURE2D_DESC description = {};
    buffer->GetDesc(&description);
    description.Usage = D3D11_USAGE_STAGING;
    description.BindFlags = 0;
    description.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    description.MiscFlags = 0;
    ID3D11Texture2D *staging = nullptr;
    bool written = false;
    if (description.SampleDesc.Count == 1 && SUCCEEDED(device->CreateTexture2D(&description, nullptr, &staging))) {
        context->CopyResource(staging, buffer);
        D3D11_MAPPED_SUBRESOURCE mapped = {};
        if (SUCCEEDED(context->Map(staging, 0, D3D11_MAP_READ, 0, &mapped))) {
            const bool bgra = description.Format == DXGI_FORMAT_B8G8R8A8_UNORM || description.Format == DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
            const bool rgba = description.Format == DXGI_FORMAT_R8G8B8A8_UNORM || description.Format == DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
            std::vector<unsigned char> rgb(static_cast<std::size_t>(description.Width) * description.Height * 3);
            for (unsigned y = 0; (bgra || rgba) && y < description.Height; ++y) {
                const unsigned char *row = static_cast<const unsigned char *>(mapped.pData) + static_cast<std::size_t>(y) * mapped.RowPitch;
                unsigned char *output = rgb.data() + static_cast<std::size_t>(y) * description.Width * 3;
                for (unsigned x = 0; x < description.Width; ++x) {
                    output[x * 3 + 0] = row[x * 4 + (bgra ? 2 : 0)];
                    output[x * 3 + 1] = row[x * 4 + 1];
                    output[x * 3 + 2] = row[x * 4 + (bgra ? 0 : 2)];
                }
            }
            context->Unmap(staging, 0);
            int length = 0;
            unsigned char *const png = bgra || rgba ? stbi_write_png_to_mem(rgb.data(), static_cast<int>(description.Width) * 3,
                                                          static_cast<int>(description.Width), static_cast<int>(description.Height), 3, &length) :
                                                      nullptr;
            FILE *file = png ? std::fopen(path, "wb") : nullptr;
            if (file) {
                written = std::fwrite(png, 1, static_cast<std::size_t>(length), file) == static_cast<std::size_t>(length);
                std::fclose(file);
            }
            std::free(png);
        }
        staging->Release();
    }
    context->Release();
    device->Release();
    buffer->Release();
    return written;
#endif
}
} // namespace

extern "C" int dc_host_auto_test_new_game() {
    return AutoTestSceneIs("new-game");
}

extern "C" void dc_host_auto_test_prompt(int prompt, int yes) {
    if (prompt != autoTestPrompt || yes != autoTestPromptYes) {
        std::fprintf(stderr, "auto-test prompt %d selection %s at frame %u\n", prompt, yes ? "yes" : "no", autoTestFrames);
        std::fflush(stderr);
    }
    autoTestPromptFrame = autoTestFrames;
    autoTestPrompt = prompt;
    autoTestPromptYes = yes;
}

extern "C" void dc_host_auto_test_controlled(int controllable) {
    autoTestControlledFrames = controllable ? autoTestControlledFrames + 1 : 0;
    if (controllable && !autoTestControlReached) {
        autoTestControlReached = true;
        std::fprintf(stderr, "auto-test control reached at frame %u\n", autoTestFrames);
        std::fflush(stderr);
    }
    if (autoTestControlledFrames == 90 && g_shenAutoTestCapture.phase == 0)
        g_shenAutoTestCapture.phase = 2;
}
#endif

extern "C" [[noreturn]] void s2_host_reject_sh4_module(const char *name) {
    std::fprintf(stderr, "%s requires its native host arcade implementation; executing the original SH-4 module is unsupported.\n", name);
    std::abort();
}

extern "C" void s2_host_poll_pad(unsigned index, unsigned *buttons, unsigned char *triggers, short *axes) {
    unsigned held = 0;
    axes[0] = axes[1] = axes[2] = axes[3] = 0;
    triggers[0] = triggers[1] = 0;
    shenmue::host::Controller pad;
    shenmue::host::ReadController(index, pad);
    if (pad.connected) {
        const unsigned keys = pad.buttons;
        if (keys & 0x1000)
            held |= 4;
        if (keys & 0x2000)
            held |= 2;
        if (keys & 0x4000)
            held |= 0x400;
        if (keys & 0x8000)
            held |= 0x200;
        if (keys & 0x10)
            held |= 8;
        if (keys & 1)
            held |= 0x10;
        if (keys & 2)
            held |= 0x20;
        if (keys & 4)
            held |= 0x40;
        if (keys & 8)
            held |= 0x80;
        triggers[0] = pad.rightTrigger;
        triggers[1] = pad.leftTrigger;
        axes[0] = static_cast<short>(static_cast<int>(pad.leftX) >> 8);
        axes[1] = static_cast<short>(std::min(127, (-static_cast<int>(pad.leftY)) >> 8));
        axes[2] = static_cast<short>(static_cast<int>(pad.rightX) >> 8);
        axes[3] = static_cast<short>(std::min(127, (-static_cast<int>(pad.rightY)) >> 8));
    }
    if (index == 0) {
        shenmue::host::InputSnapshot input;
        shenmue::host::PollInput(input, false);
        if (input.focused) {
            if (input.keys[13])
                held |= 8;
            if (input.keys['E'])
                held |= 4;
            if (input.keys[27])
                held |= 2;
            if (input.keys['Q'])
                held |= 0x400;
            if (input.keys['R'])
                held |= 0x200;
            if (input.keys[38])
                held |= 0x10;
            if (input.keys[40])
                held |= 0x20;
            if (input.keys[37])
                held |= 0x40;
            if (input.keys[39])
                held |= 0x80;
        }
    }
#if SHEN_AUTO_TEST_ENABLED
    if (index == 0 && AutoTestSceneIs("new-game") && g_shenAutoTestCapture.phase == 0 && autoTestControlledFrames == 0) {
        const unsigned step = autoTestFrames % 60;
        const int world = AutoTestWorldButtons();
        if (world >= 0)
            held |= static_cast<unsigned>(world);
        else if (autoTestPromptFrame + 2 >= autoTestFrames && autoTestPromptFrame) {
            if (!autoTestPromptYes && step < 3)
                held |= 0x40;
            else if (autoTestPromptYes && step >= 30 && step < 33) {
                if (step == 30) {
                    std::fprintf(stderr, "auto-test prompt %d confirm yes at frame %u\n", autoTestPrompt, autoTestFrames);
                    std::fflush(stderr);
                }
                held |= 4;
            }
        } else if (step < 3)
            held |= 8;
        else if (step >= 30 && step < 33)
            held |= 4;
    }
#endif
    *buttons = held;
}

extern "C" int s2_host_vibrate(unsigned, const void *, unsigned) {
    return -1;
}

extern "C" void s2_host_cache_flush(const void *data, unsigned bytes) {
    std::atomic_thread_fence(std::memory_order_seq_cst);
    char *const begin = static_cast<char *>(const_cast<void *>(data));
    __builtin___clear_cache(begin, begin + bytes);
}

extern "C" void s2_host_flush_store_queue(const volatile void *memory) {
    const std::uintptr_t source = reinterpret_cast<std::uintptr_t>(memory);
    if ((source & 0xfc000000U) != 0xe0000000U)
        std::abort();
    const unsigned control = *reinterpret_cast<volatile unsigned *>(0xff000038U + ((source >> 3U) & 4U));
    const std::uintptr_t destination = ((control & 0x1cU) << 24U) | (source & 0x03ffffe0U);
    std::memcpy(reinterpret_cast<void *>(destination), reinterpret_cast<const void *>(source & ~std::uintptr_t(31)), 32);
    std::atomic_thread_fence(std::memory_order_release);
}

extern "C" void s2_host_heap_stats(unsigned *total, unsigned *largest) {
    FILE *maps = std::fopen("/proc/self/maps", "r");
    std::uint64_t cursor = 0x10000, freeBytes = 0, largestBytes = 0;
    char line[512];
    while (maps && std::fgets(line, sizeof(line), maps) && cursor < 0x100000000ULL) {
        unsigned long long first = 0, last = 0;
        if (std::sscanf(line, "%llx-%llx", &first, &last) != 2 || last <= cursor)
            continue;
        const std::uint64_t gapEnd = std::min<std::uint64_t>(first, 0x100000000ULL);
        if (gapEnd > cursor) {
            freeBytes += gapEnd - cursor;
            largestBytes = std::max<std::uint64_t>(largestBytes, gapEnd - cursor);
        }
        cursor = last;
    }
    if (cursor < 0x100000000ULL) {
        freeBytes += 0x100000000ULL - cursor;
        largestBytes = std::max<std::uint64_t>(largestBytes, 0x100000000ULL - cursor);
    }
    if (maps)
        std::fclose(maps);
    *total = static_cast<unsigned>(std::min<std::uint64_t>(freeBytes, UINT32_MAX));
    *largest = static_cast<unsigned>(std::min<std::uint64_t>(largestBytes, UINT32_MAX));
}

extern "C" void s2_host_shutdown() {
    shenmue::host::RequestQuit();
}

extern "C" void s2_host_clear(unsigned colour) {
#if defined(SHENMUE_GFX_OPENGL)
    shenmue::host::gl::ClearFrame(colour);
#else
    shenmue::d3t::SetSceneClearColour(colour);
#endif
}

extern "C" void s2_host_present() {
    shenmue::host::InputSnapshot input;
    shenmue::host::PollInput(input, true);
    if (shenmue::host::QuitRequested())
        std::exit(0);
    if (rendererReady) {
#if !defined(SHENMUE_GFX_OPENGL)
        if (!shenmue::d3t::PresentSceneFrame())
            std::abort();
        shen_render_finish(shenmue::d3t::DX11::g_ppD3DDeviceContext);
        shenmue::d3t::DX11::g_ppD3DDeviceContext = nullptr;
#endif
#if SHEN_AUTO_TEST_ENABLED
        ++autoTestFrames;
        const char *const scene = std::getenv("SHEN_AUTO_TEST_SCENE");
        const char *const frame = scene ? std::strchr(scene, ':') : nullptr;
        const bool requested = g_shenAutoTestCapture.phase == 2 || (frame && autoTestFrames == std::strtoul(frame + 1, nullptr, 10));
#if defined(SHENMUE_GFX_OPENGL)
        if (!shenmue::host::gl::PresentFrame(requested))
            std::abort();
#endif
        if (requested) {
            const bool written = WriteAutoTestCapture(AutoTestCapturePath());
            std::fprintf(stderr, "auto-test capture %s at frame %u: %s\n", written ? "written" : "failed", autoTestFrames, AutoTestCapturePath());
            std::exit(written ? 0 : 3);
        }
#endif
#if defined(SHENMUE_GFX_OPENGL)
#if !SHEN_AUTO_TEST_ENABLED
        if (!shenmue::host::gl::PresentFrame())
            std::abort();
#endif
#else
        shen_render_present(1);
        shenmue::d3t::DX11::g_ppD3DDeviceContext = shenmue::d3t::DXGetPipelineContext(0);
        if (!shenmue::d3t::BeginUIFrame())
            std::abort();
        const float depth[4] = {0, 0, 0, 0};
        shenmue::d3t::UnmapAndClearViews(shenmue::d3t::DX11::g_ppD3DDeviceContext, shenmue::d3t::g_sceneDepthTexture, 0, depth);
#endif
    }
}
