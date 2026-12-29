#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_MATRIX_HPP)
#define SHENMUE_PLATFORM_DC_MATRIX_HPP
#include "shenmue_dc.h"
#include "common/matrix_stack_dc.h"


Matrix4x4 *GetMatrix(Matrix4x4 *memory);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
Matrix4x4 *Matrix4x4_GetRotationMatrix(Matrix4x4 *matrix);
#endif
void GetPreviousMatrix(Matrix4x4 *memory);
void LoadMatrix(const Matrix4x4 *memory);

void LoadMatrixPairs(const Matrix4x4 *memory);
void Matrix4x4_StoreCurrent(Matrix4x4 *memory);
void Matrix4x4_StoreCurrentPairs(Matrix4x4 *memory);
void Matrix4x4_LoadCurrentPairs(const Matrix4x4 *memory);
float InvertMatrix(Matrix4x4 *matrix);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#define Matrix4x4_Invert InvertMatrix
#else
#define Matrix4x4_Invert njInvertMatrix
#endif
float FactorizeMatrix(Matrix4x4 *matrix, int8_t *permutation);
extern Matrix4x4 g_savedWorkMatrix;
void SaveWorkMatrix();
void RestoreWorkMatrix();
void TranslateVector(const Vector3 *translation);
void TranslateInverseVector(const Vector3 *translation);
void UnitCurrentMatrix();
bool PushUnitMatrix();
void GetTranslation(Vector3 *position);
float InnerProduct4(const Vector4 *first, const Vector4 *second);
extern Matrix4x4 g_worldToScreenMatrix;
extern float g_projectionViewportWidth;
extern float g_projectionViewportHeight;
extern float g_projectionViewportOriginY;
extern float g_projectionViewportOriginX;
void TransformPosition(const Vector3 *input, Vector4 *output);
void RotateXSinCos(float sine, float cosine);
void RotateYSinCos(float sine, float cosine);
void RotateZSinCos(float sine, float cosine);
void MultiplyPreviousMatrix();
void UpdateWorldToScreenMatrix();
void ProjectWorldPointToScreen(const Vector3 *input, Vector2 *output);


#endif
