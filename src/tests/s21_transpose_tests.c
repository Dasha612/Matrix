// tests/s21_transpose_tests.c
#include <check.h>
#include "../s21_matrix.h"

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
  A.matrix = NULL;  // симулируем битую матрицу
  int rc = s21_transpose(&A, &res);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(transpose_invalid_dims_zero_rows) {
  matrix_t A, res;
  A.rows = 0;
  A.columns = 3;
  // даже если matrix NULL/не NULL — главное, что размеры невалидные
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

  A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0; A.matrix[1][1] = 4.0;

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

  // [ [1, 2, 3],
  //   [4, 5, 6] ]
  A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0; A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0; A.matrix[1][1] = 5.0; A.matrix[1][2] = 6.0;

  ck_assert_int_eq(s21_transpose(&A, &T), S21_OK);
  ck_assert_int_eq(T.rows, 3);
  ck_assert_int_eq(T.columns, 2);

  // Ожидаем:
  // [ [1, 4],
  //   [2, 5],
  //   [3, 6] ]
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

Suite *s21_transpose_suite(void) {
  Suite *s = suite_create("s21_transpose");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, transpose_null_A);
  tcase_add_test(tc, transpose_null_result);
  tcase_add_test(tc, transpose_inner_pointer_null);
  tcase_add_test(tc, transpose_invalid_dims_zero_rows);
  tcase_add_test(tc, transpose_invalid_dims_zero_cols);
  tcase_add_test(tc, transpose_1x1);
  tcase_add_test(tc, transpose_square_2x2);
  tcase_add_test(tc, transpose_rect_2x3_to_3x2);

  suite_add_tcase(s, tc);
  return s;
}
