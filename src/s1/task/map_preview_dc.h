#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_MAP_PREVIEW_DC_HPP)
#define SHENMUE_S1_TASK_MAP_PREVIEW_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/hlib_dc.h"
#include "common/math_dc.h"

struct MapPreviewWork {
    Vector3 position;
    int32_t yaw;
    uint32_t retained10;
    uint32_t retained14;
    int32_t enabled;
    int32_t draw;
};



typedef void (*MapPreviewCallback)(const Matrix4x4 *);
extern MapPreviewCallback g_mapPreviewCallback;
void MapPreview_Draw(const Matrix4x4 *matrix);
void MapPreview_Update(TaskData *data);
Task *MapPreview_Init(int16_t queue);

#endif

#endif
