#if !defined(__cplusplus) && !defined(SHENMUE_S1_DEBUG_PRINT_DC_HPP)
#define SHENMUE_S1_DEBUG_PRINT_DC_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/ninja_dc.h"
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#define kDebugStoreQueueControl0 ((uintptr_t)(0xff000038))
#define kDebugStoreQueueControl1 ((uintptr_t)(0xff00003c))
#define kDebugStoreQueueAlias ((uintptr_t)(0xe0000000))
enum { kDebugVertexAddressMask = 0x03ffffff };
struct DebugPrintCursor {
    uint32_t flags;
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
    int32_t lineOrigin;
};
struct DebugPrintHeader {
    uint32_t command;
    uint32_t mode;
    uint32_t textureMode;
    uint32_t texture;
    uint32_t colour;
    int32_t opaqueList;
};
struct DebugPrintTexture {
    KMSURFACEDESC surface;
    SHEN_BYTE retained20[8];
    int32_t allocated;
};






extern uint32_t g_debugPrintFlags;
extern int32_t g_debugPrintX;
extern int32_t g_debugPrintY;
extern int32_t g_debugPrintWidth;
extern int32_t g_debugPrintHeight;
extern int32_t g_debugPrintLineOrigin;
extern DebugPrintHeader g_debugPrintHeader;
extern KMSURFACEDESC g_debugPrintSurface;
extern int32_t g_debugPrintTextureAllocated;
extern char g_debugPrintBuffer[256];
extern int32_t g_debugPrintTextureIndex;
void DEBUG_InitializePrint(void *texture);
void DEBUG_SetTextureMode();
void DEBUG_ResetPrintHeader();
void DEBUG_SetOpaqueList(int32_t enabled);
void DEBUG_EnableLineOrigin();
void DEBUG_DisableLineOrigin();
void DEBUG_SetCharacterSize(int32_t width, int32_t height);
volatile uint32_t *DEBUG_WriteGlyph(int32_t x, int32_t y, int8_t character, volatile uint32_t *output);
void DEBUG_DrawString(const char *text);
void set_debug_text_position(int32_t x, int32_t y);
void DEBUG_SetPosition(int32_t x, int32_t y);
void DEBUG_SetColour(uint32_t colour);
int32_t DrawText_Debug(const char *format, ...);
void DEBUG_ReleaseTexture();
#if defined(_DEBUG)
void DrawDebugCommitHash();
#elif defined(SHENMUE_DC_BUILD_HASH)
#if SHENMUE_DC_BUILD_HASH
void DrawDebugCommitHash();
#endif
#endif

#endif

#endif
