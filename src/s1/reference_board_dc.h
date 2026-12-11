#if !defined(__cplusplus) && !defined(SHENMUE_S1_REFERENCE_BOARD_DC_HPP)
#define SHENMUE_S1_REFERENCE_BOARD_DC_HPP

#include "shenmue_dc.h"

#include "s1/task/char_dc.h"

#define COMPONENT_REFB ((shen_name)(SHEN_NAME4('R', 'E', 'F', 'B')))

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct ReferenceBoardWork {
    CharacterPoseCallback figurePose;
    Vector4 colour;
    int32_t mode;
    int32_t active;
};

extern uint32_t g_refBoardActive;
extern Vector4 g_refBoardDefaultColour;
extern Vector3 g_refBoardSavedDirection;
extern Vector4 g_refBoardSavedColour;

void REFB_Initialize();
void REFB_SetEnabled(uint32_t enabled);
void REFB_SetMode(Character *character, int32_t mode);
void REFB_SetDefaultColour(const Vector4 *colour);
void REFB_SetColour(Character *character, const Vector4 *colour);
int32_t REFB_GetDefaultColour(Vector4 *colour);
int32_t REFB_GetColour(Character *character, Vector4 *colour);
void REFB_AimLight(Character *character, ReferenceBoardWork *work, uint32_t light);
void REFB_RestoreLight(uint32_t light);
void REFB_FigurePose(Character *character);
void REFB_Callback(Character *character, void *payload);
void REFB_Allocate(Character *character, int32_t mode);
int32_t CONV_HasParticipant(Character *character);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
struct ReferenceBoardWork {
    CharacterPoseCallback figurePose;
    float retained04;
    Vector3 colour;
    int32_t sector;
    int32_t mode;
    int32_t type;
    int32_t angle;
    uint32_t status;
    float radius;
};

extern uint32_t g_refBoardActive;
extern Vector4 g_refBoardDefaultColour;
extern int32_t g_refBoardDefaultType;
extern int32_t g_refBoardDefaultAngle;
void REFB_Allocate(Character *character, int32_t mode);
void REFB_Initialize();
void REFB_SetMode(Character *character, int32_t mode);
void REFB_SetColour(Character *character, const Vector4 *colour);
void SetRefBoardValues(Character *character, int32_t type, int32_t angle);
void Script_SetRefBoardValues(ScenarioContext *context, void *parameters);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
extern Vector3 g_refBoardSavedDirection;
extern Vector4 g_refBoardSavedColour;
void REFB_RestoreLight(uint32_t light);
void REFB_Callback(Character *character, void *payload);
void REFB_FigurePose(Character *character);
void REFB_AimLight(Character *character, ReferenceBoardWork *work, uint32_t light);
void REFB_AimOrbitLight(Vector3 *position, const Vector3 *eye, int32_t angle, uint32_t light);
int32_t CONV_HasParticipant(Character *character);
void REFB_SetEnabled(uint32_t enabled);
void REFB_SetDefaultColour(const Vector4 *colour);

#endif

#endif
