#include "s21_matrix.h"

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  if (!A || !B || !A->matrix || !B->matrix) {
    return FAILURE;
  }

  if (A->rows < 0 || A->columns < 0 || B->rows < 0 || B->columns < 0)
    return FAILURE;
  int eq = SUCCESS;
  if (A->rows == B->rows && A->columns == B->columns) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        if (fabs(*(*(A->matrix + i) + j) - *(*(B->matrix + i) + j)) > 1e-6) {
          eq = 0;
          break;
        }
      }
    }
  } else {
    eq = FAILURE;
  }
  return eq;
}