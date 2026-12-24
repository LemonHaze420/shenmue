#if !defined(__cplusplus) && !defined(SHENMUE_S1_CHARACTER_MODELS_RETAIL_DC_HPP)
#define SHENMUE_S1_CHARACTER_MODELS_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"

#define MODEL_PERSISTENT ((shen_name)(SHEN_NAME4('P', 'M', 'D', 'L')))

struct PersistentCharacterModel {
    PackModel model;
    BuiltInModel *mesh;
    BuiltInModel savedMesh;
    char filename[16];
};




extern int32_t g_persistentCharacterModelCount;
extern PersistentCharacterModel *g_persistentCharacterModels;
extern PakFileHeader *g_persistentCharacterPakData;
extern int32_t *g_persistentCharacterTextureIds;
int32_t InitializeBuiltInCharacterModels();
void ReleaseBuiltInCharacterModels();
PackModel *FindBuiltInCharacterModel(const char *filename);
const char *FindBuiltInCharacterModelName(PackModel *model);
void RestoreRyoModelCacheName();

#endif

#endif
