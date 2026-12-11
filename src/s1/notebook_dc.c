#include "shenmue_dc.h"
#include "s1/notebook_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
NotebookModelWork g_notebookModelWork = SHEN_ZERO;
uint16_t g_notebookPageTurnCount = 0;
uint8_t g_notebookManualSession = 0;

void MEMO_Reset() {
    g_notebookModelWork.state = 7;
    g_notebookModelWork.initialized = 0;
    g_notebookModelWork.modelOwner = nullptr;
    g_notebookModelWork.draw.model = nullptr;
    g_notebookModelWork.frontPage = nullptr;
    g_notebookModelWork.frontStack = nullptr;
    g_notebookModelWork.backPage = nullptr;
    g_notebookModelWork.backStack = nullptr;
    g_notebookModelWork.animationFrame = 0.0f;
    g_notebookModelWork.requestMode = 0;
    g_notebookModelWork.pagePosition = 0.0f;
    g_notebookPageTurnCount = 0;
    g_notebookModelWork.task = nullptr;
    g_notebookManualSession = 0;
}

#endif
