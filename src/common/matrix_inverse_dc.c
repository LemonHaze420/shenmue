#include "platform/dc/matrix_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_S2)

#include <math.h>
#include <mathf.h>




float FactorizeMatrix(Matrix4x4 *matrix, int8_t *permutation) {
    const bool current = matrix == 0;
    float scale[4];
    float determinant = 0.0f;
    int32_t row, column, pivotIndex;
    if (current)
        matrix = GetMatrix(0);
    for (row = 0; row < 4; ++row) {
        float largest = 0.0f;
        permutation[row] = (int8_t)(row);
        for (column = 0; column < 4; ++column) {
            const float value = fabsf(((float *)&matrix->rows[row])[column]);
            if (value > largest)
                largest = value;
        }
        if (largest == 0.0f)
            return determinant;
        scale[row] = 1.0f / largest;
    }
    determinant = 1.0f;
    for (column = 0; column < 4; ++column) {
        float largest = -1.0f;
        int8_t pivotRow;
        float pivot;
        for (row = column; row < 4; ++row) {
            const int32_t index = permutation[row];
            const float value = fabsf(((float *)&matrix->rows[index])[column]) * scale[index];
            if (value > largest) {
                largest = value;
                pivotIndex = row;
            }
        }
        pivotRow = permutation[pivotIndex];
        if (pivotIndex != column) {
            permutation[pivotIndex] = permutation[column];
            permutation[column] = pivotRow;
            determinant = -determinant;
        }
        pivot = ((float *)&matrix->rows[pivotRow])[column];
        determinant *= pivot;
        if (pivot == 0.0f)
            return determinant;
        for (row = column + 1; row < 4; ++row) {
            const int8_t index = permutation[row];
            const float multiplier = ((float *)&matrix->rows[index])[column] / pivot;
            int32_t trailing;
            ((float *)&matrix->rows[index])[column] = multiplier;
            for (trailing = column + 1; trailing < 4; ++trailing) {
                const float product = multiplier * ((float *)&matrix->rows[pivotRow])[trailing];
                ((float *)&matrix->rows[index])[trailing] -= product;
            }
        }
    }
    if (current)
        LoadMatrix(matrix);
    return determinant;
}


float InvertMatrix(Matrix4x4 *matrix) {
    const bool current = matrix == 0;
    int8_t permutation[4];
    float determinant;
    Matrix4x4 inverse;
    int32_t row, column, previous, next;
    if (current)
        matrix = GetMatrix(0);
    determinant = FactorizeMatrix(matrix, permutation);
    if (determinant == 0.0f)
        return determinant;
    for (column = 0; column < 4; ++column) {
        for (row = 0; row < 4; ++row) {
            float value = permutation[row] == column ? 1.0f : 0.0f;
            for (previous = 0; previous < row; ++previous) {
                const float product = ((float *)&matrix->rows[permutation[row]])[previous] * ((float *)&inverse.rows[previous])[column];
                value -= product;
            }
            ((float *)&inverse.rows[row])[column] = value;
        }
        for (row = 3; row >= 0; --row) {
            float value = ((float *)&inverse.rows[row])[column];
            for (next = row + 1; next < 4; ++next) {
                const float product = ((float *)&matrix->rows[permutation[row]])[next] * ((float *)&inverse.rows[next])[column];
                value -= product;
            }
            ((float *)&inverse.rows[row])[column] = value / ((float *)&matrix->rows[permutation[row]])[row];
        }
    }
    *matrix = inverse;
    if (current)
        LoadMatrix(matrix);
    return determinant;
}



#endif
