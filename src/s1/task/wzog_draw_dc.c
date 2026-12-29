#include "shenmue_dc.h"
#include "s1/task/moves_state_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"
#include "platform/dc/sdk_dc.h"
#include <stdbool.h>
#include <stdint.h>

#if defined(SHENMUE_S1_SHC)
void DrawScaledScreenSpaceFill(const ScreenSpaceFillParams *packet) {
    OriginalStrip strip;
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedY1 = (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY2 = (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    (&strip)->corner0 = packet->colour;
#else
void DrawMovesProgress(const ScreenSpaceFillParams *packet) {
    OriginalStrip strip;
    (&strip)->flags = 0;
    (&strip)->corner0 = packet->colour;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0;
    (&strip)->normalizedY1 = 0;
    (&strip)->normalizedX3 = 1;
    (&strip)->normalizedY2 = 1;
    (&strip)->normalizedY3 = 0;
#endif
    UILayout_BuildQuad(&strip, packet->alignmentType, ((int32_t)(packet->halfScreenX)), ((int32_t)(packet->halfScreenY)), packet->scaledWidth, packet->scaledHeight,
        packet->positionScaleX, packet->positionScaleY, packet->angle);
    (&strip)->flags |= 0x400U;
    DrawOriginalStrip(&strip, packet->maxExtent);
}

#endif
