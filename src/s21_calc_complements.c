#include "s21_matrix.h"

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (!A || !A->matrix || !result) return S21_INCORRECT_MATRIX;
  if (A->rows <= 0 || A->columns <= 0) return S21_INCORRECT_MATRIX;
  if (A->rows != A->columns) return S21_CALCULATION_ERROR;

  int n = A->rows;

  int rc = s21_create_matrix(n, n, result);
  if (n == 1 && rc == S21_OK) {
    result->matrix[0][0] = 1.0;
  } else if (n > 1 && rc == S21_OK) {
    for (int i = 0; i < n && rc == S21_OK; i++) {
      for (int j = 0; j < n; j++) {
        matrix_t minor = {0};
        rc = build_minor(A, i, j, &minor);

        double det_minor = 0.0;
        rc = s21_determinant(&minor, &det_minor);
        s21_remove_matrix(&minor);

        double sign = ((i + j) % 2 == 0) ? 1.0 : -1.0;
        result->matrix[i][j] = sign * det_minor;
      }
    }
  }
  if (rc != S21_OK) {
    s21_remove_matrix(result);
  }
  return rc;
}
