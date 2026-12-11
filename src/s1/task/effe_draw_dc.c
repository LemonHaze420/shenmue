#include "s1/task/effe_weather_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"

    void
    shenmue_dc_weather_push(const Matrix4x4 *matrix) {
    Matrix4x4_Push(matrix);
}

    void
    shenmue_dc_weather_pop(int32_t count) {
    Matrix4x4_Pop(count);
}

    void
    shenmue_dc_weather_multiply(const Matrix4x4 *matrix) {
    Matrix4x4_Multiply(matrix);
}

    void
    shenmue_dc_weather_previous() {
    MultiplyPreviousMatrix();
}

#endif
