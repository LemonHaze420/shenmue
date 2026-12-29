#include "shenmue_dc.h"
#include "s1/character_models_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

int32_t g_persistentCharacterModelCount = 0;
PersistentCharacterModel *g_persistentCharacterModels = nullptr;
PakFileHeader *g_persistentCharacterPakData = nullptr;
int32_t *g_persistentCharacterTextureIds = nullptr;

#endif
