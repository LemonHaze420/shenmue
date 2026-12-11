#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_PARAMETERS_HPP)
#define SHENMUE_S1_TASK_EFFE_PARAMETERS_HPP
#include "shenmue_dc.h"
#include "common/math_dc.h"

extern uint32_t g_effectScriptWordParameter0;
extern uint32_t g_effectScriptWordParameter1;
extern Vector4 g_effectScriptMaximumIntensity;
extern Vector3 g_effectScriptVectorParameters[2];
extern float g_effectScriptScalarParameter0;
extern float g_effectScriptScalarParameter1;
extern float g_effectScriptScalarParameter2;
void EFFE_SetScriptWordParameter0(uint32_t value);
void EFFE_SetScriptWordParameter1(uint32_t value);
void EFFE_SetScriptMaximumIntensity(const Vector4 *value);
void EFFE_SetScriptScalarParameter1(float value);
void EFFE_SetScriptVectorParameter0(const Vector3 *value);
void EFFE_SetScriptVectorParameter1(const Vector3 *value);
void EFFE_SetScriptScalarParameter0(float value);
void EFFE_SetScriptScalarParameter2(float value);
void EFFE_SetScriptWordParameter(uint32_t mode, uint32_t value);
void EFFE_SetScriptVector3Parameter(uint32_t mode, const Vector3 *value);
void EFFE_SetScriptVector4Parameter(uint32_t mode, const Vector4 *value);
void EFFE_SetScriptScalarParameter(uint32_t mode, float value);

#endif
