#include "s1/task/effe_parameters_dc.h"
#include "shenmue_dc.h"

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
uint32_t g_effectScriptWordParameter0;
uint32_t g_effectScriptWordParameter1;
Vector4 g_effectScriptMaximumIntensity;
Vector3 g_effectScriptVectorParameters[2];
float g_effectScriptScalarParameter0;
float g_effectScriptScalarParameter1;
float g_effectScriptScalarParameter2;
#else
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
uint32_t g_effectScriptWordParameter0 = 0U;
uint32_t g_effectScriptWordParameter1 = 0U;
Vector4 g_effectScriptMaximumIntensity = SHEN_ZERO;
float g_effectScriptScalarParameter0 = 0.0f;
float g_effectScriptScalarParameter1 = 0.0f;
float g_effectScriptScalarParameter2 = 0.0f;
#else
uint32_t g_effectScriptWordParameter0 = 0U;
uint32_t g_effectScriptWordParameter1 = 3U;
Vector4 g_effectScriptMaximumIntensity = {1.0f, 1.0f, 1.0f, 1.0f};
float g_effectScriptScalarParameter0 = 2.0f;
float g_effectScriptScalarParameter1 = 1.0f;
float g_effectScriptScalarParameter2 = 0.25f;
#endif
Vector3 g_effectScriptVectorParameters[2] = SHEN_ZERO;
#endif

void EFFE_SetScriptWordParameter0(uint32_t value) {
    g_effectScriptWordParameter0 = value;
}

void EFFE_SetScriptWordParameter1(uint32_t value) {
    g_effectScriptWordParameter1 = value;
}

void EFFE_SetScriptMaximumIntensity(const Vector4 *value) {
    g_effectScriptMaximumIntensity.x = value->x;
    g_effectScriptMaximumIntensity.y = value->y;
    g_effectScriptMaximumIntensity.z = value->z;
    g_effectScriptMaximumIntensity.w = value->w;
}

void EFFE_SetScriptScalarParameter1(float value) {
    g_effectScriptScalarParameter1 = value;
}

void EFFE_SetScriptVectorParameter0(const Vector3 *value) {
    g_effectScriptVectorParameters[0].x = value->x;
    g_effectScriptVectorParameters[0].y = value->y;
    g_effectScriptVectorParameters[0].z = value->z;
}

void EFFE_SetScriptVectorParameter1(const Vector3 *value) {
    g_effectScriptVectorParameters[1].x = value->x;
    g_effectScriptVectorParameters[1].y = value->y;
    g_effectScriptVectorParameters[1].z = value->z;
}

void EFFE_SetScriptScalarParameter0(float value) {
    g_effectScriptScalarParameter0 = value;
}

void EFFE_SetScriptScalarParameter2(float value) {
    g_effectScriptScalarParameter2 = value;
}

void EFFE_SetScriptWordParameter(uint32_t mode, uint32_t value) {
    if (mode)
        EFFE_SetScriptWordParameter1(value);
    else
        EFFE_SetScriptWordParameter0(value);
}

void EFFE_SetScriptVector3Parameter(uint32_t mode, const Vector3 *value) {
    if (mode == 3)
        EFFE_SetScriptVectorParameter0(value);
    else if (mode == 4)
        EFFE_SetScriptVectorParameter1(value);
}

void EFFE_SetScriptVector4Parameter(uint32_t mode, const Vector4 *value) {
    if (mode == 2)
        EFFE_SetScriptMaximumIntensity(value);
}

void EFFE_SetScriptScalarParameter(uint32_t mode, float value) {
    if (mode == 5)
        EFFE_SetScriptScalarParameter0(value);
    else if (mode == 6)
        EFFE_SetScriptScalarParameter1(value);
    else if (mode == 7)
        EFFE_SetScriptScalarParameter2(value);
}
