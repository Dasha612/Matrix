#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  if (rows <= 0 || columns <= 0 || !result) {
    return S21_INCORRECT_MATRIX;
  }
  int error = S21_OK;
  result->rows = rows;
  result->columns = columns;
  result->matrix = NULL;

  double **m = (double **)calloc(rows, sizeof(double *));
  if (!m) {
    error = S21_INCORRECT_MATRIX;
  } else {
    for (int i = 0; i < rows; i++) {
      m[i] = (double *)calloc(columns, sizeof(double));
      if (!m[i]) {
        for (int k = 0; k < i; k++) free(m[k]);
        free(m);
        result->rows = result->columns = 0;
        error = S21_INCORRECT_MATRIX;
        break;
      }
    }
    if (error == S21_OK) {
      result->matrix = m;
    }
  }
  return error;
}