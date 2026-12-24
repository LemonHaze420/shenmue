#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_LAMP_DC_HPP)
#define SHENMUE_S1_TASK_LAMP_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"

#define COMPONENT_LAMP ((shen_name)(SHEN_NAME4('L', 'A', 'M', 'P')))
struct LampWork {
    PackModel *model;
    int32_t light;
    int32_t enabled;
#if SHENMUE_IS_S1
    int32_t intensity;
#endif
};
struct LampDrawTaskData {
    Matrix4x4 transform;
    Mt5Object *model;
    float opacity;
#if SHENMUE_IS_S1
    float opacityStep;
#endif
};

void LAMP_DrawTask(TaskData *data);
void LAMP_Callback(Character *character, void *payload);
void LAMP_Cleanup(Character *character, void *payload);
void LAMP_Initialize(Character *character);
void LAMP_SetEnabled(Character *character, int32_t enabled);

#endif

#endif
