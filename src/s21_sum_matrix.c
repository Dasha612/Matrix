#include "s21_matrix.h"

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result){
    if (!A || !B || !A->matrix || !B->matrix || !result){
        return S21_INCORRECT_MATRIX;
    }
    if (A->rows <= 0 || A->columns <= 0 || B->rows <= 0 || B->columns <= 0) return S21_INCORRECT_MATRIX;
    if (A->rows != B->rows || A->columns != B->columns){
        return S21_CALCULATION_ERROR;
    }
    int error = s21_create_matrix(A->rows, A->columns, result);
    if (error == S21_OK){
        for (int i = 0; i < A->rows; i++){
            for (int j = 0; j < A->columns; j++){
                *(*(result->matrix + i) + j) = *(*(A->matrix + i) + j) + *(*(B->matrix + i) + j);
            }
        }

    }
    return error;
}