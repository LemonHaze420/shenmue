static const char *kImageDefinitionTokens[] = {"Image", "Avail", "NotAvail", "Dynamic", "Avail_Ext", nullptr};

#if SHENMUE_IS_S1
static int32_t g_modelReadCount = 0;
static MdlmModelRead *g_modelReadFirst = nullptr;
static intptr_t g_modelReadStride = 0;

#if defined(SHENMUE_S1_SHC)
#define ModelReadAt(index) ((MdlmModelRead *)(((SHEN_BYTE *)(g_modelReadFirst)) + g_modelReadStride * (index)))
#else
static MdlmModelRead *ModelReadAt(int32_t index) {
    return ((MdlmModelRead *)(((SHEN_BYTE *)(g_modelReadFirst)) + g_modelReadStride * index));
}

static bool ModelReadComesAfter(const MdlmModelRead *left, const MdlmModelRead *right) {
    const char *first = left->directory;
    const char *second = right->directory;
    int32_t a;
    int32_t b;
    do {
        const unsigned char firstClass = ((unsigned char)(*first++));
        const unsigned char secondClass = ((unsigned char)(*second++));
        a = ((signed char)(*first++));
        b = ((signed char)(*second++));
        if (firstClass >= 'a' && firstClass <= 'z')
            a = ((signed char)(a - 0x20));
        if (secondClass >= 'a' && secondClass <= 'z')
            b = ((signed char)(b - 0x20));
    } while (a && b && a == b);
    if (a > b)
        return true;
    if (a < b)
        return false;
    first = left->filename;
    second = right->filename;
    do {
        a = ((signed char)(*first++));
        b = ((signed char)(*second++));
        if (a >= 'a' && a <= 'z')
            a = ((signed char)(a - 0x20));
        if (b >= 'a' && b <= 'z')
            b = ((signed char)(b - 0x20));
    } while (a && b && a == b);
    return a > b;
}
#endif

void MDLM_BeginModelPreload() {
    g_modelReadCount = 0;
    g_modelReadFirst = nullptr;
}

void MDLM_QueueModelPreload(PackModel **destination, const char *directory, const char *filename) {
    MdlmModelRead *const request = ((MdlmModelRead *)(AllocateSceneTransient(sizeof(MdlmModelRead))));
    request->destination = destination;
    strcpy(request->directory, directory);
    strcpy(request->filename, filename);
    if (!g_modelReadFirst) {
        g_modelReadFirst = request;
        {
        void *const next = AllocateSceneTransient(sizeof(MdlmModelRead));
        ReleaseSceneTransient(next);
        g_modelReadStride = ((intptr_t)(next)) - ((intptr_t)(g_modelReadFirst));
    }
    }
    ++g_modelReadCount;
}

#if defined(SHENMUE_S1_SHC)
static bool ModelReadComesAfter(const MdlmModelRead *left, const MdlmModelRead *right) {
    const char *first = left->directory;
    const char *second = right->directory;
    int8_t a;
    int8_t b;

    a = toupper(*first++);
    b = toupper(*second++);
    while (a != 0 && b != 0 && a == b) {
        a = toupper(*first++);
        b = toupper(*second++);
    }
    if (a > b)
        return true;
    if (a < b)
        return false;
    first = left->filename;
    second = right->filename;
    a = toupper(*first);
    ++first;
    b = toupper(*second);
    ++second;
    while (a != 0 && b != 0 && a == b) {
        a = toupper(*first);
        ++first;
        b = toupper(*second);
        ++second;
    }
    if (a > b)
        return true;
    if (a < b)
        return false;
    return false;
}
#endif

void MDLM_FinishModelPreload() {
    int32_t index;
    FileState *file;
    void *buffer;
    void *previousBuffer;
    MdlmModelRead *request;
    MdlmModelRead *previousRequest;
    if (!g_modelReadFirst || !g_modelReadCount)
        return;
    for (index = 1; index < g_modelReadCount; ++index) {
        int32_t insertion;
        MdlmModelRead current;
        current = *ModelReadAt(index);
        for (insertion = index - 1;
             insertion >= 0 && ModelReadComesAfter(ModelReadAt(insertion), &current);
             --insertion) {
            *ModelReadAt(insertion + 1) = *ModelReadAt(insertion);
        }
        *ModelReadAt(insertion + 1) = current;
    }
    request = g_modelReadFirst;
    file = nullptr;
    buffer = nullptr;
    for (index = 0; index <= g_modelReadCount; ++index) {
        if (file) {
            FileStatAndProcessIfExists(file);
            CloseFile(file);
            previousBuffer = buffer;
            previousRequest = request;
            request = ((MdlmModelRead *)(((SHEN_BYTE *)(request)) + g_modelReadStride));
        } else {
            previousBuffer = nullptr;
        }
        if (index < g_modelReadCount) {
            file = Archive_GetNextUnusedFileState();
            if (PrepareDirectoryPathForFile(file, request->directory, request->filename)) {
                const uint32_t bytes = GetDiscFileSize(file);
                buffer = HLib_AllocHeapMemBlock(bytes, SHEN_NAME_VALUE(MODEL_READ_DATA));
                OpenFile(file, buffer, bytes);
            } else {
                *request->destination = nullptr;
                file = nullptr;
                request = ((MdlmModelRead *)(((SHEN_BYTE *)(request)) + g_modelReadStride));
            }
        }
        if (previousBuffer)
            *previousRequest->destination = PAKF_ReadCharacterModel((PakChunkHeader *)previousBuffer, request->filename);
    }
    for (index = 0; index < g_modelReadCount; ++index) {
        request = ((MdlmModelRead *)(((SHEN_BYTE *)(request)) - g_modelReadStride));
        ReleaseSceneTransient(request);
    }
    g_modelReadCount = 0;
    g_modelReadFirst = nullptr;
}
#if defined(SHENMUE_S1_SHC)
#undef ModelReadAt
#endif
#endif

#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)

void MDLM_ParseDefinition(Task *task, SceneTokenArgument *arguments, uint32_t entry) {
#else

void MDLM_ParseDefinition(Task *task, SceneTokenArgument *arguments, int32_t unused, uint32_t entry) {
#endif
    MdlmTaskData *const work = ((MdlmTaskData *)(HLib_GetTaskDataForTask(task)));
    PackSlot *pack;
#if SHENMUE_IS_DEMO
    char qualifiedName[256];
#endif
    if (PACK_IsCharacterParseActive())
        pack = PACK_GetActiveReader();
    else
        pack = nullptr;
#if SHENMUE_IS_DEMO
    if (pack) {
        MDLM_QualifyPackName(qualifiedName, arguments[0].value.string, pack);
        arguments[0].value.string = qualifiedName;
    }
#endif
    {
MdlmRecord *const record = MDLM_GetRecord(task, arguments[0].value.string);
    if (record->imageCount > 0)
        return;
    {
    const uint32_t *cursor;
    const uint32_t *end;
    int32_t imageCount = 0;
    int32_t mode = 1;
    int32_t available = 0;
    SceneToken token;
    char directory[32];
    int32_t index;
    cursor = (++arguments)->source + 1;
    end = cursor + arguments->value.integer;
    while (cursor < end) {
        cursor = CHRD_DecodeToken(&token, kImageDefinitionTokens, cursor);
        switch (token.index) {
        case 0:
            ++imageCount;
            break;
        case 1:
        case 4:
            mode = 0;
            for (index = 0; index < token.count; ++index) {
                switch (token.arguments[index].type) {
                case SceneInteger:
                    if (token.arguments[index].value.integer == entry) {
                        mode = 1;
                        available = 1;
                    }
                    break;
                case SceneNumber:
                    if (token.arguments[index].value.number == ((float)((int32_t)(entry)))) {
                        available = 1;
                        mode = 1;
                    }
                    break;
                }
            }
            break;
        case 2:
            available = 1;
            mode = 1;
            for (index = 0; index < token.count; ++index) {
                switch (token.arguments[index].type) {
                case SceneInteger:
                    if (token.arguments[index].value.integer == entry) {
                        mode = 0;
                        available = 0;
                    }
                    break;
                case SceneNumber:
                    if (token.arguments[index].value.number == ((float)((int32_t)(entry)))) {
                        available = 0;
                        mode = 0;
                    }
                    break;
                }
            }
            break;
        case 3:
            mode = 2;
            break;
        }
    }
    if (!imageCount)
        return;
    if (available)
        mode = 1;
    cursor = arguments->source + 1;
    record->imageCount = imageCount;
    record->images = ((MdlmImageEntry *)(HLib_AllocHeapMemBlock(imageCount * sizeof(MdlmImageEntry), SHEN_NAME_VALUE(MODEL_IMAGE_RECORDS))));
#if SHENMUE_IS_S1
    record->pack = pack;
#endif
    {
    int32_t count = 0;
    for (; count < imageCount; ++count) {
        int32_t selector;
        int32_t insertion;
        cursor = CHRD_DecodeToken(&token, kImageDefinitionTokens, cursor);
        selector = ((int32_t)(token.arguments[0].value.number));
        insertion = 0;
        while (insertion < count && record->images[insertion].selector < selector)
            ++insertion;
        for (index = count; index > insertion; --index)
            record->images[index] = record->images[index - 1];
        record->images[insertion].selector = selector;
        {
        const char *const name = token.arguments[1].value.string;

        if (name[0] == '@') {
            record->images[insertion].imageName = MDLM_StoreName(work, name + 1);
            sprintf(directory, "scene/%02d/model/chara", g_sceneId);
        } else if (name[0] == '$') {
            const shen_name area = g_areaId;
            record->images[insertion].imageName = MDLM_StoreName(work, name + 1);
            sprintf(directory, "scene/%02d/%c%c%c%c", g_sceneId, ((const char *)&(area))[0], ((const char *)&(area))[1], ((const char *)&(area))[2], ((const char *)&(area))[3]);
        } else {
            record->images[insertion].imageName = MDLM_StoreName(work, name);
            if (name[3] == '_' && name[4] == 'U' && (name[5] == 'L' || name[5] == 'R') && name[6] == '.')
                sprintf(directory, "scene/%02d/model/hand", g_sceneId);
            else
                sprintf(directory, "scene/%02d/model/chara", g_sceneId);
        }
        switch (mode) {
        case 1:
#if SHENMUE_IS_S1
            record->images[insertion].model = FindBuiltInCharacterModel(record->images[insertion].imageName);
            if (!record->images[insertion].model) {
                if (!pack) {
                    record->images[insertion].model = nullptr;
                    MDLM_QueueModelPreload(&record->images[insertion].model, directory, record->images[insertion].imageName);
                } else {
                    record->images[insertion].model = PACK_FindCharacterModel(pack, record->images[insertion].imageName);
                }
            }
#else
            record->images[insertion].pack = pack;
            record->images[insertion].model =
                pack ? PACK_FindModel(pack, record->images[insertion].imageName) : PAKF_LoadCharacterModel(directory, record->images[insertion].imageName);
#endif
            break;
        case 0:
        case 2:
            record->images[insertion].model = nullptr;
#if SHENMUE_IS_DEMO
            record->images[insertion].pack = nullptr;
#endif
            break;
        }
    }
    }
    }
}

}
}
