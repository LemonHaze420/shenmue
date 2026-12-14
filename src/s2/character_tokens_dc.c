#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *characterEntryTokens[4] = {"Flags", "Group", "CommonMotionWork", 0};
#endif
const char displayFlag[5] = "DISP";
const char killFlag[5] = "KILL";
const char mapEventFlag[6] = "MAPEV";
const char noMapEventFlag[8] = "NOMAPEV";
const char noClipperFlag[10] = "NOCLIPPER";
const char noImageModuleFlag[12] = "NOIMGMODULE";
const char sleepFlag[6] = "SLEEP";
const char notMirroredFlag[12] = "NOTMIRRORED";
const char *characterComponentTokens[] = {"Player", "Image", "Entry", "Flags", "Coli", "Human", "Object", "Party", "Face", "Hand", "Item", "Range", "ColiOff",
    "LineWalk", "ForkLift", "MotClip", "Shadow", "ShadowOff", "Book", "KeysRing", "Fight", "Group", "MotOnly", "CasetteDeck", "CasetteTape", "Handcuffs",
    "Cloth", "TinyMot", "Tel", "Step", "Walk3D", "CommonMotionWork", "FootMark", "RefBoard", "Osage", "Knife", "TParty", "Trans", "Vehicle", "Bone",
    "DummyChara", "Bicycle", "Patrol", "Vender", "LowQuality", "DesignOK", "Clock", "ProjectionTrans", "TailLamp", "TinyGame", "Calendar", "CutMvShadow",
    "ObjBlur", "ForceTrans",
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    "ColiOn",
#endif
    0};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *characterEntryTokens[4] = {"Flags", "Group", "CommonMotionWork", 0};
const char clothOff[4] = "OFF";
const char leftHandModel[11] = "RYO_TL.MT7";
const char rightHandModel[11] = "RYO_TR.MT7";
const char noMotionClip[5] = "NONE";
const char lowPriority[4] = "LOW";
const char highPriority[5] = "HIGH";
#else
const char characterBlurModel[10] = "RYO_B.MT7";
const char clothOff[4] = "OFF";
const char leftHandModel[11] = "RYO_TL.MT7";
const char rightHandModel[11] = "RYO_TR.MT7";
const char highPriority[5] = "HIGH";
const char lowPriority[4] = "LOW";
#endif
const char *characterTableTokens[5] = {"Character", "DefImage", "LocalPos", "PreLoad", 0};
#endif
