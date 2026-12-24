#if !defined(__cplusplus) && !defined(SHENMUE_S1_MODULES_ARCADE_DC_HPP)
#define SHENMUE_S1_MODULES_ARCADE_DC_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1


struct EmulatorSessionContext {
    int32_t result;
    uint32_t mode;
    uint32_t currentTimePacked;
    uint32_t deadlinePacked;
    int32_t systemSoundMode;
    int32_t credits;
    uint32_t lastScoreBcd;
    uint32_t retained1c;
    uint32_t flags;
    uint32_t elapsedFrames;
};






extern EmulatorSessionContext g_emulatorSession;
EmulatorSessionContext *GetEmulatorSession();
uint32_t DecodeArcadeScoreBcd(const uint8_t *digits);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/ninja_dc.h"
#include "s1/input_dc.h"

struct HarrierHostFunctions {
    int32_t (*flipFrameBuffer)();
    int32_t (*render)();
    volatile uint32_t *frameActive;
    int (*processVertexRenderState)(KMVERTEXCONTEXT *);
    int (*setVertexRenderState)(KMVERTEXCONTEXT *);
    KMVERTEXCONTEXT **currentContext;
    int32_t (*startVertexStrip)(KMVERTEXBUFFDESC *);
    int32_t (*setVertex)(KMVERTEXBUFFDESC *, const void *, int32_t, int32_t);
    int32_t (*setPaletteMode)(uint32_t);
    int32_t (*setPaletteData)(const uint32_t *);
    void (*executePeripheralServer)();
    PackedPeripheralState *peripherals;
    int32_t (*setPixelClipping)(int32_t, int32_t, int32_t, int32_t);
};

#define kHarrierHostFunctionsAddress ((uintptr_t)(0x0c2e0000))
#define kHarrierModuleAddress ((uintptr_t)(0x0c2f0000))
#define kHarrierInitialDataAddress ((uintptr_t)(0x0c900000))
#define kHarrierFixedDataAddress ((uintptr_t)(0x0c920000))
#define kHarrierBackgroundDataAddress ((uintptr_t)(0x0c924000))
#define kHarrierCharacterDataAddress ((uintptr_t)(0x0c944000))
void HarrierModule(TaskData *data);

#endif

#endif
