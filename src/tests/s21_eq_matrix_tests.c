#include <check.h>
#include <math.h>

#include "../s21_matrix.h"

START_TEST(test_eq_matrix_basic_equal) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 1.0;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 4.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_basic_not_equal) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 1.0;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 5.0;  // Different value

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_different_dimensions) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);  // Different dimensions

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_different_rows) {
  matrix_t A, B;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 3, &B);  // Different rows

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_different_columns) {
  matrix_t A, B;
  s21_create_matrix(3, 2, &A);
  s21_create_matrix(3, 3, &B);  // Different columns

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_with_precision) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  // Values within precision (1e-6)
  A.matrix[0][0] = 1.0000005;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 1.0000004;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 4.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_outside_precision) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  // Values outside precision (1e-6)
  A.matrix[0][0] = 1.000001;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 1.000002;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 4.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_negative_values) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[1][0] = -3.0;
  A.matrix[1][1] = -4.0;

  B.matrix[0][0] = -1.0;
  B.matrix[0][1] = -2.0;
  B.matrix[1][0] = -3.0;
  B.matrix[1][1] = -4.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_large_values) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1e6;
  A.matrix[0][1] = 2e6;
  A.matrix[1][0] = 3e6;
  A.matrix[1][1] = 4e6;

  B.matrix[0][0] = 1e6;
  B.matrix[0][1] = 2e6;
  B.matrix[1][0] = 3e6;
  B.matrix[1][1] = 4e6;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_small_values) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1e-6;
  A.matrix[0][1] = 2e-6;
  A.matrix[1][0] = 3e-6;
  A.matrix[1][1] = 4e-6;

  B.matrix[0][0] = 1e-6;
  B.matrix[0][1] = 2e-6;
  B.matrix[1][0] = 3e-6;
  B.matrix[1][1] = 4e-6;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_null_A) {
  matrix_t B;
  s21_create_matrix(2, 2, &B);

  ck_assert_int_eq(s21_eq_matrix(NULL, &B), FAILURE);

  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_null_B) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  ck_assert_int_eq(s21_eq_matrix(&A, NULL), FAILURE);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_eq_matrix_both_null) {
  ck_assert_int_eq(s21_eq_matrix(NULL, NULL), FAILURE);
}
END_TEST

START_TEST(test_eq_matrix_null_matrix_A) {
  matrix_t A = {0}, B;
  s21_create_matrix(2, 2, &B);

  // A.matrix is NULL
  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_null_matrix_B) {
  matrix_t A, B = {0};
  s21_create_matrix(2, 2, &A);

  // B.matrix is NULL
  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_eq_matrix_both_null_matrix) {
  matrix_t A = {0}, B = {0};

  // Both matrices have NULL matrix pointers
  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
}
END_TEST

START_TEST(test_eq_matrix_negative_rows_A) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &B);

  A.rows = -1;
  A.columns = 2;
  A.matrix = NULL;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_negative_columns_A) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &B);

  A.rows = 2;
  A.columns = -1;
  A.matrix = NULL;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_negative_rows_B) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);

  B.rows = -1;
  B.columns = 2;
  B.matrix = NULL;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_eq_matrix_negative_columns_B) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);

  B.rows = 2;
  B.columns = -1;
  B.matrix = NULL;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_eq_matrix_break_early) {
  matrix_t A, B;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  // Fill with same values except one different value in the middle
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = i * 3 + j + 1;
      B.matrix[i][j] = i * 3 + j + 1;
    }
  }
  // Make one value different
  B.matrix[1][1] = 999.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_1x1_equal) {
  matrix_t A, B;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);

  A.matrix[0][0] = 42.0;
  B.matrix[0][0] = 42.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_1x1_not_equal) {
  matrix_t A, B;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);

  A.matrix[0][0] = 42.0;
  B.matrix[0][0] = 43.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

Suite *s21_eq_matrix_suite(void) {
  Suite *s;
  TCase *tc_core;
  TCase *tc_boundary;
  TCase *tc_errors;

  s = suite_create("s21_eq_matrix");

  tc_core = tcase_create("Core");
  tcase_add_test(tc_core, test_eq_matrix_basic_equal);
  tcase_add_test(tc_core, test_eq_matrix_basic_not_equal);
  tcase_add_test(tc_core, test_eq_matrix_different_dimensions);
  tcase_add_test(tc_core, test_eq_matrix_different_rows);
  tcase_add_test(tc_core, test_eq_matrix_different_columns);
  tcase_add_test(tc_core, test_eq_matrix_with_precision);
  tcase_add_test(tc_core, test_eq_matrix_outside_precision);
  tcase_add_test(tc_core, test_eq_matrix_negative_values);
  tcase_add_test(tc_core, test_eq_matrix_large_values);
  tcase_add_test(tc_core, test_eq_matrix_small_values);
  tcase_add_test(tc_core, test_eq_matrix_break_early);
  tcase_add_test(tc_core, test_eq_matrix_1x1_equal);
  tcase_add_test(tc_core, test_eq_matrix_1x1_not_equal);
  suite_add_tcase(s, tc_core);

  tc_boundary = tcase_create("Boundary");
  tcase_add_test(tc_boundary, test_eq_matrix_null_A);
  tcase_add_test(tc_boundary, test_eq_matrix_null_B);
  tcase_add_test(tc_boundary, test_eq_matrix_both_null);
  tcase_add_test(tc_boundary, test_eq_matrix_null_matrix_A);
  tcase_add_test(tc_boundary, test_eq_matrix_null_matrix_B);
  tcase_add_test(tc_boundary, test_eq_matrix_both_null_matrix);
  suite_add_tcase(s, tc_boundary);

  tc_errors = tcase_create("Errors");
  tcase_add_test(tc_errors, test_eq_matrix_negative_rows_A);
  tcase_add_test(tc_errors, test_eq_matrix_negative_columns_A);
  tcase_add_test(tc_errors, test_eq_matrix_negative_rows_B);
  tcase_add_test(tc_errors, test_eq_matrix_negative_columns_B);
  suite_add_tcase(s, tc_errors);

  return s;
}