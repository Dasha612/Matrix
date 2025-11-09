#include <check.h>
#include <stdlib.h>
#include <math.h>
#include "../s21_matrix.h"

static void fill_seq(matrix_t *M, double start) {
  double v = start;
  for (int i = 0; i < M->rows; ++i)
    for (int j = 0; j < M->columns; ++j)
      M->matrix[i][j] = v++;
}

START_TEST(sub_ok_2x3) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 3, &B), S21_OK);

  fill_seq(&A, 1.0);         // 1..6
  fill_seq(&B, 0.5);         // 0.5..5.5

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

  A.matrix[0][0] = -1; A.matrix[0][1] = 2;
  A.matrix[1][0] = 5;  A.matrix[1][1] = -7;

  B.matrix[0][0] = 3;  B.matrix[0][1] = -4;
  B.matrix[1][0] = 1;  B.matrix[1][1] =  2;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);

  ck_assert_double_eq(R.matrix[0][0], -4);
  ck_assert_double_eq(R.matrix[0][1],  6);
  ck_assert_double_eq(R.matrix[1][0],  4);
  ck_assert_double_eq(R.matrix[1][1], -9);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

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
  A.rows = 0; A.columns = 2;
  B.rows = 0; B.columns = 2;
  A.matrix = (double**)0x1;  // фиктивные непустые указатели, чтобы пройти первую проверку
  B.matrix = (double**)0x1;
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_INCORRECT_MATRIX);

  A.rows = 2; A.columns = -1;
  B.rows = 2; B.columns = -1;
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

Suite* sub_suite(void) {
  Suite *s = suite_create("s21_sub_matrix");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, sub_ok_2x3);
  tcase_add_test(tc, sub_ok_negatives);
  tcase_add_test(tc, err_null_pointers);
  tcase_add_test(tc, err_non_positive_sizes);
  tcase_add_test(tc, err_size_mismatch_calc_error);
  suite_add_tcase(s, tc);
  return s;
}

