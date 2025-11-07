#include <check.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "../s21_matrix.h"


static void assert_zero_initialized(const matrix_t *m) {
  for (int i = 0; i < m->rows; i++) {
    for (int j = 0; j < m->columns; j++) {
      ck_assert_msg(m->matrix[i][j] == 0.0,
                    "matrix[%d][%d] expected 0.0, got %.12g", i, j, m->matrix[i][j]);
    }
  }
}

// --- Тесты ---

START_TEST(create_valid_small) {
  matrix_t A = {0};
  int rc = s21_create_matrix(2, 3, &A);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_ptr_nonnull(A.matrix);
  ck_assert_int_eq(A.rows, 2);
  ck_assert_int_eq(A.columns, 3);
  assert_zero_initialized(&A);

  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

START_TEST(create_valid_square) {
  matrix_t A = {0};
  int rc = s21_create_matrix(5, 5, &A);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_ptr_nonnull(A.matrix);
  ck_assert_int_eq(A.rows, 5);
  ck_assert_int_eq(A.columns, 5);
  assert_zero_initialized(&A);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(invalid_null_result_ptr) {
  int rc = s21_create_matrix(2, 2, NULL);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(invalid_non_positive_rows) {
  matrix_t A = (matrix_t){0};
  ck_assert_int_eq(s21_create_matrix(0, 3, &A), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(-1, 3, &A), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(invalid_non_positive_cols) {
  matrix_t A = (matrix_t){0};
  ck_assert_int_eq(s21_create_matrix(3, 0, &A), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(3, -1, &A), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(remove_safe_on_empty) {
  // Должно быть безопасно вызывать remove на пустой структуре
  matrix_t A = (matrix_t){0};
  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

START_TEST(recreate_after_remove) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  A.matrix[0][0] = 123.0; // что-то записали
  s21_remove_matrix(&A);

  // Повторное создание должно снова обнулить содержимое
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  assert_zero_initialized(&A);
  s21_remove_matrix(&A);
}
END_TEST

// Необязательный/потенциально «тяжёлый» тест: попытка спровоцировать отказ аллокации.
// На некоторых окружениях он может проходить как OK, поэтому помечен как «мягкий».
// Оставь включённым, если у тебя есть ASAN/Valgrind и контролируемые ресурсы.
START_TEST(alloc_may_fail_large) {
  matrix_t A = {0};
  // Очень большие размеры — с высокой вероятностью приведут к ENOMEM, но не гарантированно.
  int rows = 50000, cols = 50000;
  int rc = s21_create_matrix(rows, cols, &A);
  if (rc == S21_OK) {
    // Если вдруг аллокация удалась — просто очистим и завершим тест без падения.
    s21_remove_matrix(&A);
  } else {
    ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  }
}
END_TEST

// --- Сборка suite/runner ---

Suite* s21_matrix_create_suite(void) {
  Suite* s = suite_create("s21_create_matrix");

  TCase* tc_core = tcase_create("core");
  tcase_add_test(tc_core, create_valid_small);
  tcase_add_test(tc_core, create_valid_square);
  tcase_add_test(tc_core, invalid_null_result_ptr);
  tcase_add_test(tc_core, invalid_non_positive_rows);
  tcase_add_test(tc_core, invalid_non_positive_cols);
  tcase_add_test(tc_core, remove_safe_on_empty);
  tcase_add_test(tc_core, recreate_after_remove);

  // Тест, который может быть «тяжёлым». При желании его можно закомментить.
  tcase_set_timeout(tc_core, 10); // на всякий
  tcase_add_test(tc_core, alloc_may_fail_large);

  suite_add_tcase(s, tc_core);
  return s;
}

