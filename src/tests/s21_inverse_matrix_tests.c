#include <check.h>
#include <float.h>
#include <math.h>

#include "../s21_matrix.h"

START_TEST(test_inverse_incorrect_matrix) {
  matrix_t result;

  // Test NULL matrix A
  ck_assert_int_eq(s21_inverse_matrix(NULL, &result), S21_INCORRECT_MATRIX);

  // Test NULL result
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  ck_assert_int_eq(s21_inverse_matrix(&A, NULL), S21_INCORRECT_MATRIX);
  s21_remove_matrix(&A);

  // Test invalid dimensions - ТОЛЬКО ДЛЯ УЖЕ СОЗДАННЫХ МАТРИЦ
  matrix_t invalid;

  // Вместо создания с нулевыми размерами, создаем нормальную и портим ее
  s21_create_matrix(2, 2, &invalid);
  invalid.rows = 0;  // Искусственно делаем некорректной
  ck_assert_int_eq(s21_inverse_matrix(&invalid, &result), S21_INCORRECT_MATRIX);
  invalid.rows = 2;  // Восстанавливаем перед удалением
  s21_remove_matrix(&invalid);

  s21_create_matrix(2, 2, &invalid);
  invalid.columns = 0;  // Искусственно делаем некорректной
  ck_assert_int_eq(s21_inverse_matrix(&invalid, &result), S21_INCORRECT_MATRIX);
  invalid.columns = 2;  // Восстанавливаем перед удалением
  s21_remove_matrix(&invalid);
}
END_TEST

START_TEST(test_inverse_null_matrix_ptr) {
  matrix_t A = {0}, result;
  A.rows = 2;
  A.columns = 2;
  A.matrix = NULL;  // matrix pointer is NULL

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_inverse_non_square) {
  matrix_t A, result;
  s21_create_matrix(2, 3, &A);

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_non_square_1x2) {
  matrix_t A, result;
  s21_create_matrix(1, 2, &A);

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_non_square_3x2) {
  matrix_t A, result;
  s21_create_matrix(3, 2, &A);

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_singular_matrix) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  // Singular matrix (determinant = 0)
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_singular_3x3) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  // Singular matrix (rows are linearly dependent)
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 9;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_singular_zero_det) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  // Matrix with zero determinant
  A.matrix[0][0] = 2;
  A.matrix[0][1] = 4;
  A.matrix[0][2] = 6;
  A.matrix[1][0] = 1;
  A.matrix[1][1] = 2;
  A.matrix[1][2] = 3;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 9;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

// --- 1x1 матрицы ---

START_TEST(test_inverse_1x1) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.0;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);
  ck_assert_double_eq_tol(result.matrix[0][0], 0.2, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_1x1_negative) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = -4.0;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);
  ck_assert_double_eq_tol(result.matrix[0][0], -0.25, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_1x1_fractional) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 0.5;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);
  ck_assert_double_eq_tol(result.matrix[0][0], 2.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_1x1_large) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 1e10;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);
  ck_assert_double_eq_tol(result.matrix[0][0], 1e-10, 1e-16);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_1x1_small) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 1e-10;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);
  ck_assert_double_eq_tol(result.matrix[0][0], 1e10, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// --- 2x2 матрицы ---

START_TEST(test_inverse_2x2) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);

  ck_assert_double_eq_tol(result.matrix[0][0], -2.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], 1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], 1.5, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], -0.5, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_2x2_negative) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[1][0] = -3.0;
  A.matrix[1][1] = -4.0;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);

  ck_assert_double_eq_tol(result.matrix[0][0], 2.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], -1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], -1.5,
                          1e-6);  // Исправлено с 1.5 на -1.5
  ck_assert_double_eq_tol(result.matrix[1][1], 0.5,
                          1e-6);  // Исправлено с -0.5 на 0.5

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_2x2_fractional) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 0.5;
  A.matrix[0][1] = 0.25;
  A.matrix[1][0] = 0.75;
  A.matrix[1][1] = 0.5;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);

  ck_assert_double_eq_tol(result.matrix[0][0], 8.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], -4.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], -12.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 8.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_2x2_unity) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  // Matrix with det = 1
  A.matrix[0][0] = 2.0;
  A.matrix[0][1] = 1.0;
  A.matrix[1][0] = 1.0;
  A.matrix[1][1] = 1.0;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);

  ck_assert_double_eq_tol(result.matrix[0][0], 1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], -1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], -1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 2.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// --- 3x3 матрицы ---

START_TEST(test_inverse_3x3) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  A.matrix[0][0] = 2.0;
  A.matrix[0][1] = 5.0;
  A.matrix[0][2] = 7.0;
  A.matrix[1][0] = 6.0;
  A.matrix[1][1] = 3.0;
  A.matrix[1][2] = 4.0;
  A.matrix[2][0] = 5.0;
  A.matrix[2][1] = -2.0;
  A.matrix[2][2] = -3.0;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);

  ck_assert_double_eq_tol(result.matrix[0][0], 1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], -1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][2], 1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], -38.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 41.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][2], -34.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[2][0], 27.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[2][1], -29.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[2][2], 24.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_3x3_identity) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      double expected = (i == j) ? 1.0 : 0.0;
      ck_assert_double_eq_tol(result.matrix[i][j], expected, 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_3x3_negative) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[0][2] = -3.0;
  A.matrix[1][0] = -4.0;
  A.matrix[1][1] = -5.0;
  A.matrix[1][2] = -6.0;
  A.matrix[2][0] = -7.0;
  A.matrix[2][1] = -8.0;
  A.matrix[2][2] = -10.0;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);

  // Правильные значения обратной матрицы
  ck_assert_double_eq_tol(result.matrix[0][0], 2.0 / 3.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], 4.0 / 3.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][2], -1.0, 1e-6);

  ck_assert_double_eq_tol(result.matrix[1][0], 2.0 / 3.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], -11.0 / 3.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][2], 2.0, 1e-6);

  ck_assert_double_eq_tol(result.matrix[2][0], -1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[2][1], 2.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[2][2], -1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST
// --- Большие матрицы ---

START_TEST(test_inverse_4x4) {
  matrix_t A, result;
  s21_create_matrix(4, 4, &A);

  // Матрица с известной обратной
  A.matrix[0][0] = 4;
  A.matrix[0][1] = 3;
  A.matrix[0][2] = 2;
  A.matrix[0][3] = 1;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;
  A.matrix[1][2] = 3;
  A.matrix[1][3] = 2;
  A.matrix[2][0] = 2;
  A.matrix[2][1] = 3;
  A.matrix[2][2] = 4;
  A.matrix[2][3] = 3;
  A.matrix[3][0] = 1;
  A.matrix[3][1] = 2;
  A.matrix[3][2] = 3;
  A.matrix[3][3] = 4;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);

  // Проверяем размеры результата
  ck_assert_int_eq(result.rows, 4);
  ck_assert_int_eq(result.columns, 4);
  ck_assert_ptr_nonnull(result.matrix);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_5x5_diagonal) {
  matrix_t A, result;
  s21_create_matrix(5, 5, &A);

  // Диагональная матрица
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      A.matrix[i][j] = (i == j) ? (i + 1.0) : 0.0;
    }
  }

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);

  // Обратная диагональной - тоже диагональная с обратными элементами
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      double expected = (i == j) ? 1.0 / (i + 1.0) : 0.0;
      ck_assert_double_eq_tol(result.matrix[i][j], expected, 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// --- Специальные случаи ---

START_TEST(test_inverse_precision) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  // Матрица с числами требующими хорошей точности
  A.matrix[0][0] = 0.123456789;
  A.matrix[0][1] = 0.987654321;
  A.matrix[1][0] = 0.555555555;
  A.matrix[1][1] = 0.444444444;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);

  // Проверяем что результат вычислен
  ck_assert_ptr_nonnull(result.matrix);
  ck_assert_int_eq(result.rows, 2);
  ck_assert_int_eq(result.columns, 2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_verify_calculation) {
  matrix_t A, inv, product;
  s21_create_matrix(2, 2, &A);

  // Проверяем что A * A^(-1) = I
  A.matrix[0][0] = 4.0;
  A.matrix[0][1] = 7.0;
  A.matrix[1][0] = 2.0;
  A.matrix[1][1] = 6.0;

  ck_assert_int_eq(s21_inverse_matrix(&A, &inv), S21_OK);
  ck_assert_int_eq(s21_mult_matrix(&A, &inv, &product), S21_OK);

  // Должны получить единичную матрицу
  ck_assert_double_eq_tol(product.matrix[0][0], 1.0, 1e-6);
  ck_assert_double_eq_tol(product.matrix[0][1], 0.0, 1e-6);
  ck_assert_double_eq_tol(product.matrix[1][0], 0.0, 1e-6);
  ck_assert_double_eq_tol(product.matrix[1][1], 1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&inv);
  s21_remove_matrix(&product);
}
END_TEST

START_TEST(test_inverse_near_singular) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  // Почти вырожденная матрица
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 2.0;
  A.matrix[1][1] = 4.0000001;

  int rc = s21_inverse_matrix(&A, &result);
  // Может вернуть либо OK (если определитель > EPS), либо CALCULATION_ERROR

  s21_remove_matrix(&A);
  if (rc == S21_OK) s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_reuse_result) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  // Первый вызов
  A.matrix[0][0] = 2.0;
  A.matrix[0][1] = 1.0;
  A.matrix[1][0] = 1.0;
  A.matrix[1][1] = 2.0;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);
  s21_remove_matrix(&result);

  // Второй вызов с той же матрицей результата
  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

Suite *inverse_matrix_suite(void) {
  Suite *s;
  TCase *tc_core;
  TCase *tc_errors;
  TCase *tc_edge;
  TCase *tc_large;
  TCase *tc_special;

  s = suite_create("Inverse Matrix");

  tc_errors = tcase_create("Errors");
  tcase_add_test(tc_errors, test_inverse_incorrect_matrix);
  tcase_add_test(tc_errors, test_inverse_null_matrix_ptr);
  tcase_add_test(tc_errors, test_inverse_non_square);
  tcase_add_test(tc_errors, test_inverse_non_square_1x2);
  tcase_add_test(tc_errors, test_inverse_non_square_3x2);
  tcase_add_test(tc_errors, test_inverse_singular_matrix);
  tcase_add_test(tc_errors, test_inverse_singular_3x3);
  tcase_add_test(tc_errors, test_inverse_singular_zero_det);

  suite_add_tcase(s, tc_errors);

  tc_edge = tcase_create("Edge Cases");
  tcase_add_test(tc_edge, test_inverse_1x1);
  tcase_add_test(tc_edge, test_inverse_1x1_negative);
  tcase_add_test(tc_edge, test_inverse_1x1_fractional);
  tcase_add_test(tc_edge, test_inverse_1x1_large);
  tcase_add_test(tc_edge, test_inverse_1x1_small);
  suite_add_tcase(s, tc_edge);

  tc_core = tcase_create("Core");
  tcase_add_test(tc_core, test_inverse_2x2);
  tcase_add_test(tc_core, test_inverse_2x2_negative);
  tcase_add_test(tc_core, test_inverse_2x2_fractional);
  tcase_add_test(tc_core, test_inverse_2x2_unity);
  tcase_add_test(tc_core, test_inverse_3x3);
  tcase_add_test(tc_core, test_inverse_3x3_identity);
  tcase_add_test(tc_core, test_inverse_3x3_negative);
  suite_add_tcase(s, tc_core);

  tc_large = tcase_create("Large Matrices");
  tcase_add_test(tc_large, test_inverse_4x4);
  tcase_add_test(tc_large, test_inverse_5x5_diagonal);
  suite_add_tcase(s, tc_large);

  tc_special = tcase_create("Special Cases");
  tcase_add_test(tc_special, test_inverse_precision);
  tcase_add_test(tc_special, test_inverse_verify_calculation);
  tcase_add_test(tc_special, test_inverse_near_singular);
  tcase_add_test(tc_special, test_inverse_reuse_result);
  suite_add_tcase(s, tc_special);

  return s;
}