#include <check.h>
#include <float.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "../s21_matrix.h"

static void assert_zero_initialized(const matrix_t* m) {
  for (int i = 0; i < m->rows; i++) {
    for (int j = 0; j < m->columns; j++) {
      ck_assert_msg(m->matrix[i][j] == 0.0,
                    "matrix[%d][%d] expected 0.0, got %.12g", i, j,
                    m->matrix[i][j]);
    }
  }
}

static void fill_matrix_sequential(matrix_t* m) {
  double counter = 1.0;
  for (int i = 0; i < m->rows; i++) {
    for (int j = 0; j < m->columns; j++) {
      m->matrix[i][j] = counter++;
    }
  }
}

// --- Основные тесты создания матриц ---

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

START_TEST(create_1x1_matrix) {
  matrix_t A = {0};
  int rc = s21_create_matrix(1, 1, &A);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_ptr_nonnull(A.matrix);
  ck_assert_int_eq(A.rows, 1);
  ck_assert_int_eq(A.columns, 1);
  ck_assert_double_eq(A.matrix[0][0], 0.0);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(create_1xN_matrix) {
  matrix_t A = {0};
  int rc = s21_create_matrix(1, 10, &A);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_ptr_nonnull(A.matrix);
  ck_assert_int_eq(A.rows, 1);
  ck_assert_int_eq(A.columns, 10);
  assert_zero_initialized(&A);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(create_Nx1_matrix) {
  matrix_t A = {0};
  int rc = s21_create_matrix(10, 1, &A);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_ptr_nonnull(A.matrix);
  ck_assert_int_eq(A.rows, 10);
  ck_assert_int_eq(A.columns, 1);
  assert_zero_initialized(&A);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(create_large_matrix) {
  matrix_t A = {0};
  int rc = s21_create_matrix(100, 100, &A);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_ptr_nonnull(A.matrix);
  ck_assert_int_eq(A.rows, 100);
  ck_assert_int_eq(A.columns, 100);

  // Проверяем что можем записать и прочитать значения
  A.matrix[50][50] = 42.5;
  ck_assert_double_eq(A.matrix[50][50], 42.5);

  s21_remove_matrix(&A);
}
END_TEST

// --- Тесты граничных значений ---

START_TEST(create_max_small_matrix) {
  matrix_t A = {0};
  int rc = s21_create_matrix(INT_MAX / 1000, 2, &A);
  if (rc == S21_OK) {
    ck_assert_ptr_nonnull(A.matrix);
    s21_remove_matrix(&A);
  }
  // Может вернуть либо OK, либо INCORRECT_MATRIX в зависимости от реализации
}
END_TEST

START_TEST(create_minimal_nonzero) {
  matrix_t A = {0};
  int rc = s21_create_matrix(1, 1, &A);
  ck_assert_int_eq(rc, S21_OK);
  ck_assert_ptr_nonnull(A.matrix);
  s21_remove_matrix(&A);
}
END_TEST

// --- Тесты ошибок ---

START_TEST(invalid_null_result_ptr) {
  int rc = s21_create_matrix(2, 2, NULL);
  ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(invalid_non_positive_rows) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(0, 3, &A), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(-1, 3, &A), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(-100, 3, &A), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(invalid_non_positive_cols) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(3, 0, &A), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(3, -1, &A), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(3, -100, &A), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(invalid_both_non_positive) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(0, 0, &A), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(-1, -1, &A), S21_INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(-5, -10, &A), S21_INCORRECT_MATRIX);
}
END_TEST

// --- Тесты удаления матриц ---

START_TEST(remove_safe_on_empty) {
  matrix_t A = {0};
  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

START_TEST(recreate_after_remove) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  A.matrix[0][0] = 123.0;
  s21_remove_matrix(&A);

  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  assert_zero_initialized(&A);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(remove_multiple_times) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(3, 3, &A), S21_OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&A);  // повторное удаление должно быть безопасно
  s21_remove_matrix(&A);

  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

START_TEST(remove_preserves_other_data) {
  matrix_t A = {0}, B = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(3, 3, &B), S21_OK);

  // Заполняем матрицы разными значениями
  fill_matrix_sequential(&A);
  fill_matrix_sequential(&B);

  // Удаляем только A
  s21_remove_matrix(&A);

  // Проверяем что B не затронута
  ck_assert_ptr_nonnull(B.matrix);
  ck_assert_int_eq(B.rows, 3);
  ck_assert_int_eq(B.columns, 3);
  ck_assert_double_eq(B.matrix[0][0], 1.0);

  s21_remove_matrix(&B);
}
END_TEST

// --- Тесты работы с данными матриц ---

START_TEST(matrix_memory_layout) {
  matrix_t A = {0};
  int rows = 4, cols = 3;
  ck_assert_int_eq(s21_create_matrix(rows, cols, &A), S21_OK);

  // Проверяем что можем обращаться ко всем элементам
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      A.matrix[i][j] = i * cols + j + 1;
    }
  }

  // Проверяем значения
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      ck_assert_double_eq(A.matrix[i][j], i * cols + j + 1);
    }
  }

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(matrix_double_precision) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);

  // Тестируем работу с разными значениями double
  A.matrix[0][0] = DBL_MAX;
  A.matrix[0][1] = DBL_MIN;
  A.matrix[1][0] = -DBL_MAX;
  A.matrix[1][1] = 0.123456789012345;

  ck_assert_double_eq(A.matrix[0][0], DBL_MAX);
  ck_assert_double_eq(A.matrix[0][1], DBL_MIN);
  ck_assert_double_eq(A.matrix[1][0], -DBL_MAX);
  ck_assert_double_eq(A.matrix[1][1], 0.123456789012345);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(matrix_nan_inf) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);

  A.matrix[0][0] = 0.0 / 0.0;   // NaN
  A.matrix[0][1] = 1.0 / 0.0;   // Inf
  A.matrix[1][0] = -1.0 / 0.0;  // -Inf

  ck_assert(isnan(A.matrix[0][0]));
  ck_assert(isinf(A.matrix[0][1]));
  ck_assert(isinf(A.matrix[1][0]));

  s21_remove_matrix(&A);
}
END_TEST

// --- Тесты на стресс и граничные случаи ---

START_TEST(sequential_create_remove) {
  matrix_t A = {0};

  // Многократное создание и удаление
  for (int i = 0; i < 10; i++) {
    ck_assert_int_eq(s21_create_matrix(i + 1, i + 2, &A), S21_OK);
    ck_assert_ptr_nonnull(A.matrix);
    ck_assert_int_eq(A.rows, i + 1);
    ck_assert_int_eq(A.columns, i + 2);

    // Записываем какие-то данные
    A.matrix[0][0] = i * 10.0;
    ck_assert_double_eq(A.matrix[0][0], i * 10.0);

    s21_remove_matrix(&A);
    ck_assert_ptr_null(A.matrix);
  }
}
END_TEST

START_TEST(create_after_failed_create) {
  matrix_t A = {0};

  // Попытка создать невалидную матрицу
  ck_assert_int_eq(s21_create_matrix(0, 5, &A), S21_INCORRECT_MATRIX);

  // Затем создаем валидную - должна работать
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_ptr_nonnull(A.matrix);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(alloc_may_fail_large) {
  matrix_t A = {0};
  int rows = 50000, cols = 50000;
  int rc = s21_create_matrix(rows, cols, &A);
  if (rc == S21_OK) {
    s21_remove_matrix(&A);
  } else {
    ck_assert_int_eq(rc, S21_INCORRECT_MATRIX);
  }
}
END_TEST

// --- Сборка suite/runner ---

Suite* s21_matrix_create_suite(void) {
  Suite* s = suite_create("s21_create_matrix");

  TCase* tc_core = tcase_create("Core");
  TCase* tc_boundary = tcase_create("Boundary Values");
  TCase* tc_errors = tcase_create("Error Cases");
  TCase* tc_remove = tcase_create("Remove Matrix");
  TCase* tc_stress = tcase_create("Stress Tests");

  // Основные функциональные тесты
  tcase_add_test(tc_core, create_valid_small);
  tcase_add_test(tc_core, create_valid_square);
  tcase_add_test(tc_core, create_1x1_matrix);
  tcase_add_test(tc_core, create_1xN_matrix);
  tcase_add_test(tc_core, create_Nx1_matrix);
  tcase_add_test(tc_core, create_large_matrix);
  tcase_add_test(tc_core, matrix_memory_layout);
  tcase_add_test(tc_core, matrix_double_precision);

  // Граничные значения
  tcase_add_test(tc_boundary, create_minimal_nonzero);
  tcase_add_test(tc_boundary, create_max_small_matrix);
  tcase_add_test(tc_boundary, matrix_nan_inf);

  // Обработка ошибок
  tcase_add_test(tc_errors, invalid_null_result_ptr);
  tcase_add_test(tc_errors, invalid_non_positive_rows);
  tcase_add_test(tc_errors, invalid_non_positive_cols);
  tcase_add_test(tc_errors, invalid_both_non_positive);

  // Тесты удаления
  tcase_add_test(tc_remove, remove_safe_on_empty);
  tcase_add_test(tc_remove, recreate_after_remove);
  tcase_add_test(tc_remove, remove_multiple_times);
  tcase_add_test(tc_remove, remove_preserves_other_data);

  // Стресс-тесты
  tcase_add_test(tc_stress, sequential_create_remove);
  tcase_add_test(tc_stress, create_after_failed_create);

  tcase_set_timeout(tc_stress, 10);
  tcase_add_test(tc_stress, alloc_may_fail_large);

  suite_add_tcase(s, tc_core);
  suite_add_tcase(s, tc_boundary);
  suite_add_tcase(s, tc_errors);
  suite_add_tcase(s, tc_remove);
  suite_add_tcase(s, tc_stress);

  return s;
}
