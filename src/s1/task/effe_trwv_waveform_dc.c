#include "shenmue_dc.h"
#include "s1/task/effe_trwv_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_instances_dc.h"
#include "s1/task/effe_terrain_dc.h"
#include "s1/task/effe_registry_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/task/trwv_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#include "s1/texture_retail_dc.h"

int32_t TRWV_UpdateWaveFlag(int32_t index, uint32_t flag, int32_t operation) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    uint32_t mask = flag;
    int32_t previous;
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    uint32_t *flags = nullptr;
    switch (mask) {
    case 1:
        flags = &waveform->flags;
        mask = 0x08000000U;
        break;
    case 2:
        flags = &waveform->flags;
        mask = 0x02000000U;
        break;
    case 3:
        flags = &waveform->flags;
        mask = 4U;
        break;
    }
#else
#if SHENMUE_IS_S1
    uint32_t mask;
#endif
    int32_t previous;
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
#if SHENMUE_IS_S1
    uint32_t *const flags = flag == 1 || flag == 2 || flag == 3 ? &waveform->flags : nullptr;
    mask = flag == 1 ? 0x08000000U : flag == 2 ? 0x02000000U : flag == 3 ? 4U : flag;
#else
    uint32_t *const flags = flag == 1 ? &waveform->flags : nullptr;
    const uint32_t mask = flag == 1 ? 0x08000000U : flag;
#endif
#endif
    previous = (*flags & mask) ? 1 : 0;
    switch (operation) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    case 0:
        break;
#endif
    case 1:
        *flags |= mask;
        break;
#if SHENMUE_IS_S1
    case 2:
        *flags &= ~mask;
        break;
#else
    case 2:
        *flags &= 0xf7ffffffU;
        break;
#endif
    case 3:
        *flags ^= mask;
        break;
    default:
        break;
    }
    return previous;
}

void TRWV_AttachNode(int32_t index, Mt5Object *model) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->attachedNode = model->child;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void EFFE_SetTerrainColour(int32_t index, uint32_t colour);
#endif

void TRWV_SetColour(int32_t index, uint32_t alpha, uint32_t red, uint32_t green, uint32_t blue) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    uint32_t colour;
#else
    TerrainEffect *terrain;
    uint32_t colour;
    int32_t offset;
#endif
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    colour = ((alpha & 0xffU) << 24) | ((red & 0xffU) << 16) | ((green & 0xffU) << 8) | (blue & 0xffU);
    waveform->colour = colour;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    EFFE_SetTerrainColour(waveform->terrainSlot, colour);
#else
    offset = ((int16_t)(waveform->terrainSlot * 0xe68));
    terrain = ((TerrainEffect *)(((SHEN_BYTE *)(g_terrainEffects)) + offset));
    terrain->colour = colour;
#endif
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void TRWV_RelocateModelPointers(Mt5Object *node, void *file) {
    if (node->mesh) {
        node->mesh = (void *)((uintptr_t)file + (uintptr_t)node->mesh);
        if (((BuiltInModel *)node->mesh)->vertices)
            ((BuiltInModel *)node->mesh)->vertices = (BuiltInModelVertex *)((uintptr_t)file + (uintptr_t)((BuiltInModel *)node->mesh)->vertices);
        if (((BuiltInModel *)node->mesh)->polygons)
            ((BuiltInModel *)node->mesh)->polygons = (uint16_t *)((uintptr_t)file + (uintptr_t)((BuiltInModel *)node->mesh)->polygons);
    }
    if (node->child) {
        node->child = (Mt5Object *)((uintptr_t)file + (uintptr_t)node->child);
        TRWV_RelocateModelPointers(node->child, file);
    }
    if (node->sibling) {
        node->sibling = (Mt5Object *)((uintptr_t)file + (uintptr_t)node->sibling);
        TRWV_RelocateModelPointers(node->sibling, file);
    }
    if (node->parent)
        node->parent = (Mt5Object *)((uintptr_t)file + (uintptr_t)node->parent);
    if (node->transform)
        node->transform = (Matrix4x4 *)((uintptr_t)file + (uintptr_t)node->transform);
    if (node->attachment)
        node->attachment = (void *)((uintptr_t)file + (uintptr_t)node->attachment);
}
#else
void TRWV_RelocateModelPointers(Mt5Object *node, void *file) {
    const uintptr_t base = ((uintptr_t)(file));
    if (node->mesh) {
        BuiltInModel *model;
        node->mesh = ((void *)(base + ((uintptr_t)(node->mesh))));
        model = ((BuiltInModel *)(node->mesh));
        if (model->vertices)
            model->vertices = ((BuiltInModelVertex *)(base + ((uintptr_t)(model->vertices))));
        if (model->polygons)
            model->polygons = ((uint16_t *)(base + ((uintptr_t)(model->polygons))));
    }
    if (node->child) {
        node->child = ((Mt5Object *)(base + ((uintptr_t)(node->child))));
        TRWV_RelocateModelPointers(node->child, file);
    }
    if (node->sibling) {
        node->sibling = ((Mt5Object *)(base + ((uintptr_t)(node->sibling))));
        TRWV_RelocateModelPointers(node->sibling, file);
    }
    if (node->parent)
        node->parent = ((Mt5Object *)(base + ((uintptr_t)(node->parent))));
    if (node->transform)
        node->transform = ((Matrix4x4 *)(base + ((uintptr_t)(node->transform))));
    if (node->attachment)
        node->attachment = ((void *)(base + ((uintptr_t)(node->attachment))));
}
#endif

int32_t InitTransformedWaveform(
    const Vector3 *origin, const char *textureRoot, const char *textureFile, const char *modelRoot, const char *modelFile, float scale, uint32_t flags) {
    register TransformedWaveform *waveform;
    uint32_t *pixels;
    register SHEN_BYTE *texture;
    SHEN_BYTE *model;
#if SHENMUE_IS_S1
    float *velocity;
    int32_t row;
#else
    uint32_t mode;
#endif
    int32_t entry;
#if SHENMUE_IS_S1
    int32_t index;
    for (index = 0; index < 2; ++index)
        if (!g_transformedWaveforms[index])
            break;
    waveform = ((TransformedWaveform *)(HLib_AllocHeapMemBlock(sizeof(TransformedWaveform), SHEN_NAME_VALUE(kTrwvAllocationToken))));
    g_transformedWaveforms[index] = waveform;
    g_transformFrameLimit = 0;
    g_transformFrame = 0;
    g_duskPreviousMinute = 0;
    g_transformFlags = 1;
#else
    int32_t index = 0;
    while (index < 2 && g_transformedWaveforms[index])
        ++index;
    waveform = ((TransformedWaveform *)(HLib_AllocMemBlock(sizeof(TransformedWaveform), kTrwvAllocationToken)));
    g_transformedWaveforms[index] = waveform;
#endif
#if SHENMUE_IS_S1
    waveform->flags = flags | 0xaU;
#else
    waveform->flags = flags;
#endif
    waveform->position = *origin;
    waveform->scale = scale;
    waveform->amplitude = 0.29999999f;
    waveform->frequency = 2.76f;
    waveform->velocityX = -0.06f;
    waveform->velocityZ = waveform->velocityX;
    waveform->retained30 = 0;
    waveform->retained34 = 0.01f;
    waveform->lightDirection.x = 1.0f;
    waveform->lightDirection.y = -0.30999998f;
    waveform->lightDirection.z = -0.72999996f;
    waveform->patchSizeX = 16.0f;
    waveform->patchSizeZ = 16.0f;
    waveform->yaw = 0;
    waveform->localOffset.x = 0.0f;
    waveform->localOffset.y = 0.0f;
    waveform->localOffset.z = 0.0f;
    waveform->positiveExtentX = 0;
    waveform->negativeExtentX = 0;
    waveform->positiveExtentZ = 0;
    waveform->negativeExtentZ = 0;
    waveform->stripOffsetU = 0;
    waveform->stripOffsetV = 10;
    waveform->shoreOffsetU = 0;
    waveform->shoreOffsetV = -2;
    waveform->gridDivisionsX = 4;
    waveform->gridDivisionsZ = 4;
    waveform->phaseY = 0;
    waveform->phaseX = 0;
    waveform->phaseStepX = 2;
    waveform->phaseStepY = 4;
    waveform->rippleActive = 0;
    waveform->rippleRecords = nullptr;
    waveform->vertexFile = nullptr;
    waveform->shoreAlphaTables = nullptr;
    waveform->velocityFile = nullptr;
    waveform->rippleModel = nullptr;
    waveform->attachedNode = nullptr;
    waveform->terrainSlot = EFFE_AllocateEffectRegistry(3, -1, nullptr, nullptr, kTrwvAllocationToken);
    waveform->textureSlot = EFFE_AllocateEffectRegistry(4, -1, nullptr, nullptr, kTrwvAllocationToken);
    waveform->auxiliaryTextureSlot = -1;
    waveform->colour = 0xffffffffU;
#if SHENMUE_IS_S1
    g_duskColourOffset.x = 0.0f;
    g_duskColourOffset.y = 0.0f;
    g_duskColourOffset.z = 0.0f;
    texture = ((SHEN_BYTE *)(ReadFile(textureRoot, textureFile, SHEN_NAME_VALUE(kTrwvAllocationToken))));
    pixels = ((uint32_t *)(texture + 0x1c));
    switch ((((int32_t)(flags)) >> 8) & 0xf) {
    case 0:
        switch ((((int32_t)(flags)) >> 12) & 0xf) {
        case 0:
            SetTerrainChannelTexture(waveform->textureSlot, *((uint32_t *)(texture + 0x14)), *((int16_t *)(texture + 0x18)), *((int16_t *)(texture + 0x1a)), pixels, 3);
            break;
        case 1:
            SetTerrainChannelTexture(waveform->textureSlot, *((uint32_t *)(texture + 0x14)), *((int16_t *)(texture + 0x18)), *((int16_t *)(texture + 0x1a)), pixels, 6);
            break;
        }
        break;
    case 1:
        SetTerrainChannelTexture(waveform->textureSlot, *((uint32_t *)(texture + 0x14)), *((int16_t *)(texture + 0x18)), *((int16_t *)(texture + 0x1a)), pixels, 3);
        break;
    }
#else
    texture = ((SHEN_BYTE *)(ReadFile(textureRoot, textureFile, SHEN_NAME_VALUE(kTrwvAllocationToken))));
    pixels = ((uint32_t *)(texture + 0x1c));
    mode = (flags >> 8) & 0xfU;
    if (mode == 0 || mode == 1)
        SetTerrainChannelTexture(waveform->textureSlot, *((uint32_t *)(texture + 0x14)), *((int16_t *)(texture + 0x18)), *((int16_t *)(texture + 0x1a)), pixels, 3);
#endif
    HLib_FreeTaskDataDefault(((TaskData *)(pixels)));
    model = ((SHEN_BYTE *)(ReadFile(modelRoot, modelFile, SHEN_NAME_VALUE(kTrwvAllocationToken))));
    waveform->model = ((Mt5Object *)(model + *((uint32_t *)(model + 8))));
    TRWV_RelocateModelPointers(waveform->model, model);
    waveform->modelFile = model;
#if SHENMUE_IS_S1
    g_trwvVelocityTable = velocity = ((float *)(HLib_AllocHeapMemBlock(0x200, SHEN_NAME_VALUE(kTrwvAllocationToken))));
    for (row = 0; row < 8; ++row) {
        for (entry = 0; entry < 8; ++entry) {
            *velocity++ = waveform->velocityX;
            *velocity++ = waveform->velocityZ;
        }
    }
#else
    g_trwvVelocityTable = ((float *)(HLib_AllocMemBlock(0x200, kTrwvAllocationToken)));
    for (entry = 0; entry < 128; entry += 2) {
        g_trwvVelocityTable[entry] = waveform->velocityX;
        g_trwvVelocityTable[entry + 1] = waveform->velocityZ;
    }
#endif
    EFFE_SetTerrainPhaseSteps(waveform->terrainSlot, g_trwvVelocityTable);
#if SHENMUE_IS_S1
    g_trwvDistanceTable = ((float *)(HLib_AllocHeapMemBlock(0x100, SHEN_NAME_VALUE(kTrwvAllocationToken))));
#else
    g_trwvDistanceTable = ((float *)(HLib_AllocMemBlock(0x100, kTrwvAllocationToken)));
#endif
    EFFE_CalculateTerrainSpectrum(waveform->frequency, g_trwvDistanceTable);
    EFFE_ScaleTerrainSpectrum(waveform->amplitude, g_trwvDistanceTable);
    EFFE_SetTerrainSpectrum(waveform->terrainSlot, g_trwvDistanceTable);
    return index;
}

#endif
