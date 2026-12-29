#if !defined(__cplusplus) && !defined(SHENMUE_S1_INITIALIZATION_DC_HPP)
#define SHENMUE_S1_INITIALIZATION_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/matrix_stack_dc.h"
#include "common/types_dc.h"
#include "s1/input_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define kTimerStartRegister ((uintptr_t)(0xffd80004))
#define kTimerConstantRegister ((uintptr_t)(0xffd80008))
#define kTimerCounterRegister ((uintptr_t)(0xffd8000c))
#define kTimerControlRegister ((uintptr_t)(0xffd80010))
#define kG2DsTimeoutRegister ((uintptr_t)(0xa05f7890))
#define kG2TrTimeoutRegister ((uintptr_t)(0xa05f7894))
#define kBootExitVector ((uintptr_t)(0x8c0000e0))
#define kUncachedAlias ((uintptr_t)(0xa0000000))
#define kVertexWorkBegin ((uintptr_t)(SHENMUE_IS_DEMO ? 0x0ce90000 : 0x0ced0000))
enum { kTextureMemoryBytes = SHENMUE_IS_DEMO ? 0x135000 : 0x130000 };
enum { kGraphicsWorkspaceBytes = SHENMUE_IS_DEMO ? 0x21340 : 0x1d4c0 };
enum { kGraphicsLightingWorkspaceBytes = kGraphicsWorkspaceBytes / 2 };
struct GraphicsWorkspace {
    SHEN_BYTE vertices[kGraphicsWorkspaceBytes];
    SHEN_BYTE lighting[kGraphicsLightingWorkspaceBytes];
};

enum { kPrimaryMatrixCapacity = 33 };
#define TASK_ASCI ((shen_name)(SHEN_NAME4('A', 'S', 'C', 'I')))
enum { kDebugOpaqueModifierBufferBytes = 0xc000 };
enum { kDebugTransparentBufferBytes = 0x30000 };

extern int32_t g_bDebugLog;
extern int32_t g_frameDebugTextEnabled;
extern uint32_t g_frameRateVblankInterval;
extern uint32_t g_frameCounter;
extern volatile uint32_t g_vblankCounter;
#if SHENMUE_IS_S1
extern int32_t g_systemInitializationFlag;
extern char g_videoMode;
int32_t GetVideoMode();
int32_t GetVideoRefreshRate();
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
enum { g_framePresentationPermission = -1 };
#else
extern int32_t g_framePresentationPermission;
#endif
extern int32_t g_palPresentationOverride;
#if defined(SHENMUE_TARGET_S1_DC_EU)
void EnablePalPresentationOverride();
void ClearPalPresentationOverride();
void RequestPalPresentationReset(void);
#endif
extern int32_t g_softResetProcessing;
extern int32_t g_discTrayProcessing;
extern int32_t g_discTrayExitFrames;
#if defined(SHENMUE_S1_SHC)
int32_t IsDiscTrayExitPending();
#endif
void SetSoftResetProcessing(int32_t enabled);
void SetDiscTrayProcessing(int32_t enabled);
void ExitBackupStorage();
void DrawLoadingGraphics(uint32_t colour);
#endif

void InitializeFrameTiming();
void InitializeDebugPrint(int32_t loadAsciiFont);
void InitializePvrTextureSlotStorage();
void InitializeDiscFileSystem();
void SOND_ResetVoiceHandle();
void FrameInterruptCallback();
#define ConfigureCpuCache shenmue_dc_configure_cpu_cache
void ConfigureCpuCache(uint32_t control);

#endif

#endif
