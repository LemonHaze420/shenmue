#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <xinput.h>
#include <intrin.h>
#include <atomic>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <vector>
#include "api/render.h"
#include "d3t/dx11_renderer.hpp"
#include "d3t/ui_renderer.hpp"
#include "d3t/archive_data.hpp"
#include <zlib.h>
#include "gfx/standalone.h"
#include "native_present.h"
#if SHEN_AUTO_TEST_ENABLED
#include <d3d11.h>
#include "auto_test_dc.h"
#endif

extern "C" const wchar_t shenmue_dc_build_label[];

namespace {
bool rendererReady;
HWND window;
bool memoryInitialized;
HANDLE mainMemoryMapping;

LRESULT CALLBACK WindowProc(HWND handle, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message == WM_CLOSE) {
        DestroyWindow(handle);
        return 0;
    }
    if (message == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(handle, message, wparam, lparam);
}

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
        description.elements[index].semanticHash = shenmue::d3t::d3t_HashData(description.elements[index].semanticName,
            static_cast<unsigned>(std::strlen(description.elements[index].semanticName)));
    }
    return shen_render_create_layout(&description);
}
}

extern "C" int s2_host_set_display_mode(unsigned mode, unsigned, unsigned, unsigned) {
    if (rendererReady)
        return 0;
    const HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSW description = {};
    description.lpfnWndProc = WindowProc;
    description.hInstance = instance;
    description.lpszClassName = L"S2GameJamNativeHost";
    description.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    if (!RegisterClassW(&description) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return -1;
    RECT rectangle{0, 0, 640, 480};
    AdjustWindowRect(&rectangle, WS_OVERLAPPEDWINDOW, FALSE);
    window = CreateWindowW(description.lpszClassName, shenmue_dc_build_label, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
        rectangle.right - rectangle.left, rectangle.bottom - rectangle.top, nullptr, nullptr, instance, nullptr);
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
    rendererReady = true;
    ShowWindow(window, SW_SHOW);
    return 0;
}

extern "C" void s2_host_initialize_memory() {
    if (memoryInitialized)
        return;
    mainMemoryMapping = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, 0x02000000, nullptr);
    if (!mainMemoryMapping)
        std::abort();
    for (const std::uintptr_t address : {0x0c000000U, 0x8c000000U, 0xac000000U}) {
        if (!MapViewOfFileEx(mainMemoryMapping, FILE_MAP_ALL_ACCESS, 0, 0, 0x02000000, reinterpret_cast<void *>(address))) {
            std::fprintf(stderr, "RAM mapping failed: %08llx error=%lu\n", static_cast<unsigned long long>(address), GetLastError());
            std::abort();
        }
    }
    for (const auto region : {std::pair<std::uintptr_t, std::size_t>{0xe0000000U, 0x04000000U}, {0xff000000U, 0x00200000U},
             {0xffd80000U, 0x10000U}, {0xa05f0000U, 0x10000U}, {0x18000000U, 0x400000U}}) {
        if (!VirtualAlloc(reinterpret_cast<void *>(region.first), region.second, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) {
            std::fprintf(stderr, "MMIO mapping failed: %08llx error=%lu\n", static_cast<unsigned long long>(region.first), GetLastError());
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
    static LARGE_INTEGER frequency = {}, origin = {};
    if (!frequency.QuadPart) {
        QueryPerformanceFrequency(&frequency);
        QueryPerformanceCounter(&origin);
    }
    LARGE_INTEGER now = {};
    QueryPerformanceCounter(&now);
    const unsigned ticks = static_cast<unsigned>((now.QuadPart - origin.QuadPart) * 12500000ULL / frequency.QuadPart);
    *reinterpret_cast<volatile unsigned *>(0xffd8000c) = UINT32_MAX - ticks;
    *reinterpret_cast<volatile unsigned *>(0xff100008) = UINT32_MAX - ticks;
}

extern "C" void s2_host_wait_vblank() {
    static LARGE_INTEGER frequency = {}, next = {};
    if (!frequency.QuadPart) {
        QueryPerformanceFrequency(&frequency);
        QueryPerformanceCounter(&next);
    }
    next.QuadPart += frequency.QuadPart / 60;
    LARGE_INTEGER now = {};
    for (;;) {
        QueryPerformanceCounter(&now);
        if (now.QuadPart >= next.QuadPart)
            break;
        if ((next.QuadPart - now.QuadPart) * 1000 > frequency.QuadPart * 2)
            Sleep(1);
        else
            SwitchToThread();
    }
    if (now.QuadPart - next.QuadPart > frequency.QuadPart / 4)
        next = now;
    s2_host_update_timer();
    s2_host_vblank();
}

extern "C" void am2Inflate(const void *source, void *destination, void *, void *, unsigned outputBytes) {
    if (!source || !destination || !outputBytes)
        std::abort();
    MEMORY_BASIC_INFORMATION region = {};
    if (!VirtualQuery(source, &region, sizeof(region)) || region.State != MEM_COMMIT)
        std::abort();
    const std::uintptr_t end = reinterpret_cast<std::uintptr_t>(region.BaseAddress) + region.RegionSize;
    const std::uintptr_t begin = reinterpret_cast<std::uintptr_t>(source);
    z_stream stream = {};
    stream.next_in = static_cast<Bytef *>(const_cast<void *>(source));
    stream.avail_in = static_cast<unsigned>((std::min)(end - begin, static_cast<std::uintptr_t>(UINT32_MAX)));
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
                static_cast<int>(description.Width), static_cast<int>(description.Height), 3, &length) : nullptr;
            FILE *file = nullptr;
            if (png && fopen_s(&file, path, "wb") == 0 && file) {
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

extern "C" __declspec(noreturn) void s2_host_reject_sh4_module(const char *name) {
    std::fprintf(stderr, "%s requires its native host arcade implementation; executing the original SH-4 module is unsupported.\n", name);
    std::abort();
}

extern "C" void s2_host_poll_pad(unsigned index, unsigned *buttons, unsigned char *triggers, short *axes) {
    unsigned held = 0;
    XINPUT_STATE state = {};
    axes[0] = axes[1] = axes[2] = axes[3] = 0;
    triggers[0] = triggers[1] = 0;
    if (index < XUSER_MAX_COUNT && XInputGetState(index, &state) == ERROR_SUCCESS) {
        const WORD keys = state.Gamepad.wButtons;
        if (keys & XINPUT_GAMEPAD_A) held |= 4;
        if (keys & XINPUT_GAMEPAD_B) held |= 2;
        if (keys & XINPUT_GAMEPAD_X) held |= 0x400;
        if (keys & XINPUT_GAMEPAD_Y) held |= 0x200;
        if (keys & XINPUT_GAMEPAD_START) held |= 8;
        if (keys & XINPUT_GAMEPAD_DPAD_UP) held |= 0x10;
        if (keys & XINPUT_GAMEPAD_DPAD_DOWN) held |= 0x20;
        if (keys & XINPUT_GAMEPAD_DPAD_LEFT) held |= 0x40;
        if (keys & XINPUT_GAMEPAD_DPAD_RIGHT) held |= 0x80;
        triggers[0] = state.Gamepad.bRightTrigger;
        triggers[1] = state.Gamepad.bLeftTrigger;
        axes[0] = static_cast<short>(static_cast<int>(state.Gamepad.sThumbLX) >> 8);
        axes[1] = static_cast<short>((std::min)(127, (-static_cast<int>(state.Gamepad.sThumbLY)) >> 8));
        axes[2] = static_cast<short>(static_cast<int>(state.Gamepad.sThumbRX) >> 8);
        axes[3] = static_cast<short>((std::min)(127, (-static_cast<int>(state.Gamepad.sThumbRY)) >> 8));
    }
    if (index == 0 && (!window || GetForegroundWindow() == window)) {
        if (GetAsyncKeyState(VK_RETURN) & 0x8000) held |= 8;
        if (GetAsyncKeyState('E') & 0x8000) held |= 4;
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) held |= 2;
        if (GetAsyncKeyState('Q') & 0x8000) held |= 0x400;
        if (GetAsyncKeyState('R') & 0x8000) held |= 0x200;
        if (GetAsyncKeyState(VK_UP) & 0x8000) held |= 0x10;
        if (GetAsyncKeyState(VK_DOWN) & 0x8000) held |= 0x20;
        if (GetAsyncKeyState(VK_LEFT) & 0x8000) held |= 0x40;
        if (GetAsyncKeyState(VK_RIGHT) & 0x8000) held |= 0x80;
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
    if (index == 0) {
        const char *script = std::getenv("SHEN_AUTO_TEST_PRESS");
        while (script && *script) {
            char *end = nullptr;
            const unsigned long frame = std::strtoul(script, &end, 10);
            if (end == script || *end != ':')
                break;
            const unsigned long mask = std::strtoul(end + 1, &end, 16);
            if (autoTestFrames >= frame && autoTestFrames < frame + 3)
                held |= static_cast<unsigned>(mask);
            script = *end == ',' ? end + 1 : nullptr;
        }
    }
#endif
    *buttons = held;
}

extern "C" int s2_host_vibrate(unsigned, const void *, unsigned) {
    return -1;
}

extern "C" void s2_host_cache_flush(const void *data, unsigned bytes) {
    std::atomic_thread_fence(std::memory_order_seq_cst);
    if (!FlushInstructionCache(GetCurrentProcess(), data, bytes))
        std::abort();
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
    MEMORY_BASIC_INFORMATION region = {};
    std::uintptr_t cursor = 0x10000;
    std::uint64_t freeBytes = 0;
    std::uint64_t largestBytes = 0;
    while (cursor < 0x100000000ULL && VirtualQuery(reinterpret_cast<void *>(cursor), &region, sizeof(region))) {
        const std::uint64_t end = (std::min)(static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(region.BaseAddress)) + region.RegionSize, 0x100000000ULL);
        if (region.State == MEM_FREE) {
            const std::uint64_t bytes = end - cursor;
            freeBytes += bytes;
            if (bytes > largestBytes) largestBytes = bytes;
        }
        if (end <= cursor) break;
        cursor = end;
    }
    *total = static_cast<unsigned>((std::min)(freeBytes, static_cast<std::uint64_t>(UINT32_MAX)));
    *largest = static_cast<unsigned>((std::min)(largestBytes, static_cast<std::uint64_t>(UINT32_MAX)));
}

extern "C" void s2_host_shutdown() {
    if (window)
        PostMessageW(window, WM_CLOSE, 0, 0);
}

extern "C" void s2_host_clear(unsigned colour) {
    shenmue::d3t::SetSceneClearColour(colour);
}

extern "C" void s2_host_present() {
    MSG message = {};
    while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
        if (message.message == WM_QUIT)
            std::exit(0);
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    if (rendererReady) {
        if (!shenmue::d3t::PresentSceneFrame())
            std::abort();
        shen_render_finish(shenmue::d3t::DX11::g_ppD3DDeviceContext);
        shenmue::d3t::DX11::g_ppD3DDeviceContext = nullptr;
#if SHEN_AUTO_TEST_ENABLED
        ++autoTestFrames;
        const char *const scene = std::getenv("SHEN_AUTO_TEST_SCENE");
        const char *const frame = scene ? std::strchr(scene, ':') : nullptr;
        const bool requested = g_shenAutoTestCapture.phase == 2 || (frame && autoTestFrames == std::strtoul(frame + 1, nullptr, 10));
        if (requested) {
            const bool written = WriteAutoTestCapture(AutoTestCapturePath());
            std::fprintf(stderr, "auto-test capture %s at frame %u: %s\n", written ? "written" : "failed", autoTestFrames, AutoTestCapturePath());
            std::exit(written ? 0 : 3);
        }
#endif
        shen_render_present(1);
        shenmue::d3t::DX11::g_ppD3DDeviceContext = shenmue::d3t::DXGetPipelineContext(0);
        if (!shenmue::d3t::BeginUIFrame())
            std::abort();
        const float depth[4] = {0, 0, 0, 0};
        shenmue::d3t::UnmapAndClearViews(shenmue::d3t::DX11::g_ppD3DDeviceContext, shenmue::d3t::g_sceneDepthTexture, 0, depth);
    }
}
