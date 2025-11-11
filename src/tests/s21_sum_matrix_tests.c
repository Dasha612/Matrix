// tests/s21_sum_matrix_tests.c
#include <check.h>
#include <float.h>
#include <math.h>

#include "../s21_matrix.h"

#define EPS 1e-6

// --- helpers ---
static void fill_seq(matrix_t *M, double start, double step) {
  double v = start;
  for (int i = 0; i < M->rows; ++i) {
    for (int j = 0; j < M->columns; ++j) {
      M->matrix[i][j] = v;
      v += step;
    }
  }
}

static void fill_matrix_zeros(matrix_t *M) {
  for (int i = 0; i < M->rows; ++i)
    for (int j = 0; j < M->columns; ++j) M->matrix[i][j] = 0.0;
}

static void fill_matrix_ones(matrix_t *M) {
  for (int i = 0; i < M->rows; ++i)
    for (int j = 0; j < M->columns; ++j) M->matrix[i][j] = 1.0;
}

// ============ POSITIVE TESTS ============

START_TEST(sum_ok_basic) {
  matrix_t A = {0}, B = {0}, R = {0};

  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 3, &B), S21_OK);

  fill_seq(&A, 1.0, 1.0);   // 1 2 3 / 4 5 6
  fill_seq(&B, -1.0, 0.5);  // -1 -0.5 0 / 0.5 1 1.5

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_int_eq(R.rows, 2);
  ck_assert_int_eq(R.columns, 3);

  ck_assert_double_eq_tol(R.matrix[0][0], 0.0, EPS);
  ck_assert_double_eq_tol(R.matrix[0][1], 1.5, EPS);
  ck_assert_double_eq_tol(R.matrix[0][2], 3.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][0], 4.5, EPS);
  ck_assert_double_eq_tol(R.matrix[1][1], 6.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][2], 7.5, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sum_ok_1x1) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(1, 1, &B), S21_OK);

  A.matrix[0][0] = 5.5;
  B.matrix[0][0] = -2.5;

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(R.rows, 1);
  ck_assert_int_eq(R.columns, 1);
  ck_assert_double_eq_tol(R.matrix[0][0], 3.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sum_ok_3x3) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(3, 3, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(3, 3, &B), S21_OK);

  fill_seq(&A, 1.0, 1.0);   // 1..9
  fill_seq(&B, 10.0, 1.0);  // 10..18

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  // Все элементы должны быть A[i][j] + B[i][j]
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], A.matrix[i][j] + B.matrix[i][j],
                              EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sum_ok_identity_matrices) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(3, 3, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(3, 3, &B), S21_OK);

  // Единичные матрицы
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
      B.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  // Результат: 2 на диагонали, 0 вне диагонали
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      double expected = (i == j) ? 2.0 : 0.0;
      ck_assert_double_eq_tol(R.matrix[i][j], expected, EPS);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sum_ok_zero_matrices) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  fill_matrix_zeros(&A);
  fill_matrix_zeros(&B);

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  // Результат тоже нулевая матрица
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 2; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], 0.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sum_ok_negative_values) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[1][0] = -3.0;
  A.matrix[1][1] = -4.0;

  B.matrix[0][0] = -5.0;
  B.matrix[0][1] = -6.0;
  B.matrix[1][0] = -7.0;
  B.matrix[1][1] = -8.0;

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], -6.0, EPS);
  ck_assert_double_eq_tol(R.matrix[0][1], -8.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][0], -10.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][1], -12.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sum_ok_fractional_values) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  A.matrix[0][0] = 0.1;
  A.matrix[0][1] = 0.2;
  A.matrix[1][0] = 0.3;
  A.matrix[1][1] = 0.4;

  B.matrix[0][0] = 0.01;
  B.matrix[0][1] = 0.02;
  B.matrix[1][0] = 0.03;
  B.matrix[1][1] = 0.04;

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 0.11, EPS);
  ck_assert_double_eq_tol(R.matrix[0][1], 0.22, EPS);
  ck_assert_double_eq_tol(R.matrix[1][0], 0.33, EPS);
  ck_assert_double_eq_tol(R.matrix[1][1], 0.44, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sum_ok_large_values) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  A.matrix[0][0] = 1e10;
  A.matrix[0][1] = 2e10;
  A.matrix[1][0] = 3e10;
  A.matrix[1][1] = 4e10;

  B.matrix[0][0] = 5e9;
  B.matrix[0][1] = 6e9;
  B.matrix[1][0] = 7e9;
  B.matrix[1][1] = 8e9;

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 1.5e10, 1e-2);
  ck_assert_double_eq_tol(R.matrix[0][1], 2.6e10, 1e-2);
  ck_assert_double_eq_tol(R.matrix[1][0], 3.7e10, 1e-2);
  ck_assert_double_eq_tol(R.matrix[1][1], 4.8e10, 1e-2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sum_ok_small_values) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  A.matrix[0][0] = 1e-10;
  A.matrix[0][1] = 2e-10;
  A.matrix[1][0] = 3e-10;
  A.matrix[1][1] = 4e-10;

  B.matrix[0][0] = 5e-11;
  B.matrix[0][1] = 6e-11;
  B.matrix[1][0] = 7e-11;
  B.matrix[1][1] = 8e-11;

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 1.5e-10, 1e-20);
  ck_assert_double_eq_tol(R.matrix[0][1], 2.6e-10, 1e-20);
  ck_assert_double_eq_tol(R.matrix[1][0], 3.7e-10, 1e-20);
  ck_assert_double_eq_tol(R.matrix[1][1], 4.8e-10, 1e-20);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// --- Большие матрицы ---

START_TEST(sum_ok_4x4) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(4, 4, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(4, 4, &B), S21_OK);

  fill_seq(&A, 1.0, 1.0);    // 1..16
  fill_seq(&B, 16.0, -1.0);  // 16..1

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  // Все элементы должны быть 17
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 4; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], 17.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sum_ok_1xN) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 5, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(1, 5, &B), S21_OK);

  for (int j = 0; j < 5; ++j) {
    A.matrix[0][j] = j + 1;
    B.matrix[0][j] = j;
  }

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  for (int j = 0; j < 5; ++j)
    ck_assert_double_eq_tol(R.matrix[0][j], 2 * j + 1, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sum_ok_Nx1) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(5, 1, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(5, 1, &B), S21_OK);

  for (int i = 0; i < 5; ++i) {
    A.matrix[i][0] = i + 1;
    B.matrix[i][0] = i;
  }

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  for (int i = 0; i < 5; ++i)
    ck_assert_double_eq_tol(R.matrix[i][0], 2 * i + 1, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// ============ NULL / POINTER GUARDS ============

START_TEST(sum_null_A) {
  matrix_t B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &B), S21_OK);
  int rc = s21_sum_matrix(NULL, &B, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_null_B) {
  matrix_t A = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  int rc = s21_sum_matrix(&A, NULL, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(sum_null_result) {
  matrix_t A = {0}, B = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(1, 1, &B), S21_OK);
  int rc = s21_sum_matrix(&A, &B, NULL);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_null_A_matrix) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &B), S21_OK);
  A.rows = 1;
  A.columns = 1;
  A.matrix = NULL;
  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_null_B_matrix) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  B.rows = 1;
  B.columns = 1;
  B.matrix = NULL;
  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

// ============ INVALID DIMENSIONS ============

START_TEST(sum_invalid_dims_A_zero_rows) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(1, 1, &B), S21_OK);

  A.rows = 0;
  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);

  A.rows = 1;
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_invalid_dims_B_zero_cols) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(1, 1, &B), S21_OK);

  B.columns = 0;
  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);

  B.columns = 1;
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_invalid_dims_negative_rows) {
  matrix_t A = {0}, B = {0}, R = {0};
  A.rows = -1;
  A.columns = 2;
  A.matrix = (double **)0x1;
  B.rows = 2;
  B.columns = 2;
  B.matrix = (double **)0x1;

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(sum_invalid_dims_negative_cols) {
  matrix_t A = {0}, B = {0}, R = {0};
  A.rows = 2;
  A.columns = -1;
  A.matrix = (double **)0x1;
  B.rows = 2;
  B.columns = 2;
  B.matrix = (double **)0x1;

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(sum_invalid_dims_both_zero) {
  matrix_t A = {0}, B = {0}, R = {0};
  A.rows = 0;
  A.columns = 0;
  A.matrix = (double **)0x1;
  B.rows = 0;
  B.columns = 0;
  B.matrix = (double **)0x1;

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

// ============ SIZE MISMATCH ============

START_TEST(sum_mismatch_sizes_rows) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(3, 2, &B), S21_OK);

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_mismatch_sizes_cols) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 3, &B), S21_OK);

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_mismatch_sizes_both_different) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(3, 2, &B), S21_OK);

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// ============ SPECIAL CASES ============

START_TEST(sum_precision_test) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  A.matrix[0][0] = 0.123456789;
  A.matrix[0][1] = 0.987654321;
  A.matrix[1][0] = 0.555555555;
  A.matrix[1][1] = 0.444444444;

  B.matrix[0][0] = 0.876543211;
  B.matrix[0][1] = 0.012345679;
  B.matrix[1][0] = 0.444444445;
  B.matrix[1][1] = 0.555555556;

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, 1e-9);
  ck_assert_double_eq_tol(R.matrix[0][1], 1.0, 1e-9);
  ck_assert_double_eq_tol(R.matrix[1][0], 1.0, 1e-9);
  ck_assert_double_eq_tol(R.matrix[1][1], 1.0, 1e-9);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sum_reuse_result_matrix) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  // Первое сложение
  fill_seq(&A, 1.0, 1.0);
  fill_seq(&B, 1.0, 1.0);
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &R), S21_OK);
  s21_remove_matrix(&R);

  // Второе сложение с тем же результатом
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &R), S21_OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sum_sequential_operations) {
  matrix_t A = {0}, B = {0}, C = {0}, R1 = {0}, R2 = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &C), S21_OK);

  fill_matrix_ones(&A);
  fill_matrix_ones(&B);
  fill_matrix_ones(&C);

  // (A + B) + C
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &R1), S21_OK);
  ck_assert_int_eq(s21_sum_matrix(&R1, &C, &R2), S21_OK);

  // Результат должен быть 3 везде
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 2; ++j)
      ck_assert_double_eq_tol(R2.matrix[i][j], 3.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
  s21_remove_matrix(&R1);
  s21_remove_matrix(&R2);
}
END_TEST

START_TEST(sum_large_matrix_10x10) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(10, 10, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(10, 10, &B), S21_OK);

  fill_seq(&A, 1.0, 1.0);    // 1..100
  fill_seq(&B, 100.0, 1.0);  // 100..199

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  // Проверяем несколько значений
  ck_assert_double_eq_tol(R.matrix[0][0], 101.0, EPS);
  ck_assert_double_eq_tol(R.matrix[9][9], 299.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// ============ SUITE ============

Suite *suite_s21_sum_matrix(void) {
  Suite *s = suite_create("s21_sum_matrix");

  TCase *tc_pos = tcase_create("positive");
  tcase_add_test(tc_pos, sum_ok_basic);
  tcase_add_test(tc_pos, sum_ok_1x1);
  tcase_add_test(tc_pos, sum_ok_3x3);
  tcase_add_test(tc_pos, sum_ok_identity_matrices);
  tcase_add_test(tc_pos, sum_ok_zero_matrices);
  tcase_add_test(tc_pos, sum_ok_negative_values);
  tcase_add_test(tc_pos, sum_ok_fractional_values);
  tcase_add_test(tc_pos, sum_ok_large_values);
  tcase_add_test(tc_pos, sum_ok_small_values);
  tcase_add_test(tc_pos, sum_ok_4x4);
  tcase_add_test(tc_pos, sum_ok_1xN);
  tcase_add_test(tc_pos, sum_ok_Nx1);

  TCase *tc_nulls = tcase_create("null_and_pointers");
  tcase_add_test(tc_nulls, sum_null_A);
  tcase_add_test(tc_nulls, sum_null_B);
  tcase_add_test(tc_nulls, sum_null_result);
  tcase_add_test(tc_nulls, sum_null_A_matrix);
  tcase_add_test(tc_nulls, sum_null_B_matrix);

  TCase *tc_invalid = tcase_create("invalid_dims");
  tcase_add_test(tc_invalid, sum_invalid_dims_A_zero_rows);
  tcase_add_test(tc_invalid, sum_invalid_dims_B_zero_cols);
  tcase_add_test(tc_invalid, sum_invalid_dims_negative_rows);
  tcase_add_test(tc_invalid, sum_invalid_dims_negative_cols);
  tcase_add_test(tc_invalid, sum_invalid_dims_both_zero);

  TCase *tc_mismatch = tcase_create("mismatch_sizes");
  tcase_add_test(tc_mismatch, sum_mismatch_sizes_rows);
  tcase_add_test(tc_mismatch, sum_mismatch_sizes_cols);
  tcase_add_test(tc_mismatch, sum_mismatch_sizes_both_different);

  TCase *tc_special = tcase_create("special_cases");
  tcase_add_test(tc_special, sum_precision_test);
  tcase_add_test(tc_special, sum_reuse_result_matrix);
  tcase_add_test(tc_special, sum_sequential_operations);
  tcase_add_test(tc_special, sum_large_matrix_10x10);

  suite_add_tcase(s, tc_pos);
  suite_add_tcase(s, tc_nulls);
  suite_add_tcase(s, tc_invalid);
  suite_add_tcase(s, tc_mismatch);
  suite_add_tcase(s, tc_special);

  return s;
}