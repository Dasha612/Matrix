#include <check.h>
#include <stdlib.h>
#include <stdio.h>

#include "../s21_matrix.h"

// --- Тесты ---

// 1) Вызов с NULL-указателем — не должен падать.
START_TEST(remove_null_pointer) {
  s21_remove_matrix(NULL);  // если бы был segfault — тест бы упал
}
END_TEST

// 2) Вызов на пустой структуре — безопасен, поля остаются нулевыми.
START_TEST(remove_on_empty_struct) {
  matrix_t A = (matrix_t){0};
  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 3) Нормальный сценарий: создали -> заполнили -> удалили -> проверили обнуление полей.
START_TEST(remove_after_create_small) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);

  A.matrix[0][0] = 42.0;  // что-то записали, чтобы точно было, что память выделена

  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 4) Идемпотентность: повторный вызов безопасен и не падает.
START_TEST(double_remove_is_safe) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(3, 3, &A), S21_OK);

  s21_remove_matrix(&A);
  // второй раз на уже "пустой" структуре
  s21_remove_matrix(&A);

  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 5) «Полупустая» структура: rows/cols заполнены, но matrix == NULL.
// Текущая реализация (if (A && A->matrix)) не трогает rows/cols в этом случае — проверим именно это поведение.
START_TEST(remove_with_null_matrix_field_only) {
  matrix_t A;
  A.matrix  = NULL;
  A.rows    = 5;
  A.columns = 7;

  s21_remove_matrix(&A);

  // matrix должен остаться NULL; rows/cols — без изменений (согласно реализации с проверкой A && A->matrix)
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 5);
  ck_assert_int_eq(A.columns, 7);
}
END_TEST

// 6) Чуть крупнее размер: создать/удалить — убедиться в корректной очистке.
START_TEST(remove_after_create_bigger) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(50, 40, &A), S21_OK);
  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// --- Сборка suite/runner ---

Suite* s21_remove_matrix_suite(void) {
  Suite* s = suite_create("s21_remove_matrix");

  TCase* tc_core = tcase_create("core");
  tcase_add_test(tc_core, remove_null_pointer);
  tcase_add_test(tc_core, remove_on_empty_struct);
  tcase_add_test(tc_core, remove_after_create_small);
  tcase_add_test(tc_core, double_remove_is_safe);
  tcase_add_test(tc_core, remove_with_null_matrix_field_only);
  tcase_add_test(tc_core, remove_after_create_bigger);

  suite_add_tcase(s, tc_core);
  return s;
}