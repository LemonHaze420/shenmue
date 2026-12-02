#ifndef SHENMUE_S2_BRIDGE_BENDING_DC_H
#define SHENMUE_S2_BRIDGE_BENDING_DC_H
#include "s2/events/event_dc.h"
typedef struct BridgeBendingDefinition {
    float sectionWidth;
    shen_name character, model, attachedCharacter;
    int partCount;
    const int *parts;
} BridgeBendingDefinition;
typedef struct BridgeQteAction {
    unsigned int motion, recoverMotion, fallMotion, qte;
    int camera, fallCamera;
} BridgeQteAction;
typedef struct BridgeBendingWork {
    unsigned int reserved00;
    Vector3 position;
    Vector3i rotation;
    int phase, phaseStep, amplitude;
    shen_name attachedCharacter;
    float range, scale, tickFactor;
    int pairCount;
    BridgeBendingDefinition *definition;
#if !defined(SHENMUE_EVENT_BRIDGE_CB00)
    float attachedHeight;
#endif
} BridgeBendingWork;
typedef struct BridgeAttachment {
    shen_name character;
    int delay;
} BridgeAttachment;
extern HLibTask *bridgeBendingTask;
void QueueBridgeBending(BridgeBendingDefinition *definition, int delay);
void QueueBridgeAttachment(shen_name character, int delay);
void BridgeAttachmentCallback(void *data);
void BridgeBendingCallback(void *data);
void ResetBridgeSections(BridgeBendingWork *work);
void UpdateBridgePhase(BridgeBendingWork *work);
void BendHasiBridge(BridgeBendingWork *work);
void CalculateBridgeSectionRotation(int index, Vector3i *rotation, BridgeBendingWork *work);
void CalculateBridgeSectionPosition(Vector3 *position, Vector3i *rotation, BridgeBendingWork *work);
void UpdateBridgeAttachedCharacter(BridgeBendingWork *work);
void SetBridgeAttachedCharacterHeight(BridgeBendingWork *work, float height);
void QueueBridgeEnd(int delay);
void BridgeEndCallback(void *data);
void SetBridgeAttachedHeightOffset(float height);
typedef char BridgeDefinitionSize[(sizeof(BridgeBendingDefinition) == 24) ? 1 : -1];
#if defined(SHENMUE_EVENT_BRIDGE_CB00)
typedef char BridgeWorkSize[(sizeof(BridgeBendingWork) == 64) ? 1 : -1];
#else
typedef char BridgeWorkSize[(sizeof(BridgeBendingWork) == 68) ? 1 : -1];
#endif

#endif
