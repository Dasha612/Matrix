#include "s21_matrix.h"

int s21_mult_number(matrix_t *A, double number, matrix_t *result){
    if (!A || !A->matrix || !result){
        return S21_INCORRECT_MATRIX;
    }
    if (A->rows <= 0 || A->columns <= 0) return S21_INCORRECT_MATRIX;
    
    int error = s21_create_matrix(A->rows, A->columns, result);
    if (error == S21_OK){
        for (int i = 0; i < A->rows; i++){
            for (int j = 0; j < A->columns; j++){
                *(*(result->matrix + i) + j) = *(*(A->matrix + i) + j) * number;
            }
        }

    }
    return error;
}