#include "s21_matrix.h"


static int build_minor(const matrix_t *A, int skip_row, int skip_col, matrix_t *out) {
    if (!A || !A->matrix || !out)
        return S21_INCORRECT_MATRIX;
    if (A->rows <= 0 || A->columns <= 0)
        return S21_INCORRECT_MATRIX;
    if (A->rows != A->columns)
        return S21_CALCULATION_ERROR;
    int n = A->rows;
    if (skip_row < 0 || skip_row >= n || skip_col < 0 || skip_col >= n)
        return S21_CALCULATION_ERROR;
    if (n == 1)
        return S21_CALCULATION_ERROR;

    
    int error = S21_OK;
    if (s21_create_matrix(n - 1, n - 1, out) != S21_OK){
        error = S21_INCORRECT_MATRIX;
    } else {
        int m_i = 0;
        for (int i = 0; i < n; i++) {
            if (i == skip_row) continue;    
            int m_j = 0;
            for (int j = 0; j < n; j++) {
                if (j == skip_col) continue;  
                out->matrix[m_i][m_j++] = A->matrix[i][j];
            }
            m_i++;
        }
    } 
    return error;
}



int s21_determinant(matrix_t *A, double *result){
    int error = S21_OK;

    if (!A || !A->matrix || !result)
        return S21_INCORRECT_MATRIX;
    if (A->rows <= 0 || A->columns <= 0)
        return S21_INCORRECT_MATRIX;
    if (A->rows != A->columns)
        return S21_CALCULATION_ERROR;
    *result = 0.0;

    if(A->rows == 1) {
        *result =  A->matrix[0][0];
    } else if(A->rows == 2){
        *result = A->matrix[0][0]* A->matrix[1][1] -  A->matrix[1][0] * A->matrix[0][1];
    } else {
        for (int j = 0; j < A->columns; j++){
            double a0j = A->matrix[0][j];
            if (a0j == 0.0) {
                continue;
            }
            matrix_t minor;
            if(build_minor(A, 0, j, &minor) != S21_OK){
                error = S21_CALCULATION_ERROR;
                break;
            }
            double det_minor = 0.0;
            int rc = s21_determinant(&minor, &det_minor);
            s21_remove_matrix(&minor);
            
            if (rc != S21_OK) {
                error = S21_CALCULATION_ERROR;
                break;
            }
            
            double sign = (j % 2 == 0) ? 1.0 : -1.0;  // (-1)^(0+j)
            *result += sign * a0j * det_minor;
        }

        


    }
    return error;
}


