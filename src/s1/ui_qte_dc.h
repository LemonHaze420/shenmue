#if !defined(__cplusplus) && !defined(SHENMUE_S1_UI_QTE_DC_HPP)
#define SHENMUE_S1_UI_QTE_DC_HPP
#include "shenmue_dc.h"
#include "s1/ui_dc.h"
#include "s1/hlib_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

extern const uint16_t kQteDirectionMasks[16];
extern IconMenuPosition g_qteMenuPosition;
#if SHENMUE_IS_S1
void UI_ICQuCallback(TaskData *data);
void UI_ICQuMainCallback(TaskData *data);
#else
extern int32_t g_qteSessionFrameCount;
void UI_ICMCMainCallback(TaskData *data);
#endif
void UI_QteInitializeSprite();
void UI_QteReadInput();
void UI_QteReadDirectionInput();
void UI_QteUpdateBlink();
void UI_QteDraw(void *parameter);

#endif

#endif
