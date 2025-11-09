// tests/s21_sum_matrix_tests.c
#include <check.h>
#include <math.h>
#include "../s21_matrix.h"

#define EPS 1e-6

// --- helpers ---
static void fill_seq(matrix_t *M, double start, double step) {
  double v = start;
  for (int i = 0; i < M->rows; ++i) {
    for (int j = 0; j < M->columns; ++j) {
      M->matrix[i][j] = v;
      v += step;
    }
  }
}

// ============ POSITIVE ============

START_TEST(sum_ok_basic) {
  matrix_t A = {0}, B = {0}, R = {0};

  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 3, &B), S21_OK);

  fill_seq(&A, 1.0, 1.0);   // 1 2 3 / 4 5 6
  fill_seq(&B, -1.0, 0.5);  // -1 -0.5 0 / 0.5 1 1.5

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_OK);

  // размеры результата равны размерам A/B
  ck_assert_int_eq(R.rows, 2);
  ck_assert_int_eq(R.columns, 3);

  // проверяем значения поэлементно
  ck_assert_double_eq_tol(R.matrix[0][0], 0.0, EPS);   // 1 + (-1)
  ck_assert_double_eq_tol(R.matrix[0][1], 1.5, EPS);   // 2 + (-0.5)
  ck_assert_double_eq_tol(R.matrix[0][2], 3.0, EPS);   // 3 + 0
  ck_assert_double_eq_tol(R.matrix[1][0], 4.5, EPS);   // 4 + 0.5
  ck_assert_double_eq_tol(R.matrix[1][1], 6.0, EPS);   // 5 + 1
  ck_assert_double_eq_tol(R.matrix[1][2], 7.5, EPS);   // 6 + 1.5

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// ============ NULL / pointer guards ============

START_TEST(sum_null_A) {
  matrix_t B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &B), S21_OK);
  int rc = s21_sum_matrix(NULL, &B, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_null_B) {
  matrix_t A = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  int rc = s21_sum_matrix(&A, NULL, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(sum_null_result) {
  matrix_t A = {0}, B = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(1, 1, &B), S21_OK);
  int rc = s21_sum_matrix(&A, &B, NULL);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_null_A_matrix) {
  matrix_t A = {0}, B = {0}, R = {0};
  // Создаем B нормально
  ck_assert_int_eq(s21_create_matrix(1, 1, &B), S21_OK);
  // A с нулевым указателем matrix (имитируем "неинициализированную" матрицу)
  A.rows = 1; A.columns = 1; A.matrix = NULL;
  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_null_B_matrix) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  B.rows = 1; B.columns = 1; B.matrix = NULL;
  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

// ============ invalid dimensions ============

START_TEST(sum_invalid_dims_A_zero_rows) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(1, 1, &B), S21_OK);

  // Имитируем испорченные размеры (но matrix не NULL, чтобы пройти первый if)
  A.rows = 0;

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);

  // вернем валидные размеры, чтобы корректно освободить
  A.rows = 1;
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_invalid_dims_B_zero_cols) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(1, 1, &B), S21_OK);

  B.columns = 0;

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);

  B.columns = 1;
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// ============ size mismatch ============

START_TEST(sum_mismatch_sizes_rows) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(3, 2, &B), S21_OK);

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sum_mismatch_sizes_cols) {
  matrix_t A = {0}, B = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 3, &B), S21_OK);

  int rc = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(rc, S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// ============ suite ============

Suite *suite_s21_sum_matrix(void) {
  Suite *s = suite_create("s21_sum_matrix");

  TCase *tc_pos = tcase_create("positive");
  tcase_add_test(tc_pos, sum_ok_basic);
  suite_add_tcase(s, tc_pos);

  TCase *tc_nulls = tcase_create("null_and_pointers");
  tcase_add_test(tc_nulls, sum_null_A);
  tcase_add_test(tc_nulls, sum_null_B);
  tcase_add_test(tc_nulls, sum_null_result);
  tcase_add_test(tc_nulls, sum_null_A_matrix);
  tcase_add_test(tc_nulls, sum_null_B_matrix);
  suite_add_tcase(s, tc_nulls);

  TCase *tc_invalid = tcase_create("invalid_dims");
  tcase_add_test(tc_invalid, sum_invalid_dims_A_zero_rows);
  tcase_add_test(tc_invalid, sum_invalid_dims_B_zero_cols);
  suite_add_tcase(s, tc_invalid);

  TCase *tc_mismatch = tcase_create("mismatch_sizes");
  tcase_add_test(tc_mismatch, sum_mismatch_sizes_rows);
  tcase_add_test(tc_mismatch, sum_mismatch_sizes_cols);
  suite_add_tcase(s, tc_mismatch);

  return s;
}
