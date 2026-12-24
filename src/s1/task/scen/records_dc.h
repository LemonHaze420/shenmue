#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCEN_RECORDS_DC_HPP)
#define SHENMUE_S1_TASK_SCEN_RECORDS_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/types_dc.h"
#include "common/math_dc.h"
#include "s1/fcv_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct ScenLipCue {
    int16_t viseme;
    uint16_t mode;
    uint16_t durationFrames;
    uint16_t retained06;
};

struct AnimatedMovementCurveWork {
    int32_t frame;
    FcvSplineReader channels[9];
};
struct AnimatedMovementSample {
    Vector3 position;
    Vector3i rotation;
    Vector3 root;
};


void AllocSPLI_Wrapper_AnimatedMovementCurveWork(AnimatedMovementCurveWork *work);
void FreeMovementSplines(AnimatedMovementCurveWork *work);
int32_t AnimatedMoveObject_ReadFCVKey_Internal_AnimatedMovementCurveWork(AnimatedMovementCurveWork *work, AnimatedMovementSample *sample);
struct ScenarioActorState {
    uint32_t characterId;
    int16_t flags;
    uint8_t lipDelay;
    uint8_t movementDelay;
    int16_t animationFrames;
    SHEN_BYTE retained0a[0x0e];
    Vector3 savedPosition;
    Vector3i savedRotation;
    Vector3 savedRoot;
    uint32_t savedMotionFlags;
    AnimatedMovementCurveWork movementCurves;
    ScenLipCue generatedLipCues[74];
    SHEN_BYTE retained390[8];
};
typedef int32_t (*ScenarioSequenceFunction)(int32_t, const int32_t *, ScenarioActorState *);
struct ScenarioSequenceFunctionSlot {
    int32_t command;
    ScenarioSequenceFunction function;
    const int32_t *parameters;
    ScenarioActorState *runtime;
};

struct ScenPendingCommand {
    int32_t command;
    void *argument;
};

struct ScenLineEntry {
    int32_t textOffset;
    int32_t voiceOffset;
    uint8_t code[4];
    float duration;
};

struct ScntScriptSlot {
    uint16_t selectedStateOffset;
    uint16_t waitOffset;
    uint16_t resumeOffset;
    uint16_t reentryOffset;
    float range;
};

struct ScenTimelineEntry {
    float time;
    ScenLineEntry *payload;
    uint32_t command;
    uint32_t retained0c;
};

enum { kScenObjectCapacity = SHENMUE_IS_DEMO ? 32 : 24 };
enum { kScenSequenceObjectCapacity = SHENMUE_IS_DEMO ? 16 : 12 };
enum { kScenTimelineCapacity = SHENMUE_IS_DEMO ? 50 : 40 };
enum { kScntScriptSlotCapacity = SHENMUE_IS_DEMO ? 416 : 325 };

struct ScenDialogueTables {
    ScenTimelineEntry entries[kScenTimelineCapacity];
    uint32_t referencedCharacterIds[kScenObjectCapacity];
    Character *referencedObjects[kScenObjectCapacity];
    SHEN_ARRAY(ScntScriptSlot, kScntScriptSlotCapacity, scriptSlots);
};
extern ScenDialogueTables g_scenDialogueTables;
#define g_scntScriptSlots (g_scenDialogueTables.scriptSlots)

struct ScenRuntimeObject {
    ScenRuntimeObject *hashNext;
    uint32_t name;
    uint8_t reserved08;
    int8_t runtimeState;
    uint8_t cachedState;
    int8_t conversationCameraConfig[4];
    SHEN_BYTE retained0f;
    int32_t conversationCameraMode;
    uint8_t locationCount;
    int8_t pointCount;
    uint8_t participantCount;
    int8_t kvPairCount;
    uint16_t scriptSlot;
    SHEN_BYTE retained1a[2];
#if SHENMUE_IS_DEMO
    ScenPendingCommand pendingCommands[32];
    int32_t pendingCommandCount;
#endif
    union {
        uint32_t runtimeFlags;
        uint8_t runtimeFlagBytes[4];
        uint16_t runtimeFlagHalves[2];
        struct {
            uint32_t bit31 : 1;
            uint32_t bit30 : 1;
            uint32_t bit29 : 1;
            uint32_t bit28 : 1;
            uint32_t bit27 : 1;
            uint32_t bit26 : 1;
            uint32_t bit25 : 1;
            uint32_t bit24 : 1;
            uint32_t bit23 : 1;
            uint32_t bit22 : 1;
            uint32_t bit21 : 1;
            uint32_t bit20 : 1;
            uint32_t bit19 : 1;
            uint32_t bit18 : 1;
            uint32_t bit17 : 1;
            uint32_t bit16 : 1;
            uint32_t bit15 : 1;
            uint32_t bit14 : 1;
            uint32_t bit13 : 1;
            uint32_t bit12 : 1;
            uint32_t bit11 : 1;
            uint32_t bit10 : 1;
            uint32_t bit9 : 1;
            uint32_t bit8 : 1;
            uint32_t bit7 : 1;
            uint32_t bit6 : 1;
            uint32_t bit5 : 1;
            uint32_t bit4 : 1;
            uint32_t bit3 : 1;
            uint32_t bit2 : 1;
            uint32_t bit1 : 1;
            uint32_t bit0 : 1;
        } bits;
    } u;
    int16_t selectorValues[4];
    void *participants;
    Vector3 *locations;
    Vector3 *talkPoints;
    Vector3 *nearestPoint;
    const char *voicePath;
    void *kvPairs;
    SHEN_BYTE *scriptStart;
    SHEN_BYTE *lineTable;
    ScenLineEntry *activeLineOrMarker;
    ScenLineEntry *lastLine;
    int32_t subtitleSpeakerClass;
    SHEN_BYTE *fileHeader;
    SHEN_BYTE *instructionPtr;
    void *savedInstructionPtr;
#if SHENMUE_IS_DEMO
    SHEN_BYTE retained164[4];
#endif
    SHEN_BYTE *subroutineReturn;
    SHEN_BYTE *walkAwayReply;
#if SHENMUE_IS_DEMO
    float interactionDistance;
#endif
    int8_t interactionAngleMode;
    SHEN_BYTE retained175;
    uint16_t interactionAngleMinimum;
    uint16_t interactionAngleMaximum;
#if SHENMUE_IS_S1
    int16_t voicePendingFrames;
    int16_t exitPendingFrames;
    int16_t restorePendingFrames;
    int16_t waitPendingFrames;
    SHEN_BYTE retained76[2];
#else
    SHEN_BYTE retained17a[2];
#endif
};

struct ScenSequenceDefinitionRecord {
    uint32_t name;
    uint32_t size;
    int8_t participantCount;
    int8_t pointCount;
    uint8_t locationCount;
    int8_t kvPairCount;
    uint32_t retained0c;
    uint32_t voicePathOffset;
    uint32_t scriptOffset;
    uint32_t lineTableOffset;
    uint32_t retained1c;
    uint32_t participantsOffset;
    uint32_t talkPointsOffset;
    uint32_t locationsOffset;
    uint32_t kvPairsOffset;
};

struct ScenRuntimeKVPair {
    uint32_t key;
    uint32_t value;
};

struct ScenDefinitionRecord {
    SHEN_BYTE retained00[0x10];
    uint32_t name;
    uint32_t reserved14;
    uint8_t participantCount;
    int8_t pointCount;
    uint8_t locationCount;
    int8_t kvPairCount;
    uint32_t reserved1c;
    uint32_t voicePathOffset;
    uint32_t scriptOffset;
    uint32_t lineTableOffset;
    uint32_t reserved2c;
    uint32_t participantsOffset;
    uint32_t talkPointsOffset;
    uint32_t locationsOffset;
    uint32_t kvPairsOffset;
};








#endif

#endif
