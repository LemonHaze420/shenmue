#if defined(SHENMUE_S1_SHC)
static uint32_t CopyMeshTextures(BuiltInModel *mesh, int32_t *textures, uint8_t mode, uint32_t index) {
#else
static uint32_t CopyMeshTextures(BuiltInModel *mesh, int32_t *textures, int32_t mode, uint32_t index) {
#endif
    uint16_t *cursor = mesh->polygons;
    for (;;) {
        if (*cursor == 16 || *cursor == 17 || *cursor == 18 || *cursor == 19 || *cursor == 20 || *cursor == 21 ||
            *cursor == 24 || *cursor == 25 || *cursor == 26 || *cursor == 27 || *cursor == 28 || *cursor == 29 ||
            *cursor == 12 || *cursor == 13 || *cursor == 14 || *cursor == 15) {
            const uint16_t size = cursor[1];
            cursor = cursor + (size >> 1) + 2;
        } else if (*cursor == 2 || *cursor == 3 || *cursor == 4 || *cursor == 5 || *cursor == 6 || *cursor == 7) {
            const uint16_t size = cursor[1];
            cursor = cursor + (size >> 1) + 2;
        } else if (*cursor == 9) {
            const int32_t operation = mode;
            if (!operation)
                textures[index] = cursor[1];
            else if (operation == 1)
                cursor[1] = ((uint16_t)(textures[index]));
            cursor = cursor + 2;
            ++index;
        } else if (*cursor == 10 || *cursor == 8 || *cursor == 11) {
            cursor = cursor + 2;
        } else if (((uint8_t)(*cursor)) >= 16 && ((uint8_t)(*cursor)) <= 21) {
            const uint16_t size = cursor[1];
            cursor = cursor + (size >> 1) + 2;
        } else if (!*cursor) {
            ++cursor;
        } else {
            return index;
        }
    }
}

uint32_t MEMO_CopyStripTextures(Mt5Object *model, int32_t *textures, int32_t mode, uint32_t index) {
    BuiltInModel *const mesh = ((BuiltInModel *)(model->mesh));
    mesh->flags &= ~0x8000U;
    if (mesh)
        index = CopyMeshTextures(mesh, textures, mode, ((uint8_t)(index)));
    if (model->child)
        index = MEMO_CopyStripTextures(model->child, textures, mode, index);
    if (model->sibling)
        index = MEMO_CopyStripTextures(model->sibling, textures, mode, index);
    return ((uint8_t)(index));
}

void MEMO_UpdateModelTextures(Mt5Object *model, NotebookTextureBinding *textures, int32_t count, int32_t *stripTextures) {
    MEMO_CopyStripTextures(model, stripTextures, 1, 0);
    MT5_InitializeModelBindings(model, textures, count);
}

PackModel *MEMO_LoadModel(PakChunkHeader *file, NotebookTextureBinding *textures, int32_t *stripTextures) {
    Mt5Object *model = nullptr;
    int32_t textureCount;
    NotebookTextureBinding *textureList;
#if SHENMUE_IS_S1
    int32_t surfaces[kStandaloneTextureIdCount];
#else
    int32_t surfaces[1536];
#endif
    PakChunkHeader *chunk = file;
    PackModel *result;
    uint32_t bytes;
    for (;;) {
        switch (chunk->tag) {
        case MT5_HRCM:
            model = (Mt5Object *)((SHEN_BYTE *)file + ((const uint32_t *)chunk)[2]);
            break;
        case MT5_TEXD:
            textureCount = ((const int32_t *)chunk)[2];
            break;
        case MT5_TEXN: {
            int32_t index;
            PakChunkHeader *texture = chunk;
            int32_t *surface = surfaces;
            for (index = 0; index < textureCount; ++index) {
                chunk = texture;
                *surface++ = LoadTEXN(texture);
                texture = (PakChunkHeader *)((SHEN_BYTE *)chunk + chunk->size);
            }
            break;
        }
        case MT5_TEXL:
            textureList = (NotebookTextureBinding *)((SHEN_BYTE *)file + ((const uint32_t *)chunk)[2]);
            break;
        case MT5_PTRL: {
            int32_t index;
            const int32_t count = ((const int32_t *)chunk)[2];
            const uint32_t *offset = (const uint32_t *)chunk + 3;
            for (index = 0; index < count; ++index, ++offset) {
                uintptr_t *const field = (uintptr_t *)((SHEN_BYTE *)file + *offset);
                if (*field)
                    *field += (uintptr_t)file;
            }
            break;
        }
        }
        if (chunk->tag == MT5_PTRL) {
            int32_t index;
            for (index = 0; index < textureCount; ++index) {
                textures[index].texture = textureList[index].texture;
                textures[index].idLow = textures[index].texture[0];
                textures[index].idHigh = textures[index].texture[1];
            }
            if (textureCount) {
                MEMO_CopyStripTextures(model, stripTextures, 0, 0);
                MT5_InitializeModelBindings(model, textureList, textureCount);
            }
            break;
        }
        chunk = (PakChunkHeader *)((SHEN_BYTE *)chunk + chunk->size);
    }
    bytes = (uint32_t)textureCount * sizeof(int32_t);
    result = (PackModel *)HLib_AllocHeapMemBlock(bytes + sizeof(PackModel), SHEN_NAME_VALUE(MT5_MAI));
    result->characterType = 0;
    result->pakf = file;
    result->model = model;
    result->textureCount = textureCount;
    if (textureCount)
        memcpy(result + 1, surfaces, bytes);
    return result;
}
