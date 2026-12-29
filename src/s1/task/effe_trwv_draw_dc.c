#include "shenmue_dc.h"
#include "s1/task/effe_trwv_dc.h"
#include "platform/dc/model_packets_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_terrain_dc.h"
#include "s1/lighting_dc.h"
#include "s1/legacy_renderer_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#include "s1/input_dc.h"
#include "platform/dc/matrix_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/trwv_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/came_dc.h"
#include "s1/initialization_dc.h"
#include "s1/game_display_dc.h"
#include "s1/map_frustum_dc.h"
#endif
#include <mathf.h>
#if SHENMUE_IS_S1
#include "s1/task/effe_trwv_assets_dc.h"
#include "s1/task/effe_instances_dc.h"
#include "s1/file_loader_dc.h"
#include "platform/dc/particle_effects_dc.h"
#include "s1/texture_retail_dc.h"
#include "platform/dc/sdk_dc.h"
#endif

#if !SHENMUE_IS_S1
static bool ReplaceWaveLight(const TransformedWaveform *waveform, Vector3 *saved) {
    if (!(waveform->flags & 0x4000000U) || ((waveform->flags & 1U) && (g_inputState.slots[3].held & 0x8000U)))
        return false;
    GetLightDirection(0, saved);
    SetEffectTransformByIndex(0, &waveform->lightDirection);
    CommitLightState();
    return true;
}

static uint32_t WaveColour(const TransformedWaveform *waveform) {
    const uint8_t *bytes;
    if (!(waveform->flags & 1U) || !(g_inputState.slots[2].held & 0x8000U))
        return waveform->colour;
    bytes = ((const uint8_t *)(&g_inputState.slots[1]));
    return (((uint32_t)(bytes[0xe])) << 24U) | (((uint32_t)(bytes[0xf])) << 16U) | (((uint32_t)(bytes[0x10])) << 8U) | bytes[0x11];
}
#endif

static void TranslateWave(const TransformedWaveform *waveform, float height) {
    TranslateCurrent(waveform->position.x, waveform->position.y + height, waveform->position.z);
    RotateCurrentY(waveform->yaw);
    TranslateVector(&waveform->localOffset);
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
static void DrawTerrainTree(int32_t texture, int16_t u, int16_t v, Mt5Object *node);
#endif

static void DrawShoreLayers(TransformedWaveform *waveform);

static void DrawRippleSurface(TransformedWaveform *waveform);

void TRWV_ApplyRippleAlpha(void);

#if SHENMUE_IS_S1

static void ComputeDuskColourOffset(uint32_t minutes, const uint32_t *colour) {
    struct {
        uint32_t red;
        uint32_t green;
        uint32_t blue;
    } channels;
    int32_t red;
    int32_t green;
    int32_t blue;
    const uint32_t value = *colour;
    channels.red = (uint8_t)(value >> 16);
    channels.green = (uint8_t)(value >> 8);
    channels.blue = (uint8_t)value;
    red = channels.red - 88;
    green = channels.green - 128;
    blue = channels.blue - 87;
    if (minutes == 120.0f) {
        g_duskColourOffset.x = (float)red;
        g_duskColourOffset.y = (float)green;
        g_duskColourOffset.z = (float)blue;
    } else {
        g_duskColourOffset.x = (float)(red * minutes) / 120.0f;
        g_duskColourOffset.y = (float)(green * minutes) / 120.0f;
        g_duskColourOffset.z = (float)(blue * minutes) / 120.0f;
    }
}

static void ApplyDuskColourOffset(uint32_t *colour, int32_t redOffset, int32_t greenOffset, int32_t blueOffset) {
    const uint32_t value = *colour;
    const int32_t alpha = (uint8_t)(value >> 24);
    int32_t red = (uint8_t)(value >> 16);
    int32_t green = (uint8_t)(value >> 8);
    int32_t blue = (uint8_t)value;
    if (red >= 16)
        red -= redOffset;
    if (green >= 16)
        green -= greenOffset;
    if (blue >= 16)
        blue -= blueOffset;
    *colour = ((alpha << 24) & 0xff000000U) | ((red << 16) & 0xff0000U) | ((green << 8) & 0xff00U) | (uint8_t)blue;
}
#endif

void TRWV_DrawSurface(void *data) {
#if SHENMUE_IS_DEMO
    int32_t u;
    int32_t v;
#endif
#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO
    bool replaceLight;
#endif
    BuiltInModel *mesh;
    Vector3 saved;
#if SHENMUE_IS_S1
#if !defined(SHENMUE_S1_SHC)
    bool updateSurface;
#endif
    Matrix4x4 camera;
    Vector3 eye;
    float nearestDistance;
    float radius;
    bool allCulled;
#endif
    int32_t z;
    TransformedWaveform *waveform = ((TransformedWaveform *)(data));
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
    if (!g_framePresentationPermission)
        return;
    if (!g_bShouldDraw)
        return;

    if ((!(waveform->flags & 4U) && !(waveform->flags & 0x10000000U)) || (waveform->flags & 8U)) {
#else
    if (!g_framePresentationPermission || !g_bShouldDraw)
        return;

    updateSurface = (!(waveform->flags & 4U) && !(waveform->flags & 0x10000000U)) || (waveform->flags & 8U);
    replaceLight = updateSurface && (waveform->flags & 0x4000000U) && (!(waveform->flags & 1U) || !(g_inputState.slots[3].held & 0x8000U));
    if (updateSurface) {
#endif
        uint32_t colour;
        GameDateTime date;
        int32_t hours;
        int32_t minutes;
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
        int32_t u;
        int32_t v;
#endif
#if defined(SHENMUE_S1_SHC)
        if ((waveform->flags & 0x4000000U) && (!(waveform->flags & 1U) || !(g_inputState.slots[3].held & 0x8000U))) {
#else
        if (replaceLight) {
#endif
            GetLightDirection(0, &saved);
            SetEffectTransformByIndex(0, &waveform->lightDirection);
        }
        CommitLightState();
        colour = waveform->colour;
        if (waveform->flags & 1U) {
            if (g_inputState.slots[2].held & 0x8000U) {
                const uint8_t *const bytes = ((const uint8_t *)(&g_inputState.slots[1]));
                colour = (((uint32_t)(bytes[0xe])) << 24U) | (((uint32_t)(bytes[0xf])) << 16U) | (((uint32_t)(bytes[0x10])) << 8U) | bytes[0x11];
            } else {
                colour = waveform->colour;
            }
        }

        shenGetCurrentDateTime(&date);
        hours = ((int8_t)(date.hours));
        minutes = ((int8_t)(date.minutes));
        if (hours >= 17 && hours <= 18) {
            if (!(waveform->flags & 0x20000000U)) {
                if (minutes == g_duskPreviousMinute + 1)
                    ComputeDuskColourOffset(hours == 18 ? minutes + 60 : minutes, &colour);
                ApplyDuskColourOffset(&colour, (int32_t)g_duskColourOffset.x, (int32_t)g_duskColourOffset.y, (int32_t)g_duskColourOffset.z);
            }
        } else if (hours >= 19) {
            if (!(waveform->flags & 0x20000000U)) {
                ComputeDuskColourOffset(120, &colour);
                ApplyDuskColourOffset(&colour, (int32_t)g_duskColourOffset.x, (int32_t)g_duskColourOffset.y, (int32_t)g_duskColourOffset.z);
            }
        } else {
            if (g_duskColourOffset.x != 0.0f)
                g_duskColourOffset.x = 0.0f;
            if (g_duskColourOffset.y != 0.0f)
                g_duskColourOffset.y = 0.0f;
            if (g_duskColourOffset.z != 0.0f)
                g_duskColourOffset.z = 0.0f;
        }
        g_duskPreviousMinute = (int8_t)date.minutes;
        g_terrainEffects[waveform->terrainSlot].colour = colour;
        if (waveform->flags & 0x8000000U)
            EFFE_ComputeTerrainLighting(waveform->terrainSlot, waveform->scale, 1);
        else
            EFFE_ComputeTerrainLighting(waveform->terrainSlot, waveform->scale, (waveform->flags & 0x2000000U) ? 2 : 0);
#else
    replaceLight = ReplaceWaveLight(waveform, &saved);
    g_terrainEffects[waveform->terrainSlot].colour = WaveColour(waveform);
    EFFE_ComputeTerrainLighting(waveform->terrainSlot, waveform->scale, (waveform->flags & 0x8000000U) != 0);
#endif
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        if ((waveform->flags & 1U) && (g_inputState.slots[3].held & 0x2000U)) {
            const InputSlot *pad = &g_inputState.slots[3];
            EFFE_ApplyTerrainColours(waveform->terrainSlot, waveform->textureSlot, pad->rightStickX - 128, pad->rightStickY - 128,
                (BuiltInModel *)waveform->model->mesh);
        } else {
            EFFE_ApplyTerrainColours(waveform->terrainSlot, waveform->textureSlot, waveform->activeStripOffsetU, waveform->activeStripOffsetV,
                (BuiltInModel *)waveform->model->mesh);
        }
#else
        u = waveform->activeStripOffsetU;
        v = waveform->activeStripOffsetV;
        if ((waveform->flags & 1U) && (g_inputState.slots[3].held & 0x2000U)) {
            const uint8_t *const bytes = ((const uint8_t *)(&g_inputState.slots[3]));
            u = bytes[0x10] - 128;
            v = bytes[0x11] - 128;
        }
        EFFE_ApplyTerrainColours(waveform->textureSlot, ((int16_t)(u)), ((int16_t)(v)), ((BuiltInModel *)(waveform->model->mesh)));
#endif
#if SHENMUE_IS_S1
    }

    CAME_CopyViewMatrix(&camera);

    CAME_GetEyePosition(&eye);
    nearestDistance = 9999.0f;
    radius = waveform->scale * 11.3136f;
    allCulled = true;
#endif
    mesh = ((BuiltInModel *)(waveform->model->mesh));
    Matrix4x4_Push(nullptr);
    TranslateWave(waveform, 0.0f);
    TranslateCurrent(-((float)(waveform->negativeExtentX)) * waveform->patchSizeX, 0.0f, -((float)(waveform->negativeExtentZ)) * waveform->patchSizeZ);
    for (z = -waveform->negativeExtentZ; z < waveform->positiveExtentZ + 1; ++z) {
        int32_t x;
        Matrix4x4_Push(nullptr);
        for (x = -waveform->negativeExtentX; x < waveform->positiveExtentX + 1; ++x) {
#if SHENMUE_IS_S1
            Vector3 centre;
            bool inView;
            bool visible;
            Matrix4x4_Push(nullptr);
            LoadMatrix(&camera);
            Matrix4x4_InvertRigidTransform();
            MultiplyPreviousMatrix();

            TransformCurrentPoint(&mesh->centre, &centre);
            LoadMatrix(&camera);
            inView = MT5_TestSecondaryClipSphere(&centre, radius);
            visible = inView && (eye.y >= 2.5f || COLS_TestWorldOcclusionSphere(&centre, radius));
            Matrix4x4_Pop(1);
            if (visible) {
                if (!(waveform->flags & 4U)) {
                    const float dx = centre.x - eye.x;
                    const float dy = centre.y - eye.y;
                    const float dz = centre.z - eye.z;
                    const float distance = SHEN_SQRT(SHEN_FMA(dz, dz, SHEN_FMA(dy, dy, dx * dx)));
                    if (distance < nearestDistance)
                        nearestDistance = distance;
                }
                EFFE_DrawTerrainModel(mesh);
            }
            if (allCulled && inView)
                allCulled = false;
#else
            EFFE_DrawTerrainModel(mesh);
#endif
            TranslateCurrent(waveform->patchSizeX, 0.0f, 0.0f);
        }
        Matrix4x4_Pop(1);
        TranslateCurrent(0.0f, 0.0f, waveform->patchSizeZ);
    }
    Matrix4x4_Pop(1);
    if (waveform->shoreAlphaTables)
        DrawShoreLayers(waveform);
    if (waveform->rippleActive)
        DrawRippleSurface(waveform);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    if ((!(waveform->flags & 4U) && !(waveform->flags & 0x10000000U)) || (waveform->flags & 8U)) {
        if ((waveform->flags & 0x4000000U) && (!(waveform->flags & 1U) || !(g_inputState.slots[3].held & 0x8000U))) {
            SetEffectTransformByIndex(0, &saved);
            CommitLightState();
        }
    }
#else
    if (replaceLight) {
        SetEffectTransformByIndex(0, &saved);
        CommitLightState();
    }
#endif
#if SHENMUE_IS_S1
    if (!(waveform->flags & 4U))
        waveform->flags = allCulled || nearestDistance > 64.0f ? waveform->flags | 0x10000000U : waveform->flags & ~0x10000000U;
    if (waveform->flags & 8U)
        waveform->flags &= ~8U;
#endif
}

#if !MATCHING
void EFFE_ReleaseEffectRegistry(int32_t mode, int32_t index);
#endif

void TRWV_ReleaseRippleModel(int32_t index) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->rippleActive = 0;
    if (waveform->rippleRecords)
        HLib_FreeTaskDataDefault(((TaskData *)(waveform->rippleRecords)));
    waveform->rippleRecords = nullptr;
    if (waveform->auxiliaryTextureSlot >= 0) {
#if SHENMUE_IS_S1
        ReleaseCachedTextureSurface(waveform->auxiliaryTextureSlot);
#endif
        EFFE_ReleaseEffectRegistry(4, waveform->auxiliaryTextureSlot);
    }
    waveform->auxiliaryTextureSlot = -1;
    if (waveform->rippleModel)
        HLib_FreeTaskDataDefault(((TaskData *)(waveform->rippleModelFile)));
    waveform->rippleModel = nullptr;
}

static void EFFE_UpdateTerrainHeights(float real[17][17], float imaginary[17][17], TerrainPhase phases[8][8]);

static void EFFE_BuildTerrainSpectrum(float real[17][17], float imaginary[17][17], TerrainPhase phases[8][8]);

void EFFE_UpdateTerrain(int16_t index) {
    TerrainEffect *terrain = &g_terrainEffects[index];
    EFFE_UpdateTerrainHeights(terrain->real, terrain->imaginary, terrain->phases);
}

static void EFFE_UpdateTerrainHeights(float real[17][17], float imaginary[17][17], TerrainPhase phases[8][8]) {
    int32_t row, column;
    Vector2 values[16];
    for (row = 0; row != 8; ++row) {
        TerrainPhase *phase = phases[row];
        for (column = 0; column < 8; ++column, ++phase) {
            phase->first += phase->firstStep;
            if (phase->first > kFftPhasePi)
                phase->first -= kFftPhaseTurn;
            else if (phase->first < -kFftPhasePi)
                phase->first += kFftPhaseTurn;
            phase->second += phase->secondStep;
            if (phase->second > kFftPhasePi)
                phase->second -= kFftPhaseTurn;
            else if (phase->second < -kFftPhasePi)
                phase->second += kFftPhaseTurn;
        }
    }
    EFFE_BuildTerrainSpectrum(real, imaginary, phases);
    for (row = 0; row < 16; ++row) {
        for (column = 0; column < 16; ++column) {
            values[column].x = real[row][column];
            values[column].y = imaginary[row][column];
        }
        FftInverse16(values);
        for (column = 0; column < 16; ++column) {
            real[row][column] = values[column].x;
            imaginary[row][column] = values[column].y;
        }
    }
    for (column = 0; column < 16; ++column) {
        for (row = 0; row < 16; ++row) {
            values[row].x = real[row][column];
            values[row].y = imaginary[row][column];
        }
        FftInverse16(values);
        for (row = 0; row < 16; ++row) {
            real[row][column] = values[row].x;
            imaginary[row][column] = values[row].y;
        }
    }
    for (row = 0; row < 17; ++row) {
        real[row][16] = real[row][0];
        real[16][row] = real[0][row];
    }
}

static void EFFE_BuildTerrainSpectrum(float real[17][17], float imaginary[17][17], TerrainPhase phases[8][8]) {
    int32_t row;
    for (row = 0; row < 8; ++row) {
        int32_t column;
        for (column = 0; column < 8; ++column) {
            const TerrainPhase *phase = &phases[row][column];
            const float firstCosine = SHEN_COS(phase->first);
            const float secondCosine = SHEN_COS(phase->second);
            const float firstSine = SHEN_SIN(phase->first);
            const float secondSine = SHEN_SIN(phase->second);
            const float firstReal = phase->amplitude * firstCosine;
            const float firstImaginary = phase->amplitude * firstSine;
            const float secondReal = phase->amplitude * secondCosine;
            const float secondImaginary = phase->amplitude * secondSine;
            real[row][column] = firstReal;
            imaginary[row][column] = firstImaginary;
            real[row][16 - column] = secondReal;
            imaginary[row][16 - column] = secondImaginary;
            real[16 - row][column] = secondReal;
            imaginary[16 - row][column] = -secondImaginary;
            real[16 - row][16 - column] = firstReal;
            imaginary[16 - row][16 - column] = -firstImaginary;
        }
    }
    for (row = 0; row <= 16; row += 16) {
        real[row][0] = 0.0f;
        imaginary[row][0] = 0.0f;
        real[row][16] = 0.0f;
        imaginary[row][16] = 0.0f;
    }
}

static void DrawRippleSurface(TransformedWaveform *waveform) {
    uint32_t colour = 0xffffffffU;
    const InputSlot *const pad = &g_inputState.slots[2];
    if ((waveform->flags & 1U) && (pad->held & 0x800U))
        colour = (((uint32_t)(pad->triggers[0])) << 24U) | (((uint32_t)(pad->triggers[1])) << 16U) | (((uint32_t)(pad->leftStickX)) << 8U) |
                 pad->leftStickY;
    g_terrainEffects[waveform->terrainSlot].colour = colour;
    EFFE_ComputeTerrainLighting(waveform->terrainSlot, waveform->scale, waveform->flags & 0x8000000U ? 1 : 0);
    TRWV_ApplyRippleAlpha();
    EFFE_BuildTerrainUVs(waveform->gridDivisionsX, waveform->gridDivisionsZ, ((BuiltInModel *)(waveform->rippleModel->mesh)));
    EFFE_OffsetTerrainUVs(waveform->phaseX, 0, ((BuiltInModel *)(waveform->rippleModel->mesh)));
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    EFFE_CopyTerrainColours(waveform->terrainSlot, waveform->auxiliaryTextureSlot, ((BuiltInModel *)(waveform->rippleModel->mesh)));
#else
    EFFE_CopyTerrainColours(waveform->auxiliaryTextureSlot, ((BuiltInModel *)(waveform->rippleModel->mesh)));
#endif
    Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate(waveform->position.x, waveform->position.y + 0.001f, waveform->position.z);
    Matrix4x4_RotateAroundY_Wrapper(waveform->yaw);
    Matrix4x4_preTranslate(waveform->localOffset.x, waveform->localOffset.y, waveform->localOffset.z);
    EFFE_DrawTerrainModel(((BuiltInModel *)(waveform->rippleModel->mesh)));
    Matrix4x4_Pop(1);
    EFFE_BuildTerrainUVs(waveform->gridDivisionsX, waveform->gridDivisionsZ, ((BuiltInModel *)(waveform->rippleModel->mesh)));
    EFFE_OffsetTerrainUVs(0, waveform->phaseY, ((BuiltInModel *)(waveform->rippleModel->mesh)));
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    EFFE_CopyTerrainColours(waveform->terrainSlot, waveform->auxiliaryTextureSlot, ((BuiltInModel *)(waveform->rippleModel->mesh)));
#else
    EFFE_CopyTerrainColours(waveform->auxiliaryTextureSlot, ((BuiltInModel *)(waveform->rippleModel->mesh)));
#endif
    Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate(waveform->position.x, waveform->position.y + 0.0019999999f, waveform->position.z);
    Matrix4x4_RotateAroundY_Wrapper(waveform->yaw);
    Matrix4x4_preTranslate(waveform->localOffset.x, waveform->localOffset.y, waveform->localOffset.z);
    EFFE_DrawTerrainModel(((BuiltInModel *)(waveform->rippleModel->mesh)));
    Matrix4x4_Pop(1);
}

static void DrawShoreLayers(TransformedWaveform *waveform) {
    int32_t layer;
    uint32_t colour;
    const InputSlot *const pad = &g_inputState.slots[2];
    Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate(waveform->position.x, waveform->position.y + 0.01f, waveform->position.z);
    Matrix4x4_RotateAroundY_Wrapper(waveform->yaw);
    Matrix4x4_preTranslate(waveform->localOffset.x, waveform->localOffset.y, waveform->localOffset.z);
    for (layer = 0; layer < waveform->negativeExtentZ + 1; ++layer) {
        switch (layer) {
        case 0:
            EFFE_CopyUnlitTerrainHeights(waveform->terrainSlot, 0xffffffffU);
            if ((waveform->flags & 1U) && (pad->held & 0x800U))
                colour = (((uint32_t)(pad->triggers[0])) << 24U) | (((uint32_t)(pad->triggers[1])) << 16U) |
                         (((uint32_t)(pad->leftStickX)) << 8U) | pad->leftStickY;
            else
                colour = 0xffffffffU;
            g_terrainEffects[waveform->terrainSlot].colour = colour;
            EFFE_ApplyShoreAlpha(waveform->shoreAlphaTables);
            if ((waveform->flags & 1U) && (pad->held & 0x2000U))
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
                EFFE_ApplyTerrainColours(
                    waveform->terrainSlot, waveform->auxiliaryTextureSlot, pad->rightStickX - 128, pad->rightStickY - 128, ((BuiltInModel *)(waveform->rippleModel->mesh)));
#else
                EFFE_ApplyTerrainColours(
                    waveform->auxiliaryTextureSlot, pad->rightStickX - 128, pad->rightStickY - 128, ((BuiltInModel *)(waveform->rippleModel->mesh)));
#endif
            else
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
                EFFE_ApplyTerrainColours(waveform->terrainSlot, waveform->auxiliaryTextureSlot, waveform->activeShoreOffsetU, waveform->activeShoreOffsetV,
                                         ((BuiltInModel *)(waveform->rippleModel->mesh)));
#else
                EFFE_ApplyTerrainColours(waveform->auxiliaryTextureSlot, waveform->activeShoreOffsetU, waveform->activeShoreOffsetV,
                                         ((BuiltInModel *)(waveform->rippleModel->mesh)));
#endif
            break;
        case 1:
        case 2:
        case 3:
            EFFE_ApplyShoreAlpha(waveform->shoreAlphaTables + layer * 289);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
            EFFE_CopyTerrainColours(waveform->terrainSlot, waveform->auxiliaryTextureSlot, ((BuiltInModel *)(waveform->rippleModel->mesh)));
#else
            EFFE_CopyTerrainColours(waveform->auxiliaryTextureSlot, ((BuiltInModel *)(waveform->rippleModel->mesh)));
#endif
            if ((waveform->flags & 1U) && (pad->held & 0x800U))
                colour = (((uint32_t)(pad->triggers[0])) << 24U) | (((uint32_t)(pad->triggers[1])) << 16U) |
                         (((uint32_t)(pad->leftStickX)) << 8U) | pad->leftStickY;
            else
                colour = 0xffffffffU;
            g_terrainEffects[waveform->terrainSlot].colour = colour;
            break;
        case 4:
            layer = waveform->negativeExtentZ + 1;
            continue;
        default:
            continue;
        }
        EFFE_DrawTerrainModel(((BuiltInModel *)(waveform->rippleModel->mesh)));
        Matrix4x4_preTranslate(0.0f, 0.0f, -waveform->patchSizeZ);
    }
    Matrix4x4_Pop(1);
}

#if SHENMUE_IS_S1
void TRWV_DrawModel(void *data) {
    Vector3 saved;
    uint32_t colour;
    TransformedWaveform *const waveform = ((TransformedWaveform *)(data));
    if (!g_framePresentationPermission)
        return;
    if (!g_bShouldDraw)
        return;
    if ((waveform->flags & 0x4000000U) && (!(waveform->flags & 1U) || !(g_inputState.slots[3].held & 0x8000U))) {
        GetLightDirection(0, &saved);
        SetEffectTransformByIndex(0, &waveform->lightDirection);
        CommitLightState();
    }
    Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate(waveform->position.x, waveform->position.y, waveform->position.z);
    colour = waveform->colour;
    if ((waveform->flags & 1U) && (g_inputState.slots[2].held & 0x8000U)) {
        const uint8_t *const bytes = ((const uint8_t *)(&g_inputState.slots[1]));
        colour = (((uint32_t)(bytes[0xe])) << 24U) | (((uint32_t)(bytes[0xf])) << 16U) | (((uint32_t)(bytes[0x10])) << 8U) | bytes[0x11];
    }
    g_terrainEffects[waveform->terrainSlot].colour = colour;
    if ((waveform->flags & 1U) && (g_inputState.slots[3].held & 0x2000U)) {
        const uint8_t *const bytes = ((const uint8_t *)(&g_inputState.slots[3]));
        float spacing = ((float)(bytes[0xf])) / 255.0f;
        spacing = spacing * spacing * 4.0f;
        if (waveform->flags & 0x8000000U)
            EFFE_ComputeTerrainLighting(waveform->terrainSlot, spacing, 1);
        else
            EFFE_ComputeTerrainLighting(waveform->terrainSlot, spacing, waveform->flags & 0x2000000U ? 2 : 0);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        DrawTerrainTree(waveform->terrainSlot, waveform->textureSlot, bytes[0x10] - 128, bytes[0x11] - 128, waveform->model);
#else
        DrawTerrainTree(waveform->textureSlot, bytes[0x10] - 128, bytes[0x11] - 128, waveform->model);
#endif
    } else {
        if (waveform->flags & 0x8000000U)
            EFFE_ComputeTerrainLighting(waveform->terrainSlot, waveform->scale, 1);
        else
            EFFE_ComputeTerrainLighting(waveform->terrainSlot, waveform->scale, waveform->flags & 0x2000000U ? 2 : 0);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        DrawTerrainTree(waveform->terrainSlot, waveform->textureSlot, waveform->activeStripOffsetU, waveform->activeStripOffsetV, waveform->model);
#else
        DrawTerrainTree(waveform->textureSlot, waveform->activeStripOffsetU, waveform->activeStripOffsetV, waveform->model);
#endif
    }
    Matrix4x4_Pop(1);
    if ((waveform->flags & 0x4000000U) && (!(waveform->flags & 1U) || !(g_inputState.slots[3].held & 0x8000U))) {
        SetEffectTransformByIndex(0, &saved);
        UpdateEffectLightsForCamera();
    }
}
#else
void TRWV_DrawModel(void *data) {
    Vector3 saved;
    bool replaceLight;
    int32_t u;
    int32_t v;
    float spacing;
    TransformedWaveform *waveform = ((TransformedWaveform *)(data));

    replaceLight = ReplaceWaveLight(waveform, &saved);
    Matrix4x4_Push(nullptr);
    TranslateVector(&waveform->position);
    g_terrainEffects[waveform->terrainSlot].colour = WaveColour(waveform);
    u = waveform->activeStripOffsetU;
    v = waveform->activeStripOffsetV;
    spacing = waveform->scale;
    if ((waveform->flags & 1U) && (g_inputState.slots[3].held & 0x2000U)) {
        float level;
        const uint8_t *const bytes = ((const uint8_t *)(&g_inputState.slots[3]));
        level = ((float)(bytes[0xf])) / 255.0f;
        spacing = (level * 4.0f) * level;
        u = bytes[0x10] - 128;
        v = bytes[0x11] - 128;
    }
    EFFE_ComputeTerrainLighting(waveform->terrainSlot, spacing, (waveform->flags & 0x8000000U) != 0);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    DrawTerrainTree(waveform->terrainSlot, waveform->textureSlot, ((int16_t)(u)), ((int16_t)(v)), waveform->model);
#else
    DrawTerrainTree(waveform->textureSlot, ((int16_t)(u)), ((int16_t)(v)), waveform->model);
#endif
    Matrix4x4_Pop(1);
    if (replaceLight) {
        SetEffectTransformByIndex(0, &saved);
        CommitLightState();
    }
}
#endif

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
static void DrawTerrainTree(int32_t texture, int16_t u, int16_t v, Mt5Object *node) {
    Matrix4x4_Push(nullptr);
#if SHENMUE_IS_S1
    Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
    if (node->rotation.z)
        Matrix4x4_RotateAroundZ_Wrapper(node->rotation.z);
    if (node->rotation.y)
        Matrix4x4_RotateAroundY_Wrapper(node->rotation.y);
    if (node->rotation.x)
        Matrix4x4_RotateAroundX_Wrapper(node->rotation.x);
    if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f) {
        Matrix4x4_Scale(node->scale.x, node->scale.y, node->scale.z);
        SetModelScale(node->scale.x);
    }
#else
    TranslateVector(&node->position);
    if (node->rotation.z)
        njRotateZ(nullptr, node->rotation.z);
    if (node->rotation.y)
        RotateCurrentY(node->rotation.y);
    if (node->rotation.x)
        njRotateX(nullptr, node->rotation.x);
    if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f) {
        njScale(nullptr, node->scale.x, node->scale.y, node->scale.z);
        SetModelScale(node->scale.x);
    }
#endif
    if (node->mesh) {
        Vector4 centre;
        float radius;
        bool visible;
        int32_t index;
        BuiltInModel *const mesh = ((BuiltInModel *)(node->mesh));

#if SHENMUE_IS_S1
        radius = mesh->radius * g_modelScale;
        TransformPosition(&mesh->centre, &centre);
#else
        TransformPosition(&mesh->centre, &centre);
        radius = mesh->radius * g_modelScale;
#endif
        visible = true;
        for (index = 0; index < 4; ++index) {
            const Vector4 *plane = &(g_projectionFrustumPlanes[index]);
            float distance = centre.y * plane->y;
            distance = SHEN_FMA(centre.x, plane->x, distance);
            distance = SHEN_FMA(centre.z, plane->z, distance);
            if (radius < distance) {
                visible = false;
                break;
            }
        }
        if (visible) {
            EFFE_ApplyTerrainColours(texture, u, v, mesh);
            EFFE_DrawTerrainModel(mesh);
        }
    }
    if (node->child)
        DrawTerrainTree(texture, u, v, node->child);
    Matrix4x4_Pop(1);
    if (node->sibling)
        DrawTerrainTree(texture, u, v, node->sibling);
}
#endif

#endif
