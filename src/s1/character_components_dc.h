#if !defined(__cplusplus) && !defined(SHENMUE_S1_CHARACTER_COMPONENTS_DC_HPP)
#define SHENMUE_S1_CHARACTER_COMPONENTS_DC_HPP

#include "shenmue_dc.h"
#include "s1/task/lamp_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"

#define COMPONENT_STEP ((shen_name)(SHEN_NAME4('S', 'T', 'E', 'P')))
enum StepSurfaceType SHEN_ENUM_BASE(uint8_t) { StepSoft = 0, StepHard = 1, StepNormal = 2 };
#if SHENMUE_IS_DEMO
enum SHEN_ENUM_CLASS StepParameter SHEN_ENUM_BASE(uint8_t) { Enabled = 0, Mode = 1 };
#endif
struct StepWork {
    StepSurfaceType surface;
    uint8_t enabled;
    uint8_t mode;
};

void STEP_Allocate(Character *character, const char *surface, int32_t mode);
void STEP_SetParameter(Character *character, StepParameter parameter, uint8_t value);
void CHAR_ApplyTransformAndScale(Character *character);
void KNIF_DrawModel(Mt5Object *model);
void KNIF_FigurePose(Character *character);
void KNIF_Initialize(Character *character);
void KNIF_SetLightEnabled(uint32_t enabled);
void KNIF_SetLightType(uint32_t type);
void KNIF_SetLightColour(const Vector4 *colour);
void KNIF_SetLightIntensity(float intensity);
void KNIF_SetLightPosition(const Vector4 *position);
void KNIF_SetLightDirection(const Vector4 *direction);
void KNIF_SetLightRange(float range);
void KNIF_SetLightFalloff(float falloff);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/char_dc.h"

#define COMPONENT_SPLW ((shen_name)(SHEN_NAME4('S', 'P', 'L', 'W')))

struct SplineWalkSample {
    const void *path;
    float frame;
    float speed;
    float remaining;
};
struct SplineWalkWork {
    Character *owner;
    SplineWalkSample sample;
};


float SPLN_GetLength(const void *path);
void SPLN_EvaluatePosition(SplineWalkSample *sample, Vector3 *position);
void SPLW_Callback(Character *character, void *payload);
void SPLW_Allocate(Character *character);
void KEYR_Allocate(Character *character);
void FLMW_Allocate(Character *character);

#endif

#endif
