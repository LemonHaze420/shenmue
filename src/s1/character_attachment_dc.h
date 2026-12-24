#if !defined(__cplusplus) && !defined(SHENMUE_S1_CHARACTER_ATTACHMENT_DC_HPP)
#define SHENMUE_S1_CHARACTER_ATTACHMENT_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define COMPONENT_FIXO ((shen_name)(SHEN_NAME4('F', 'I', 'X', 'O')))

struct FixedObjectWork {
    Vector3 position;
    Vector3i rotation;
    Vector3 attachmentPosition;
    Vector3i attachmentRotation;
    int16_t state;
    uint16_t flags;
    Vector3 offsetPosition;
    Vector3i offsetRotation;
    uintptr_t sourceNodeOrMatrix;
    Character *owner;
};





void fixoSetCharaPos(Character *target, Character *owner, int32_t nodeId, const Vector3 *position, const Vector3i *rotation);
void fixoClearAttachment(Character *character);
void fixoSetAttachmentPosition(Character *character, const Vector3 *position);
void fixoSetAttachmentRotation(Character *character, const Vector3i *rotation);
void fixoSetAttachmentOffset(Character *character, const Vector3 *position, const Vector3i *rotation);
bool fixoSetAttachmentOffsetFromNode(Character *character, int32_t nodeKind);
void FIXO_Allocate(Character *character);
void FIXO_Callback(Character *character, void *payload);
void Matrix4x4_TransformMatrixAndCalculateEulerAngles(const Matrix4x4 *transform, Vector3 *position, Vector3i *rotation);

#endif

#endif
