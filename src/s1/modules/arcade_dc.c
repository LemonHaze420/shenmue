#include "shenmue_dc.h"
#include "s1/modules/arcade_dc.h"
#if !MATCHING
void Arcade_InitDefaultHangOnRanking();
void Arcade_InitDefaultSpaceHarrierRanking();
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1

EmulatorSessionContext g_emulatorSession = SHEN_ZERO;

void Arcade_InitDefaultRankings() {
    Arcade_InitDefaultHangOnRanking();
    Arcade_InitDefaultSpaceHarrierRanking();
}

uint32_t DecodeArcadeScoreBcd(const uint8_t *digits) {
    int32_t index;
    uint32_t score;
    const int32_t placeValues[8] = {10000000, 1000000, 100000, 10000, 1000, 100, 10, 1};
    score = 0;
    for (index = 0; index < 4; ++index) {
        score += (digits[index] >> 4) * placeValues[index * 2];
        score += (digits[index] & 15) * placeValues[index * 2 + 1];
    }
    return score;
}

void EncodeArcadeScoreBcd(int32_t score, uint8_t *digits) {
    const int32_t placeValues[8] = {10000000, 1000000, 100000, 10000, 1000, 100, 10, 1};
    int32_t index;
    for (index = 0; index < 4; ++index) {
        int32_t digit = -1;
        int32_t value;
        while (score >= 0) {
            ++digit;
            score -= placeValues[index * 2];
        }
        score += placeValues[index * 2];
        value = digit << 4;
        digit = -1;
        while (score >= 0) {
            ++digit;
            score -= placeValues[index * 2 + 1];
        }
        score += placeValues[index * 2 + 1];
        digits[index] = ((uint8_t)(value | digit));
    }
}

EmulatorSessionContext *GetEmulatorSession() {
    return &g_emulatorSession;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/file_loader_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

int32_t kmStartVertexStrip(KMVERTEXBUFFDESC *buffer);
int32_t kmSetVertex(KMVERTEXBUFFDESC *buffer, const void *vertices, int32_t type, int32_t bytes);
int32_t kmSetPaletteMode(uint32_t mode);
int32_t kmSetPaletteData(const uint32_t *colours);
int32_t kmSetPixelClipping(int32_t left, int32_t top, int32_t right, int32_t bottom);

static void HarrierInertCallback(TaskData * unused) {
}

void HarrierModule(TaskData * unused) {
    RegisterWeatherTaskCallback(nullptr);
    shenLoadFile("module", "HARRIER.BIN", ((void *)(kHarrierModuleAddress)), shenOpenFile("module", "HARRIER.BIN"));
    shenLoadFile("harrier", "ICHIDATA.DC", ((void *)(kHarrierInitialDataAddress)), shenOpenFile("harrier", "ICHIDATA.DC"));
    shenLoadFile("harrier", "FIXDATA.DC", ((void *)(kHarrierFixedDataAddress)), shenOpenFile("harrier", "FIXDATA.DC"));
    shenLoadFile("harrier", "BGDATA.DC", ((void *)(kHarrierBackgroundDataAddress)), shenOpenFile("harrier", "BGDATA.DC"));
    shenLoadFile("harrier", "CGDATA.DC", ((void *)(kHarrierCharacterDataAddress)), shenOpenFile("harrier", "CGDATA.DC"));
    {
HarrierHostFunctions functions = {0};
    functions.flipFrameBuffer = kmFlipFrameBuffer;
    functions.render = kmRender;
    functions.frameActive = &g_renderSubmissionActive;
    functions.processVertexRenderState = kmProcessVertexRenderState;
    functions.setVertexRenderState = kmSetVertexRenderState;
    functions.currentContext = &g_ninjaCurrentContext;
    functions.startVertexStrip = kmStartVertexStrip;
    functions.setVertex = kmSetVertex;
    functions.setPaletteMode = kmSetPaletteMode;
    functions.setPaletteData = kmSetPaletteData;
    functions.executePeripheralServer = ExecutePeripheralServer;
    functions.peripherals = g_packedPeripheralState;
    functions.setPixelClipping = kmSetPixelClipping;
    {
HarrierHostFunctions *const exports = ((HarrierHostFunctions *)(kHarrierHostFunctionsAddress));
    memcpy(exports, &functions, sizeof(functions));
    {
typedef void (*ModuleEntry)(HarrierHostFunctions *);
    ((ModuleEntry)(kHarrierModuleAddress))(exports);
    HLib_SetCurrentTaskMainCallback(HarrierInertCallback);

}

}
}
}

#endif
