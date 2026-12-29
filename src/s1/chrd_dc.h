#if !defined(__cplusplus) && !defined(SHENMUE_S1_CHRD_DC_HPP)
#define SHENMUE_S1_CHRD_DC_HPP

#include "shenmue_dc.h"
#include "s1/chrd_base_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"

struct CharacterEntryDefinition {
    uint32_t flags;
    SceneToken characterFlags;
    SceneToken group;
    SceneToken commonMotion;
#if SHENMUE_IS_DEMO
    CharacterNodePrefix transform;
#else
    CharacterIdTransform transform;
#endif
};


#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_CHRD_OWNER)
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterDefinitionTokens[] = {"Player", "Image", "Entry", "Flags", "Coli", "Human", "Object", "Party", "Face", "Hand",
    "Item", "Range", "ColiOff", "LineWalk", "ForkLift", "MotClip", "Shadow", "ShadowOff", "Book", "KeysRing", "Fight", "Group", "MotOnly", "CasetteDeck",
    "CasetteTape", "Handcuffs", "Cloth", "TinyMot", "Tel", "Step", "Walk3D", "CommonMotionWork", "FootMark", "RefBoard", "Osage", "Knife", "TParty", "Trans",
    "Vehicle", "Bone", "DummyChara", "Bicycle", "Patrol", "Vender", "LowQuality", "DesignOK", "Clock", "ProjectionTrans", "TailLamp", "TinyGame", "Calendar",
#if SHENMUE_IS_S1
    "CutMvShadow",
#endif
    nullptr};
enum { kCharacterDefinitionTokenCount = sizeof(kCharacterDefinitionTokens) / sizeof(kCharacterDefinitionTokens[0]) - 1 };
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterEntryTokens[] = {"Flags", "Group", "CommonMotionWork", nullptr};
#endif
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_CHRD_SHADOW_OWNER)
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterShadowTokens[] = {"Image", "Mode", "Position", "Scale", "Yang", "Height", nullptr};
#endif
#if SHENMUE_IS_DEMO
#define COMPONENT_IMGM ((shen_name)(SHEN_NAME4('I', 'M', 'G', 'M')))
#define COMPONENT_MEVW ((shen_name)(SHEN_NAME4('M', 'E', 'V', 'W')))
#endif
#if SHENMUE_IS_DEMO
CharacterNodePrefix *CHRD_GetLocalPosition(int16_t index);
int32_t CHRD_GetTransformIndex(const CharacterNodePrefix *node);
#else
CharacterIdTransform *CHRD_GetLocalPosition(int32_t index);
int32_t CHRD_GetTransformIndex(const CharacterNode *node);
#endif
int32_t CHRD_ParseEntry(CharacterEntryDefinition *definition, const SceneTokenArgument *arguments, int32_t count, uint32_t entry);
void CHRD_ApplyCharacterFlags(Character *character, const SceneTokenArgument *arguments, int32_t count);
void CHRD_ApplyShadow(Character *character, const SceneTokenArgument *arguments, int32_t count);
void *CHRD_FindCachedShadowModel(const char *filename);
void *CHRD_LoadShadowModel(const char *name);
void CHAR_SetShadowPosition(Character *character, const Vector3 *position);
void CHAR_SetShadowScale(Character *character, const Vector3 *scale);
void CHAR_SetShadowYaw(Character *character, int32_t yaw);
void CHAR_SetShadowMode(Character *character, int32_t mode);
void CHAR_SetShadowHeight(Character *character, float height);
void CHAR_SetStoredShadowHeightEnabled(Character *character, int32_t enabled);
void CHRD_InitializeMapChunk(const shen_name *tag, uint32_t entry);

#endif

#endif
