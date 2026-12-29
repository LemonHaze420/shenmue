#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/debug_print_dc.h"
#include "platform/dc/runtime_dc.h"
#include "platform/dc/sdk_dc.h"
#include <stdarg.h>
#include <stdio.h>
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include <umachine.h>
#include "s1/initialization_dc.h"
#if defined(_DEBUG)
#define DEBUG_PRINT_COMMIT_HASH 1
#elif defined(SHENMUE_DC_BUILD_HASH)
#if SHENMUE_DC_BUILD_HASH
#define DEBUG_PRINT_COMMIT_HASH 1
#endif
#endif
#ifdef DEBUG_PRINT_COMMIT_HASH
#include "build_info.h"
#endif

uint32_t g_debugPrintFlags;
int32_t g_debugPrintX;
int32_t g_debugPrintY;
int32_t g_debugPrintWidth;
int32_t g_debugPrintHeight;
int32_t g_debugPrintLineOrigin;
DebugPrintHeader g_debugPrintHeader;
KMSURFACEDESC g_debugPrintSurface;
int32_t g_debugPrintTextureAllocated;
char g_debugPrintBuffer[256];
int32_t g_debugPrintTextureIndex;

void DEBUG_InitializePrint(void *texture) {
    g_debugPrintX = 0;
    g_debugPrintY = 0;
    g_debugPrintLineOrigin = 0;
    g_debugPrintTextureIndex = -1;
    g_debugPrintWidth = 8;
    g_debugPrintHeight = 8;
    g_debugPrintFlags = 0;
    if (texture) {
        texture = ((SHEN_BYTE *)(texture)) + 0x1c;
        kmCreateTextureSurface(&g_debugPrintSurface, 128, 128, ((KMTEXTURETYPE)(0x302)));
        kmLoadTexture(&g_debugPrintSurface, ((Uint32 *)(texture)), 0, 0);
        g_debugPrintTextureAllocated = 1;
    }
    DEBUG_ResetPrintHeader();
}

void DEBUG_SetOpaqueList(int32_t enabled) {
    g_debugPrintHeader.opaqueList = enabled;
    g_debugPrintHeader.command &= 0xf8ffffffU;
    g_debugPrintHeader.textureMode &= 0x03ffffffU;
    if (enabled)
        g_debugPrintHeader.textureMode |= 0x20000000U;
    else {
        g_debugPrintHeader.command |= 0x02000000U;
        g_debugPrintHeader.textureMode |= 0x94000000U;
    }
}

void DEBUG_SetTextureMode() {
    uint32_t flags;
    const KMSURFACEDESC *surface = &(g_debugPrintSurface);
    DebugPrintHeader *const header = &(g_debugPrintHeader);
    flags = surface->fSurfaceFlags;
    header->texture = ((flags & 1U) << 31) | ((flags & 8U) << 27) | (surface->PixelFormat & 0x38000000U) | ((~flags & 4U) << 24) |
        ((flags & 16U) << 21) | (((uint32_t)(surface->pSurface)) >> 3);
}

void DEBUG_ResetPrintHeader() {
    g_debugPrintHeader.command = 0xa2000009U;
    g_debugPrintHeader.mode = 0x80000000U;
    g_debugPrintHeader.textureMode = 0x949004e4U;
    DEBUG_SetTextureMode();
    g_debugPrintHeader.colour = 0xffffffffU;
    g_debugPrintHeader.opaqueList = 0;
}

volatile uint32_t *DEBUG_WriteGlyph(int32_t x, int32_t y, int8_t character, volatile uint32_t *output) {
    float u[3];
    float v[3];
    const uint32_t *uWords;
    const uint32_t *vWords;
    int32_t value;
    float left;
    float right;
    float top;
    float bottom;
    left = (float)x;
    right = left + (float)g_debugPrintWidth;
    top = bottom = (float)y;
    bottom += (float)g_debugPrintHeight;
    ((uint32_t *)output)[0] = 0xffffffffU;
    ((float *)output)[1] = left;
    ((float *)output)[2] = top;
    ((float *)output)[3] = 1000.0001f;
    ((float *)output)[4] = right;
    ((float *)output)[5] = top;
    ((float *)output)[6] = 1000.0001f;
    ((float *)output)[7] = right;
    prefetch((void *)output);
    output += 8;
    ((float *)output)[0] = bottom;
    ((float *)output)[1] = 1000.0001f;
    ((float *)output)[2] = left;
    ((float *)output)[3] = bottom;
    value = character;
    output[4] = (value << 24) | (value << 16) | (value << 8) | value;
    u[0] = (float)(value & 15);
    u[0] *= 0.0625f;
    v[0] = (float)(16 - (value >> 4));
    v[0] *= 0.0625f;
    u[2] = u[0] + 0.0625f;
    v[2] = v[0] - 0.0625f;
    u[1] = u[2];
    v[1] = v[0];
    uWords = (const uint32_t *)u;
    vWords = (const uint32_t *)v;
    output[5] = ((*uWords++ >> 16) << 16) | (*vWords++ >> 16);
    output[6] = ((*uWords++ >> 16) << 16) | (*vWords++ >> 16);
    output[7] = ((*uWords >> 16) << 16) | (*vWords >> 16);
    prefetch((void *)output);
    return output + 8;
}

void DEBUG_EnableLineOrigin() {
    g_debugPrintFlags |= 1U;
}

void DEBUG_DisableLineOrigin() {
    g_debugPrintFlags &= ~1U;
}

void DEBUG_SetCharacterSize(int32_t width, int32_t height) {
    g_debugPrintWidth = width;
    g_debugPrintHeight = height;
}

void DEBUG_DrawString(register const char *text) {
    int32_t x;
    volatile uint32_t *output;
    int32_t y;
    uint32_t retainOrigin;
    int32_t list;
    uint32_t address;
    uint32_t area;
    list = g_debugPrintHeader.opaqueList ? 0 : 2;
    address = g_sdkVertexBufferPointers[list];
    retainOrigin = g_debugPrintFlags & 1U;
    x = g_debugPrintX;
    y = g_debugPrintY;
    area = address >> 24;
    *((volatile uint32_t *)(kDebugStoreQueueControl0)) = area;
    *((volatile uint32_t *)(kDebugStoreQueueControl1)) = area;
    output = ((volatile uint32_t *)((address & kDebugVertexAddressMask) | kDebugStoreQueueAlias));
    output[0] = g_debugPrintHeader.command;
    output[1] = g_debugPrintHeader.mode;
    output[2] = g_debugPrintHeader.textureMode;
    output[3] = g_debugPrintHeader.texture;
    output[4] = g_debugPrintHeader.colour;
    prefetch((void *)output);
    output += 8;
    while (*text) {
        if (*text == ' ')
            x += g_debugPrintWidth;
        else if (*text == '\n') {
            x = 0;
            if (retainOrigin)
                x = g_debugPrintLineOrigin;
            y += g_debugPrintHeight;
        } else if (*text == '\r')
            if (retainOrigin)
                x = g_debugPrintLineOrigin;
            else
                x = 0;
        else {
            output = DEBUG_WriteGlyph(x, y, *text++, output);
            x += g_debugPrintWidth;
            continue;
        }
        ++text;
    }
    g_debugPrintX = x;
    g_debugPrintY = y;
    g_sdkVertexBufferPointers[list] = (g_sdkVertexBufferPointers[list] & ~kDebugVertexAddressMask) | (((uint32_t)(output)) & kDebugVertexAddressMask);
}

void set_debug_text_position(int32_t x, int32_t y) {
    g_debugPrintLineOrigin = g_debugPrintX = g_debugPrintWidth * x;
    g_debugPrintY = g_debugPrintHeight * y;
}

void DEBUG_SetPosition(int32_t x, int32_t y) {
    g_debugPrintX = x;
    g_debugPrintY = y;
}

void DEBUG_SetColour(uint32_t colour) {
    g_debugPrintHeader.colour = colour;
}

int32_t DrawText_Debug(const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    vsprintf(g_debugPrintBuffer, format, arguments);
    va_end(arguments);
    DEBUG_DrawString(g_debugPrintBuffer);
    return 0;
}

void DEBUG_ReleaseTexture() {
    if (g_debugPrintTextureAllocated) {
        kmFreeTexture(&g_debugPrintSurface);
        g_debugPrintTextureAllocated = 0;
    }
}

int32_t shenmue_dc_draw_text_debug_stack(const uintptr_t *stack) {
    shenmue_sdk_vsprintf(g_debugPrintBuffer, ((const char *)(stack[0])), stack + 1);
    DEBUG_DrawString(g_debugPrintBuffer);
    return 0;
}

#if !SHENMUE_IS_DEMO
void InitializeDebugPrint(int32_t loadAsciiFont) {
    void *texture;
#if defined(SHENMUE_S1_SHC)
    SetVertexBufferSizes(0, kDebugOpaqueModifierBufferBytes, kDebugTransparentBufferBytes, 0);
#else
    SetVertexBufferSizes(0, kDebugOpaqueModifierBufferBytes, kDebugTransparentBufferBytes, 0, g_punchThroughBufferBytes);
#endif
    SetBorderColour(0);
    texture = loadAsciiFont ? ReadFile("font", "ASCII.PVR", SHEN_NAME_VALUE(TASK_ASCI)) : nullptr;
    DEBUG_InitializePrint(texture);
    HLib_FreeTaskDataDefault(((TaskData *)(texture)));
    DEBUG_EnableLineOrigin();
    DEBUG_SetCharacterSize(16, 16);
}
#endif

#ifdef DEBUG_PRINT_COMMIT_HASH
void DrawDebugCommitHash() {
    DebugPrintCursor cursor;
    DebugPrintHeader header;
    uint32_t previousControl0;
    uint32_t previousControl1;
    if (!g_debugPrintTextureAllocated || !g_debugPrintSurface.pSurface)
        return;
    cursor.flags = g_debugPrintFlags;
    cursor.x = g_debugPrintX;
    cursor.y = g_debugPrintY;
    cursor.width = g_debugPrintWidth;
    cursor.height = g_debugPrintHeight;
    cursor.lineOrigin = g_debugPrintLineOrigin;
    header = g_debugPrintHeader;
    volatile uint32_t *const control0 = ((volatile uint32_t *)(kDebugStoreQueueControl0));
    volatile uint32_t *const control1 = ((volatile uint32_t *)(kDebugStoreQueueControl1));
    previousControl0 = *control0;
    previousControl1 = *control1;
    DEBUG_ResetPrintHeader();
    DEBUG_SetCharacterSize(8, 8);
    set_debug_text_position(1, 1);
    DEBUG_DrawString(SHENMUE_BUILD_LABEL);
    g_debugPrintFlags = cursor.flags;
    g_debugPrintX = cursor.x;
    g_debugPrintY = cursor.y;
    g_debugPrintWidth = cursor.width;
    g_debugPrintHeight = cursor.height;
    g_debugPrintLineOrigin = cursor.lineOrigin;
    g_debugPrintHeader = header;
    *control0 = previousControl0;
    *control1 = previousControl1;
}
#endif

#endif
