// tests/s21_determinant_tests.c
#include <check.h>
#include <float.h>
#include <math.h>

#include "../s21_matrix.h"

#define EPS 1e-6
#define DBLEQ(a, b) (fabs((a) - (b)) < EPS)

START_TEST(det_null_A) {
  double out = 0.0;
  ck_assert_int_eq(s21_determinant(NULL, &out), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(det_null_result_ptr) {
  matrix_t A;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 42.0;
  ck_assert_int_eq(s21_determinant(&A, NULL), S21_INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_null_inner_ptr) {
  matrix_t A;
  A.rows = 2;
  A.columns = 2;
  A.matrix = NULL;
  double out = 0.0;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(det_nonpositive_size) {
  matrix_t A;
  A.rows = 0;
  A.columns = 0;
  A.matrix = NULL;
  double out = 0.0;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(det_negative_size) {
  matrix_t A;
  A.rows = -1;
  A.columns = 2;
  A.matrix = (double **)0x1;
  double out = 0.0;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(det_not_square_rectangular) {
  matrix_t A;
  s21_create_matrix(2, 3, &A);
  double out = 0.0;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_not_square_1x2) {
  matrix_t A;
  s21_create_matrix(1, 2, &A);
  double out = 0.0;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_not_square_3x4) {
  matrix_t A;
  s21_create_matrix(3, 4, &A);
  double out = 0.0;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

// --- Основные тесты детерминанта ---

START_TEST(det_1x1_positive) {
  matrix_t A;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 7.5;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 7.5));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_1x1_negative) {
  matrix_t A;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = -7.5;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, -7.5));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_1x1_zero) {
  matrix_t A;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 0.0;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 0.0));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_1x1_large) {
  matrix_t A;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = DBL_MAX;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, DBL_MAX));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_2x2_basic) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, -2.0));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_2x2_negative) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[1][0] = -3.0;
  A.matrix[1][1] = -4.0;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, -2.0));  // (-1)*(-4) - (-2)*(-3) = 4 - 6 = -2
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_2x2_fractional) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 0.5;
  A.matrix[0][1] = 1.5;
  A.matrix[1][0] = 2.5;
  A.matrix[1][1] = 3.5;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, -2.0));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_2x2_zero) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 2.0;
  A.matrix[1][1] = 4.0;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 0.0));  // 1*4 - 2*2 = 4 - 4 = 0
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_3x3_known) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 1;
  A.matrix[1][2] = 4;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = 6;
  A.matrix[2][2] = 0;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 1.0));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_3x3_identity) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  // Единичная матрица
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 1.0));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_3x3_zeros) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  // Нулевая матрица
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = 0.0;
    }
  }
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 0.0));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_3x3_negative) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = -1;
  A.matrix[0][1] = -2;
  A.matrix[0][2] = -3;
  A.matrix[1][0] = -4;
  A.matrix[1][1] = -5;
  A.matrix[1][2] = -6;
  A.matrix[2][0] = -7;
  A.matrix[2][1] = -8;
  A.matrix[2][2] = -9;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 0.0));  // Вырожденная матрица
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_3x3_large_numbers) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1e6;
  A.matrix[0][1] = 2e6;
  A.matrix[0][2] = 3e6;
  A.matrix[1][0] = 4e6;
  A.matrix[1][1] = 5e6;
  A.matrix[1][2] = 6e6;
  A.matrix[2][0] = 7e6;
  A.matrix[2][1] = 8e6;
  A.matrix[2][2] = 9e6;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 0.0));  // Вырожденная матрица
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_singular_equal_rows) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 2;
  A.matrix[0][1] = 5;
  A.matrix[0][2] = -3;
  A.matrix[1][0] = 1;
  A.matrix[1][1] = -2;
  A.matrix[1][2] = 1;
  A.matrix[2][0] = 1;
  A.matrix[2][1] = -2;
  A.matrix[2][2] = 1;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 0.0));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_singular_equal_columns) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 1;
  A.matrix[0][2] = 1;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 2;
  A.matrix[1][2] = 2;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 3;
  A.matrix[2][2] = 3;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 0.0));
  s21_remove_matrix(&A);
}
END_TEST

// --- Большие матрицы ---

START_TEST(det_4x4_basic) {
  matrix_t A;
  s21_create_matrix(4, 4, &A);
  // Матрица с известным детерминантом
  double values[4][4] = {
      {1, 0, 2, -1}, {3, 0, 0, 5}, {2, 1, 4, -3}, {1, 0, 5, 0}};
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      A.matrix[i][j] = values[i][j];
    }
  }
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 30.0));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_4x4_identity) {
  matrix_t A;
  s21_create_matrix(4, 4, &A);
  // Единичная матрица 4x4
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 1.0));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_5x5_diagonal) {
  matrix_t A;
  s21_create_matrix(5, 5, &A);
  // Диагональная матрица
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      A.matrix[i][j] = (i == j) ? (i + 1.0) : 0.0;
    }
  }
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 120.0));  // 1 * 2 * 3 * 4 * 5 = 120
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_5x5_triangular) {
  matrix_t A;
  s21_create_matrix(5, 5, &A);
  // Верхняя треугольная матрица
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      A.matrix[i][j] = (j >= i) ? (i * 5 + j + 1) : 0.0;
    }
  }
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  // Детерминант треугольной матрицы = произведение диагональных элементов
  double expected = 1.0;
  for (int i = 0; i < 5; i++) {
    expected *= A.matrix[i][i];
  }
  ck_assert(DBLEQ(out, expected));
  s21_remove_matrix(&A);
}
END_TEST

// --- Специальные случаи ---

START_TEST(det_precision_test) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  // Тест на точность вычислений
  A.matrix[0][0] = 0.123456789;
  A.matrix[0][1] = 0.987654321;
  A.matrix[1][0] = 0.555555555;
  A.matrix[1][1] = 0.444444444;

  double expected = 0.123456789 * 0.444444444 - 0.987654321 * 0.555555555;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(fabs(out - expected) < 1e-9);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_reuse_output_var) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 3;
  A.matrix[0][1] = 8;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 6;

  double out = 999.0;  // начальное значение
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, -14.0));  // 3*6 - 8*4 = 18 - 32 = -14

  // Повторное использование той же переменной
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, -2.0));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_sequential_calls) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);

  A.matrix[0][0] = 5;
  A.matrix[0][1] = 6;
  A.matrix[1][0] = 7;
  A.matrix[1][1] = 8;

  B.matrix[0][0] = 1;
  B.matrix[0][1] = 2;
  B.matrix[0][2] = 3;
  B.matrix[1][0] = 4;
  B.matrix[1][1] = 5;
  B.matrix[1][2] = 6;
  B.matrix[2][0] = 7;
  B.matrix[2][1] = 8;
  B.matrix[2][2] = 9;

  double detA = 0.0, detB = 0.0;
  ck_assert_int_eq(s21_determinant(&A, &detA), S21_OK);
  ck_assert_int_eq(s21_determinant(&B, &detB), S21_OK);

  ck_assert(DBLEQ(detA, -2.0));  // 5*8 - 6*7 = 40 - 42 = -2
  ck_assert(DBLEQ(detB, 0.0));   // Вырожденная матрица

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// --- Стресс-тесты ---

START_TEST(det_large_matrix_6x6) {
  matrix_t A;
  s21_create_matrix(6, 6, &A);
  // Заполняем простыми значениями
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 6; j++) {
      A.matrix[i][j] = i * 6 + j + 1;
    }
  }
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  // Для этой конкретной матрицы детерминант должен быть 0
  ck_assert(DBLEQ(out, 0.0));
  s21_remove_matrix(&A);
}
END_TEST

Suite *s21_determinant_suite(void) {
  Suite *s = suite_create("s21_determinant");
  TCase *tc_core = tcase_create("Core");
  TCase *tc_errors = tcase_create("Error Cases");
  TCase *tc_large = tcase_create("Large Matrices");
  TCase *tc_special = tcase_create("Special Cases");

  // Ошибки
  tcase_add_test(tc_errors, det_null_A);
  tcase_add_test(tc_errors, det_null_result_ptr);
  tcase_add_test(tc_errors, det_null_inner_ptr);
  tcase_add_test(tc_errors, det_nonpositive_size);
  tcase_add_test(tc_errors, det_negative_size);
  tcase_add_test(tc_errors, det_not_square_rectangular);
  tcase_add_test(tc_errors, det_not_square_1x2);
  tcase_add_test(tc_errors, det_not_square_3x4);

  // Основные тесты
  tcase_add_test(tc_core, det_1x1_positive);
  tcase_add_test(tc_core, det_1x1_negative);
  tcase_add_test(tc_core, det_1x1_zero);
  tcase_add_test(tc_core, det_1x1_large);
  tcase_add_test(tc_core, det_2x2_basic);
  tcase_add_test(tc_core, det_2x2_negative);
  tcase_add_test(tc_core, det_2x2_fractional);
  tcase_add_test(tc_core, det_2x2_zero);
  tcase_add_test(tc_core, det_3x3_known);
  tcase_add_test(tc_core, det_3x3_identity);
  tcase_add_test(tc_core, det_3x3_zeros);
  tcase_add_test(tc_core, det_3x3_negative);
  tcase_add_test(tc_core, det_3x3_large_numbers);
  tcase_add_test(tc_core, det_singular_equal_rows);
  tcase_add_test(tc_core, det_singular_equal_columns);

  // Большие матрицы
  tcase_add_test(tc_large, det_4x4_basic);
  tcase_add_test(tc_large, det_4x4_identity);
  tcase_add_test(tc_large, det_5x5_diagonal);
  tcase_add_test(tc_large, det_5x5_triangular);
  tcase_add_test(tc_large, det_large_matrix_6x6);

  // Специальные случаи
  tcase_add_test(tc_special, det_precision_test);
  tcase_add_test(tc_special, det_reuse_output_var);
  tcase_add_test(tc_special, det_sequential_calls);

  suite_add_tcase(s, tc_errors);
  suite_add_tcase(s, tc_core);
  suite_add_tcase(s, tc_large);
  suite_add_tcase(s, tc_special);

  return s;
}