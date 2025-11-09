// tests/s21_mult_number_tests.c
#include <check.h>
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
  matrix_t A = { .matrix = NULL, .rows = 2, .columns = 2 };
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
  matrix_t A = { .matrix = (double**)0x1, .rows = 0, .columns = 3 }; // rows<=0
  matrix_t R;
  int rc = s21_mult_number(&A, 3.0, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(mult_num_zero_cols) {
  matrix_t A = { .matrix = (double**)0x1, .rows = 3, .columns = 0 }; // cols<=0
  matrix_t R;
  int rc = s21_mult_number(&A, -1.0, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

// ---------- POSITIVE: regular multiply ----------
START_TEST(mult_num_regular_positive) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);
  // Fill A:
  double v = 1.0;
  for (int i = 0; i < A.rows; ++i)
    for (int j = 0; j < A.columns; ++j)
      A.matrix[i][j] = v++;

  double k = 2.5;
  int rc = s21_mult_number(&A, k, &R);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(R.rows, A.rows);
  ck_assert_int_eq(R.columns, A.columns);

  for (int i = 0; i < A.rows; ++i)
    for (int j = 0; j < A.columns; ++j)
      ck_assert_msg(fabs(R.matrix[i][j] - (A.matrix[i][j] * k)) < EPS,
                    "Mismatch at (%d,%d): got %f, exp %f",
                    i, j, R.matrix[i][j], A.matrix[i][j] * k);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(mult_num_by_zero) {
  matrix_t A, R;
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  A.matrix[0][0] = -3.0; A.matrix[0][1] = 5.0;
  A.matrix[1][0] = 7.2;  A.matrix[1][1] = -1.1;

  int rc = s21_mult_number(&A, 0.0, &R);
  ck_assert_int_eq(rc, S21_OK);

  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 2; ++j)
      ck_assert(fabs(R.matrix[i][j] - 0.0) < EPS);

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

  ck_assert(fabs(R.matrix[0][0] - (1.0  * k)) < EPS);
  ck_assert(fabs(R.matrix[0][1] - (-2.0 * k)) < EPS);
  ck_assert(fabs(R.matrix[0][2] - (3.5  * k)) < EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

Suite *mult_number_suite(void) {
  Suite *s = suite_create("s21_mult_number");
  TCase *tc_neg = tcase_create("negatives");
  TCase *tc_pos = tcase_create("positives");

  // Negative cases
  tcase_add_test(tc_neg, mult_num_null_A_ptr);
  tcase_add_test(tc_neg, mult_num_null_A_matrix);
  tcase_add_test(tc_neg, mult_num_null_result_ptr);
  tcase_add_test(tc_neg, mult_num_zero_rows);
  tcase_add_test(tc_neg, mult_num_zero_cols);

  // Positive cases
  tcase_add_test(tc_pos, mult_num_regular_positive);
  tcase_add_test(tc_pos, mult_num_by_zero);
  tcase_add_test(tc_pos, mult_num_negative_scalar);

  suite_add_tcase(s, tc_neg);
  suite_add_tcase(s, tc_pos);
  return s;
}

