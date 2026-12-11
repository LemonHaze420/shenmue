#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_TRWV_ASSETS_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_TRWV_ASSETS_DC_HPP
#include "s1/task/effe_trwv_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)





extern TrwvRippleList g_trwvRipples;
void TRWV_InitRippleRecords(TrwvRippleList *list, TrwvRippleRecord *records, float spacing);
int32_t TRWV_LoadRippleModel(int32_t index, const char *textureDirectory, const char *textureFilename, const char *modelDirectory, const char *modelFilename);
void TRWV_StartRipples(int32_t index);
void TRWV_StopRipples(int32_t index);
void TRWV_ReleaseRippleModel(int32_t index);
int32_t TRWV_LoadShoreModels(int32_t index, const char *textureDirectory, const char *textureFilename, const char *modelDirectory, const char *modelFilename);
void TRWV_LoadShoreAlpha(int32_t index, const char *directory, const char *filename);
void TRWV_SetShoreOffsets(int32_t index, int32_t u, int32_t v);
void TRWV_BuildShoreStripUVs(int32_t index, int32_t x, int32_t z);

#endif

#endif
