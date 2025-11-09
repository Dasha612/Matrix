#include <check.h>
#include <math.h>
#include "../s21_matrix.h"

START_TEST(comp_null_A) {
  matrix_t R;
  ck_assert_int_eq(s21_calc_complements(NULL, &R), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(comp_null_result) {
  matrix_t A;
  s21_create_matrix(1, 1, &A);
  ck_assert_int_eq(s21_calc_complements(&A, NULL), S21_INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(comp_null_inner_ptr) {
  matrix_t A, R;
  A.rows = 2; A.columns = 2; A.matrix = NULL;
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(comp_invalid_dims_nonpositive) {
  matrix_t A, R;
  A.rows = -1; A.columns = 3;
  A.matrix = (double**)0x1; // фиктивный ненулевой указатель
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(comp_not_square) {
  matrix_t A, R;
  s21_create_matrix(2, 3, &A);  // не квадратная
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(comp_1x1_identity) {
  matrix_t A, R;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 7.5;
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  ck_assert_int_eq(R.rows, 1);
  ck_assert_int_eq(R.columns, 1);
  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_2x2_basic) {
  matrix_t A, R;
  s21_create_matrix(2, 2, &A);
  // [[1, 2],
  //  [3, 4]]
  A.matrix[0][0] = 1; A.matrix[0][1] = 2;
  A.matrix[1][0] = 3; A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  // Кофакторы: [[ 4, -3],
  //             [-2,  1]]
  ck_assert_double_eq_tol(R.matrix[0][0],  4.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], -3.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], -2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1],  1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_3x3_known) {
  matrix_t A, R;
  s21_create_matrix(3, 3, &A);
  // Классический пример (инвертируемая матрица):
  // [[1, 2, 3],
  //  [0, 4, 5],
  //  [1, 0, 6]]
  A.matrix[0][0] = 1; A.matrix[0][1] = 2; A.matrix[0][2] = 3;
  A.matrix[1][0] = 0; A.matrix[1][1] = 4; A.matrix[1][2] = 5;
  A.matrix[2][0] = 1; A.matrix[2][1] = 0; A.matrix[2][2] = 6;

  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  // Кофакторная матрица:
  // [[ 24,  5, -4],
  //  [-12,  3,  2],
  //  [ -2, -5,  4]]
  double exp[3][3] = {{24, 5, -4}, {-12, 3, 2}, {-2, -5, 4}};
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], exp[i][j], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

Suite* s21_calc_complements_suite(void) {
  Suite *s = suite_create("s21_calc_complements");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, comp_null_A);
  tcase_add_test(tc, comp_null_result);
  tcase_add_test(tc, comp_null_inner_ptr);
  tcase_add_test(tc, comp_invalid_dims_nonpositive);
  tcase_add_test(tc, comp_not_square);
  tcase_add_test(tc, comp_1x1_identity);
  tcase_add_test(tc, comp_2x2_basic);
  tcase_add_test(tc, comp_3x3_known);

  suite_add_tcase(s, tc);
  return s;
}
