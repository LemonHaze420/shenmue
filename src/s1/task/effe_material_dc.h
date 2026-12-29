#ifndef SHENMUE_S1_EFFE_MATERIAL_DC_H
#define SHENMUE_S1_EFFE_MATERIAL_DC_H

#pragma inline(EnableWeatherBlend, DisableWeatherBlend, EnableWeatherAlpha, DisableWeatherAlpha, SetWeatherBlendMode)
static void EnableWeatherBlend(ModelPolygonContext *material) {
    material->flags |= 0x02000000U;
}

static void DisableWeatherBlend(ModelPolygonContext *material) {
    material->flags &= ~0x02000000U;
}

static void EnableWeatherAlpha(ModelPolygonContext *material) {
    uint32_t *tsp = &material->tsp;
    *tsp |= 0x00100000U;
}

static void DisableWeatherAlpha(ModelPolygonContext *material) {
    uint32_t *tsp = &material->tsp;
    *tsp &= ~0x00100000U;
}

static void SetWeatherBlendMode(ModelPolygonContext *material, uint32_t mode) {
    uint32_t *tsp = &material->tsp;
    *tsp = (*tsp & 0x00ffffffU) | mode;
}

#endif
