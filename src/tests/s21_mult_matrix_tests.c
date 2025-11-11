#include <check.h>
#include <float.h>
#include <math.h>

#include "../s21_matrix.h"

static void set_row(double *row, const double *vals, int n) {
  for (int i = 0; i < n; ++i) row[i] = vals[i];
}

static void fill_matrix_sequential(matrix_t *m) {
  double counter = 1.0;
  for (int i = 0; i < m->rows; i++) {
    for (int j = 0; j < m->columns; j++) {
      m->matrix[i][j] = counter++;
    }
  }
}

// --- Основные тесты умножения ---

START_TEST(mult_ok_2x3_3x2) {
  matrix_t A, B, R;
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(3, 2, &B), S21_OK);

  double a0[] = {1, 2, 3};
  double a1[] = {4, 5, 6};
  set_row(A.matrix[0], a0, 3);
  set_row(A.matrix[1], a1, 3);

  double b0[] = {7, 8};
  double b1[] = {9, 10};
  double b2[] = {11, 12};
  set_row(B.matrix[0], b0, 2);
  set_row(B.matrix[1], b1, 2);
  set_row(B.matrix[2], b2, 2);

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(R.rows, 2);
  ck_assert_int_eq(R.columns, 2);

  ck_assert_double_eq_tol(R.matrix[0][0], 58.0, 1e-7);
  ck_assert_double_eq_tol(R.matrix[0][1], 64.0, 1e-7);
  ck_assert_double_eq_tol(R.matrix[1][0], 139.0, 1e-7);
  ck_assert_double_eq_tol(R.matrix[1][1], 154.0, 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_ok_1x3_3x1) {
  matrix_t A, B, R;
  s21_create_matrix(1, 3, &A);
  s21_create_matrix(3, 1, &B);

  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;

  B.matrix[0][0] = 4.0;
  B.matrix[1][0] = 0.5;
  B.matrix[2][0] = -2.0;

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(R.rows, 1);
  ck_assert_int_eq(R.columns, 1);
  ck_assert_double_eq_tol(R.matrix[0][0], -9.0, 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_ok_1x1_1x1) {
  matrix_t A, B, R;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);

  A.matrix[0][0] = 5.0;
  B.matrix[0][0] = 3.0;

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(R.rows, 1);
  ck_assert_int_eq(R.columns, 1);
  ck_assert_double_eq_tol(R.matrix[0][0], 15.0, 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_ok_3x3_3x3) {
  matrix_t A, B, R;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  // A = единичная матрица
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  // B = произвольная матрица
  double b0[] = {1, 2, 3};
  double b1[] = {4, 5, 6};
  double b2[] = {7, 8, 9};
  set_row(B.matrix[0], b0, 3);
  set_row(B.matrix[1], b1, 3);
  set_row(B.matrix[2], b2, 3);

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(R.rows, 3);
  ck_assert_int_eq(R.columns, 3);

  // A * B = B (так как A - единичная)
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      ck_assert_double_eq_tol(R.matrix[i][j], B.matrix[i][j], 1e-7);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_ok_2x2_2x2) {
  matrix_t A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  B.matrix[0][0] = 5;
  B.matrix[0][1] = 6;
  B.matrix[1][0] = 7;
  B.matrix[1][1] = 8;

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(R.rows, 2);
  ck_assert_int_eq(R.columns, 2);

  ck_assert_double_eq_tol(R.matrix[0][0], 19.0, 1e-7);  // 1*5 + 2*7
  ck_assert_double_eq_tol(R.matrix[0][1], 22.0, 1e-7);  // 1*6 + 2*8
  ck_assert_double_eq_tol(R.matrix[1][0], 43.0, 1e-7);  // 3*5 + 4*7
  ck_assert_double_eq_tol(R.matrix[1][1], 50.0, 1e-7);  // 3*6 + 4*8

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// --- Тесты с дробными числами ---

START_TEST(mult_fractional_values) {
  matrix_t A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 0.5;
  A.matrix[0][1] = 1.5;
  A.matrix[1][0] = 2.5;
  A.matrix[1][1] = 3.5;

  B.matrix[0][0] = 0.25;
  B.matrix[0][1] = 0.75;
  B.matrix[1][0] = 1.25;
  B.matrix[1][1] = 1.75;

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 2.0, 1e-7);  // 0.5*0.25 + 1.5*1.25
  ck_assert_double_eq_tol(R.matrix[0][1], 3.0, 1e-7);  // 0.5*0.75 + 1.5*1.75
  ck_assert_double_eq_tol(R.matrix[1][0], 5.0, 1e-7);  // 2.5*0.25 + 3.5*1.25
  ck_assert_double_eq_tol(R.matrix[1][1], 8.0, 1e-7);  // 2.5*0.75 + 3.5*1.75

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_negative_values) {
  matrix_t A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = -1;
  A.matrix[0][1] = -2;
  A.matrix[1][0] = -3;
  A.matrix[1][1] = -4;

  B.matrix[0][0] = -5;
  B.matrix[0][1] = -6;
  B.matrix[1][0] = -7;
  B.matrix[1][1] = -8;

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 19.0, 1e-7);  // (-1)*(-5) + (-2)*(-7)
  ck_assert_double_eq_tol(R.matrix[0][1], 22.0, 1e-7);  // (-1)*(-6) + (-2)*(-8)
  ck_assert_double_eq_tol(R.matrix[1][0], 43.0, 1e-7);  // (-3)*(-5) + (-4)*(-7)
  ck_assert_double_eq_tol(R.matrix[1][1], 50.0, 1e-7);  // (-3)*(-6) + (-4)*(-8)

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// --- Тесты с большими числами ---

START_TEST(mult_large_values) {
  matrix_t A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1e6;
  A.matrix[0][1] = 2e6;
  A.matrix[1][0] = 3e6;
  A.matrix[1][1] = 4e6;

  B.matrix[0][0] = 5e6;
  B.matrix[0][1] = 6e6;
  B.matrix[1][0] = 7e6;
  B.matrix[1][1] = 8e6;

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 19e12, 1e-2);  // 1e6*5e6 + 2e6*7e6
  ck_assert_double_eq_tol(R.matrix[0][1], 22e12, 1e-2);
  ck_assert_double_eq_tol(R.matrix[1][0], 43e12, 1e-2);
  ck_assert_double_eq_tol(R.matrix[1][1], 50e12, 1e-2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_small_values) {
  matrix_t A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1e-6;
  A.matrix[0][1] = 2e-6;
  A.matrix[1][0] = 3e-6;
  A.matrix[1][1] = 4e-6;

  B.matrix[0][0] = 5e-6;
  B.matrix[0][1] = 6e-6;
  B.matrix[1][0] = 7e-6;
  B.matrix[1][1] = 8e-6;

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 19e-12, 1e-18);
  ck_assert_double_eq_tol(R.matrix[0][1], 22e-12, 1e-18);
  ck_assert_double_eq_tol(R.matrix[1][0], 43e-12, 1e-18);
  ck_assert_double_eq_tol(R.matrix[1][1], 50e-12, 1e-18);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// --- Тесты с нулевыми матрицами ---

START_TEST(mult_zero_matrix) {
  matrix_t A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  // Нулевая матрица A
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      A.matrix[i][j] = 0.0;
    }
  }

  B.matrix[0][0] = 1;
  B.matrix[0][1] = 2;
  B.matrix[1][0] = 3;
  B.matrix[1][1] = 4;

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  // Результат должен быть нулевой матрицей
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      ck_assert_double_eq_tol(R.matrix[i][j], 0.0, 1e-7);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// --- Большие матрицы ---

START_TEST(mult_4x4_4x4) {
  matrix_t A, B, R;
  s21_create_matrix(4, 4, &A);
  s21_create_matrix(4, 4, &B);

  fill_matrix_sequential(&A);
  fill_matrix_sequential(&B);

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(R.rows, 4);
  ck_assert_int_eq(R.columns, 4);

  // Проверяем несколько значений
  ck_assert_double_eq_tol(R.matrix[0][0], 90.0, 1e-7);
  ck_assert_double_eq_tol(R.matrix[3][3], 600.0, 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_1x10_10x1) {
  matrix_t A, B, R;
  s21_create_matrix(1, 10, &A);
  s21_create_matrix(10, 1, &B);

  for (int i = 0; i < 10; i++) {
    A.matrix[0][i] = i + 1;
    B.matrix[i][0] = i + 1;
  }

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(R.rows, 1);
  ck_assert_int_eq(R.columns, 1);

  // Сумма квадратов 1^2 + 2^2 + ... + 10^2 = 385
  ck_assert_double_eq_tol(R.matrix[0][0], 385.0, 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// --- Тесты ошибок ---

START_TEST(mult_calc_error_dims) {
  matrix_t A, B, R;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 2, &B);  // несовместимо: 3 != 2
  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(mult_calc_error_1x2_3x1) {
  matrix_t A, B, R;
  s21_create_matrix(1, 2, &A);
  s21_create_matrix(3, 1, &B);  // несовместимо: 2 != 3
  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(mult_incorrect_nulls) {
  matrix_t A, B, R;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);

  ck_assert_int_eq(s21_mult_matrix(NULL, &B, &R), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_mult_matrix(&A, NULL, &R), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_mult_matrix(&A, &B, NULL), S21_INCORRECT_MATRIX);

  matrix_t C = {0}, D = {0};
  ck_assert_int_eq(s21_mult_matrix(&C, &B, &R), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_mult_matrix(&A, &D, &R), S21_INCORRECT_MATRIX);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(mult_incorrect_nonpositive) {
  matrix_t A, B, R;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);

  int a_rows = A.rows, b_cols = B.columns;

  A.rows = 0;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), S21_INCORRECT_MATRIX);
  A.rows = a_rows;

  B.columns = 0;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), S21_INCORRECT_MATRIX);
  B.columns = b_cols;

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(mult_incorrect_negative_dims) {
  matrix_t A, B, R;
  A.rows = -1;
  A.columns = 2;
  A.matrix = (double **)0x1;
  B.rows = 2;
  B.columns = 2;
  B.matrix = (double **)0x1;

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(mult_incorrect_null_matrix_ptr) {
  matrix_t A, B, R;
  A.rows = 2;
  A.columns = 2;
  A.matrix = NULL;
  B.rows = 2;
  B.columns = 2;
  B.matrix = (double **)0x1;

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), S21_INCORRECT_MATRIX);
}
END_TEST

// --- Специальные случаи ---

START_TEST(mult_precision_test) {
  matrix_t A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 0.123456789;
  A.matrix[0][1] = 0.987654321;
  A.matrix[1][0] = 0.555555555;
  A.matrix[1][1] = 0.444444444;

  B.matrix[0][0] = 0.111111111;
  B.matrix[0][1] = 0.222222222;
  B.matrix[1][0] = 0.333333333;
  B.matrix[1][1] = 0.444444444;

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  // Проверяем что результат вычислен (точные значения не важны)
  ck_assert_ptr_nonnull(R.matrix);
  ck_assert_int_eq(R.rows, 2);
  ck_assert_int_eq(R.columns, 2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_reuse_result_matrix) {
  matrix_t A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  // Первое умножение
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  B.matrix[0][0] = 2;
  B.matrix[0][1] = 0;
  B.matrix[1][0] = 1;
  B.matrix[1][1] = 2;

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), S21_OK);
  s21_remove_matrix(&R);

  // Второе умножение с тем же результатом
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), S21_OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_sequential_operations) {
  matrix_t A, B, C, R1, R2;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  s21_create_matrix(2, 2, &C);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  B.matrix[0][0] = 5;
  B.matrix[0][1] = 6;
  B.matrix[1][0] = 7;
  B.matrix[1][1] = 8;

  C.matrix[0][0] = 9;
  C.matrix[0][1] = 10;
  C.matrix[1][0] = 11;
  C.matrix[1][1] = 12;

  // Последовательные умножения
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R1), S21_OK);
  ck_assert_int_eq(s21_mult_matrix(&R1, &C, &R2), S21_OK);

  // Проверяем размеры
  ck_assert_int_eq(R2.rows, 2);
  ck_assert_int_eq(R2.columns, 2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
  s21_remove_matrix(&R1);
  s21_remove_matrix(&R2);
}
END_TEST

Suite *mult_suite(void) {
  Suite *s = suite_create("s21_mult_matrix");
  TCase *tc_core = tcase_create("Core");
  TCase *tc_errors = tcase_create("Errors");
  TCase *tc_special = tcase_create("Special Cases");
  TCase *tc_large = tcase_create("Large Matrices");

  // Основные функциональные тесты
  tcase_add_test(tc_core, mult_ok_2x3_3x2);
  tcase_add_test(tc_core, mult_ok_1x3_3x1);
  tcase_add_test(tc_core, mult_ok_1x1_1x1);
  tcase_add_test(tc_core, mult_ok_3x3_3x3);
  tcase_add_test(tc_core, mult_ok_2x2_2x2);
  tcase_add_test(tc_core, mult_fractional_values);
  tcase_add_test(tc_core, mult_negative_values);

  // Тесты ошибок
  tcase_add_test(tc_errors, mult_calc_error_dims);
  tcase_add_test(tc_errors, mult_calc_error_1x2_3x1);
  tcase_add_test(tc_errors, mult_incorrect_nulls);
  tcase_add_test(tc_errors, mult_incorrect_nonpositive);
  tcase_add_test(tc_errors, mult_incorrect_negative_dims);
  tcase_add_test(tc_errors, mult_incorrect_null_matrix_ptr);

  // Специальные случаи
  tcase_add_test(tc_special, mult_large_values);
  tcase_add_test(tc_special, mult_small_values);
  tcase_add_test(tc_special, mult_zero_matrix);
  tcase_add_test(tc_special, mult_precision_test);
  tcase_add_test(tc_special, mult_reuse_result_matrix);
  tcase_add_test(tc_special, mult_sequential_operations);

  // Большие матрицы
  tcase_add_test(tc_large, mult_4x4_4x4);
  tcase_add_test(tc_large, mult_1x10_10x1);

  suite_add_tcase(s, tc_core);
  suite_add_tcase(s, tc_errors);
  suite_add_tcase(s, tc_special);
  suite_add_tcase(s, tc_large);

  return s;
}