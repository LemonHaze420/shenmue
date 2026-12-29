#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/vf_stage_utils_dc.h"
#include "s1/matrix_stack_dc.h"
#include <string.h>

#if !MATCHING
void UnitCurrentMatrix();
#endif

#if !MATCHING
void InitializeTransformConstants();
#endif

void vfAdvanceStageObject(register VFStageObject *object) {
    Vector3 axis;
    Vector3 direction;
    Vector3 input;
    Vector3 point;
    int32_t offset;
    register const VFStageAnimationWork *definition;
    int32_t i;
    if ((!object->VFSO_U1 mode && ((*object->VFSO_U2 definition).VFSAW_U1 flags & 2U)) ||
        (object->VFSO_U1 mode && ((*object->VFSO_U2 definition).VFSAW_U1 flags & 4U))) {
        definition = &(*object->VFSO_U2 definition);
        i = 0;
        if (definition->VFSAW_U2 shapeCount <= 0)
            return;
        do {
            switch (((const VFStageObjectShape *)(((const SHEN_BYTE *)(definition->VFSAW_U3 shapes)) + (int8_t)((int8_t)i * sizeof(VFStageObjectShape))))->type) {
            case 1: {
#if SHENMUE_IS_DEMO
                InitializeTransformConstants();
#else
                UnitCurrentMatrix();
#endif
                Matrix4x4_preTranslate(object->position.x, object->position.y, object->position.z);
                {
#if SHENMUE_IS_DEMO
                    register const int32_t *rotation = object->u.orientation;
                    Matrix4x4_SetViewMatrixFromEuler(rotation[0], rotation[1], rotation[2]);
#else
                    register const Vector3i *rotation = &object->rotation;
                    Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
#endif
                }
                offset = ((int8_t)(((int8_t)(i)) * sizeof(VFStageObjectShape)));
                input.x = ((const VFStageObjectShape *)(((const SHEN_BYTE *)(definition->VFSAW_U3 shapes)) + offset))->values[0];
                input.y = ((const VFStageObjectShape *)(((const SHEN_BYTE *)(definition->VFSAW_U3 shapes)) + offset))->values[1];
                input.z = ((const VFStageObjectShape *)(((const SHEN_BYTE *)(definition->VFSAW_U3 shapes)) + offset))->values[2];
                Matrix4x4_TransformPoint(&input, &point);
                ((VFStageObjectShape *)(((SHEN_BYTE *)(object->worldShapes)) + offset))->values[0] = point.x;
                ((VFStageObjectShape *)(((SHEN_BYTE *)(object->worldShapes)) + offset))->values[1] = point.y;
                ((VFStageObjectShape *)(((SHEN_BYTE *)(object->worldShapes)) + offset))->values[2] = point.z;
                break;
            }
            case 2: {
#if SHENMUE_IS_DEMO
                InitializeTransformConstants();
#else
                UnitCurrentMatrix();
#endif
                Matrix4x4_preTranslate(object->position.x, object->position.y, object->position.z);
#if SHENMUE_IS_DEMO
                Matrix4x4_RotateAroundY_Wrapper(object->u.orientation[1]);
#else
                Matrix4x4_RotateAroundY_Wrapper(object->rotation.y);
#endif
                offset = ((int8_t)(((int8_t)(i)) * sizeof(VFStageObjectShape)));
                input.x = ((const VFStageObjectShape *)(((const SHEN_BYTE *)(definition->VFSAW_U3 shapes)) + offset))->values[0];
                input.y = 0.0f;
                input.z = ((const VFStageObjectShape *)(((const SHEN_BYTE *)(definition->VFSAW_U3 shapes)) + offset))->values[1];
                Matrix4x4_TransformPoint(&input, &point);
                ((VFStageObjectShape *)(((SHEN_BYTE *)(object->worldShapes)) + offset))->values[0] = point.x;
                ((VFStageObjectShape *)(((SHEN_BYTE *)(object->worldShapes)) + offset))->values[1] = point.z;
                axis.x = ((const VFStageObjectShape *)(((const SHEN_BYTE *)(definition->VFSAW_U3 shapes)) + offset))->values[2];
                axis.y = 0.0f;
                axis.z = ((const VFStageObjectShape *)(((const SHEN_BYTE *)(definition->VFSAW_U3 shapes)) + offset))->values[3];
                Matrix4x4_Transform(&axis, &direction);
                ((VFStageObjectShape *)(((SHEN_BYTE *)(object->worldShapes)) + offset))->values[2] = direction.x;
                ((VFStageObjectShape *)(((SHEN_BYTE *)(object->worldShapes)) + offset))->values[3] = direction.z;
                axis.x = ((const VFStageObjectShape *)(((const SHEN_BYTE *)(definition->VFSAW_U3 shapes)) + offset))->values[4];
                axis.y = 0.0f;
                axis.z = ((const VFStageObjectShape *)(((const SHEN_BYTE *)(definition->VFSAW_U3 shapes)) + offset))->values[5];
                Matrix4x4_Transform(&axis, &direction);
                ((VFStageObjectShape *)(((SHEN_BYTE *)(object->worldShapes)) + offset))->values[4] = direction.x;
                ((VFStageObjectShape *)(((SHEN_BYTE *)(object->worldShapes)) + offset))->values[5] = direction.z;
                break;
            }
            }
        } while (++i < definition->VFSAW_U2 shapeCount);
    }
}

#endif
