#include <check.h>
#include <math.h>
#include "../s21_matrix.h"

START_TEST(eq_equal_matrices) {
    matrix_t A, B;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(2, 2, &B);

    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0;
    A.matrix[1][0] = 3.0; A.matrix[1][1] = 4.0;

    B.matrix[0][0] = 1.0; B.matrix[0][1] = 2.0;
    B.matrix[1][0] = 3.0; B.matrix[1][1] = 4.0;

    ck_assert_int_eq(s21_eq_matrix(&A, &B), 1);

    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_different_matrices) {
    matrix_t A, B;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(2, 2, &B);

    A.matrix[0][0] = 1.0;
    B.matrix[0][0] = 2.0;

    ck_assert_int_eq(s21_eq_matrix(&A, &B), 0);

    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_different_sizes) {
    matrix_t A, B;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(3, 2, &B);

    ck_assert_int_eq(s21_eq_matrix(&A, &B), 0);

    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_null_matrix_struct) {
    matrix_t A;
    s21_create_matrix(2, 2, &A);

    // Второй аргумент NULL
    ck_assert_int_eq(s21_eq_matrix(&A, NULL), S21_INCORRECT_MATRIX);
    // Первый аргумент NULL
    ck_assert_int_eq(s21_eq_matrix(NULL, &A), S21_INCORRECT_MATRIX);

    s21_remove_matrix(&A);
}
END_TEST

START_TEST(eq_null_inner_pointer) {
    matrix_t A, B;
    s21_create_matrix(2, 2, &A);

    // Создаём структуру B, но без выделения памяти под matrix
    B.rows = 2;
    B.columns = 2;
    B.matrix = NULL;

    ck_assert_int_eq(s21_eq_matrix(&A, &B), S21_INCORRECT_MATRIX);

    s21_remove_matrix(&A);
}
END_TEST

START_TEST(eq_precision_test) {
    matrix_t A, B;
    s21_create_matrix(1, 1, &A);
    s21_create_matrix(1, 1, &B);

    A.matrix[0][0] = 1.0000000;
    B.matrix[0][0] = 1.0000005; // Разница меньше 1e-6 → считать равными

    ck_assert_int_eq(s21_eq_matrix(&A, &B), 1);

    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

Suite* s21_eq_matrix_suite(void) {
    Suite *s;
    TCase *tc;

    s = suite_create("s21_eq_matrix");
    tc = tcase_create("Core");

    tcase_add_test(tc, eq_equal_matrices);
    tcase_add_test(tc, eq_different_matrices);
    tcase_add_test(tc, eq_different_sizes);
    tcase_add_test(tc, eq_null_matrix_struct);
    tcase_add_test(tc, eq_null_inner_pointer);
    tcase_add_test(tc, eq_precision_test);

    suite_add_tcase(s, tc);
    return s;
}
