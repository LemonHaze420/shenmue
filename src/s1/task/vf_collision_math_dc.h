#pragma once
#include "s1/task/vf_collision_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/collision_dc.h"

int32_t VFCL_TestShapeParallelogram(const CollisionQuery *shape, const CollisionParallelogram *box)
    ;
void VFCL_ExtractPlanarEuler(const Matrix4x4 *matrix, Vector3i *rotation) ;
void VFCL_RotateStageObjectVector(VFStageObject *object, Vector3 *vector) ;
void VFCL_TransposeCurrentMatrix() ;
float VFCL_VectorLength(const Vector3 *vector) ;
void VFCL_CrossProduct(const Vector3 *first, const Vector3 *second, Vector3 *output) ;
void VFCL_NormalizeVectorUnchecked(Vector3 *vector) ;
int32_t VFCL_CalculatePlaneNormal(const Vector3 *first, const Vector3 *second, const Vector3 *third, Vector3 *normal)
    ;
 float VFCL_SetVectorLength(Vector3 *output, const Vector3 *source, float length) ;
 void VFCL_ScaleVector(Vector3 *output, const Vector3 *source, float scale) ;
void VFCL_AlignCurrentMatrix(const Vector3 *from, const Vector3 *to) ;
void VFCL_CheckAllStageIntersections(VFMADataPrefix *game) ;
void VFCL_UpdateStageObjectPhysics(VFMADataPrefix *game) ;
void VFCL_TriggerStageObjectReaction(VFMADataPrefix *game) ;
void VFCL_EvaluateStageObjectAnimations() ;
extern VFMADataPrefix *g_vfStageCollisionGame;
extern int32_t g_vfStageObjectHandledSlots;
void vfResetStageObjectAcceleration(VFStageObject *object);
#endif
