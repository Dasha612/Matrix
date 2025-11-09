#include "s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result){
    if (!A || !A->matrix || !result) {
        return S21_INCORRECT_MATRIX;
    }
    if (A->rows <= 0 || A->columns <= 0) return S21_INCORRECT_MATRIX;
    matrix_t res;

    int error = s21_create_matrix(A->rows, A->columns, result);
    
    double det = 0;
    
    if (s21_determinant(A, &det) == S21_OK && det != 0 && error == S21_OK){
        error = s21_create_matrix(A->rows, A->columns, &res); //матрица куда запишем матрицу алг доп
        s21_calc_complements(A, &res);
        matrix_t t_alg_dop;
        error = s21_create_matrix(A->rows, A->columns, &t_alg_dop);
        error = s21_transpose(&res, &t_alg_dop);
        for(int i = 0; i < A->rows && error == S21_OK; i++){
            for (int j = 0; j < A->columns; j++){
                A->matrix[i][j] = 1 / A->matrix[i][j];
            }
        }
        error = s21_mult_matrix(A, &res, result);
    }
    return error;
}