#if !defined(__cplusplus) && !defined(SHENMUE_S1_NOTEBOOK_DC_HPP)
#define SHENMUE_S1_NOTEBOOK_DC_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
struct NotebookTextureBinding {
    const uint32_t *texture;
    uint32_t idLow;
    uint32_t idHigh;
};

#if SHENMUE_IS_S1
enum { kNotebookTextureCapacity = 16 };
#else
enum { kNotebookTextureCapacity = 32 };
#endif
#if SHENMUE_IS_S1 && !SHENMUE_DC_HOST
struct NotebookTextures {
    NotebookTextureBinding memo[kNotebookTextureCapacity];
    NotebookTextureBinding model[kNotebookTextureCapacity];
    NotebookTextureBinding copies[kNotebookTextureCapacity];
    int32_t stripTextures[32];
    void *textureFile;
    int32_t textureCount;
};
extern struct NotebookTextures g_notebookTextures;
#define g_notebookMemoTextures (g_notebookTextures.memo)
#define g_notebookModelTextures (g_notebookTextures.model)
#define g_notebookModelTextureCopies (g_notebookTextures.copies)
#define g_notebookStripTextures (g_notebookTextures.stripTextures)
#define g_notebookTextureFile (g_notebookTextures.textureFile)
#define g_notebookTextureCount (g_notebookTextures.textureCount)
#else
extern NotebookTextureBinding g_notebookMemoTextures[kNotebookTextureCapacity];
extern NotebookTextureBinding g_notebookModelTextures[kNotebookTextureCapacity];
extern NotebookTextureBinding g_notebookModelTextureCopies[kNotebookTextureCapacity];
extern int32_t g_notebookStripTextures[32];
extern void *g_notebookTextureFile;
extern int32_t g_notebookTextureCount;
#endif
extern int32_t g_notebookMemoSurfaceIds[4];
extern PakChunkHeader *g_notebookMemoChunks[4];
extern int32_t g_notebookSavedMotionVisible;
extern int32_t g_notebookSavedShadowVisible;
int32_t MEMO_LoadPageTextures(void *file, uint32_t size, int32_t *surfaces, NotebookTextureBinding *textures);
#if defined(SHENMUE_S1_SHC) && (SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_JP))
void MEMO_RenderPageText(int16_t page);
#else
void MEMO_RenderPageText(uint16_t page);
#endif
PackModel *MEMO_LoadModel(PakChunkHeader *file, NotebookTextureBinding *textures, int32_t *stripTextures);
uint32_t MEMO_CopyStripTextures(Mt5Object *model, int32_t *textures, int32_t mode, uint32_t index);
void MEMO_UpdateModelTextures(Mt5Object *model, NotebookTextureBinding *textures, int32_t count, int32_t *stripTextures);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/hlib_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/ui_item_menu_dc.h"

struct NotebookModelWork {
    ItemPreviewDraw draw;
    PackModel *modelOwner;
    Mt5Object *frontPage;
    Mt5Object *frontStack;
    Mt5Object *backPage;
    Mt5Object *backStack;
    float pagePosition;
    float pagePositionStep;
    float animationFrame;
    int32_t pageRotation;
    int16_t leftPages;
    int16_t rightPages;
    uint8_t initialized;
    uint8_t state;
    uint8_t requestMode;
    SHEN_BYTE retained4b;
    Mt5Object *turningPage;
    int32_t savedAuthorState;
    Task *task;
};




extern NotebookModelWork g_notebookModelWork;
extern uint16_t g_notebookPageTurnCount;
extern uint8_t g_notebookManualSession;
extern uint8_t g_notebookSavedHelpToken;
extern uint8_t g_notebookAdvanceRequested;
void MEMO_PrepareNextPage();
void MEMO_CommitNextPage();
void MEMO_PreparePreviousPage();
void MEMO_CommitPreviousPage();
int32_t MEMO_FindLastPage();
void MEMO_RequestClose();
void MEMO_BeginScriptSession(uint8_t mode);
void MEMO_EndScriptSession();
void MEMO_ScriptCallback(TaskData *data);
int32_t MEMO_Update();

#endif

#endif
