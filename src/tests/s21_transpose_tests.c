// tests/s21_transpose_tests.c
#include <check.h>
#include <float.h>
#include <math.h>

#include "../s21_matrix.h"

#define EPS 1e-12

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

// ============ ERROR TESTS ============

START_TEST(transpose_null_A) {
  matrix_t res;
  int rc = s21_transpose(NULL, &res);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(transpose_null_result) {
  matrix_t A;
  s21_create_matrix(1, 1, &A);
  int rc = s21_transpose(&A, NULL);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(transpose_inner_pointer_null) {
  matrix_t A, res;
  A.rows = 2;
  A.columns = 3;
  A.matrix = NULL;
  int rc = s21_transpose(&A, &res);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(transpose_invalid_dims_zero_rows) {
  matrix_t A, res;
  A.rows = 0;
  A.columns = 3;
  A.matrix = NULL;
  int rc = s21_transpose(&A, &res);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(transpose_invalid_dims_zero_cols) {
  matrix_t A, res;
  A.rows = 2;
  A.columns = 0;
  A.matrix = NULL;
  int rc = s21_transpose(&A, &res);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(transpose_invalid_dims_negative_rows) {
  matrix_t A, res;
  A.rows = -1;
  A.columns = 3;
  A.matrix = (double **)0x1;
  int rc = s21_transpose(&A, &res);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(transpose_invalid_dims_negative_cols) {
  matrix_t A, res;
  A.rows = 2;
  A.columns = -1;
  A.matrix = (double **)0x1;
  int rc = s21_transpose(&A, &res);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(transpose_invalid_dims_both_zero) {
  matrix_t A, res;
  A.rows = 0;
  A.columns = 0;
  A.matrix = NULL;
  int rc = s21_transpose(&A, &res);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(transpose_invalid_dims_both_negative) {
  matrix_t A, res;
  A.rows = -2;
  A.columns = -3;
  A.matrix = (double **)0x1;
  int rc = s21_transpose(&A, &res);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

// ============ POSITIVE TESTS - SMALL MATRICES ============

START_TEST(transpose_1x1) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  A.matrix[0][0] = 42.0;

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 1);
  ck_assert_int_eq(T.columns, 1);
  ck_assert_double_eq(T.matrix[0][0], 42.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_square_2x2) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 2);
  ck_assert_int_eq(T.columns, 2);

  ck_assert_double_eq(T.matrix[0][0], 1.0);
  ck_assert_double_eq(T.matrix[0][1], 3.0);
  ck_assert_double_eq(T.matrix[1][0], 2.0);
  ck_assert_double_eq(T.matrix[1][1], 4.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_rect_2x3_to_3x2) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 3);
  ck_assert_int_eq(T.columns, 2);

  ck_assert_double_eq(T.matrix[0][0], 1.0);
  ck_assert_double_eq(T.matrix[0][1], 4.0);
  ck_assert_double_eq(T.matrix[1][0], 2.0);
  ck_assert_double_eq(T.matrix[1][1], 5.0);
  ck_assert_double_eq(T.matrix[2][0], 3.0);
  ck_assert_double_eq(T.matrix[2][1], 6.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_rect_3x2_to_2x3) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(3, 2, &A), S21_OK);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;
  A.matrix[2][0] = 5.0;
  A.matrix[2][1] = 6.0;

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 2);
  ck_assert_int_eq(T.columns, 3);

  ck_assert_double_eq(T.matrix[0][0], 1.0);
  ck_assert_double_eq(T.matrix[0][1], 3.0);
  ck_assert_double_eq(T.matrix[0][2], 5.0);
  ck_assert_double_eq(T.matrix[1][0], 2.0);
  ck_assert_double_eq(T.matrix[1][1], 4.0);
  ck_assert_double_eq(T.matrix[1][2], 6.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_1xN_to_Nx1) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(1, 5, &A), S21_OK);

  for (int j = 0; j < 5; ++j) A.matrix[0][j] = j + 1;

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 5);
  ck_assert_int_eq(T.columns, 1);

  for (int i = 0; i < 5; ++i) ck_assert_double_eq(T.matrix[i][0], i + 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_Nx1_to_1xN) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(5, 1, &A), S21_OK);

  for (int i = 0; i < 5; ++i) A.matrix[i][0] = i + 1;

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 1);
  ck_assert_int_eq(T.columns, 5);

  for (int j = 0; j < 5; ++j) ck_assert_double_eq(T.matrix[0][j], j + 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

// ============ POSITIVE TESTS - LARGE MATRICES ============

START_TEST(transpose_square_3x3) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(3, 3, &A), S21_OK);

  fill_seq(&A, 1.0, 1.0);  // 1..9

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 3);
  ck_assert_int_eq(T.columns, 3);

  // Проверяем транспонирование
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j)
      ck_assert_double_eq(T.matrix[i][j], A.matrix[j][i]);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_square_4x4) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(4, 4, &A), S21_OK);

  fill_seq(&A, 1.0, 1.0);  // 1..16

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 4);
  ck_assert_int_eq(T.columns, 4);

  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 4; ++j)
      ck_assert_double_eq(T.matrix[i][j], A.matrix[j][i]);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_large_rect_5x8) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(5, 8, &A), S21_OK);

  fill_seq(&A, 1.0, 1.0);  // 1..40

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 8);
  ck_assert_int_eq(T.columns, 5);

  for (int i = 0; i < 8; ++i)
    for (int j = 0; j < 5; ++j)
      ck_assert_double_eq(T.matrix[i][j], A.matrix[j][i]);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_large_rect_8x5) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(8, 5, &A), S21_OK);

  fill_seq(&A, 1.0, 1.0);  // 1..40

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 5);
  ck_assert_int_eq(T.columns, 8);

  for (int i = 0; i < 5; ++i)
    for (int j = 0; j < 8; ++j)
      ck_assert_double_eq(T.matrix[i][j], A.matrix[j][i]);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

// ============ SPECIAL CASES ============

START_TEST(transpose_zero_matrix) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(3, 3, &A), S21_OK);

  fill_matrix_zeros(&A);

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 3);
  ck_assert_int_eq(T.columns, 3);

  // Транспонированная нулевая матрица тоже нулевая
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) ck_assert_double_eq(T.matrix[i][j], 0.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_ones_matrix) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(3, 4, &A), S21_OK);

  fill_matrix_ones(&A);

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 4);
  ck_assert_int_eq(T.columns, 3);

  // Транспонированная матрица из единиц тоже из единиц
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 3; ++j) ck_assert_double_eq(T.matrix[i][j], 1.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_identity_matrix) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(4, 4, &A), S21_OK);

  // Единичная матрица
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 4; ++j) A.matrix[i][j] = (i == j) ? 1.0 : 0.0;

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 4);
  ck_assert_int_eq(T.columns, 4);

  // Транспонированная единичная матрица равна самой себе
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 4; ++j)
      ck_assert_double_eq(T.matrix[i][j], A.matrix[i][j]);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_negative_values) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);

  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[0][2] = -3.0;
  A.matrix[1][0] = -4.0;
  A.matrix[1][1] = -5.0;
  A.matrix[1][2] = -6.0;

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 3);
  ck_assert_int_eq(T.columns, 2);

  ck_assert_double_eq(T.matrix[0][0], -1.0);
  ck_assert_double_eq(T.matrix[0][1], -4.0);
  ck_assert_double_eq(T.matrix[1][0], -2.0);
  ck_assert_double_eq(T.matrix[1][1], -5.0);
  ck_assert_double_eq(T.matrix[2][0], -3.0);
  ck_assert_double_eq(T.matrix[2][1], -6.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_fractional_values) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);

  A.matrix[0][0] = 0.1;
  A.matrix[0][1] = 0.2;
  A.matrix[1][0] = 0.3;
  A.matrix[1][1] = 0.4;

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 2);
  ck_assert_int_eq(T.columns, 2);

  ck_assert_double_eq_tol(T.matrix[0][0], 0.1, EPS);
  ck_assert_double_eq_tol(T.matrix[0][1], 0.3, EPS);
  ck_assert_double_eq_tol(T.matrix[1][0], 0.2, EPS);
  ck_assert_double_eq_tol(T.matrix[1][1], 0.4, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_large_values) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);

  A.matrix[0][0] = 1e10;
  A.matrix[0][1] = 2e10;
  A.matrix[1][0] = 3e10;
  A.matrix[1][1] = 4e10;

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 2);
  ck_assert_int_eq(T.columns, 2);

  ck_assert_double_eq_tol(T.matrix[0][0], 1e10, 1e-2);
  ck_assert_double_eq_tol(T.matrix[0][1], 3e10, 1e-2);
  ck_assert_double_eq_tol(T.matrix[1][0], 2e10, 1e-2);
  ck_assert_double_eq_tol(T.matrix[1][1], 4e10, 1e-2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

START_TEST(transpose_small_values) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);

  A.matrix[0][0] = 1e-10;
  A.matrix[0][1] = 2e-10;
  A.matrix[1][0] = 3e-10;
  A.matrix[1][1] = 4e-10;

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 2);
  ck_assert_int_eq(T.columns, 2);

  ck_assert_double_eq_tol(T.matrix[0][0], 1e-10, 1e-20);
  ck_assert_double_eq_tol(T.matrix[0][1], 3e-10, 1e-20);
  ck_assert_double_eq_tol(T.matrix[1][0], 2e-10, 1e-20);
  ck_assert_double_eq_tol(T.matrix[1][1], 4e-10, 1e-20);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

// ============ DOUBLE TRANSPOSE ============

START_TEST(transpose_double_transpose) {
  matrix_t A, T1, T2;
  ck_assert_int_eq(s21_create_matrix(3, 4, &A), S21_OK);

  fill_seq(&A, 1.0, 1.0);  // 1..12

  // Первое транспонирование
  ck_assert_int_eq(s21_transpose(&A, &T1), S21_OK);
  // Второе транспонирование (транспонируем результат)
  ck_assert_int_eq(s21_transpose(&T1, &T2), S21_OK);

  // Двойное транспонирование должно вернуть исходную матрицу
  ck_assert_int_eq(T2.rows, A.rows);
  ck_assert_int_eq(T2.columns, A.columns);

  for (int i = 0; i < A.rows; ++i)
    for (int j = 0; j < A.columns; ++j)
      ck_assert_double_eq(T2.matrix[i][j], A.matrix[i][j]);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T1);
  s21_remove_matrix(&T2);
}
END_TEST

// ============ REUSE RESULT ============

START_TEST(transpose_reuse_result_matrix) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);

  fill_seq(&A, 1.0, 1.0);

  // Первое транспонирование
  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  s21_remove_matrix(&T);

  // Второе транспонирование с тем же результатом
  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

// ============ PRECISION TEST ============

START_TEST(transpose_precision_test) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);

  A.matrix[0][0] = 0.123456789012345;
  A.matrix[0][1] = 0.987654321098765;
  A.matrix[1][0] = 0.555555555555555;
  A.matrix[1][1] = 0.444444444444444;

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);

  ck_assert_double_eq_tol(T.matrix[0][0], 0.123456789012345, 1e-14);
  ck_assert_double_eq_tol(T.matrix[0][1], 0.555555555555555, 1e-14);
  ck_assert_double_eq_tol(T.matrix[1][0], 0.987654321098765, 1e-14);
  ck_assert_double_eq_tol(T.matrix[1][1], 0.444444444444444, 1e-14);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

// ============ VERY LARGE MATRIX ============

START_TEST(transpose_very_large_matrix) {
  matrix_t A, T;
  ck_assert_int_eq(s21_create_matrix(10, 10, &A), S21_OK);

  fill_seq(&A, 1.0, 1.0);  // 1..100

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 10);
  ck_assert_int_eq(T.columns, 10);

  // Проверяем несколько ключевых элементов
  ck_assert_double_eq(T.matrix[0][0], 1.0);
  ck_assert_double_eq(T.matrix[0][9], 91.0);
  ck_assert_double_eq(T.matrix[9][0], 10.0);
  ck_assert_double_eq(T.matrix[9][9], 100.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&T);
}
END_TEST

Suite *s21_transpose_suite(void) {
  Suite *s = suite_create("s21_transpose");
  TCase *tc_errors = tcase_create("Errors");
  TCase *tc_small = tcase_create("Small Matrices");
  TCase *tc_large = tcase_create("Large Matrices");
  TCase *tc_special = tcase_create("Special Cases");

  // Error tests
  tcase_add_test(tc_errors, transpose_null_A);
  tcase_add_test(tc_errors, transpose_null_result);
  tcase_add_test(tc_errors, transpose_inner_pointer_null);
  tcase_add_test(tc_errors, transpose_invalid_dims_zero_rows);
  tcase_add_test(tc_errors, transpose_invalid_dims_zero_cols);
  tcase_add_test(tc_errors, transpose_invalid_dims_negative_rows);
  tcase_add_test(tc_errors, transpose_invalid_dims_negative_cols);
  tcase_add_test(tc_errors, transpose_invalid_dims_both_zero);
  tcase_add_test(tc_errors, transpose_invalid_dims_both_negative);

  // Small matrices
  tcase_add_test(tc_small, transpose_1x1);
  tcase_add_test(tc_small, transpose_square_2x2);
  tcase_add_test(tc_small, transpose_rect_2x3_to_3x2);
  tcase_add_test(tc_small, transpose_rect_3x2_to_2x3);
  tcase_add_test(tc_small, transpose_1xN_to_Nx1);
  tcase_add_test(tc_small, transpose_Nx1_to_1xN);

  // Large matrices
  tcase_add_test(tc_large, transpose_square_3x3);
  tcase_add_test(tc_large, transpose_square_4x4);
  tcase_add_test(tc_large, transpose_large_rect_5x8);
  tcase_add_test(tc_large, transpose_large_rect_8x5);
  tcase_add_test(tc_large, transpose_very_large_matrix);

  // Special cases
  tcase_add_test(tc_special, transpose_zero_matrix);
  tcase_add_test(tc_special, transpose_ones_matrix);
  tcase_add_test(tc_special, transpose_identity_matrix);
  tcase_add_test(tc_special, transpose_negative_values);
  tcase_add_test(tc_special, transpose_fractional_values);
  tcase_add_test(tc_special, transpose_large_values);
  tcase_add_test(tc_special, transpose_small_values);
  tcase_add_test(tc_special, transpose_double_transpose);
  tcase_add_test(tc_special, transpose_reuse_result_matrix);
  tcase_add_test(tc_special, transpose_precision_test);

  suite_add_tcase(s, tc_errors);
  suite_add_tcase(s, tc_small);
  suite_add_tcase(s, tc_large);
  suite_add_tcase(s, tc_special);

  return s;
}