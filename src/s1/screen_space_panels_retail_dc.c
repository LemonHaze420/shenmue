#include "s1/screen_space_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"

void DrawBorderedRectangle(float x, float y, float depth, uint32_t fillColour, uint32_t borderColour, int32_t width, int32_t height) {
    OriginalStrip strip;
    float innerWidth;
    float halfWidth;
    float innerHeight;
    float halfHeight;
    float borderDepth;
    if (!g_framePresentationPermission)
        return;
    innerWidth = ((float)(width - 4));
    innerHeight = ((float)(height - 4));

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY2 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    (&strip)->corner0 = fillColour;
    (&strip)->vertexCount = fillColour;
    UILayout_BuildQuad(&strip, 5, ((int32_t)(x)), ((int32_t)(y)), ((int32_t)(innerWidth)), ((int32_t)(innerHeight)), 1.0f, 1.0f, 0);
    (&strip)->flags |= 0x400U;
    DrawOriginalStrip(&strip, depth);
    (&strip)->corner0 = borderColour;
    (&strip)->vertexCount = borderColour;
    halfHeight = innerHeight / 2.0f;
    UILayout_BuildQuad(&strip, 5, ((int32_t)(x)), ((int32_t)((y - halfHeight) + -1.0f)), width, 2, 1.0f, 1.0f, 0);
    borderDepth = depth + 1.0f;
    DrawOriginalStrip(&strip, borderDepth);
    UILayout_BuildQuad(&strip, 5, ((int32_t)(x)), ((int32_t)((halfHeight + y) + 1.0f)), width, 2, 1.0f, 1.0f, 0);
    DrawOriginalStrip(&strip, borderDepth);
    halfWidth = innerWidth / 2.0f;
    UILayout_BuildQuad(&strip, 5, ((int32_t)((x - halfWidth) + -1.0f)), ((int32_t)(y)), 2, height, 1.0f, 1.0f, 0);
    DrawOriginalStrip(&strip, borderDepth);
    UILayout_BuildQuad(&strip, 5, ((int32_t)((halfWidth + x) + 1.0f)), ((int32_t)(y)), 2, height, 1.0f, 1.0f, 0);
    DrawOriginalStrip(&strip, borderDepth);
}

#endif
