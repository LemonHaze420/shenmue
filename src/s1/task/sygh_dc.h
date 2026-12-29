#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SYGH_HPP)
#define SHENMUE_S1_TASK_SYGH_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct SYGHSprite {
    float x, y, scaleX, scaleY, depth;
    int16_t surface;
    uint16_t reserved16;
    int16_t u, v;
    uint16_t reserved1c, width, height;
    uint8_t flags, reserved23;
};


struct SYGHColourQuad {
    float x, y, scaleX, scaleY, depth;
    uint32_t colour;
    uint16_t width, height;
    uint32_t reserved1c;
    uint8_t flags;
    SHEN_ARRAY(SHEN_BYTE, 3, reserved21);
};

struct SYGHPopupRectangle {
    float centreX, x, reserved08, reserved0c, y;
    uint32_t colour;
    int16_t width, height;
};

struct SYGHDrawState {
    SYGHPopupRectangle popup;
    SYGHColourQuad side, underline, footer;
    SHEN_ARRAY(SYGHSprite, 2, buttons);
    SYGHSprite background, frame, title, marker, move, help, description, cursor;
    float slideX, slideY, scale;
    SHEN_ARRAY(uint16_t, 2, slideFlags);
    uint16_t slideState, selectionLimit;
    float depth;
    uint8_t moveListState, runtime;
    uint16_t reservedState;
};

#if !defined(SHENMUE_S1_SHC)
SHEN_INLINE constexpr SYGHDrawState kSyghInitialDrawState = {
    {320.0f, 264.0f, 0.0f, 0.0f, 8.0f, 0x7f000000, 256, 176},
    {0.0f, 215.0f, 0.0f, 0.0f, 2.0f, 0x1f0000ff, 48, 379},
    {320.0f, 404.0f, 1.0f, 1.0f, 2.0f, 0x7f507dae, 32, 1, 0, 1},
    {288.0f, 403.0f, 0.0f, 0.0f, 3.0f, 0x7f0000ff, 608, 1},
    {SHEN_ARRAY_BEGIN {240.0f, 310.0f, 1.0f, 1.0f, 8.0f, 0, 0, 0, 0, 0, 64, 32, 5}, {400.0f, 310.0f, 1.0f, 1.0f, 8.0f, 0, 0, 0, 0, 0, 64, 32, 5} SHEN_ARRAY_END},
    {0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0, 0, 0, 256, 256, 5},
    {0.0f, 0.0f, 1.0f, 1.0f, 2.0f, 0, 0, 0, 0, 0, 128, 128, 5},
    {320.0f, 0.0f, 1.0f, 1.0f, 12.0f, 0, 0, 0, 0, 0, 512, 32, 5},
    {616.0f, 403.0f, 1.0f, 1.0f, 6.0f, 0, 0, 0, 0, 0, 32, 64, 5},
    {0.0f, 0.0f, 0.0f, 0.0f, 8.0f, 0, 0, 0, 0, 0, 0, 0, 5},
    {0.0f, 0.0f, 1.0f, 1.0f, 4.0f, 0, 0, 0, 0, 0, 32, 512, 5},
    {0.0f, 152.0f, 1.0f, 1.0f, 4.0f, 0, 0, 0, 0, 0, 32, 512, 5},
    {0.0f, 432.0f, 0.0f, 1.0f, 3.0f, 0, 0, 0, 0, 0, 16, 16, 1},
    -304.0f,
    240.0f,
    1.0f,
    {SHEN_ARRAY_BEGIN 0, 0 SHEN_ARRAY_END},
    0,
    90,
    1.0f};
#endif

extern SYGHDrawState g_syghDrawState;
extern uint8_t g_moveHelpPopupState;
extern SHEN_ARRAY(int16_t, 7, g_moveHelpSurfaceIds);

struct SYGHOverlayState {
    bool visible;
    bool opening;
    float x;
    float y;
    uint8_t animationSet;
    uint16_t moveId;
    uint16_t skillValue;
    SHEN_ARRAY(char, 256, moveName);
    SHEN_ARRAY(char, 256, instruction);
    char descriptionLines[6][37];
};

void InitializeMovesScreenRuntimeData();
void EnqueueSYGH();
void CtrlTrainingHelp_SYGH_Callback(TaskData *taskData);
void SYGH_Destroy();
void SYGH_SetMoveSkill(uint16_t animationSet, uint16_t moveId, uint16_t value);
void SYGH_RemoveMoveSkill(uint16_t animationSet, uint16_t moveId);
uint16_t SYGH_GetMoveSkill(uint16_t animationSet, uint16_t moveId);
void SYGH_ApplyMajorStepMoveSkillProgression();
void SYGH_OpenMoveList(uint16_t animationSet);
void SYGH_SetSelectedMove(uint16_t selection);
const SYGHOverlayState *SYGH_GetOverlayState(void);

#endif
