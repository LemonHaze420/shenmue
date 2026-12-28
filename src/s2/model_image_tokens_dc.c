#include "s2/model_image_tokens_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
const char *modelImageDefinitionTokens[6] = {"Image", "Avail", "NotAvail", "Dynamic", "Avail_Ext", 0};
const char modelCharacterDirectoryFormat[23] = "scene/%02d/model/chara";
const char modelSceneDirectoryFormat[20] = "scene/%02d/%c%c%c%c";
const char modelHandDirectoryFormat[22] = "scene/%02d/model/hand";
const char *modelImageAnimationTokens[5] = {"Num", "Loop", "Wait", "Kind", 0};
const char modelImageModeNone[5] = "NONE";
const char modelImageModeRepeat[7] = "REPEAT";
const char *modelRigNames[21] = {"AKI", "BIG", "CHA", "DEB", "KKO", "GEN", "IWA", "JIJ", "KOD", "KOK", "OHS",
    "REN", "SYP", "YKI", "YUA", "SIN", "CAT", "YAG", "DOG", "PNW", "KCT"};
#endif
