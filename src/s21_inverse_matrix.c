#include "s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (!A || !result) return S21_INCORRECT_MATRIX;
  if (A->rows < 1 || A->columns < 1) return S21_INCORRECT_MATRIX;
  if (!A->matrix) return S21_INCORRECT_MATRIX;
  if (A->rows != A->columns) return S21_CALCULATION_ERROR;

  int rc = S21_OK;
  double det = 0.0;

  rc = s21_determinant(A, &det);

  if (rc == S21_OK && det != 0) {
    if (A->rows == 1) {
      rc = s21_create_matrix(1, 1, result);
      if (rc == S21_OK) {
        result->matrix[0][0] = 1.0 / A->matrix[0][0];
      } else {
        rc = S21_CALCULATION_ERROR;
      }

    } else {
      matrix_t cof = {0};  // матрица алгебраических дополнений
      matrix_t adj = {0};  // её транспонированная
      if (rc == S21_OK) rc = s21_calc_complements(A, &cof);
      if (rc == S21_OK) rc = s21_transpose(&cof, &adj);
      if (rc == S21_OK) rc = s21_create_matrix(A->rows, A->columns, result);
      double k = 1.0 / det;
      for (int i = 0; i < A->rows && rc == S21_OK; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = adj.matrix[i][j] * k;
        }
      }
      s21_remove_matrix(&cof);
      s21_remove_matrix(&adj);
    }
  } else {
    rc = S21_CALCULATION_ERROR;
  }

  return rc;
}