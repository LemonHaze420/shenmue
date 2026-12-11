#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_VF_STAGE_UTILS_DC_HPP)
#define SHENMUE_S1_TASK_VF_STAGE_UTILS_DC_HPP
#include "shenmue_dc.h"
#include "s1/task/vf_setup_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
typedef int32_t VFStageIndex;
struct VFStageObjectShape {
    uint32_t type;
    float values[6];
};
#define VFSAW_U u.
#define VFSAW_U1 u1.
#define VFSAW_U2 u2.
#define VFSAW_U3 u3.
struct VFStageAnimationWork {
    union {
        uint8_t index;
        uint8_t state;
    } u;
    uint8_t boneId;
    SHEN_BYTE retained02[2];
    Vector3 position;
    Vector3i rotation;
    union {
        uint32_t flags;
        uint32_t entityFlags;
    } u1;
    union {
        int32_t shapeCount;
        int32_t entryCount;
    } u2;
    union {
        VFStageObjectShape shapes[3];
        VFStageObjectShape entries[3];
    } u3;
    uint8_t hitGuardStrength;
    uint8_t hitReactionGuardType;
    int16_t hitParameter;
    int32_t animatedNodeCount;
    const int16_t *animatedNodeKinds;
    uint32_t frameRate;
    int32_t startFrame;
    uint32_t maximumFrame;
    const int32_t *keyframeData;
    uint32_t reactionSoundCommand;
    uint32_t hitReactionSoundCommand;
    int32_t landingSoundCommand;
    uint32_t soundCommand;
    float groundOffset;
    float timeScale;
    uint32_t rotationAmount;
    int32_t axisRotateStep;
};
typedef struct VFStageKeyframe {
    int32_t frame;
    float value;
} VFStageKeyframe;
typedef struct VFStageObjectKeyframeChannel {
    const int32_t *keys;
    int16_t cursor;
    int16_t count;
} VFStageObjectKeyframeChannel;
struct VFStageObjectKeyframeCursor {
    Mt5Object *node;
    VFStageObjectKeyframeChannel channels[6];
};
typedef VFStageAnimationWork VOBJ;
#define VFSO_U u.
#define VFSO_U1 u1.
#define VFSO_U10 u10.
#define VFSO_U11 u11.
#define VFSO_U12 u12.
#define VFSO_U2 u2.
#define VFSO_U3 u3.
#define VFSO_U4 u4.
#define VFSO_U5 u5.
#define VFSO_U6 u6.
#define VFSO_U7_U u7.u.
#define VFSO_U8 u8.
#define VFSO_U9 u9.
struct VFStageObject {
    union {
        uint8_t index;
        uint8_t objectIndex;
    } u;
    union {
        uint8_t mode;
        uint8_t state;
    } u1;
    SHEN_BYTE retained02[2];
    union {
        VFStageAnimationWork *definition;
        VOBJ *object;
    } u2;
    uint32_t flags;
    union {
        uint32_t controlFlags;
        uint32_t stateFlags;
    } u3;
    union {
        uint32_t retained10;
        int32_t contactSlotMask;
    } u4;
    union {
        uint32_t retained14;
        int32_t environmentFlags;
    } u5;
    Vector3 position;
    Vector3i rotation;
    union {
        int32_t cachedRotation;
        int32_t field38;
    } u6;
    union {
        SHEN_BYTE retained34[8];
        struct {
            float velocityX;
            float velocityY;
        } u;
    } u7;
    union {
        Vector3 velocity;
        Vector3 localVelocity;
    } u8;
    union {
        Vector3 acceleration;
        Vector3i angle;
    } u9;
    union {
        Character *currentCharacter;
        Character *otherCharacter;
    } u10;
    Character *otherCharacter2;
    union {
        Character *secondaryCharacter;
        Character *linkedObject;
    } u11;
    uint32_t savedCollisionFlags;
    union {
        Character *hitCharacter;
        Character *character;
    } u12;
    VFStageObjectShape worldShapes[3];
    int32_t frameIndex;
    VFStageObjectKeyframeCursor *keyframeCursors;
    VFStageObject *next;
};







extern VFStageAnimationWork *g_vfStageAnimationSlots[8];
extern VFStageObject *g_vfStageObjectsByIndex[20];
extern VFStageObject *g_vfStageObjects;
extern float g_vfStageObjectMaximumDistanceSquared;
void vfInitializeStageObjects();
void vfAdvanceStageObject(VFStageObject *object);
void vfResetStageObjectAcceleration(VFStageObject *object);
void vfSetStageObjectHit(int32_t index, Character *character);
void vfSetStageObjectVelocity(int32_t index, float x, float y, float z);
#else
typedef int16_t VFStageIndex;
#endif
void vfSetStageAnimationIndex(VFStageIndex index, int8_t value);
#if SHENMUE_IS_DEMO
void vfSetupVOBJFromDYNA(VFStageIndex index, const shen_name *name, int32_t nodeCount, const int32_t *nodeKinds, uint32_t frameRate, int32_t startFrame,
    uint32_t maximumFrame, uint32_t soundCommand);
#else
void vfSetupVOBJFromDYNA(VFStageIndex index, const shen_name *name, int32_t nodeCount, const int16_t *nodeKinds, uint32_t frameRate, int32_t startFrame,
    uint32_t maximumFrame, uint32_t soundCommand);
#endif
void vfAddStageObjectShape(VFStageIndex index, uint32_t flags, const VFStageObjectShape *shape);
void vfSetStageObjectReaction(VFStageIndex index, int8_t strength, int8_t type, int16_t parameter, int32_t sound);
#if SHENMUE_IS_S1
void vfSetStageObjectResponse(
    VFStageIndex index, int32_t sound, uint32_t axisStep, int32_t flags, int32_t timeScale, uint32_t rotation, float groundOffset, float response);
#else
void vfSetStageObjectResponse(int16_t index, int32_t sound, uint32_t flags, int32_t axisStep, int32_t rotation, float response, float groundOffset);
#endif
void vfSetStageObjectAttachment(VFStageIndex index, int8_t bone, const Vector3 *position, const Vector3i *rotation);
void vfSetStageAnimationFlags(VFStageIndex index, uint32_t flags);
#if SHENMUE_IS_S1
void vfCreateStageObject(VFStageIndex index, Character *character, int32_t animation);
#else
void vfCreateStageObject(VFStageIndex index, Character *character, int16_t animation);
#endif
void vfAssignStageObjectByChara(VFStageIndex index, Character *character, uint32_t flags);
void vfSetStageObjectPosition(VFStageIndex index, float x, float y, float z);
void vfSetStageObjectRotation(VFStageIndex index, uint32_t x, uint32_t y, uint32_t z);
void vfSetStageObjectFlags(VFStageIndex index, uint32_t flags);
void vfSetStageObjectControlFlags(VFStageIndex index, uint32_t flags);
void vfUpdateAdvanceAllStageObjects();
uint32_t vfStageObjectHasCharacterContact(VFStageIndex index, Character *character);
uint32_t vfStageObjectHasSlotContact(VFStageIndex index, int32_t slot);

#endif

#endif
