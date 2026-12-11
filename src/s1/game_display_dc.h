#if !defined(__cplusplus) && !defined(SHENMUE_S1_GAME_DISPLAY_DC_HPP)
#define SHENMUE_S1_GAME_DISPLAY_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_S1
extern int32_t g_bShouldDraw;
#endif

#define COMPONENT_GAME ((shen_name)(SHEN_NAME4('G', 'A', 'M', 'E')))
enum { kGameDisplayCapacity = 64 };
struct GameDisplayEntry {
    Vector3 position;
    Mt5Object *node;
    float opacity;
    Vector3 scale;
};
struct GameDisplayWork {
    Mt5Object *model;
    int32_t count;
    int32_t baseNode;
    Vector3 digitStep;
    int32_t maximum;
    int32_t decimalShift;
    uint32_t retained20;
    GameDisplayEntry entries[kGameDisplayCapacity];
};





void GAME_Draw(void *parameter);
void GAME_Callback(Character *character, void *payload);
void GAME_Allocate(Character *character);
void GAME_Disable(Character *character);
void GAME_StageNode(GameDisplayWork *work, int32_t kind, const Vector3 *position, float opacity, const Vector3 *scale);
void GAME_StageCharacterNode(Character *character, int32_t kind, const Vector3 *position, float opacity, const Vector3 *scale);
void GAME_StageNumericDisplay(GameDisplayWork *work, uint32_t value, const Vector3 *origin, float opacity, const Vector3 *scale);

#endif

#endif
