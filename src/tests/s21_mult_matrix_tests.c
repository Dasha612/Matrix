#include <check.h>
#include "../s21_matrix.h"

static void set_row(double *row, const double *vals, int n) {
  for (int i = 0; i < n; ++i) row[i] = vals[i];
}

START_TEST(mult_ok_2x3_3x2) {
  matrix_t A, B, R;
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(3, 2, &B), S21_OK);

  // A = [1 2 3; 4 5 6]
  double a0[] = {1, 2, 3};
  double a1[] = {4, 5, 6};
  set_row(A.matrix[0], a0, 3);
  set_row(A.matrix[1], a1, 3);

  // B = [7 8; 9 10; 11 12]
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

  // ожидаем: [[58,64],[139,154]]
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
  A.matrix[0][1] =  2.0;
  A.matrix[0][2] =  3.0;

  B.matrix[0][0] = 4.0;
  B.matrix[1][0] = 0.5;
  B.matrix[2][0] = -2.0;

  int rc = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(R.rows, 1);
  ck_assert_int_eq(R.columns, 1);
  // -1*4 + 2*0.5 + 3*(-2) = -4 + 1 - 6 = -9
  ck_assert_double_eq_tol(R.matrix[0][0], -9.0, 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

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

START_TEST(mult_incorrect_nulls) {
  matrix_t A, B, R;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);

  ck_assert_int_eq(s21_mult_matrix(NULL, &B, &R), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_mult_matrix(&A, NULL, &R), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_mult_matrix(&A, &B, NULL), S21_INCORRECT_MATRIX);

  // сломанная matrix-подсхема
  matrix_t C = {0}, D = {0};
  ck_assert_int_eq(s21_mult_matrix(&C, &B, &R), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_mult_matrix(&A, &D, &R), S21_INCORRECT_MATRIX);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(mult_incorrect_nonpositive) {
  matrix_t A, B, R;
  // создаём валидные матрицы, потом временно «портим» размеры,
  // чтобы пройти ветку rows/cols <= 0 (matrix != NULL, иначе сработает ранний if)
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);

  int a_rows = A.rows, b_cols = B.columns;

  A.rows = 0;  // некорректный размер
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), S21_INCORRECT_MATRIX);
  A.rows = a_rows;

  B.columns = 0; // ещё один некорректный
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), S21_INCORRECT_MATRIX);
  B.columns = b_cols;

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

Suite *mult_suite(void) {
  Suite *s = suite_create("s21_mult_matrix");
  TCase *tc = tcase_create("mult");

  tcase_add_test(tc, mult_ok_2x3_3x2);
  tcase_add_test(tc, mult_ok_1x3_3x1);
  tcase_add_test(tc, mult_calc_error_dims);
  tcase_add_test(tc, mult_incorrect_nulls);
  tcase_add_test(tc, mult_incorrect_nonpositive);

  suite_add_tcase(s, tc);
  return s;
}
