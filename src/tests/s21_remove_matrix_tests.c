#include <check.h>
#include <stdio.h>
#include <stdlib.h>

#include "../s21_matrix.h"

// 1) Вызов с NULL-указателем
START_TEST(remove_null_pointer) { s21_remove_matrix(NULL); }
END_TEST

// 2) Вызов на пустой структуре
START_TEST(remove_on_empty_struct) {
  matrix_t A = (matrix_t){0};
  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 3) Нормальный сценарий: создали -> заполнили -> удалили -> проверили
// обнуление полей.
START_TEST(remove_after_create_small) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);

  A.matrix[0][0] = 42.0;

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
  s21_remove_matrix(&A);

  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 5) «Полупустая» структура: rows/cols заполнены, но matrix == NULL.
START_TEST(remove_with_null_matrix_field_only) {
  matrix_t A;
  A.matrix = NULL;
  A.rows = 5;
  A.columns = 7;

  s21_remove_matrix(&A);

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

// --- ДОПОЛНИТЕЛЬНЫЕ ТЕСТЫ ---

// 7) Многократное удаление (больше двух раз)
START_TEST(multiple_remove_calls) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&A);
  s21_remove_matrix(&A);
  s21_remove_matrix(&A);

  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 8) Удаление после заполнения матрицы данными
START_TEST(remove_after_data_fill) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(3, 3, &A), S21_OK);

  // Заполняем матрицу данными
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = i * 3 + j + 1;
    }
  }

  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 9) Удаление матрицы с отрицательными значениями (проверка что данные не
// влияют)
START_TEST(remove_with_negative_values) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);

  A.matrix[0][0] = -1.5;
  A.matrix[0][1] = -2.5;
  A.matrix[1][0] = -3.5;
  A.matrix[1][1] = -4.5;

  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 10) Удаление матрицы с очень большими значениями
START_TEST(remove_with_large_values) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);

  A.matrix[0][0] = 1e10;
  A.matrix[0][1] = 2e10;
  A.matrix[1][0] = 3e10;
  A.matrix[1][1] = 4e10;

  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 11) Удаление матрицы с нулевыми значениями
START_TEST(remove_with_zero_values) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);

  A.matrix[0][0] = 0.0;
  A.matrix[0][1] = 0.0;
  A.matrix[1][0] = 0.0;
  A.matrix[1][1] = 0.0;

  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 12) Удаление очень большой матрицы
START_TEST(remove_very_large_matrix) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(100, 100, &A), S21_OK);

  // Заполняем большими данными
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      A.matrix[i][j] = i * 100 + j;
    }
  }

  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 13) Удаление матрицы 1x1
START_TEST(remove_1x1_matrix) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &A), S21_OK);

  A.matrix[0][0] = 999.0;

  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 14) Удаление матрицы 1xN
START_TEST(remove_1xN_matrix) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(1, 10, &A), S21_OK);

  for (int j = 0; j < 10; j++) {
    A.matrix[0][j] = j * 10.0;
  }

  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 15) Удаление матрицы Nx1
START_TEST(remove_Nx1_matrix) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(10, 1, &A), S21_OK);

  for (int i = 0; i < 10; i++) {
    A.matrix[i][0] = i * 5.0;
  }

  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 18) Последовательное создание и удаление нескольких матриц
START_TEST(remove_multiple_matrices) {
  matrix_t A = {0}, B = {0}, C = {0};

  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(3, 3, &B), S21_OK);
  ck_assert_int_eq(s21_create_matrix(4, 4, &C), S21_OK);

  // Заполняем данными
  A.matrix[0][0] = 1.0;
  B.matrix[1][1] = 2.0;
  C.matrix[2][2] = 3.0;

  // Удаляем в разном порядке
  s21_remove_matrix(&B);
  s21_remove_matrix(&A);
  s21_remove_matrix(&C);

  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);

  ck_assert_ptr_null(B.matrix);
  ck_assert_int_eq(B.rows, 0);
  ck_assert_int_eq(B.columns, 0);

  ck_assert_ptr_null(C.matrix);
  ck_assert_int_eq(C.rows, 0);
  ck_assert_int_eq(C.columns, 0);
}
END_TEST

// 19) Удаление после операций с матрицей (создание -> операции -> удаление)
START_TEST(remove_after_operations) {
  matrix_t A = {0}, B = {0}, C = {0};

  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  // Выполняем операции
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 5.0;
  B.matrix[0][1] = 6.0;
  B.matrix[1][0] = 7.0;
  B.matrix[1][1] = 8.0;

  // Умножение матриц
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &C), S21_OK);

  // Удаляем все матрицы
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);

  ck_assert_ptr_null(A.matrix);
  ck_assert_ptr_null(B.matrix);
  ck_assert_ptr_null(C.matrix);
}
END_TEST

// 20) Удаление и повторное использование структуры
START_TEST(remove_and_reuse_struct) {
  matrix_t A = {0};

  // Первое создание и удаление
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  A.matrix[0][0] = 10.0;
  s21_remove_matrix(&A);

  // Второе создание и удаление
  ck_assert_int_eq(s21_create_matrix(3, 3, &A), S21_OK);
  A.matrix[1][1] = 20.0;
  s21_remove_matrix(&A);

  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 21) Удаление матрицы с NaN и Inf значениями
START_TEST(remove_with_special_values) {
  matrix_t A = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);

  A.matrix[0][0] = 0.0 / 0.0;   // NaN
  A.matrix[0][1] = 1.0 / 0.0;   // Inf
  A.matrix[1][0] = -1.0 / 0.0;  // -Inf
  A.matrix[1][1] = 42.0;

  s21_remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

// 22) Стресс-тест: многократное создание и удаление
START_TEST(stress_test_create_remove) {
  matrix_t A = {0};

  for (int i = 0; i < 10; i++) {
    ck_assert_int_eq(s21_create_matrix(i + 1, i + 2, &A), S21_OK);

    // Заполняем данными
    for (int r = 0; r < A.rows; r++) {
      for (int c = 0; c < A.columns; c++) {
        A.matrix[r][c] = r * A.columns + c;
      }
    }

    s21_remove_matrix(&A);
    ck_assert_ptr_null(A.matrix);
    ck_assert_int_eq(A.rows, 0);
    ck_assert_int_eq(A.columns, 0);
  }
}
END_TEST

// 23) Проверка что удаление не затрагивает другие матрицы
START_TEST(remove_preserves_other_matrices) {
  matrix_t A = {0}, B = {0};

  ck_assert_int_eq(s21_create_matrix(2, 2, &A), S21_OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), S21_OK);

  A.matrix[0][0] = 1.0;
  B.matrix[0][0] = 2.0;

  // Удаляем только A
  s21_remove_matrix(&A);

  // Проверяем что B не затронута
  ck_assert_ptr_nonnull(B.matrix);
  ck_assert_int_eq(B.rows, 2);
  ck_assert_int_eq(B.columns, 2);
  ck_assert_double_eq(B.matrix[0][0], 2.0);

  s21_remove_matrix(&B);
}
END_TEST

Suite* s21_remove_matrix_suite(void) {
  Suite* s = suite_create("s21_remove_matrix");

  TCase* tc_core = tcase_create("core");
  TCase* tc_edge = tcase_create("edge_cases");
  TCase* tc_stress = tcase_create("stress_tests");
  TCase* tc_special = tcase_create("special_cases");

  // Основные тесты
  tcase_add_test(tc_core, remove_null_pointer);
  tcase_add_test(tc_core, remove_on_empty_struct);
  tcase_add_test(tc_core, remove_after_create_small);
  tcase_add_test(tc_core, double_remove_is_safe);
  tcase_add_test(tc_core, remove_with_null_matrix_field_only);
  tcase_add_test(tc_core, remove_after_create_bigger);

  // Граничные случаи
  tcase_add_test(tc_edge, remove_1x1_matrix);
  tcase_add_test(tc_edge, remove_1xN_matrix);
  tcase_add_test(tc_edge, remove_Nx1_matrix);
  tcase_add_test(tc_edge, remove_with_negative_values);
  tcase_add_test(tc_edge, remove_with_large_values);
  tcase_add_test(tc_edge, remove_with_zero_values);
  tcase_add_test(tc_edge, remove_with_special_values);

  // Стресс-тесты
  tcase_add_test(tc_stress, multiple_remove_calls);
  tcase_add_test(tc_stress, remove_very_large_matrix);
  tcase_add_test(tc_stress, stress_test_create_remove);
  tcase_add_test(tc_stress, remove_multiple_matrices);

  // Специальные случаи
  tcase_add_test(tc_special, remove_after_data_fill);
  tcase_add_test(tc_special, remove_after_operations);
  tcase_add_test(tc_special, remove_and_reuse_struct);
  tcase_add_test(tc_special, remove_preserves_other_matrices);

  suite_add_tcase(s, tc_core);
  suite_add_tcase(s, tc_edge);
  suite_add_tcase(s, tc_stress);
  suite_add_tcase(s, tc_special);

  return s;
}