#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *const itemSelectorLabels[9] = {"セーブ", "設定", "全技巻物",
    "コレクション", "アルバム", "マップ",
    "質屋パンフレット", "巻物", "マップジャンプ"};
#elif defined(SHENMUE_TARGET_S2_DC_JP_1001)
const char *const itemSelectorLabels[9] = {"記録", "設定", "全技巻物",
    "コレクション", "アルバム", "マップ",
    "質屋", "技書", "マップジャンプ"};
#else
const char *const itemSelectorLabels[9] = {"Save", "Settings", "Moves Scroll", "Collection", "Album", "Maps", "Pawnshop Fliers", "Move Handbook", "Map Jamp"};
#if defined(SHENMUE_TARGET_S2_DC_EU)
static const char *const germanLabels[9] = {"Speicher", "Einst.", "Martial-Arts-Schrift", "Sammlung", "Album", "Karten", "Pfandhaushandzettel",
    "Technik-Handbuch", "Map Jamp"};
static const char *const frenchLabels[9] = {"Sauveg.", "Config.", "Mvmts d'Art Martiaux", "Collection", "Album", "Cartes", "Tract prメt. sur g.",
    "Manuscrit des mvnts", "Map Jamp"};
static const char *const spanishLabels[9] = {"Guardar", "Configu.", "Per. Artes Marciales", "Colecciモn", "サlbum", "Mapas",
    "Fol. casa de empeンos", "Manual de movimientos", "Map Jamp"};
const char *const *const itemSelectorLanguages[4] = {itemSelectorLabels, germanLabels, frenchLabels, spanishLabels};
#endif
#endif
#endif
