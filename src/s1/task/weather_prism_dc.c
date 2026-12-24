#include "shenmue_dc.h"
#include "s1/task/weather_utils_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#include <mathf.h>

void EFFE_BuildPrismBounds(
    WeatherSnowPrism *prism, const Vector2 *first, const Vector2 *second, const Vector2 *third, const Vector2 *fourth, float minimumY, float maximumY) {
    WeatherNodeData *node;
    int32_t index;
    float height;
    int32_t triangleIndex;
    if (!prism)
        return;
    node = &(prism->node);
    {
Vector2 corners[4] = {0};
    corners[0] = *first;
    corners[1] = *second;
    corners[2] = *third;
    corners[3] = *fourth;
    node->u.prismBounds.minimumY = minimumY;
    node->u.prismBounds.maximumY = maximumY;
    for (index = 0; index < 4; ++index) {
        node->u.prismBounds.cornerX[index] = corners[index].x;
        if (index < 3)
            node->u.prismBounds.cornerZ[index] = corners[index].y;
        else
            prism->lastCornerZ = corners[index].y;
    }
    height = maximumY - minimumY;
    for (triangleIndex = 0; triangleIndex < 2; ++triangleIndex) {
        int32_t angle;
        WeatherSnowTriangle *triangle;
        float lastSin;
        float lastCos;
        float lastX;
        float lastZ;
        float middleSin;
        float middleCos;
        float middleX;
        float middleZ;
        float volume;
        Vector2 points[3] = {0};
    points[0] = corners[0];
    points[1] = corners[triangleIndex + 1];
    points[2] = corners[triangleIndex + 2];
        { int32_t index = 0;
for (; index < 2; ++index) {
            int32_t other;
            for (other = index + 1; other < 3; ++other) {
                if (points[index].x > points[other].x) {
                    const float x = points[index].x, z = points[index].y;
                    points[index].x = points[other].x;
                    points[index].y = points[other].y;
                    points[other].x = x;
                    points[other].y = z;
                }
            }
        }
}
        angle = ((int32_t)(ArcTan2Fixed(points[2].y - points[0].y, points[2].x - points[0].x)));
        triangle = &(prism->triangles[triangleIndex]);
        triangle->cosine = CosFixed(-angle);
        triangle->sine = SinFixed(-angle);
        triangle->originX = points[0].x;
        triangle->originZ = points[0].y;
        lastSin = SinFixed(angle);
        lastCos = CosFixed(angle);
        lastX = points[2].x - points[0].x, lastZ = points[2].y - points[0].y;
        triangle->extentX = SHEN_FMA(lastX, lastSin, lastCos * lastZ);
        triangle->cornerZ = lastSin * lastZ - lastCos * lastX;
        middleSin = SinFixed(angle);
        middleCos = CosFixed(angle);
        middleX = points[1].x - points[0].x, middleZ = points[1].y - points[0].y;
        triangle->cornerX = SHEN_FMA(middleX, middleSin, middleCos * middleZ);
        triangle->extentZ = middleSin * middleZ - middleCos * middleX;
        volume = triangle->extentX * triangle->extentZ;
        volume /= 2.0f;
        volume *= height;
        triangle->area = SHEN_FABS(volume);
    }
    node->volume = prism->triangles[0].area + prism->triangles[1].area;

}
}

#endif
