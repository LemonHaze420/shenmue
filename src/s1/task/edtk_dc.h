#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EDTK_HPP)
#define SHENMUE_S1_TASK_EDTK_HPP
#include "shenmue_dc.h"

#include "s1/hlib_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <stddef.h>

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include <stdbool.h>
#include <stdint.h>

#define ENDING_MESSAGE_TEXTURES ((shen_name)(SHEN_NAME4('E', 'D', 'M', 'J')))
SHEN_INLINE constexpr char kEndingMessageDirectory[] = "sprite";
SHEN_INLINE constexpr char kEndingMessageFilename[] = "ENDMOJI0.SPR";
struct EdtkMessageSprite {
    int16_t surface;
    int16_t height;
};
struct EdtkMessageState {
    int16_t index;
    int16_t opacity;
    int16_t fadeStep;
    int16_t remaining;
    int16_t duration;
    uint8_t state;
    uint8_t retained0b;
};

extern const SHEN_ARRAY(EdtkMessageSprite, 10, kEndingMessageSprites);
extern SHEN_ARRAY(int32_t, 10, g_pEDTK_PVRs);
extern EdtkMessageState g_edtkMessageState;
void EnqueueEDTK();
void EDTK_StartMessage(int16_t index, int16_t duration);
void EDTK_Callback(TaskData *taskData);
void EDTK_DrawMessage(void *parameter);
void Script_EDTKUtils(ScenarioContext *context, void *rawParams);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#define ENDING_MESSAGE_TEXTURES ((shen_name)(SHEN_NAME4('E', 'D', 'M', 'J')))
SHEN_INLINE constexpr char kEndingMessageDirectory[] = "sprite";
SHEN_INLINE constexpr char kEndingMessageFilename[] = "ENDMOJI0.SPR";
enum EdtkUtilityMode { ResetState = 0, Enqueue = 1, EdtkUtilityMode_Destroy = 2, SetBackdropPosition = 3 };
struct EdtkUtilityParameters {
    EdtkUtilityMode mode;
    float width;
    float height;
};

extern Task *g_pEDTK_Task;
extern SHEN_ARRAY(int32_t, 3, g_pEDTK_PVRs);
extern float g_endingBackdropScrollX;
extern float g_endingBackdropScrollY;
void EDTK_Reset();
void EnqueueEDTK();
void EDTK_Destroy();
void EDTK_SetBackdropPosition(float x, float y);
void EDTK_DrawBackdrop(void *parameter);
void EDTK_Callback(TaskData *data);
void Script_EDTKUtils(ScenarioContext *context, void *params);
#endif

#endif
