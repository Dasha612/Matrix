#include "s21_matrix.h"

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result){
    if (!A || !B || !A->matrix || !B->matrix || !result){
        return S21_INCORRECT_MATRIX;
    }
    if (A->rows <= 0 || A->columns <= 0 || B->rows <= 0 || B->columns <= 0) return S21_INCORRECT_MATRIX;
    if (A->columns != B->rows){
        return S21_CALCULATION_ERROR;
    }
    int error = s21_create_matrix(A->rows, B->columns, result);
    if (error == S21_OK){
        for (int i = 0; i < A->rows; i++){
            for (int j = 0; j < B->columns; j++){
                double sum = 0.0;
                for(int k = 0; k < A->columns; k++){
                    sum += *(*(A->matrix + i) + k) * *(*(B->matrix + k) + j);
                }
                *(*(result->matrix + i) + j) = sum;
            }
        }

    }
    return error;
}