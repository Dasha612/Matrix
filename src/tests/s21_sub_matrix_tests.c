#include <check.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>

#include "../s21_matrix.h"

static void fill_seq(matrix_t *M, double start) {
  double v = start;
  for (int i = 0; i < M->rows; ++i)
    for (int j = 0; j < M->columns; ++j) M->matrix[i][j] = v++;
}

static void fill_matrix_zeros(matrix_t *M) {
  for (int i = 0; i < M->rows; ++i)
    for (int j = 0; j < M->columns; ++j) M->matrix[i][j] = 0.0;
}

static void fill_matrix_ones(matrix_t *M) {
  for (int i = 0; i < M->rows; ++i)
    for (int j = 0; j < M->columns; ++j) M->matrix[i][j] = 1.0;
}

// --- Основные позитивные тесты ---

START_TEST(sub_ok_2x3) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 3, &B), S21_OK);

  fill_seq(&A, 1.0);  // 1..6
  fill_seq(&B, 0.5);  // 0.5..5.5

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 3; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], 0.5, 1e-12);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sub_ok_negatives) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  A.matrix[0][0] = -1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 5;
  A.matrix[1][1] = -7;

  B.matrix[0][0] = 3;
  B.matrix[0][1] = -4;
  B.matrix[1][0] = 1;
  B.matrix[1][1] = 2;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  ck_assert_double_eq(R.matrix[0][0], -4);
  ck_assert_double_eq(R.matrix[0][1], 6);
  ck_assert_double_eq(R.matrix[1][0], 4);
  ck_assert_double_eq(R.matrix[1][1], -9);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sub_ok_1x1) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(1, 1, &B), S21_OK);

  A.matrix[0][0] = 10.5;
  B.matrix[0][0] = 3.2;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 7.3, 1e-12);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sub_ok_3x3) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(3, 3, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(3, 3, &B), S21_OK);

  fill_seq(&A, 1.0);   // 1..9
  fill_seq(&B, 10.0);  // 10..18

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  // Все элементы должны быть -9
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], -9.0, 1e-12);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sub_ok_identity_minus_identity) {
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

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  // Результат - нулевая матрица
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], 0.0, 1e-12);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sub_ok_zero_matrix) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  fill_matrix_zeros(&A);
  fill_seq(&B, 1.0);  // 1..4

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  // Результат: 0 - B = -B
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 2; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], -B.matrix[i][j], 1e-12);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// --- Тесты с дробными числами ---

START_TEST(sub_ok_fractional) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  A.matrix[0][0] = 0.1;
  A.matrix[0][1] = 0.2;
  A.matrix[1][0] = 0.3;
  A.matrix[1][1] = 0.4;

  B.matrix[0][0] = 0.05;
  B.matrix[0][1] = 0.15;
  B.matrix[1][0] = 0.25;
  B.matrix[1][1] = 0.35;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 0.05, 1e-12);
  ck_assert_double_eq_tol(R.matrix[0][1], 0.05, 1e-12);
  ck_assert_double_eq_tol(R.matrix[1][0], 0.05, 1e-12);
  ck_assert_double_eq_tol(R.matrix[1][1], 0.05, 1e-12);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// --- Тесты с большими числами ---

START_TEST(sub_ok_large_values) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  A.matrix[0][0] = 1e10;
  A.matrix[0][1] = 2e10;
  A.matrix[1][0] = 3e10;
  A.matrix[1][1] = 4e10;

  B.matrix[0][0] = 1e9;
  B.matrix[0][1] = 2e9;
  B.matrix[1][0] = 3e9;
  B.matrix[1][1] = 4e9;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 9e9, 1e-2);
  ck_assert_double_eq_tol(R.matrix[0][1], 18e9, 1e-2);
  ck_assert_double_eq_tol(R.matrix[1][0], 27e9, 1e-2);
  ck_assert_double_eq_tol(R.matrix[1][1], 36e9, 1e-2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sub_ok_small_values) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  A.matrix[0][0] = 1e-10;
  A.matrix[0][1] = 2e-10;
  A.matrix[1][0] = 3e-10;
  A.matrix[1][1] = 4e-10;

  B.matrix[0][0] = 0.5e-10;
  B.matrix[0][1] = 1e-10;
  B.matrix[1][0] = 1.5e-10;
  B.matrix[1][1] = 2e-10;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 0.5e-10, 1e-20);
  ck_assert_double_eq_tol(R.matrix[0][1], 1e-10, 1e-20);
  ck_assert_double_eq_tol(R.matrix[1][0], 1.5e-10, 1e-20);
  ck_assert_double_eq_tol(R.matrix[1][1], 2e-10, 1e-20);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// --- Большие матрицы ---

START_TEST(sub_ok_4x4) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(4, 4, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(4, 4, &B), S21_OK);

  fill_seq(&A, 1.0);  // 1..16
  fill_seq(&B, 0.5);  // 0.5..15.5

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  // Все элементы должны быть 0.5
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 4; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], 0.5, 1e-12);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sub_ok_1xN) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 5, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(1, 5, &B), S21_OK);

  for (int j = 0; j < 5; ++j) {
    A.matrix[0][j] = j + 1;
    B.matrix[0][j] = j;
  }

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  for (int j = 0; j < 5; ++j)
    ck_assert_double_eq_tol(R.matrix[0][j], 1.0, 1e-12);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sub_ok_Nx1) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(5, 1, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(5, 1, &B), S21_OK);

  for (int i = 0; i < 5; ++i) {
    A.matrix[i][0] = i + 1;
    B.matrix[i][0] = i;
  }

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  for (int i = 0; i < 5; ++i)
    ck_assert_double_eq_tol(R.matrix[i][0], 1.0, 1e-12);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// --- Тесты ошибок ---

START_TEST(err_null_pointers) {
  matrix_t A = {0}, B = {0}, R = {0};
  // Любой из аргументов == NULL
  ck_assert_int_eq(s21_sub_matrix(NULL, &B, &R), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_sub_matrix(&A, NULL, &R), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_sub_matrix(&A, &B, NULL), S21_INCORRECT_MATRIX);

  // matrix-поля == NULL
  A.rows = A.columns = 1;
  B.rows = B.columns = 1;
  A.matrix = NULL;
  B.matrix = NULL;
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(err_non_positive_sizes) {
  matrix_t A = {0}, B = {0}, R = {0};

  // Нулевые/отрицательные размеры -> INCORRECT_MATRIX
  A.rows = 0;
  A.columns = 2;
  B.rows = 0;
  B.columns = 2;
  A.matrix = (double **)0x1;
  B.matrix = (double **)0x1;
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_INCORRECT_MATRIX);

  A.rows = 2;
  A.columns = -1;
  B.rows = 2;
  B.columns = -1;
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_INCORRECT_MATRIX);

  A.rows = -1;
  A.columns = -1;
  B.rows = -1;
  B.columns = -1;
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(err_size_mismatch_calc_error) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(3, 2, &B), S21_OK);

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(err_size_mismatch_different_rows) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(3, 3, &B), S21_OK);

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(err_size_mismatch_different_cols) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 4, &B), S21_OK);

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(err_partial_null_matrix_A) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  A.rows = 2;
  A.columns = 2;
  A.matrix = NULL;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_INCORRECT_MATRIX);

  s21_remove_matrix(&B);
}
END_TEST

START_TEST(err_partial_null_matrix_B) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);

  B.rows = 2;
  B.columns = 2;
  B.matrix = NULL;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_INCORRECT_MATRIX);

  s21_remove_matrix(&A);
}
END_TEST

// --- Специальные случаи ---

START_TEST(sub_precision_test) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  A.matrix[0][0] = 0.123456789;
  A.matrix[0][1] = 0.987654321;
  A.matrix[1][0] = 0.555555555;
  A.matrix[1][1] = 0.444444444;

  B.matrix[0][0] = 0.023456789;
  B.matrix[0][1] = 0.887654321;
  B.matrix[1][0] = 0.455555555;
  B.matrix[1][1] = 0.344444444;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 0.1, 1e-9);
  ck_assert_double_eq_tol(R.matrix[0][1], 0.1, 1e-9);
  ck_assert_double_eq_tol(R.matrix[1][0], 0.1, 1e-9);
  ck_assert_double_eq_tol(R.matrix[1][1], 0.1, 1e-9);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sub_reuse_result_matrix) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  // Первое вычитание
  fill_seq(&A, 1.0);
  fill_seq(&B, 0.5);
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);
  s21_remove_matrix(&R);

  // Второе вычитание с тем же результатом
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(sub_sequential_operations) {
  matrix_t A = {0}, B = {0}, C = {0}, R1 = {0}, R2 = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &C), S21_OK);

  fill_matrix_ones(&A);
  fill_matrix_ones(&B);
  fill_matrix_ones(&C);

  // (A - B) - C
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R1), S21_OK);
  ck_assert_int_eq(s21_sub_matrix(&R1, &C, &R2), S21_OK);

  // Результат должен быть -1 везде
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 2; ++j)
      ck_assert_double_eq_tol(R2.matrix[i][j], -1.0, 1e-12);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
  s21_remove_matrix(&R1);
  s21_remove_matrix(&R2);
}
END_TEST

START_TEST(sub_large_matrix_10x10) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(10, 10, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(10, 10, &B), S21_OK);

  fill_seq(&A, 1.0);   // 1..100
  fill_seq(&B, 51.0);  // 51..150

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  // Все элементы должны быть -50
  for (int i = 0; i < 10; ++i)
    for (int j = 0; j < 10; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], -50.0, 1e-12);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

Suite *sub_suite(void) {
  Suite *s = suite_create("s21_sub_matrix");
  TCase *tc_core = tcase_create("core");
  TCase *tc_errors = tcase_create("errors");
  TCase *tc_special = tcase_create("special_cases");
  TCase *tc_large = tcase_create("large_matrices");

  // Основные функциональные тесты
  tcase_add_test(tc_core, sub_ok_2x3);
  tcase_add_test(tc_core, sub_ok_negatives);
  tcase_add_test(tc_core, sub_ok_1x1);
  tcase_add_test(tc_core, sub_ok_3x3);
  tcase_add_test(tc_core, sub_ok_identity_minus_identity);
  tcase_add_test(tc_core, sub_ok_zero_matrix);
  tcase_add_test(tc_core, sub_ok_fractional);

  // Тесты ошибок
  tcase_add_test(tc_errors, err_null_pointers);
  tcase_add_test(tc_errors, err_non_positive_sizes);
  tcase_add_test(tc_errors, err_size_mismatch_calc_error);
  tcase_add_test(tc_errors, err_size_mismatch_different_rows);
  tcase_add_test(tc_errors, err_size_mismatch_different_cols);
  tcase_add_test(tc_errors, err_partial_null_matrix_A);
  tcase_add_test(tc_errors, err_partial_null_matrix_B);

  // Специальные случаи
  tcase_add_test(tc_special, sub_ok_large_values);
  tcase_add_test(tc_special, sub_ok_small_values);
  tcase_add_test(tc_special, sub_precision_test);
  tcase_add_test(tc_special, sub_reuse_result_matrix);
  tcase_add_test(tc_special, sub_sequential_operations);

  // Большие матрицы
  tcase_add_test(tc_large, sub_ok_4x4);
  tcase_add_test(tc_large, sub_ok_1xN);
  tcase_add_test(tc_large, sub_ok_Nx1);
  tcase_add_test(tc_large, sub_large_matrix_10x10);

  suite_add_tcase(s, tc_core);
  suite_add_tcase(s, tc_errors);
  suite_add_tcase(s, tc_special);
  suite_add_tcase(s, tc_large);

  return s;
}