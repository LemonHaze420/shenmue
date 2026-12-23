#include "platform/dc/matrix.hpp"

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_S2)

#include <cmath>

namespace shenmue { namespace matrix_stack {

namespace {

struct MatrixValues {
    float elements[4][4];
};

inline MatrixValues &Storage(Matrix4x4 *matrix) {
    return *reinterpret_cast<MatrixValues *>(matrix);
}

} // namespace

// @verified - d
float FactorizeMatrix(Matrix4x4 *matrix, std::int8_t *permutation) {
    Matrix4x4 *const original = matrix;
    if (!matrix)
        matrix = GetMatrix(0);
    std::int32_t row, column, pivotColumn, index;
    float pivot, value;
    float scale[4];
    float determinant = 0.0f;
    for (pivotColumn = 0; pivotColumn < 4; ++pivotColumn) {
        permutation[pivotColumn] = static_cast<std::int8_t>(pivotColumn);
        pivot = 0.0f;
        for (column = 0; column < 4; ++column) {
            value = std::fabs(Storage(matrix).elements[pivotColumn][column]);
            if (value > pivot)
                pivot = value;
        }
        if (pivot == 0.0f)
            goto done;
        scale[pivotColumn] = 1.0f / pivot;
    }
    determinant = 1.0f;
    for (pivotColumn = 0; pivotColumn < 4; ++pivotColumn) {
        pivot = -1.0f;
        for (row = pivotColumn; row < 4; ++row) {
            index = permutation[row];
            value = std::fabs(Storage(matrix).elements[index][pivotColumn]) * scale[index];
            if (value > pivot) {
                pivot = value;
                column = row;
            }
        }
        const std::int8_t pivotRow = permutation[column];
        if (column != pivotColumn) {
            permutation[column] = permutation[pivotColumn];
            permutation[pivotColumn] = pivotRow;
            determinant = -determinant;
        }
        pivot = Storage(matrix).elements[pivotRow][pivotColumn];
        determinant *= pivot;
        if (pivot == 0.0f)
            goto done;
        for (row = pivotColumn + 1; row < 4; ++row) {
            index = permutation[row];
            value = Storage(matrix).elements[index][pivotColumn] /= pivot;
            for (column = pivotColumn + 1; column < 4; ++column)
                Storage(matrix).elements[index][column] -= value * Storage(matrix).elements[pivotRow][column];
        }
    }
    if (!original)
        LoadMatrix(matrix);
done:
    return determinant;
}

// @verified - d
float InvertMatrix(Matrix4x4 *matrix) {
    Matrix4x4 *const original = matrix;
    if (!matrix)
        matrix = GetMatrix(0);
    std::int8_t permutation[4];
    const float determinant = FactorizeMatrix(matrix, permutation);
    if (determinant == 0.0f)
        return determinant;
    MatrixValues inverse;
    std::int8_t index;
    for (std::int8_t column = 0; column < 4; ++column) {
        for (std::int8_t row = 0; row < 4; ++row) {
            index = permutation[row];
            float value = index == column ? 1.0f : 0.0f;
            for (std::int8_t previous = 0; previous < row; ++previous)
                value -= Storage(matrix).elements[index][previous] * inverse.elements[previous][column];
            inverse.elements[row][column] = value;
        }
        for (std::int8_t row = 3; row >= 0; --row) {
            float value = inverse.elements[row][column];
            index = permutation[row];
            for (std::int8_t next = row + 1; next < 4; ++next)
                value -= Storage(matrix).elements[index][next] * inverse.elements[next][column];
            inverse.elements[row][column] = value / Storage(matrix).elements[index][row];
        }
    }
#if SHENMUE_IS_S2
    CopyMatrix(matrix, reinterpret_cast<Matrix4x4 *>(&inverse));
#else
    *matrix = *reinterpret_cast<Matrix4x4 *>(&inverse);
#endif
    if (!original)
        LoadMatrix(matrix);
    return determinant;
}

} } // namespace shenmue::matrix_stack

#endif
