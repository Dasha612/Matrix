// tests/s21_mult_number_tests.c
#include <check.h>
#include <float.h>
#include <math.h>

#include "../s21_matrix.h"

#define EPS 1e-6

// ---------- NEGATIVE: NULLs ----------
START_TEST(mult_num_null_A_ptr) {
  matrix_t *A = NULL;
  matrix_t R;
  int rc = s21_mult_number(A, 2.0, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(mult_num_null_A_matrix) {
  matrix_t A = {.matrix = NULL, .rows = 2, .columns = 2};
  matrix_t R;
  int rc = s21_mult_number(&A, 2.0, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(mult_num_null_result_ptr) {
  matrix_t A;
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  A.matrix[0][0] = 5.0;
  int rc = s21_mult_number(&A, 2.0, NULL);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

// ---------- NEGATIVE: bad sizes ----------
START_TEST(mult_num_zero_rows) {
  matrix_t A = {.matrix = (double **)0x1, .rows = 0, .columns = 3};
  matrix_t R;
  int rc = s21_mult_number(&A, 3.0, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(mult_num_zero_cols) {
  matrix_t A = {.matrix = (double **)0x1, .rows = 3, .columns = 0};
  matrix_t R;
  int rc = s21_mult_number(&A, -1.0, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(mult_num_negative_rows) {
  matrix_t A = {.matrix = (double **)0x1, .rows = -1, .columns = 3};
  matrix_t R;
  int rc = s21_mult_number(&A, 3.0, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(mult_num_negative_cols) {
  matrix_t A = {.matrix = (double **)0x1, .rows = 3, .columns = -1};
  matrix_t R;
  int rc = s21_mult_number(&A, -1.0, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(mult_num_both_zero) {
  matrix_t A = {.matrix = (double **)0x1, .rows = 0, .columns = 0};
  matrix_t R;
  int rc = s21_mult_number(&A, 5.0, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

// ---------- POSITIVE: regular multiply ----------
START_TEST(mult_num_regular_positive) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);

  double v = 1.0;
  for (int i = 0; i < A.rows; ++i)
    for (int j = 0; j < A.columns; ++j) A.matrix[i][j] = v++;

  double k = 2.5;
  int rc = s21_mult_number(&A, k, &R);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(R.rows, A.rows);
  ck_assert_int_eq(R.columns, A.columns);

  for (int i = 0; i < A.rows; ++i)
    for (int j = 0; j < A.columns; ++j)
      ck_assert_msg(fabs(R.matrix[i][j] - (A.matrix[i][j] * k)) < EPS,
                    "Mismatch at (%d,%d): got %f, exp %f", i, j, R.matrix[i][j],
                    A.matrix[i][j] * k);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_num_by_zero) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  A.matrix[0][0] = -3.0;
  A.matrix[0][1] = 5.0;
  A.matrix[1][0] = 7.2;
  A.matrix[1][1] = -1.1;

  int rc = s21_mult_number(&A, 0.0, &R);
  ck_assert_int_eq(rc, S21_OK);

  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 2; ++j) ck_assert(fabs(R.matrix[i][j] - 0.0) < EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_num_negative_scalar) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(1, 3, &A), S21_OK);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[0][2] = 3.5;

  double k = -4.0;
  int rc = s21_mult_number(&A, k, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert(fabs(R.matrix[0][0] - (1.0 * k)) < EPS);
  ck_assert(fabs(R.matrix[0][1] - (-2.0 * k)) < EPS);
  ck_assert(fabs(R.matrix[0][2] - (3.5 * k)) < EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

// --- Дополнительные позитивные тесты ---

START_TEST(mult_num_1x1_matrix) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  A.matrix[0][0] = 8.0;

  int rc = s21_mult_number(&A, 0.5, &R);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(R.rows, 1);
  ck_assert_int_eq(R.columns, 1);
  ck_assert_double_eq_tol(R.matrix[0][0], 4.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_num_large_matrix) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(10, 10, &A), S21_OK);

  // Заполняем матрицу последовательными значениями
  for (int i = 0; i < 10; ++i)
    for (int j = 0; j < 10; ++j) A.matrix[i][j] = i * 10 + j + 1;

  double k = 3.0;
  int rc = s21_mult_number(&A, k, &R);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(R.rows, 10);
  ck_assert_int_eq(R.columns, 10);

  // Проверяем все элементы
  for (int i = 0; i < 10; ++i)
    for (int j = 0; j < 10; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], A.matrix[i][j] * k, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_num_fractional_scalar) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  A.matrix[0][0] = 2.0;
  A.matrix[0][1] = 4.0;
  A.matrix[1][0] = 6.0;
  A.matrix[1][1] = 8.0;

  double k = 0.25;  // 1/4
  int rc = s21_mult_number(&A, k, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 0.5, EPS);  // 2 * 0.25
  ck_assert_double_eq_tol(R.matrix[0][1], 1.0, EPS);  // 4 * 0.25
  ck_assert_double_eq_tol(R.matrix[1][0], 1.5, EPS);  // 6 * 0.25
  ck_assert_double_eq_tol(R.matrix[1][1], 2.0, EPS);  // 8 * 0.25

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_num_identity_matrix) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(3, 3, &A), S21_OK);

  // Единичная матрица
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) A.matrix[i][j] = (i == j) ? 1.0 : 0.0;

  double k = 5.0;
  int rc = s21_mult_number(&A, k, &R);
  ck_assert_int_eq(rc, S21_OK);

  // Результат - диагональная матрица с 5.0 на диагонали
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], (i == j) ? 5.0 : 0.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_num_zero_matrix) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);

  // Нулевая матрица
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 3; ++j) A.matrix[i][j] = 0.0;

  double k = 100.0;
  int rc = s21_mult_number(&A, k, &R);
  ck_assert_int_eq(rc, S21_OK);

  // Результат тоже нулевая матрица
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 3; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], 0.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

// --- Тесты с граничными значениями чисел ---

START_TEST(mult_num_large_scalar) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  double k = 1e10;
  int rc = s21_mult_number(&A, k, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 1e10, 1e-2);
  ck_assert_double_eq_tol(R.matrix[0][1], 2e10, 1e-2);
  ck_assert_double_eq_tol(R.matrix[1][0], 3e10, 1e-2);
  ck_assert_double_eq_tol(R.matrix[1][1], 4e10, 1e-2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_num_small_scalar) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  double k = 1e-10;
  int rc = s21_mult_number(&A, k, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 1e-10, 1e-16);
  ck_assert_double_eq_tol(R.matrix[0][1], 2e-10, 1e-16);
  ck_assert_double_eq_tol(R.matrix[1][0], 3e-10, 1e-16);
  ck_assert_double_eq_tol(R.matrix[1][1], 4e-10, 1e-16);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_num_negative_matrix_values) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[1][0] = -3.0;
  A.matrix[1][1] = -4.0;

  double k = -2.0;
  int rc = s21_mult_number(&A, k, &R);
  ck_assert_int_eq(rc, S21_OK);

  // (-1)*(-2)=2, (-2)*(-2)=4, (-3)*(-2)=6, (-4)*(-2)=8
  ck_assert_double_eq_tol(R.matrix[0][0], 2.0, EPS);
  ck_assert_double_eq_tol(R.matrix[0][1], 4.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][0], 6.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][1], 8.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

// --- Тесты на точность ---

START_TEST(mult_num_precision_test) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  A.matrix[0][0] = 0.123456789;
  A.matrix[0][1] = 0.987654321;
  A.matrix[1][0] = 0.555555555;
  A.matrix[1][1] = 0.444444444;

  double k = 3.14159265359;
  int rc = s21_mult_number(&A, k, &R);
  ck_assert_int_eq(rc, S21_OK);

  // Проверяем с высокой точностью
  ck_assert_double_eq_tol(R.matrix[0][0], 0.123456789 * k, 1e-9);
  ck_assert_double_eq_tol(R.matrix[0][1], 0.987654321 * k, 1e-9);
  ck_assert_double_eq_tol(R.matrix[1][0], 0.555555555 * k, 1e-9);
  ck_assert_double_eq_tol(R.matrix[1][1], 0.444444444 * k, 1e-9);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

// --- Тесты на повторное использование ---

START_TEST(mult_num_reuse_result) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  // Первое умножение
  int rc = s21_mult_number(&A, 2.0, &R);
  ck_assert_int_eq(rc, S21_OK);
  s21_remove_matrix(&R);

  // Второе умножение с тем же результатом
  rc = s21_mult_number(&A, 3.0, &R);
  ck_assert_int_eq(rc, S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 3.0, EPS);
  ck_assert_double_eq_tol(R.matrix[0][1], 6.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][0], 9.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][1], 12.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_num_sequential_operations) {
  matrix_t A, R1, R2;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  A.matrix[0][0] = 2.0;
  A.matrix[0][1] = 4.0;
  A.matrix[1][0] = 6.0;
  A.matrix[1][1] = 8.0;

  // Первое умножение
  ck_assert_int_eq(s21_mult_number(&A, 0.5, &R1), S21_OK);
  // Второе умножение на результат
  ck_assert_int_eq(s21_mult_number(&R1, 2.0, &R2), S21_OK);

  // Должны получить исходную матрицу
  ck_assert_double_eq_tol(R2.matrix[0][0], 2.0, EPS);
  ck_assert_double_eq_tol(R2.matrix[0][1], 4.0, EPS);
  ck_assert_double_eq_tol(R2.matrix[1][0], 6.0, EPS);
  ck_assert_double_eq_tol(R2.matrix[1][1], 8.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R1);
  s21_remove_matrix(&R2);
}
END_TEST

// --- Тесты с разными размерами матриц ---

START_TEST(mult_num_1xN_matrix) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(1, 5, &A), S21_OK);

  for (int j = 0; j < 5; ++j) A.matrix[0][j] = j + 1;

  double k = 10.0;
  int rc = s21_mult_number(&A, k, &R);
  ck_assert_int_eq(rc, S21_OK);

  for (int j = 0; j < 5; ++j)
    ck_assert_double_eq_tol(R.matrix[0][j], (j + 1) * 10.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_num_Nx1_matrix) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(5, 1, &A), S21_OK);

  for (int i = 0; i < 5; ++i) A.matrix[i][0] = i + 1;

  double k = 10.0;
  int rc = s21_mult_number(&A, k, &R);
  ck_assert_int_eq(rc, S21_OK);

  for (int i = 0; i < 5; ++i)
    ck_assert_double_eq_tol(R.matrix[i][0], (i + 1) * 10.0, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

Suite *mult_number_suite(void) {
  Suite *s = suite_create("s21_mult_number");
  TCase *tc_neg = tcase_create("negatives");
  TCase *tc_pos_basic = tcase_create("positives_basic");
  TCase *tc_pos_advanced = tcase_create("positives_advanced");
  TCase *tc_special = tcase_create("special_cases");

  // Negative cases
  tcase_add_test(tc_neg, mult_num_null_A_ptr);
  tcase_add_test(tc_neg, mult_num_null_A_matrix);
  tcase_add_test(tc_neg, mult_num_null_result_ptr);
  tcase_add_test(tc_neg, mult_num_zero_rows);
  tcase_add_test(tc_neg, mult_num_zero_cols);
  tcase_add_test(tc_neg, mult_num_negative_rows);
  tcase_add_test(tc_neg, mult_num_negative_cols);
  tcase_add_test(tc_neg, mult_num_both_zero);

  // Basic positive cases
  tcase_add_test(tc_pos_basic, mult_num_regular_positive);
  tcase_add_test(tc_pos_basic, mult_num_by_zero);
  tcase_add_test(tc_pos_basic, mult_num_negative_scalar);
  tcase_add_test(tc_pos_basic, mult_num_1x1_matrix);
  tcase_add_test(tc_pos_basic, mult_num_fractional_scalar);
  tcase_add_test(tc_pos_basic, mult_num_identity_matrix);
  tcase_add_test(tc_pos_basic, mult_num_zero_matrix);

  // Advanced positive cases
  tcase_add_test(tc_pos_advanced, mult_num_large_matrix);
  tcase_add_test(tc_pos_advanced, mult_num_large_scalar);
  tcase_add_test(tc_pos_advanced, mult_num_small_scalar);
  tcase_add_test(tc_pos_advanced, mult_num_negative_matrix_values);
  tcase_add_test(tc_pos_advanced, mult_num_1xN_matrix);
  tcase_add_test(tc_pos_advanced, mult_num_Nx1_matrix);

  // Special cases
  tcase_add_test(tc_special, mult_num_precision_test);
  tcase_add_test(tc_special, mult_num_reuse_result);
  tcase_add_test(tc_special, mult_num_sequential_operations);

  suite_add_tcase(s, tc_neg);
  suite_add_tcase(s, tc_pos_basic);
  suite_add_tcase(s, tc_pos_advanced);
  suite_add_tcase(s, tc_special);

  return s;
}