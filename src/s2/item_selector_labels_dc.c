#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *const itemSelectorLabels[9] = {"\xa5\xbb\xa1\xbc\xa5\xd6", "\xc0\xdf\xc4\xea", "\xc1\xb4\xb5\xbb\xb4\xac\xca\xaa",
    "\xa5\xb3\xa5\xec\xa5\xaf\xa5\xb7\xa5\xe7\xa5\xf3", "\xa5\xa2\xa5\xeb\xa5\xd0\xa5\xe0", "\xa5\xde\xa5\xc3\xa5\xd7",
    "\xbc\xc1\xb2\xb0\xa5\xd1\xa5\xf3\xa5\xd5\xa5\xec\xa5\xc3\xa5\xc8", "\xb4\xac\xca\xaa", "\xa5\xde\xa5\xc3\xa5\xd7\xa5\xb8\xa5\xe3\xa5\xf3\xa5\xd7"};
#elif defined(SHENMUE_TARGET_S2_DC_JP_1001)
const char *const itemSelectorLabels[9] = {"\xb5\xad\xcf\xbf", "\xc0\xdf\xc4\xea", "\xc1\xb4\xb5\xbb\xb4\xac\xca\xaa",
    "\xa5\xb3\xa5\xec\xa5\xaf\xa5\xb7\xa5\xe7\xa5\xf3", "\xa5\xa2\xa5\xeb\xa5\xd0\xa5\xe0", "\xa5\xde\xa5\xc3\xa5\xd7",
    "\xbc\xc1\xb2\xb0", "\xb5\xbb\xbd\xf1", "\xa5\xde\xa5\xc3\xa5\xd7\xa5\xb8\xa5\xe3\xa5\xf3\xa5\xd7"};
#else
const char *const itemSelectorLabels[9] = {"Save", "Settings", "Moves Scroll", "Collection", "Album", "Maps", "Pawnshop Fliers", "Move Handbook", "Map Jamp"};
#if defined(SHENMUE_TARGET_S2_DC_EU)
static const char *const germanLabels[9] = {"Speicher", "Einst.", "Martial-Arts-Schrift", "Sammlung", "Album", "Karten", "Pfandhaushandzettel",
    "Technik-Handbuch", "Map Jamp"};
static const char *const frenchLabels[9] = {"Sauveg.", "Config.", "Mvmts d'Art Martiaux", "Collection", "Album", "Cartes", "Tract pr\xa5\xe1t. sur g.",
    "Manuscrit des mvnts", "Map Jamp"};
static const char *const spanishLabels[9] = {"Guardar", "Configu.", "Per. Artes Marciales", "Colecci\xa5\xe2n", "\xa5\xb5lbum", "Mapas",
    "Fol. casa de empe\xa5\xf3os", "Manual de movimientos", "Map Jamp"};
const char *const *const itemSelectorLanguages[4] = {itemSelectorLabels, germanLabels, frenchLabels, spanishLabels};
#endif
#endif
#endif
