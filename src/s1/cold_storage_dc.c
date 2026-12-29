#include "shenmue_dc.h"
#include "s1/cold_storage_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/file_loader_dc.h"
#include "s1/font_dc.h"
#include "s1/hlib_dc.h"
#include <string.h>
void *AllocateColdStorageAsset(ColdStorageAsset asset, int32_t fromEnd, shen_name token);

#define COLD_STORAGE_ASSET(name) name

void AllocFONTs() {
    const shen_name fontName = SHEN_NAME4('F', 'O', 'N', 'T');
    FontStorage *const font = ((FontStorage *)(HLib_AllocHeapMemBlock(sizeof(FontStorage), SHEN_NAME_VALUE(fontName))));
    HLib_KeepMemBlockOnReset(font);
    g_pFont = font;
    memset(font->kanjiName, 0, sizeof(font->kanjiName));
    memset(font->kanaName, 0, sizeof(font->kanaName));
    memset(font->ryoName, 0, sizeof(font->ryoName));
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !SHENMUE_S1_DC_WESTERN
    memset(font->japaneseRyoName, 0, sizeof(font->japaneseRyoName));
#endif
    font->kana = AllocateColdStorageAsset(COLD_STORAGE_ASSET(KanaFont), 0, fontName);
    strcpy(((FontStorage *)(g_pFont))->kanaName, "DC_KANA.FON");
    font->kanji = AllocateColdStorageAsset(COLD_STORAGE_ASSET(KanjiFont), 0, fontName);
    strcpy(((FontStorage *)(g_pFont))->kanjiName, "DC_KANJI.FON");
    font->ryo = AllocateColdStorageAsset(COLD_STORAGE_ASSET(RyoFont), 0, fontName);
    strcpy(((FontStorage *)(g_pFont))->ryoName, "RYOU.FON");
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !SHENMUE_S1_DC_WESTERN
    font->japaneseRyo = AllocateColdStorageAsset(COLD_STORAGE_ASSET(JapaneseRyoFont), 0, fontName);
    strcpy(((FontStorage *)(g_pFont))->japaneseRyoName, "RYOU_JPN.FON");
#endif
}

void LoadFont(const char *name) {
    FontStorage *const *const font = ((FontStorage *const *)(&g_pFont));
    if (!strlen((*font)->kanjiName) || SIMM_CompareNames(name, (*font)->kanjiName)) {
        shenLoadFile("/font", name, (*font)->kanji, 0x55c46);
        strcpy((*font)->kanjiName, name);
    }
}

#if defined(SHENMUE_S1_SHC)
void LoadRyoFont(const char *name) {
    FontStorage *const *const font = ((FontStorage *const *)(&g_pFont));
    if (!strlen((*font)->ryoName) || SIMM_CompareNames(name, (*font)->ryoName)) {
        shenLoadFile("/font", name, (*font)->ryo, 0x55c46);
        strcpy((*font)->ryoName, name);
    }
}
#endif

void LoadKanaFont(const char *name) {
    FontStorage *const *const font = ((FontStorage *const *)(&g_pFont));
    if (!strlen((*font)->kanaName) || SIMM_CompareNames(name, (*font)->kanaName)) {
        shenLoadFile("/font", name, (*font)->kana, 0x1e20);
        strcpy((*font)->kanaName, name);
    }
}

#if defined(SHENMUE_S1_SHC)
char *GetKanjiFontName() {
    return ((FontStorage *)g_pFont)->kanjiName;
}

char *GetRyoFontName() {
    return ((FontStorage *)g_pFont)->ryoName;
}

char *GetKanaFontName() {
    return ((FontStorage *)g_pFont)->kanaName;
}
#endif

#endif
