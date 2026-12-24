#include "shenmue_dc.h"
#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/sdk_dc.h"
#include "s1/hlib_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"

#include <string.h>

void MT5_InitializeNodeBindings_Mt5Object_int32_t(Mt5Object *node, int32_t textureCount) {
    if (node->mesh) {
        if (textureCount)
            PrepareTexturedModel(node->mesh);
        else
            PrepareUntexturedModel(node->mesh, nullptr, nullptr);
    }
    if (node->child)
        MT5_InitializeNodeBindings_Mt5Object_int32_t(node->child, textureCount);
    if (node->sibling)
        MT5_InitializeNodeBindings_Mt5Object_int32_t(node->sibling, textureCount);
    node->attachment = nullptr;
}

void MT5_InitializeModelBindings(Mt5Object *node, void *textures, int32_t textureCount) {
    if (textureCount)
        SetModelTextureIds(textures, textureCount);
    MT5_InitializeNodeBindings_Mt5Object_int32_t(node, textureCount);
}

PackModel *PAKF_Mallocs(PakChunkHeader *chunk, int32_t *textureIds, int32_t shrink) {
    PackModel *model;
    Mt5Object *node = nullptr;
    void *textures = textureIds;
    int32_t textureCount;
    PakChunkHeader *textureData;
    PakChunkHeader *cursor = chunk;
    for (;;) {
        switch (cursor->tag) {
        case MT5_HRCM:
            node = ((Mt5Object *)(((SHEN_BYTE *)(chunk)) + ((const uint32_t *)(cursor))[2]));
            break;
        case MT5_TEXD:
            textureData = cursor;
            textureCount = ((int32_t *)(cursor))[2];
            break;
        case MT5_TEXL:
            textures = ((SHEN_BYTE *)(chunk)) + ((const uint32_t *)(cursor))[2];
            break;
        case MT5_PTRL: {
            int32_t index;
            const int32_t count = ((const int32_t *)(cursor))[2];
            const uint32_t *offset = ((const uint32_t *)(cursor)) + 3;
            for (index = 0; index < count; ++index, ++offset) {
                uint32_t *const field = ((uint32_t *)(((SHEN_BYTE *)(chunk)) + *offset));
                if (*field)
                    *field += ((uint32_t)(chunk));
            }
            break;
        }
        case MT5_NAME:
            break;
        }
        if (cursor->tag == MT5_PTRL) {
            MT5_InitializeModelBindings(node, textures, textureCount);
            break;
        }
        cursor = ((PakChunkHeader *)(((SHEN_BYTE *)(cursor)) + cursor->size));
    }
    if (shrink && textureData)
        HLib_ShrinkMemBlock(chunk, ((SHEN_BYTE *)(textureData)) - ((SHEN_BYTE *)(chunk)));
    if (textureIds) {
        const uint32_t size = ((uint32_t)(textureCount)) * sizeof(int32_t);
        model = ((PackModel *)(HLib_AllocHeapMemBlock(size + sizeof(PackModel), MT5_MAI)));
        if (textureCount)
            memcpy(model + 1, textureIds, size);
    } else {
        model = ((PackModel *)(HLib_AllocHeapMemBlock(sizeof(PackModel), MT5_MAI)));
    }
    model->characterType = 0;
    model->pakf = chunk;
    model->model = node;
    model->textureCount = textureCount;
    return model;
}

PackModel *PAKF_ReadStandalone(PakChunkHeader *chunk) {
    void *textures;
    Mt5Object *node = nullptr;
    PakChunkHeader *textureData;
    int32_t textureIds[1536];
    int32_t textureCount;
    PakChunkHeader *cursor = chunk;
    for (;;) {
        switch (cursor->tag) {
        case MT5_HRCM:
            node = ((Mt5Object *)(((SHEN_BYTE *)(chunk)) + ((const uint32_t *)(cursor))[2]));
            break;
        case MT5_TEXD:
            textureData = cursor;
            textureCount = ((int32_t *)(cursor))[2];
            break;
        case MT5_TEXN: {
            int32_t index;
            int32_t *textureId = textureIds;
            PakChunkHeader *texture = cursor;
            for (index = 0; index < textureCount; ++index) {
                cursor = texture;
                *textureId++ = LoadTEXN(texture);
                texture = ((PakChunkHeader *)(((SHEN_BYTE *)(cursor)) + cursor->size));
            }
            break;
        }
        case MT5_TEXL:
            textures = ((SHEN_BYTE *)(chunk)) + ((const uint32_t *)(cursor))[2];
            break;
        case MT5_PTRL: {
            int32_t index;
            const int32_t count = ((const int32_t *)(cursor))[2];
            const uint32_t *offset = ((const uint32_t *)(cursor)) + 3;
            for (index = 0; index < count; ++index, ++offset) {
                uint32_t *const field = ((uint32_t *)(((SHEN_BYTE *)(chunk)) + *offset));
                if (*field)
                    *field += ((uint32_t)(chunk));
            }
            break;
        }
        }
        if (cursor->tag == MT5_PTRL) {
            MT5_InitializeModelBindings(node, textures, textureCount);
            break;
        }
        cursor = ((PakChunkHeader *)(((SHEN_BYTE *)(cursor)) + cursor->size));
    }
    if (textureData)
        HLib_ShrinkMemBlock(chunk, ((SHEN_BYTE *)(textureData)) - ((SHEN_BYTE *)(chunk)));
    {
        PackModel *const model = ((PackModel *)(HLib_AllocHeapMemBlock(textureCount * 4 + sizeof(PackModel), MT5_MAI)));
        model->characterType = 0;
        model->pakf = chunk;
        model->model = node;
        model->textureCount = textureCount;
        if (textureCount)
            memcpy(model + 1, textureIds, textureCount * 4);
        return model;
    }
}

Mt5Object *PAKF_CloneModelRoot(PackModel *model) {
    return MT5_CloneInstance(((Mt5Object *)(model->model)));
}

void PAKF_SetModelName_char(PackModel *model, const char *name) {
    if (!model)
        return;
    {
const Mt5Object *const node = ((const Mt5Object *)(model->model));
    if (node && node->kind > kModelCharacterTypeBase - 1)
        model->characterType = node->kind - kModelCharacterTypeBase;
    else
        model->characterType = PAKF_GetCharacterType(name);

}
}

PackModel *PAKF_ReadCharacterModel(PakChunkHeader *data, const char *name) {
    PackModel *model = PAKF_ReadStandalone(data);
    PAKF_SetModelName_char(model, name);
    return model;
}

PackModel *PAKF_LoadCharacterModel(const char *directory, const char *filename) {
    return PAKF_ReadCharacterModel(((PakChunkHeader *)(ReadFile(directory, filename, MT5_MODEL))), filename);
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_DEMO)
const ModelCharacterType kModelCharacterTypes[] = {{"ANA", 0}, {"BAT", 0}, {"BGM", 0}, {"BIB", 0}, {"BIK", 0}, {"BLC", 0}, {"BOX", 0},
    {"BXB", 0}, {"FRK", 0}, {"JIM", 0}, {"KEB", 0}, {"M02", 0}, {"MEA", 0}, {"S01", 0}, {"S02", 0}, {"S03", 0}, {"S04", 0}, {"S05", 0}, {"S06", 0}, {"S07", 0},
    {"S08", 0}, {"S09", 0}, {"S10", 0}, {"SAG", 0}, {"SAI", 0}, {"SAK", 0}, {"SIZ", 0}, {"SMM", 0}, {"SOU", 0}, {"SYD", 0}, {"TAT", 0}, {"UHO", 0}, {"X04", 0},
    {"X14", 0}, {"X15", 0}, {"X20", 0}, {"X31", 0}, {"X41", 0}, {"X42", 0}, {"X43", 0}, {"X44", 0}, {"X45", 0}, {"X46", 0}, {"X47", 0}, {"X48", 0}, {"X49", 0},
    {"TOG", 1}, {"CAT", 16}, {"CT2", 16}, {"CT3", 16}, {"CT4", 16}, {"CHA", 2}, {"CLJ", 3}, {"KBO", 3}, {"X02", 3}, {"X16", 3}, {"X17", 3}, {"X34", 3},
    {"DG1", 18}, {"C01", 4}, {"C02", 4}, {"C03", 4}, {"C04", 4}, {"C05", 4}, {"C06", 4}, {"C07", 4}, {"C08", 4}, {"C09", 4}, {"F04", 4}, {"JKA", 4}, {"KAL", 4},
    {"KAN", 4}, {"M05", 4}, {"RES", 4}, {"SET", 4}, {"WHO", 4}, {"X35", 4}, {"GIB", 5}, {"GIW", 5}, {"JNC", 5}, {"M04", 5}, {"BGW", 7}, {"BOM", 7}, {"CHE", 7},
    {"CHU", 7}, {"CMB", 7}, {"F03", 7}, {"FUO", 7}, {"INE", 7}, {"JPA", 7}, {"KAP", 7}, {"KEK", 7}, {"KEM", 7}, {"M03", 7}, {"MUK", 7}, {"RYW", 7}, {"SNN", 7},
    {"SYA", 7}, {"SYG", 7}, {"SYK", 7}, {"TEN", 7}, {"TOJ", 7}, {"TOR", 7}, {"WAP", 7}, {"X03", 7}, {"X09", 7}, {"X11", 7}, {"X13", 7}, {"X22", 7}, {"X23", 7},
    {"X24", 7}, {"X32", 7}, {"X50", 7}, {"YAN", 7}, {"YOP", 7}, {"CHG", 8}, {"RIC", 8}, {"X29", 8}, {"X60", 8}, {"X61", 8}, {"X62", 8}, {"X63", 8}, {"X64", 8},
    {"X65", 8}, {"X66", 8}, {"X67", 8}, {"X68", 8}, {"X69", 8}, {"001", 10}, {"ACS", 10}, {"AME", 10}, {"APA", 10}, {"AZS", 10}, {"BLA", 10}, {"BLB", 10},
    {"BUR", 10}, {"BUS", 10}, {"CHO", 10}, {"CHR", 10}, {"CMA", 10}, {"CMC", 10}, {"CYU", 10}, {"DE2", 10}, {"DEN", 10}, {"DES", 10}, {"DKY", 10}, {"FKJ", 10},
    {"FRT", 10}, {"FUK", 10}, {"GAT", 10}, {"GMT", 10}, {"HEO", 10}, {"HNN", 10}, {"HOR", 10}, {"IRI", 10}, {"IWA", 10}, {"JEA", 10}, {"KAI", 10}, {"KBN", 10},
    {"KES", 10}, {"KIM", 10}, {"KIN", 10}, {"KOE", 10}, {"KOK", 10}, {"KOO", 10}, {"KOU", 10}, {"KOW", 10}, {"KTT", 10}, {"KW1", 10}, {"KW2", 10}, {"KW3", 10},
    {"KW4", 10}, {"KW5", 10}, {"LLY", 10}, {"M01", 10}, {"MAA", 10}, {"MEY", 10}, {"MIR", 10}, {"MOU", 10}, {"NIA", 10}, {"NIB", 10}, {"NIN", 10}, {"NIY", 10},
    {"ONK", 10}, {"PAN", 10}, {"RAA", 10}, {"RAH", 10}, {"RIK", 10}, {"ROO", 10}, {"SAN", 10}, {"SCA", 10}, {"SYN", 10}, {"SYO", 10}, {"T01", 10}, {"T04", 10},
    {"TAO", 10}, {"TBB", 10}, {"TOB", 10}, {"TOK", 10}, {"TON", 10}, {"TOS", 10}, {"UGE", 10}, {"X01", 10}, {"X05", 10}, {"X06", 10}, {"X07", 10}, {"X10", 10},
    {"X12", 10}, {"X21", 10}, {"X30", 10}, {"X51", 10}, {"X52", 10}, {"X53", 10}, {"YOW", 10}, {"YUR", 10}, {"YUT", 10}, {"ZAK", 10}, {"ZAS", 10}, {"REN", 11},
    {"F01", 15}, {"HKY", 15}, {"KBY", 15}, {"MEI", 15}, {"RIM", 15}, {"SHE", 15}, {"SIN", 15}, {"ARI", 12}, {"CHJ", 12}, {"CHW", 12}, {"F02", 12}, {"FRB", 12},
    {"FRO", 12}, {"HID", 12}, {"HOB", 12}, {"HOS", 12}, {"HOU", 12}, {"HSA", 12}, {"HSB", 12}, {"JOJ", 12}, {"KAO", 12}, {"KYF", 12}, {"SHA", 12}, {"SHB", 12},
    {"SY2", 12}, {"SYE", 12}, {"SYP", 12}, {"WTE", 12}, {"X08", 12}, {"X18", 12}, {"X19", 12}, {"X25", 12}, {"X26", 12}, {"X27", 12}, {"X28", 12}, {"X33", 12},
    {"X40", 12}, {"YUA", 12}, {"YG1", 17}, {"YGT", 17}, {"KC1", 20}, {"xxx", 255}};
#endif
