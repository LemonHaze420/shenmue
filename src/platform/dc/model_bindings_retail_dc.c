#include "platform/dc/sdk_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/model_types_dc.h"

#if defined(SHENMUE_S1_SHC)
int32_t BindModelContexts(BuiltInModel *model);

static int32_t RemapModelTextures(BuiltInModel *model, const int32_t *textureIds) {
    uint16_t *cursor = model->polygons;
    for (;;) {
        if (*cursor == 16 || *cursor == 17 || *cursor == 18 || *cursor == 19 || *cursor == 20 || *cursor == 21 ||
            *cursor == 24 || *cursor == 25 || *cursor == 26 || *cursor == 27 || *cursor == 28 || *cursor == 29 ||
            *cursor == 12 || *cursor == 13 || *cursor == 14 || *cursor == 15) {
            cursor += (cursor[1] >> 1) + 2;
        } else if (*cursor == 2 || *cursor == 3 || *cursor == 4 || *cursor == 5 || *cursor == 6 || *cursor == 7) {
            cursor += (cursor[1] >> 1) + 2;
        } else if (*cursor == 9) {
            const int32_t texture = textureIds[cursor[1]];
            if (texture == -1)
                cursor[1] = 0xffff;
            else
                cursor[1] = (uint16_t)texture;
            cursor += 2;
        } else if (*cursor == 10 || *cursor == 8 || *cursor == 11) {
            cursor = cursor + 2;
        } else if (((uint8_t)(*cursor)) >= 16 && ((uint8_t)(*cursor)) <= 21) {
            cursor += (cursor[1] >> 1) + 2;
        } else if (!*cursor) {
            ++cursor;
        } else {
            return -1;
        }
    }
}
#else
static int32_t RemapModelTextures(BuiltInModel *model, const int32_t *textureIds) {
    uint16_t *cursor = model->polygons;
    for (;;) {
        const uint16_t command = *cursor;
        if ((command >= 2 && command <= 7) || (command >= 12 && command <= 21) || (command >= 24 && command <= 29)) {
            cursor = (uint16_t *)((SHEN_BYTE *)(cursor) + (cursor[1] & ~1U) + 4);
        } else if (command == 9) {
            cursor[1] = (uint16_t)(textureIds[cursor[1]]);
            cursor += 2;
        } else if (command == 8 || command == 10 || command == 11) {
            cursor += 2;
        } else if ((uint8_t)(command) >= 16 && (uint8_t)(command) <= 21) {
            cursor = (uint16_t *)((SHEN_BYTE *)(cursor) + (cursor[1] & ~1U) + 4);
        } else if (!command) {
            ++cursor;
        } else {
            return -1;
        }
    }
}

static void ClearContextTexture(ModelPolygonContext *context) {
    context->tsp &= 0xffffffc0U;
    context->texture &= 0xf8000000U;
}

static int32_t BindModelContexts(BuiltInModel *model) {
    uint16_t *cursor = model->polygons;
    ModelPolygonContext *context = 0;
    int32_t texture = -2;
    for (;;) {
        int16_t command;
        uint8_t opcode;
        command = (int16_t)(*cursor);
        if (command < 0)
            return 0;
        opcode = (uint8_t)(command);
        if (opcode >= 2 && opcode <= 7) {
            context = (ModelPolygonContext *)(cursor + 2);
            cursor = (uint16_t *)((SHEN_BYTE *)(context) + cursor[1]);
            if (texture > -2) {
                if (texture == -1)
                    ClearContextTexture(context);
                else
                    BindModelTexture(context, texture);
                context = 0;
                texture = -2;
            }
        } else if (opcode == 9) {
            texture = (int16_t)(cursor[1]);
            cursor += 2;
            if (context) {
                if (texture < 0)
                    ClearContextTexture(context);
                else
                    BindModelTexture(context, texture);
                texture = -2;
                context = 0;
            }
        } else if (opcode == 8 || opcode == 11) {
            cursor += 2;
        } else if (opcode == 10) {
            cursor += 4;
        } else if ((opcode >= 12 && opcode <= 21) || (opcode >= 24 && opcode <= 29)) {
            cursor = (uint16_t *)((SHEN_BYTE *)(cursor) + cursor[1] + 4);
        } else if (!opcode) {
            ++cursor;
        } else {
            return -1;
        }
    }
}

static void FinishUntexturedContext(ModelPolygonContext *context) {
    ClearContextTexture(context);
    context->flags |= 0xdU;
    context->tsp = (context->tsp & 0xffffff3fU) | 0xc0U;
}

#endif

void PrepareTexturedModel(void *data, const int32_t *textureIds) {
    BuiltInModel *const model = (BuiltInModel *)(data);
    if (!(model->flags & 0x8000U)) {
        model->flags |= 0x8000U;
        RemapModelTextures(model, textureIds);
        BindModelContexts(model);
    }
}

#if !defined(SHENMUE_S1_SHC)
int32_t PrepareUntexturedModel(void *data, void *textureIds, void *materialIds) {
    BuiltInModel *const model = (BuiltInModel *)(data);
    const uint32_t *const textures = textureIds ? *(const uint32_t *const *)(textureIds) : 0;
    const uint32_t *const materials = materialIds ? *(const uint32_t *const *)(materialIds) : 0;
    uint16_t *cursor = model->polygons;
    ModelPolygonContext *context = 0;
    int32_t texture = -1;
    for (;;) {
        int16_t command;
        uint8_t opcode;
        command = (int16_t)(*cursor);
        if (command < 1) {
            if (context)
                FinishUntexturedContext(context);
            return 0;
        }
        opcode = (uint8_t)(command);
        if (opcode >= 2 && opcode <= 7) {
            if (context)
                FinishUntexturedContext(context);
            context = (ModelPolygonContext *)(cursor + 2);
            context->flags &= 0xfffcffffU;
            cursor = (uint16_t *)((SHEN_BYTE *)(context) + (int16_t)(cursor[1]));
            if (texture >= 0) {
                BindModelTexture(context, texture);
                context = 0;
            }
        } else if (opcode == 9) {
            const uint32_t value = textures[(int16_t)(cursor[1]) * 3];
            cursor += 2;
            if (context) {
                BindModelTexture(context, (int32_t)(value));
                texture = -1;
                context = 0;
            } else {
                texture = (int32_t)(value);
            }
        } else if (opcode == 10) {
            cursor[3] = (uint16_t)(materials[(int16_t)(cursor[1]) * 3]);
            cursor += 4;
        } else if (opcode == 8 || opcode == 11) {
            cursor += 2;
        } else if ((opcode >= 12 && opcode <= 21) || (opcode >= 24 && opcode <= 29)) {
            cursor = (uint16_t *)((SHEN_BYTE *)(cursor) + cursor[1] + 4);
        } else if (!opcode) {
            ++cursor;
        } else {
            return -1;
        }
    }
}
#endif

#endif
