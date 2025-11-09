// tests/s21_determinant_tests.c
#include <check.h>
#include <math.h>
#include "../s21_matrix.h"

#define EPS 1e-6
#define DBLEQ(a,b) (fabs((a) - (b)) < EPS)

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
  A.matrix = NULL; // структура есть, памяти под матрицу нет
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

START_TEST(det_not_square) {
  matrix_t A;
  s21_create_matrix(2, 3, &A);  // прямоугольная
  double out = 0.0;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_1x1) {
  matrix_t A;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = -7.5;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, -7.5));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_2x2) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  // |a b| = a*d - b*c  =  (1*4 - 2*3) = -2
  // |c d|
  A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0; A.matrix[1][1] = 4.0;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, -2.0));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_3x3) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  // Матрица с det = 1
  // [1 2 3]
  // [0 1 4]
  // [5 6 0]
  A.matrix[0][0] = 1; A.matrix[0][1] = 2; A.matrix[0][2] = 3;
  A.matrix[1][0] = 0; A.matrix[1][1] = 1; A.matrix[1][2] = 4;
  A.matrix[2][0] = 5; A.matrix[2][1] = 6; A.matrix[2][2] = 0;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 1.0));
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_singular) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  // Вырожденная: две равные строки → det = 0
  // [2 5 -3]
  // [1 -2  1]
  // [1 -2  1]
  A.matrix[0][0] = 2; A.matrix[0][1] = 5;  A.matrix[0][2] = -3;
  A.matrix[1][0] = 1; A.matrix[1][1] = -2; A.matrix[1][2] = 1;
  A.matrix[2][0] = 1; A.matrix[2][1] = -2; A.matrix[2][2] = 1;
  double out = NAN;
  ck_assert_int_eq(s21_determinant(&A, &out), S21_OK);
  ck_assert(DBLEQ(out, 0.0));
  s21_remove_matrix(&A);
}
END_TEST

Suite *s21_determinant_suite(void) {
  Suite *s = suite_create("s21_determinant");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, det_null_A);
  tcase_add_test(tc, det_null_result_ptr);
  tcase_add_test(tc, det_null_inner_ptr);
  tcase_add_test(tc, det_nonpositive_size);
  tcase_add_test(tc, det_not_square);
  tcase_add_test(tc, det_1x1);
  tcase_add_test(tc, det_2x2);
  tcase_add_test(tc, det_3x3);
  tcase_add_test(tc, det_singular);

  suite_add_tcase(s, tc);
  return s;
}
