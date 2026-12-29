#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_OBJE_RENDER_DC_HPP)
#define SHENMUE_S1_TASK_OBJE_RENDER_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_DEMO
#include "s1/map_info_dc.h"
#include "s1/task/obje_grid_dc.h"
#else
#include "s1/dynamic_map_dc.h"
#endif
#include "s1/hlib_dc.h"

struct ObjectTaskWork {
    uint32_t retained00;
    int32_t state;
};

extern float g_fCurrWorldToGridFactor;
extern Vector3 g_objeCameraPosition;
extern Matrix4x4 g_mapClipBaseMatrix;
#if SHENMUE_IS_DEMO
int32_t OBJE_GetGridTier(float distance);
void OBJE_GetGridCell(const Vector3 *position, ObjectGridCell *cell);
#else
extern Vector2s g_objeCameraCell;
extern Matrix4x4 g_mapAlphaClipBaseMatrix;
#if defined(SHENMUE_S1_SHC)
void MT5_SaveClipMatrix(void);
void MT5_SaveAlphaClipMatrix(void);
void OBJE_DrawCellRuns(int32_t cellCount, const Vector2s *cells, const DynamicMapClipCellRun *runs, DynamicMapClipRecord *const *records, int32_t runCount,
    int16_t originX, int16_t originZ);
void OBJE_DrawOccludedCellRuns(int32_t cellCount, const Vector2s *cells, const DynamicMapClipCellRun *runs, DynamicMapClipRecord *const *records,
    int32_t runCount, int16_t originX, int16_t originZ);
void OBJE_DrawAlphaCellRuns(int32_t cellCount, const Vector2s *cells, const DynamicMapClipCellRun *runs, DynamicMapClipRecord *const *records, int32_t runCount,
    int16_t originX, int16_t originZ, float opacity);
#else
void OBJE_DrawCellRuns(DynamicMapClipRecord *const *records, int32_t cellCount, const Vector2s *cells, const DynamicMapClipCellRun *runs, int32_t runCount,
    int16_t originX, int16_t originZ);
void OBJE_DrawOccludedCellRuns(DynamicMapClipRecord *const *records, int32_t cellCount, const Vector2s *cells, const DynamicMapClipCellRun *runs,
    int32_t runCount, int16_t originX, int16_t originZ);
void OBJE_DrawAlphaCellRuns(DynamicMapClipRecord *const *records, int32_t cellCount, const Vector2s *cells, const DynamicMapClipCellRun *runs, int32_t runCount,
    int16_t originX, int16_t originZ, float opacity);
#endif
#endif
void OBJE_Update(TaskData *);
void OBJE_DrawStaticMaps(void *);
void OBJE_DrawTransformedMaps(void *);
void OBJE_DrawMapModel(Mt5Object *model, int32_t slot);
#if SHENMUE_IS_DEMO
void OBJE_DrawMapCells(int32_t slot, int32_t cellCount, const ObjectGridCell *cells);
void OBJE_DrawOccludedMapCells(int32_t slot, int32_t cellCount, const ObjectGridCell *cells);
void OBJE_DrawTransformedMapCells(int32_t slot, int32_t transform, int32_t cellCount, const ObjectGridCell *cells);
void OBJE_DrawOccludedTransformedMapCells(int32_t slot, int32_t transform, int32_t cellCount, const ObjectGridCell *cells);
#endif
void MT5_DrawClipRecords(DynamicMapClipRecord *const *records, int32_t count);
void MT5_DrawOccludedClipRecords(DynamicMapClipRecord *const *records, int32_t count);
void MT5_DrawAlwaysVisibleClipRecords(DynamicMapClipRecord *const *records, int32_t count);
#if SHENMUE_IS_S1
void MT5_DrawAlphaClipRecords(DynamicMapClipRecord *const *records, int32_t count, float opacity);
void MT5_DrawAlwaysVisibleAlphaClipRecords(DynamicMapClipRecord *const *records, int32_t count, float opacity);
#endif

#endif

#endif
