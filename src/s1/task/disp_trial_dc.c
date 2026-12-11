#include "auto_test_dc.h"
#include "shenmue_dc.h"
#define ENUM_VALUE(type, name) name
#include "s1/task/disp_dc.h"
#include "s1/boot_dc.h"
#include "s1/input_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/cdtt_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/krep_dc.h"
#include "platform/dc/sdk_dc.h"

void ClearScenarioFlags();
void TIME_ResetTrialClock();
extern int32_t g_sceneId;
extern uint32_t g_areaId;
extern uint32_t g_entryPoint;
#if SHENMUE_IS_DEMO
int32_t shenExecuteAICACommand(uint32_t command, uint32_t argument, int32_t parameter);
SystemModule g_trialTitleNextModule = SHEN_ZERO;
int32_t g_trialTitlePromptAlpha = SHEN_ZERO;
int32_t g_trialTitleAlternateAlpha = SHEN_ZERO;
uint32_t g_trialTitlePromptColour = SHEN_ZERO;
uint32_t g_trialTitleAlternateColour = SHEN_ZERO;
int16_t g_trialTitleInputDelay = SHEN_ZERO;
int16_t g_trialTitleBlinkTicks = SHEN_ZERO;
uint8_t g_trialTitleBlinkPhase = SHEN_ZERO;
SHEN_ARRAY(int32_t, 3, g_trialTitleTextures) = SHEN_ZERO;
SHEN_ARRAY(int32_t, 71, g_trialSystemTitleTextures) = SHEN_ZERO;
int8_t g_trialTitleState = SHEN_ZERO;
int8_t g_trialTitleSelection = 1;
int8_t g_trialTitleAreaSelection = SHEN_ZERO;
int8_t g_trialTitleOptionSelection = SHEN_ZERO;
int8_t g_trialTitleAudioOption = SHEN_ZERO;
int8_t g_trialTitleAreaJumpOption = SHEN_ZERO;
int8_t g_trialTitleDialogueOption = SHEN_ZERO;
int8_t g_trialTitlePreviousDialogueOption = SHEN_ZERO;
uint16_t g_trialTitlePressed = SHEN_ZERO;
uint16_t g_trialTitleHeld = SHEN_ZERO;
uint16_t g_trialTitleRepeated = SHEN_ZERO;
uint16_t g_trialTitleRepeatDelay = SHEN_ZERO;
uint32_t g_trialTitleCursorColour = SHEN_ZERO;
int32_t g_trialTitleCursorAlpha = SHEN_ZERO;
int32_t g_trialTitleCursorDelta = SHEN_ZERO;

void TrialTitle_ResetBlink(uint8_t reverse) {
    g_trialTitleBlinkTicks = 18;
    g_trialTitleBlinkPhase = 0;
    if (!reverse) {
        g_trialTitlePromptAlpha = 0;
        g_trialTitleAlternateAlpha = 255;
    } else {
        g_trialTitlePromptAlpha = 255;
        g_trialTitleAlternateAlpha = 0;
    }
    g_trialTitlePromptColour = 0x00ffffff;
    g_trialTitleAlternateColour = 0x00ffffff;
    g_trialTitleNextModule = ENUM_VALUE(SystemModule, SetToDisplay);
}


void TrialTitle_SubmitStrip(OriginalStrip *strip, int32_t surface, float depth) {
    SetRenderFlags_UnmapAndDraw_0(strip, surface, depth);
}

bool TrialTitle_DrawFrontend(uint32_t renderTarget) {
    size_t index;
    uint32_t rangeIndex;
    bool drawn = false;
    (void)renderTarget;
    return drawn;
}

void TrialTitle_DrawPressStart() {
    typedef void (*AspectFn)(OriginalStrip *, int32_t, int32_t, int32_t, int32_t, int32_t);
    OriginalStrip strip;
    AspectFn adjust;
    if (g_trialTitleInputDelay == 0
#if SHEN_AUTO_TEST_ENABLED
        && !auto_test::TitleLatched()
#endif
    ) {
        if (--g_trialTitleBlinkTicks <= 0) {
            g_trialTitleBlinkTicks = 18;
            g_trialTitleBlinkPhase = (g_trialTitleBlinkPhase + 1) & 1U;
            if (g_trialTitleBlinkPhase) {
                g_trialTitlePromptAlpha = 0;
                g_trialTitleAlternateAlpha = 255;
            } else {
                g_trialTitlePromptAlpha = 255;
                g_trialTitleAlternateAlpha = 0;
            }
        }
        if (g_trialTitleBlinkPhase) {
            g_trialTitlePromptAlpha += 32;
            if (g_trialTitlePromptAlpha >= 255)
                g_trialTitlePromptAlpha = 255;
            g_trialTitleAlternateAlpha -= 32;
            if (g_trialTitleAlternateAlpha <= 0)
                g_trialTitleAlternateAlpha = 0;
        } else {
            g_trialTitlePromptAlpha -= 32;
            if (g_trialTitlePromptAlpha <= 0)
                g_trialTitlePromptAlpha = 0;
            g_trialTitleAlternateAlpha += 32;
            if (g_trialTitleAlternateAlpha >= 255)
                g_trialTitleAlternateAlpha = 255;
        }
    }
    g_trialTitlePromptColour = (((uint32_t)(g_trialTitlePromptAlpha)) << 24U) | 0x00ffffffU;
    g_trialTitleAlternateColour = (((uint32_t)(g_trialTitleAlternateAlpha)) << 24U) | 0x00ffffffU;
    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY2 = 1.0f;
    *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
    (&strip)->flags |= 0x400U;
    adjust = (AspectFn)(AdjustAspectRatioMatrix);
    adjust(&strip, 5, 320, 240, 1024, 512);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_trialTitleTextures[1], -8.0f);
    strip.corner0 = g_trialTitlePromptColour;
    adjust(&strip, 5, 320, 300, 512, 32);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_trialTitleTextures[0], -7.0f);
    strip.corner0 = g_trialTitleAlternateColour;
    adjust(&strip, 5, 320, 300, 64, 64);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_trialTitleTextures[2], -7.0f);
}

static constexpr ColourBlendPair kTrialTitleFadeIn= {{255}, {0}, 15};
static constexpr ColourBlendPair kTrialTitleFadeOut= {{0}, {255}, 15};

static void DrawTrialTitleQuad(OriginalStrip *strip, const TrialTitleQuad *quad, int32_t texture, float x) {
    AdjustAspectRatioMatrix(strip, 5, ((int32_t)(x)), ((int32_t)(quad->y)), quad->width, quad->height, SHENMUE_IS_PC ? 1 : 0);
    TrialTitle_SubmitStrip(strip, g_trialSystemTitleTextures[texture], quad->depth);
}

void TrialTitle_ResetState() {
    g_trialTitleState = 0;
}

void TrialTitle_ResetGame() {
    ClearScenarioFlags();
    g_sceneId = 80;
    g_entryPoint = 0;
    shenInitDefaultStats();
    shenInitDefaultCassetteInventory();
    CDTT_SetMode(ENUM_VALUE(CDTTMode, GameplayDateSetup));
    TIME_ResetTrialClock();
}

void TrialTitle_Module(TaskData *taskData) {
    uint32_t systemSize;
    ModuleTaskData *module;
    TrialTitleWork *work;
    const uint32_t titleSize = ((uint32_t)(shenOpenFile("sprite", "TNTITLE.SPR")));
    void *const title = HLib_AllocHeapMemBlock(titleSize, kTrialTitleToken);
    void *system;
    shenLoadFile("sprite", "TNTITLE.SPR", title, ((int32_t)(titleSize)));
    LoadSpriteTextureList(title, titleSize, (&g_trialTitleTextures[0]));
    HLib_FreeTaskDataDefault(((TaskData *)(title)));
    systemSize = ((uint32_t)(shenOpenFile("sprite", "TNSYSNCG.SPR")));
    system = HLib_AllocHeapMemBlock(systemSize, kTrialSystemTitleToken);
    shenLoadFile("sprite", "TNSYSNCG.SPR", system, ((int32_t)(systemSize)));
    LoadSpriteTextureList(system, systemSize, (&g_trialSystemTitleTextures[0]));
    HLib_FreeTaskDataDefault(((TaskData *)(system)));
    krepEnqueue(0);
    TrialTitle_ResetBlink(0);
    module = ((ModuleTaskData *)(taskData));
    work = ((TrialTitleWork *)(module->data));
    work->film = FILM_Init(8);
    if (g_trialTitleState == 1) {
        int8_t area;
        g_trialTitleInputDelay = 0;
        area = g_trialTitleAreaSelection;
        TrialTitle_ResetGame();
        g_trialTitleState = 1;
        g_trialTitleAreaSelection = area;
        HLib_SetCurrentTaskMainCallback(TrialTitle_EnterMenu);
        SOND_PlayCdAudio(0xf0006, 15);
    } else {
        ConstructColours(work->film, &kTrialTitleFadeIn, ENUM_VALUE(ConstructColourMode, ApplyImmediately));
        work->fadeDelay = 15;
        g_trialTitleInputDelay = 60;
        work->attractDelay = 600;
        HLib_SetCurrentTaskMainCallback(TrialTitle_FadeIn);
        SOND_PlayCdAudio(0xf0008, 0);
    }
}

void TrialTitle_FadeIn(TaskData *taskData) {
    TrialTitleWork *work;
    TrialTitle_DrawPressStart();
    work = ((TrialTitleWork *)(((ModuleTaskData *)(taskData))->data));
    if (--work->fadeDelay < 0)
        HLib_SetCurrentTaskMainCallback(TrialTitle_PressStart);
}

void TrialTitle_FadeOut(TaskData *taskData) {
    TrialTitleWork *work = ((TrialTitleWork *)(((ModuleTaskData *)(taskData))->data));
    if (--work->fadeDelay < 0)
        HLib_SetCurrentTaskMainCallback(TrialTitle_Exit);
    else
        TrialTitle_DrawPressStart();
}

void TrialTitle_PressStart(TaskData *taskData) {
#if SHEN_AUTO_TEST_ENABLED
    TrialTitleWork *captureWork;
#endif
#if SHEN_AUTO_TEST_ENABLED
    if (auto_test::TitleLatched()) {
        TrialTitle_DrawPressStart();
        return;
    }
    g_inputState.slots[0].pressedPriority = 0;
#endif
    g_isOnMainMenu = 1;
    if (--g_trialTitleInputDelay < 0)
        g_trialTitleInputDelay = 0;
    if (!g_trialTitleInputDelay && (g_inputState.slots[0].pressedPriority & 0x800U)) {
        shenExecuteAICACommand(0x900ab, 0, 0);
        TrialTitle_ResetGame();
        HLib_SetCurrentTaskMainCallback(TrialTitle_EnterMenu);
    } else {
        TrialTitleWork *work = ((TrialTitleWork *)(((ModuleTaskData *)(taskData))->data));
        if (--work->attractDelay < 0) {
            ConstructColours(work->film, &kTrialTitleFadeOut, ENUM_VALUE(ConstructColourMode, ApplyImmediately));
            work->fadeDelay = 15;
            g_trialTitleNextModule = ENUM_VALUE(SystemModule, SetToDisplay);
            HLib_SetCurrentTaskMainCallback(TrialTitle_FadeOut);
        }
    }
    TrialTitle_DrawPressStart();
#if SHEN_AUTO_TEST_ENABLED
    captureWork = ((TrialTitleWork *)(((ModuleTaskData *)(taskData))->data));
    auto_test::LatchTitleFrame(
        !g_trialTitleInputDelay && captureWork->attractDelay > 0 && g_trialTitlePromptAlpha == 255);
#endif
}

void TrialTitle_EnterMenu(TaskData *unused0) {
    g_isOnMainMenu = 0;
    if (g_trialTitleState == 1)
        g_trialTitleSelection = 1;
    else {
        g_trialTitleState = 0;
        TrialTitle_DrawPressStart();
    }
    g_trialTitleCursorColour = 0xff000000;
    g_trialTitleCursorAlpha = 0;
    g_trialTitleCursorDelta = 3;
    SOND_PlayCdAudio(0xf0007, 15);
    HLib_SetCurrentTaskMainCallback(TrialTitle_Menu);
}

void TrialTitle_Menu(TaskData *taskData) {
    int8_t index;
    const TrialTitleQuad *quad;
    g_trialTitleHeld = g_inputState.slots[0].held;
    g_trialTitlePressed = g_inputState.slots[0].pressedPriority;
    if (!(g_trialTitleHeld & 0xf000U) && !(g_trialTitlePressed & 0xf000U)) {
        g_trialTitleRepeatDelay = 16;
        g_trialTitleRepeated = 0;
    } else if (g_trialTitleHeld & 0xf000U) {
        if (--g_trialTitleRepeatDelay <= 0) {
            g_trialTitleRepeatDelay = 4;
            g_trialTitleRepeated = g_trialTitleHeld & 0xf000U;
        } else
            g_trialTitleRepeated = g_trialTitlePressed & g_trialTitleHeld & 0xf000U;
    }
    g_trialTitleCursorAlpha += g_trialTitleCursorDelta;
    if (g_trialTitleCursorAlpha <= 0)
        g_trialTitleCursorDelta = 3;
    else if (g_trialTitleCursorAlpha >= 159)
        g_trialTitleCursorDelta = -3;
    g_trialTitleCursorColour = 0xff000000U;
    g_trialTitleCursorColour |= ((uint32_t)(g_trialTitleCursorAlpha)) << 16U;
    if (g_trialTitleState == 1)
        TrialTitle_AreaSelect();
    else if (g_trialTitleState == 3)
        TrialTitle_Options();
    else if (g_trialTitleState == 0) {
        OriginalStrip strip;
        if (g_trialTitleRepeated & 0x1000U) {
            shenExecuteAICACommand(0xab, 0, 0);
            if (--g_trialTitleSelection < 1)
                g_trialTitleSelection = 3;
        }
        if (g_trialTitleRepeated & 0x2000U) {
            shenExecuteAICACommand(0xab, 0, 0);
            if (++g_trialTitleSelection > 3)
                g_trialTitleSelection = 1;
        }
        if (g_trialTitlePressed & 0x400U) {
            shenExecuteAICACommand(0x900ab, 0, 0);
            g_trialTitleState = g_trialTitleSelection;
            if (g_trialTitleSelection == 2) {
                g_areaId = kTrialTitleAreas[0];
                g_trialTitleNextModule = ENUM_VALUE(SystemModule, Map);
                HLib_SetCurrentTaskMainCallback(TrialTitle_Exit);
            } else if (g_trialTitleSelection == 1)
                SOND_PlayCdAudio(0xf0006, 15);
            else if (g_trialTitleSelection == 3) {
                g_trialTitleAudioOption = ((int8_t)(SOND_GetSystemOutputMode()));
                g_trialTitleAreaJumpOption = ((int8_t)(GetAreaJumpEnabled()));
                g_trialTitleDialogueOption = ((int8_t)(GetDialogueMode()));
                SOND_PlayCdAudio(0xe0005, 15);
            }
        } else if (g_trialTitlePressed & 0x200U) {
            shenExecuteAICACommand(0x800ab, 0, 0);
            TrialTitle_ResetBlink(1);
            ((TrialTitleWork *)(((ModuleTaskData *)(taskData))->data))->attractDelay = 600;
            HLib_SetCurrentTaskMainCallback(TrialTitle_PressStart);
            SOND_PlayCdAudio(0xf0008, 0);
        }
        (&strip)->flags = 0;
        (&strip)->corner0 = 0xffffffffU;
        (&strip)->vertexCount = 0;
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY1 = 0.0f;
        (&strip)->normalizedX3 = 1.0f;
        (&strip)->normalizedY2 = 1.0f;
        *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
        (&strip)->flags |= 0x400U;
        for (index = 0; index < 15; ++index) {
            quad = &kTrialMainMenuQuads[index];
            AdjustAspectRatioMatrix(&strip, 5, ((int32_t)(quad->x)), ((int32_t)(quad->y)), quad->width, quad->height, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip,
                g_trialSystemTitleTextures[GetAreaJumpEnabled() && quad->alternate != 71 && quad->alternate != 69 ? quad->alternate : quad->texture], quad->depth);
        }
        strip.vertexCount = g_trialTitleCursorColour;
        quad = &kTrialMainMenuQuads[g_trialTitleSelection * 2];
        UILayout_BuildQuad(&strip, 5, 191, ((int32_t)(quad->y + 2.0f)), 32, 32, 1.7000001f, 1.7000001f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_trialSystemTitleTextures[2], -7.0f);
    }
    {
        OriginalStrip background;
        (&background)->flags = 0;
        (&background)->corner0 = 0xffffffffU;
        (&background)->vertexCount = 0;
        (&background)->normalizedX2 = 0.0f;
        (&background)->normalizedY1 = 0.0f;
        (&background)->normalizedX3 = 1.0f;
        (&background)->normalizedY2 = 1.0f;
        *((uint32_t *)(&(&background)->normalizedY3)) = 0;
        (&background)->flags |= 0x400U;
        AdjustAspectRatioMatrix(&background, 5, 320, 240, 1024, 512, 0);
        SetRenderFlags_UnmapAndDraw_0(&background, g_trialSystemTitleTextures[1], -8.0f);
    }
}

void TrialTitle_AreaSelect() {
    int8_t index;
    OriginalStrip strip;
    const TrialTitleQuad *quad;
    if (g_trialTitlePressed & 0xf000U) {
        if ((g_trialTitlePressed & 0x4000U) && g_trialTitleAreaSelection != 0) {
            shenExecuteAICACommand(0xab, 0, 0);
            g_trialTitleAreaSelection = 0;
        }
        if ((g_trialTitlePressed & 0x8000U) && g_trialTitleAreaSelection != 1) {
            shenExecuteAICACommand(0xab, 0, 0);
            g_trialTitleAreaSelection = 1;
        }
        if ((g_trialTitlePressed & 0x1000U) && g_trialTitleAreaSelection != 2) {
            shenExecuteAICACommand(0xab, 0, 0);
            g_trialTitleAreaSelection = 2;
        }
        if ((g_trialTitlePressed & 0x2000U) && g_trialTitleAreaSelection != 3) {
            shenExecuteAICACommand(0xab, 0, 0);
            g_trialTitleAreaSelection = 3;
        }
    }
    if (g_trialTitlePressed & 0x400U) {
        shenExecuteAICACommand(0x900ab, 0, 0);
        g_areaId = kTrialTitleAreas[g_trialTitleAreaSelection + 1];
        g_trialTitleNextModule = ENUM_VALUE(SystemModule, Map);
        HLib_SetCurrentTaskMainCallback(TrialTitle_Exit);
    } else if (g_trialTitlePressed & 0x200U) {
        shenExecuteAICACommand(0x800ab, 0, 0);
        g_trialTitleState = 0;
        SOND_PlayCdAudio(0xf0007, 15);
    }
    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY2 = 1.0f;
    *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
    (&strip)->flags |= 0x400U;
    for (index = 0; index < 4; ++index) {
        quad = &kTrialAreaMenuQuads[index];
        AdjustAspectRatioMatrix(&strip, 5, ((int32_t)(quad->x)), ((int32_t)(quad->y)), quad->width, quad->height, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_trialSystemTitleTextures[index == g_trialTitleAreaSelection ? quad->alternate : quad->texture], quad->depth);
    }
    for (; index < 22; ++index) {
        quad = &kTrialAreaMenuQuads[index];
        AdjustAspectRatioMatrix(&strip, 5, ((int32_t)(quad->x)), ((int32_t)(quad->y)), quad->width, quad->height, 0);
        if (GetAreaJumpEnabled() && quad->alternate != 71 && quad->alternate != 69) {
            if (quad->alternate == 39)
                AdjustAspectRatioMatrix(&strip, 5, ((int32_t)(quad->x)), ((int32_t)(quad->y)), 64, quad->height, 0);
            else if (quad->alternate == 63)
                AdjustAspectRatioMatrix(&strip, 5, ((int32_t)(quad->x + 16.0f)), ((int32_t)(quad->y)), quad->width, quad->height, 0);
            else if (quad->alternate == 13)
                AdjustAspectRatioMatrix(&strip, 5, ((int32_t)(quad->x - 8.0f)), ((int32_t)(quad->y)), quad->width, quad->height, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_trialSystemTitleTextures[quad->alternate], quad->depth);
        } else
            SetRenderFlags_UnmapAndDraw_0(&strip, g_trialSystemTitleTextures[quad->texture], quad->depth);
    }
    for (index = 0; index < 4; ++index) {
        quad = &kTrialAreaMenuQuads[index + 22];
        UILayout_BuildQuad(&strip, 5, ((int32_t)(quad->x)), ((int32_t)(quad->y)), quad->width, quad->height, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_trialSystemTitleTextures[index == g_trialTitleAreaSelection ? quad->alternate : quad->texture], quad->depth);
    }
}

void TrialTitle_Options() {
    g_trialTitlePreviousDialogueOption = g_trialTitleDialogueOption;
    if (g_trialTitleRepeated & 0x1000U) {
        shenExecuteAICACommand(0xab, 0, 0);
        if (--g_trialTitleOptionSelection < 0)
            g_trialTitleOptionSelection = kTrialOptionMaximum[GetAreaJumpEnabled()];
    }
    if (g_trialTitleRepeated & 0x2000U) {
        shenExecuteAICACommand(0xab, 0, 0);
        if (++g_trialTitleOptionSelection > kTrialOptionMaximum[GetAreaJumpEnabled()])
            g_trialTitleOptionSelection = 0;
    }
    if (g_trialTitleRepeated & 0x4000U) {
        if (g_trialTitleOptionSelection == 0 && g_trialTitleAudioOption != 1) {
            shenExecuteAICACommand(0xab, 0, 0);
            g_trialTitleAudioOption = 1;
        } else if (g_trialTitleOptionSelection == 1 && g_trialTitleAreaJumpOption != 0) {
            shenExecuteAICACommand(0xab, 0, 0);
            g_trialTitleAreaJumpOption = 0;
        } else if (g_trialTitleOptionSelection == 2 && g_trialTitleDialogueOption > 0) {
            shenExecuteAICACommand(0xab, 0, 0);
            if (--g_trialTitleDialogueOption < 0)
                g_trialTitleDialogueOption = 0;
        }
    }
    if (g_trialTitleRepeated & 0x8000U) {
        if (g_trialTitleOptionSelection == 0 && g_trialTitleAudioOption != 0) {
            shenExecuteAICACommand(0xab, 0, 0);
            g_trialTitleAudioOption = 0;
        } else if (g_trialTitleOptionSelection == 1 && g_trialTitleAreaJumpOption != 1) {
            shenExecuteAICACommand(0xab, 0, 0);
            g_trialTitleAreaJumpOption = 1;
            g_trialTitleDialogueOption = 2;
        } else if (g_trialTitleOptionSelection == 2 && g_trialTitleDialogueOption < 3) {
            shenExecuteAICACommand(0xab, 0, 0);
            if (++g_trialTitleDialogueOption > 3)
                g_trialTitleDialogueOption = 3;
        }
    }
    SetAreaJumpEnabled(((uint8_t)(g_trialTitleAreaJumpOption)));
    SetDialogueMode(((uint8_t)(g_trialTitleDialogueOption)));
    TrialTitle_DrawOptions();
    if (g_trialTitlePressed & 0x600U) {
        shenExecuteAICACommand(0x900ab, 0, 0);
        g_trialTitleState = 0;
        SOND_SetSystemOutputMode(g_trialTitleAudioOption);
        SOND_PlayCdAudio(0xf0007, 15);
    }
}

void TrialTitle_DrawOptions() {
    size_t index;
    TrialTitleQuad *row;
    OriginalStrip strip = {0x1000400, 0, 0, 0, 0, 0, 0, 0, 0, 0xffffffff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1.0f, 1.0f};
    for (index = 0; index < 16; ++index) {
        const TrialTitleQuad *quad = &(kTrialOptionsQuads[index]);
        const bool alternate = GetAreaJumpEnabled() && quad->alternate != 71 && quad->alternate != 69;
        float x = quad->x;
        if (alternate && quad->alternate == 62)
            x -= 13.0f;
        else if (alternate && quad->alternate == 20)
            x += 2.0f;
        DrawTrialTitleQuad(&strip, quad, alternate ? quad->alternate : quad->texture, x);
    }
    for (index = 16; index < (sizeof(kTrialOptionsQuads) / sizeof((kTrialOptionsQuads)[0])); ++index) {
        const TrialTitleQuad *quad = &(kTrialOptionsQuads[index]);
        int32_t texture = quad->texture;
        if (index == 16 || index == 17)
            texture = g_trialTitleAudioOption == 1 ? quad->alternate : quad->texture;
        else if (index == 18 || index == 19)
            texture = g_trialTitleAudioOption == 0 ? quad->alternate : quad->texture;
        else if (index == 20) {
            if (GetAreaJumpEnabled() || !g_trialTitleDialogueOption)
                continue;
            texture = g_trialTitleDialogueOption < g_trialTitlePreviousDialogueOption ? 6 : 3;
        } else if (index == 22) {
            if (GetAreaJumpEnabled() || g_trialTitleDialogueOption == 3)
                continue;
            texture = g_trialTitlePreviousDialogueOption < g_trialTitleDialogueOption ? 8 : 5;
        } else if (index >= 23 && index <= 25)
            texture = kTrialDialogueGlyphs[g_trialTitleDialogueOption][index - 23];
        else if (index == 26) {
            if (g_trialTitleDialogueOption != 1)
                continue;
            texture = GetAreaJumpEnabled() ? quad->alternate : quad->texture;
        } else if (index == 27 || index == 28)
            texture = !g_trialTitleAreaJumpOption ? quad->alternate : quad->texture;
        else if (index == 29 || index == 30)
            texture = g_trialTitleAreaJumpOption == 1 ? quad->alternate : quad->texture;
        DrawTrialTitleQuad(&strip, quad, texture, quad->x);
    }
    strip.vertexCount = g_trialTitleCursorColour;
    row = &(kTrialOptionsQuads[((size_t)(g_trialTitleOptionSelection)) + 2]);
    UILayout_BuildQuad(&strip, 5, 36, ((int32_t)(row->y + 2.0f)), 32, 32, 1.5f, 1.5f, 0);
    TrialTitle_SubmitStrip(&strip, g_trialSystemTitleTextures[2], -7.0f);
}

void TrialTitle_Exit(TaskData *unused0) {
    SOND_StopCdAudio();
    njSetBackColor(0xff000000, 0xff000000, 0xff000000);
    HLib_UpdateTaskQueue(g_trialTitleNextModule, 0);
}
#endif


#if (SHENMUE_IS_DEMO)
const SHEN_ARRAY(TrialTitleQuad, 15, kTrialMainMenuQuads) = {
    SHEN_ARRAY_BEGIN{ 128.0f,  68.0f,  256,  128,  64,  71,  -7.0f},
    { 458.0f,  72.0f,  512,  64,  60,  63,  -7.0f},
    { 104.0f,  160.0f,  256,  128,  66,  71,  -7.0f},
    { 408.0f,  160.0f,  512,  128,  67,  71,  -7.0f},
    { 104.0f,  276.0f,  256,  128,  66,  71,  -7.0f},
    { 408.0f,  276.0f,  512,  128,  67,  71,  -7.0f},
    { 104.0f,  392.0f,  256,  128,  66,  71,  -7.0f},
    { 408.0f,  392.0f,  512,  128,  67,  71,  -7.0f},
    { 72.0f,  152.0f,  128,  128,  57,  71,  -6.0f},
    { 122.0f,  160.0f,  128,  128,  58,  71,  -6.0f},
    { 408.0f,  160.0f,  512,  128,  24,  25,  -6.0f},
    { 104.0f,  276.0f,  128,  128,  70,  71,  -6.0f},
    { 408.0f,  276.0f,  512,  128,  52,  53,  -6.0f},
    { 104.0f,  392.0f,  128,  128,  12,  71,  -6.0f},
    { 408.0f,  392.0f,  512,  128,  35,  36,  -6.0f} SHEN_ARRAY_END};
#endif

#if (SHENMUE_IS_DEMO)
const SHEN_ARRAY(TrialTitleQuad, 26, kTrialAreaMenuQuads) = {
    SHEN_ARRAY_BEGIN{ 144.0f,  262.0f,  256,  212,  65,  69,  -7.0f},
    { 496.0f,  262.0f,  256,  212,  65,  69,  -7.0f},
    { 320.0f,  144.0f,  256,  212,  65,  69,  -7.0f},
    { 320.0f,  380.0f,  256,  212,  65,  69,  -7.0f},
    { 156.0f,  56.0f,  512,  64,  13,  13,  -7.0f},
    { 458.0f,  56.0f,  512,  64,  60,  63,  -7.0f},
    { 192.0f,  262.0f,  128,  128,  0,  71,  -6.0f},
    { 544.0f,  262.0f,  128,  128,  0,  71,  -6.0f},
    { 368.0f,  144.0f,  128,  128,  0,  71,  -6.0f},
    { 368.0f,  380.0f,  128,  128,  0,  71,  -6.0f},
    { 192.0f,  254.0f,  128,  128,  57,  71,  -5.0f},
    { 544.0f,  254.0f,  128,  128,  54,  71,  -5.0f},
    { 368.0f,  144.0f,  128,  128,  58,  71,  -5.0f},
    { 368.0f,  380.0f,  128,  128,  59,  71,  -5.0f},
    { 86.0f,  238.0f,  128,  32,  17,  71,  -5.0f},
    { 448.0f,  238.0f,  128,  32,  22,  71,  -5.0f},
    { 280.0f,  120.0f,  128,  32,  47,  71,  -5.0f},
    { 272.0f,  356.0f,  128,  32,  50,  71,  -5.0f},
    { 104.0f,  296.0f,  128,  32,  38,  39,  -5.0f},
    { 484.0f,  296.0f,  256,  32,  31,  31,  -5.0f},
    { 280.0f,  182.0f,  128,  32,  40,  41,  -5.0f},
    { 280.0f,  416.0f,  128,  32,  43,  44,  -5.0f},
    { 288.0f,  262.0f,  64,  64,  3,  6,  -5.0f},
    { 352.0f,  262.0f,  64,  64,  5,  8,  -5.0f},
    { 320.0f,  232.0f,  64,  64,  4,  7,  -5.0f},
    { 320.0f,  288.0f,  64,  64,  10,  9,  -5.0f} SHEN_ARRAY_END};
#endif

#if (SHENMUE_IS_DEMO)
const SHEN_ARRAY(TrialTitleQuad, 31, kTrialOptionsQuads) = {
    SHEN_ARRAY_BEGIN{ 164.0f,  64.0f,  256,  64,  56,  71,  -7.0f},
    { 463.0f,  64.0f,  512,  64,  61,  62,  -7.0f},
    { 170.0f,  156.0f,  464,  112,  68,  71,  -7.0f},
    { 170.0f,  274.0f,  464,  112,  68,  71,  -7.0f},
    { 170.0f,  392.0f,  464,  112,  68,  71,  -7.0f},
    { 170.0f,  156.0f,  128,  128,  55,  71,  -6.0f},
    { 170.0f,  274.0f,  256,  128,  11,  71,  -6.0f},
    { 170.0f,  392.0f,  128,  128,  14,  71,  -6.0f},
    { 168.0f,  156.0f,  128,  32,  45,  71,  -5.0f},
    { 170.0f,  274.0f,  256,  128,  19,  20,  -5.0f},
    { 170.0f,  368.0f,  128,  32,  26,  27,  -5.0f},
    { 396.0f,  156.0f,  128,  32,  32,  71,  -6.0f},
    { 568.0f,  156.0f,  128,  32,  46,  71,  -6.0f},
    { 396.0f,  274.0f,  64,  32,  15,  71,  -6.0f},
    { 568.0f,  274.0f,  64,  32,  18,  71,  -6.0f},
    { 480.0f,  376.0f,  128,  32,  28,  29,  -6.0f},
    { 396.0f,  156.0f,  128,  128,  65,  69,  -7.0f},
    { 466.0f,  156.0f,  96,  96,  3,  6,  -7.0f},
    { 496.0f,  156.0f,  96,  96,  5,  8,  -7.0f},
    { 568.0f,  156.0f,  128,  128,  65,  69,  -7.0f},
    { 348.0f,  392.0f,  128,  128,  3,  6,  -7.0f},
    { 480.0f,  392.0f,  240,  160,  69,  69,  -7.0f},
    { 612.0f,  392.0f,  128,  128,  5,  8,  -7.0f},
    { 170.0f,  396.0f,  128,  32,  21,  71,  -6.0f},
    { 430.0f,  408.0f,  64,  32,  34,  71,  -6.0f},
    { 520.0f,  408.0f,  64,  32,  34,  71,  -6.0f},
    { 172.0f,  424.0f,  256,  32,  48,  49,  -6.0f},
    { 396.0f,  274.0f,  128,  128,  65,  69,  -7.0f},
    { 466.0f,  274.0f,  96,  96,  3,  6,  -7.0f},
    { 496.0f,  274.0f,  96,  96,  5,  8,  -7.0f},
    { 568.0f,  274.0f,  128,  128,  65,  69,  -7.0f} SHEN_ARRAY_END};
#endif

#if (SHENMUE_IS_DEMO)
const SHEN_ARRAY(shen_name, 5, kTrialTitleAreas) = {
    SHEN_NAME4('T', 'I', 'K', 'N'), SHEN_NAME4('H', 'G', 'Y', 'F'), SHEN_NAME4('H', 'G', 'M', 'F'), SHEN_NAME4('H', 'G', 'R', 'F'), SHEN_NAME4('H', 'G', 'S', 'F')};
#endif

#if (SHENMUE_IS_DEMO)
const int32_t kTrialDialogueGlyphs[4][3] = {{21, 34, 33}, {42, 34, 16}, {23, 34, 34}, {51, 33, 34}};
const int8_t kTrialOptionMaximum[2] = {2, 1};
#endif
