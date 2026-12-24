#include "s1/notebook_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void MEMO_PrepareNextPage() {
    MEMO_RenderPageText(g_notebookPageTurnCount);
    g_notebookModelTextures[4].texture = g_notebookModelTextures[6].texture;
    g_notebookModelTextures[4].texture = g_notebookModelTextures[6].texture;
    g_notebookModelTextures[4].texture = g_notebookModelTextures[6].texture;
    if (!(g_notebookPageTurnCount & 1U)) {
        g_notebookModelTextures[6] = g_notebookMemoTextures[1];
        g_notebookModelTextures[5] = g_notebookMemoTextures[0];
    } else {
        g_notebookModelTextures[6] = g_notebookMemoTextures[3];
        g_notebookModelTextures[5] = g_notebookMemoTextures[2];
    }
    MEMO_UpdateModelTextures(g_notebookModelWork.draw.model, g_notebookModelTextures, g_notebookTextureCount, g_notebookStripTextures);
}

void MEMO_CommitNextPage() {
    g_notebookModelTextures[7] = g_notebookModelTextures[5];
    MEMO_UpdateModelTextures(g_notebookModelWork.draw.model, g_notebookModelTextures, g_notebookTextureCount, g_notebookStripTextures);
}

#if SHENMUE_IS_DEMO
void MEMO_NoOp_0() {
}
#endif

#if SHENMUE_IS_DEMO
void MEMO_NoOp_1() {
}
#endif

void MEMO_PreparePreviousPage() {
    const int32_t previous = ((int16_t)(g_notebookPageTurnCount)) - 1;
    MEMO_RenderPageText(((uint16_t)(previous < 0 ? 0 : previous)));
    g_notebookModelTextures[5] = g_notebookModelTextures[7];
    if (g_notebookPageTurnCount & 1U) {
        g_notebookModelTextures[7] = g_notebookMemoTextures[0];
        g_notebookModelTextures[4] = g_notebookMemoTextures[1];
    } else {
        g_notebookModelTextures[7] = g_notebookMemoTextures[2];
        g_notebookModelTextures[4] = g_notebookMemoTextures[3];
    }
    MEMO_UpdateModelTextures(g_notebookModelWork.draw.model, g_notebookModelTextures, g_notebookTextureCount, g_notebookStripTextures);
}

void MEMO_CommitPreviousPage() {
    g_notebookModelTextures[6] = g_notebookModelTextures[4];
    MEMO_UpdateModelTextures(g_notebookModelWork.draw.model, g_notebookModelTextures, g_notebookTextureCount, g_notebookStripTextures);
}

#endif
