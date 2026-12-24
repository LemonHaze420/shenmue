#include "platform/dc/model_packets_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/legacy_renderer_dc.h"

#pragma section ALIGN32
ModelPacketState g_modelPacketState = SHEN_ZERO;
ModelPacketMaterial g_modelPacketMaterial = SHEN_ZERO;
#pragma section
uint32_t g_modelSpecularPowerOffset = 0;
uint32_t g_modelAlphaBlendMode = 0x68;

void ExecuteModelPackets(const BuiltInModel *model) {
#if !SHENMUE_IS_S1
    g_modelPacketState.dispatch = g_modelLightingMode == Single ? g_modelPacketSingleDispatch : g_modelPacketMultipleDispatch;
    g_modelPacketState.nearClip = g_tempNearClip;
    g_modelPacketState.farClip = g_tempFarClip;
    g_modelPacketState.inverseNearClip = g_tempExtentNearClip;
    g_modelPacketState.modelScale = g_modelScale;
    g_modelPacketState.inverseModelScale = g_inverseModelScale;
    g_modelPacketState.front = g_graphicsWorkspaceFront;
    g_modelPacketState.frontSaved = g_graphicsWorkspaceFrontSaved;
    g_modelPacketState.frontBase = g_graphicsWorkspaceFrontBase;
    g_modelPacketState.back = g_graphicsWorkspaceBack;
    g_modelPacketState.backSaved = g_graphicsWorkspaceBackSaved;
    g_modelPacketState.backBase = g_graphicsWorkspaceBackBase;
    g_modelPacketState.pretransformed = g_modelPretransformed;
    g_modelPacketState.opaqueCursor = (g_sdkVertexBufferPointers[0] & 0x03ffffffU) | 0xe0000000U;
    g_modelPacketState.transparentCursor = (g_sdkVertexBufferPointers[2] & 0x03ffffffU) | 0xe0000000U;
    g_modelPacketState.punchThroughCursor = (g_sdkVertexBufferPointers[4] & 0x03ffffffU) | 0xe0000000U;
#endif
    ExecuteModelPacketStream(model->polygons);
    g_sdkVertexBufferPointers[0] = (g_sdkVertexBufferPointers[0] & 0xfc000000U) | (g_modelPacketState.opaqueCursor & 0x03ffffffU);
    g_sdkVertexBufferPointers[2] = (g_sdkVertexBufferPointers[2] & 0xfc000000U) | (g_modelPacketState.transparentCursor & 0x03ffffffU);
    g_sdkVertexBufferPointers[4] = (g_sdkVertexBufferPointers[4] & 0xfc000000U) | (g_modelPacketState.punchThroughCursor & 0x03ffffffU);
}


#endif
