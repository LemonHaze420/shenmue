#pragma once

#include "common/matrix_stack.hpp"

#if SHENMUE_IS_DC

namespace shenmue {
namespace matrix_stack {

#if SHENMUE_IS_S2
Matrix4x4 *GetMatrix(Matrix4x4 *memory = 0);
#elif SHENMUE_S2_GCC295
Matrix4x4 *GetMatrix(Matrix4x4 *memory = 0);
#else
Matrix4x4 *GetMatrix(Matrix4x4 *memory = nullptr);
#endif
#if SHENMUE_IS_S2
Matrix4x4 *StoreXmtrx(Matrix4x4 *memory) asm("_shenmue_dc_store_xmtrx");
float *StoreXmtrx3x3(float *memory) asm("_shenmue_dc_store_xmtrx3x3");
Matrix4x4 *StoreXmtrxBasis(Matrix4x4 *memory) asm("_shenmue_dc_store_xmtrx_basis");
float *StoreXmtrx4x3(float *memory) asm("_shenmue_dc_store_xmtrx4x3");
Matrix4x4 *StoreXmtrxPairs(Matrix4x4 *memory) asm("_shenmue_dc_store_xmtrx_pairs");
void LoadXmtrx3x3(const float *memory) asm("_shenmue_dc_load_xmtrx3x3");
void LoadXmtrxBasis(const Vector4 *rows) asm("_shenmue_dc_load_xmtrx_basis");
void LoadXmtrx4x3(const float *memory) asm("_shenmue_dc_load_xmtrx4x3");
void LoadXmtrx(const Matrix4x4 *memory) asm("_shenmue_dc_load_xmtrx");
void LoadXmtrxPairs(const Matrix4x4 *memory) asm("_shenmue_dc_load_xmtrx_pairs");
bool PopMatrixStackEntry(std::int32_t count, MatrixStackEntry *entry) asm("_shenmue_dc_pop_matrix_stack_entry");
void RotateXInverseSinCos(float sine, float cosine) asm("_shenmue_dc_rotate_x_inverse_sincos");
void RotateXInverse(std::int32_t angle) asm("_shenmue_dc_rotate_x_inverse");
void RotateYInverseSinCos(float sine, float cosine) asm("_shenmue_dc_rotate_y_inverse_sincos");
void RotateYInverse(std::int32_t angle) asm("_shenmue_dc_rotate_y_inverse");
void RotateZInverseSinCos(float sine, float cosine) asm("_shenmue_dc_rotate_z_inverse_sincos");
void RotateZInverse(std::int32_t angle) asm("_shenmue_dc_rotate_z_inverse");
void UnitXmtrx3x3() asm("_shenmue_dc_unit_xmtrx3x3");
bool DiscardMatrices(std::int32_t count);
float *GetMatrix3x3(float *memory);
Matrix4x4 *GetMatrixBasis(Matrix4x4 *memory);
float *GetMatrix4x3(float *memory);
Matrix4x4 *GetMatrixPairs(Matrix4x4 *memory);
void OrthogonalizeMatrix(Matrix4x4 *matrix);
void LoadMatrix3x3(const float *memory);
void LoadMatrix4x3(const float *memory);
void CopyMatrix(Matrix4x4 *destination, const Matrix4x4 *source);
void TransformPoints(const Vector3 *input, Vector3 *output, std::int32_t count);
void TransformVectors(const Vector3 *input, Vector3 *output, std::int32_t count);
#endif
void GetPreviousMatrix(Matrix4x4 *memory) asm("_shenmue_dc_get_previous_particle_matrix");
#if SHENMUE_S2_GCC295
void LoadMatrix(const Matrix4x4 *memory = 0);
#else
void LoadMatrix(const Matrix4x4 *memory = nullptr);
#endif
// GameJam's second entry point: same null handling, loads the matrix with paired (64-bit) moves
void LoadMatrixPairs(const Matrix4x4 *memory);
float InvertMatrix(Matrix4x4 *matrix);
float FactorizeMatrix(Matrix4x4 *matrix, std::int8_t *permutation);
#if SHENMUE_IS_S2
float GetMatrixDeterminant(const Matrix4x4 *matrix);
#endif
extern Matrix4x4 g_savedWorkMatrix;
void SaveWorkMatrix();
void RestoreWorkMatrix();
void TranslateVector(const Vector3 *translation);
void TranslateInverseVector(const Vector3 *translation);
void UnitCurrentMatrix();
bool PushUnitMatrix();
void GetTranslation(Vector3 *position);
float InnerProduct4(const Vector4 &first, const Vector4 &second);
extern Matrix4x4 g_worldToScreenMatrix;
#if SHENMUE_IS_S2
extern Matrix4x4 g_worldToViewMatrix;
#endif
extern float g_projectionViewportWidth;
extern float g_projectionViewportHeight;
extern float g_projectionViewportOriginY;
extern float g_projectionViewportOriginX;
void TransformPosition(const Vector3 *input, Vector4 *output);
#if SHENMUE_IS_S2
void TransformVector4(const Vector4 *input, Vector4 *output);
#endif
#if SHENMUE_IS_S2
void RotateXRadians(float angle);
void RotateXInverseRadians(float angle);
void RotateYRadians(float angle);
void RotateYInverseRadians(float angle);
void RotateZRadians(float angle);
void RotateZInverseRadians(float angle);
#endif
void RotateXSinCos(float sine, float cosine);
void RotateYSinCos(float sine, float cosine);
void RotateZSinCos(float sine, float cosine);
void MultiplyPreviousMatrix();
#if SHENMUE_IS_S2
void UpdateWorldToScreenMatrix(float width, float height);
#else
void UpdateWorldToScreenMatrix();
#endif
void ProjectWorldPointToScreen(const Vector3 *input, Vector2 *output);
#if SHENMUE_IS_S2
void MultiplyPrimaryMatrix();
void PushMultipliedPrimaryMatrix();
void PushPrimaryMatrix();
void UpdatePrePassWorldToScreenMatrix();
void UpdateWorldToViewMatrix();
void TransformPointToView(const Vector3 *input, Vector3 *output);
#endif

} // namespace matrix_stack
} // namespace shenmue

#endif
