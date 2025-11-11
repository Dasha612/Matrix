#include <check.h>
#include <math.h>

#include "../s21_matrix.h"

START_TEST(comp_null_A) {
  matrix_t R;
  ck_assert_int_eq(s21_calc_complements(NULL, &R), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(comp_null_result) {
  matrix_t A;
  s21_create_matrix(1, 1, &A);
  ck_assert_int_eq(s21_calc_complements(&A, NULL), S21_INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(comp_null_inner_ptr) {
  matrix_t A, R;
  A.rows = 2;
  A.columns = 2;
  A.matrix = NULL;
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(comp_invalid_dims_nonpositive) {
  matrix_t A, R;
  A.rows = -1;
  A.columns = 3;
  A.matrix = (double **)0x1;
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(comp_invalid_dims_zero) {
  matrix_t A, R;
  A.rows = 0;
  A.columns = 3;
  A.matrix = (double **)0x1;
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_INCORRECT_MATRIX);
}
END_TEST

START_TEST(comp_not_square_rectangular) {
  matrix_t A, R;
  s21_create_matrix(2, 3, &A);
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(comp_not_square_1x2) {
  matrix_t A, R;
  s21_create_matrix(1, 2, &A);
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(comp_not_square_3x2) {
  matrix_t A, R;
  s21_create_matrix(3, 2, &A);
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(comp_1x1_identity) {
  matrix_t A, R;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 7.5;
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  ck_assert_int_eq(R.rows, 1);
  ck_assert_int_eq(R.columns, 1);
  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_1x1_zero) {
  matrix_t A, R;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 0.0;
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  ck_assert_int_eq(R.rows, 1);
  ck_assert_int_eq(R.columns, 1);
  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_1x1_negative) {
  matrix_t A, R;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = -5.5;
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  ck_assert_int_eq(R.rows, 1);
  ck_assert_int_eq(R.columns, 1);
  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_2x2_basic) {
  matrix_t A, R;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 4.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], -3.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], -2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], 1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_2x2_negative) {
  matrix_t A, R;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = -1;
  A.matrix[0][1] = -2;
  A.matrix[1][0] = -3;
  A.matrix[1][1] = -4;

  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], -4.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], 3.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], 2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], -1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_2x2_fractional) {
  matrix_t A, R;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 0.5;
  A.matrix[0][1] = 1.5;
  A.matrix[1][0] = 2.5;
  A.matrix[1][1] = 3.5;

  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 3.5, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], -2.5, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], -1.5, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], 0.5, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_2x2_zero_det) {
  matrix_t A, R;
  s21_create_matrix(2, 2, &A);
  // Вырожденная матрица (определитель = 0)
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  // Кофакторы все равно вычисляются
  ck_assert_double_eq_tol(R.matrix[0][0], 4.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], -2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], -2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], 1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_3x3_known) {
  matrix_t A, R;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 4;
  A.matrix[1][2] = 5;
  A.matrix[2][0] = 1;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 6;

  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  double exp[3][3] = {{24, 5, -4}, {-12, 3, 2}, {-2, -5, 4}};
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j)
      ck_assert_double_eq_tol(R.matrix[i][j], exp[i][j], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_3x3_identity) {
  matrix_t A, R;
  s21_create_matrix(3, 3, &A);
  // Единичная матрица
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  // Для единичной матрицы кофакторная матрица тоже единичная
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      double expected = (i == j) ? 1.0 : 0.0;
      ck_assert_double_eq_tol(R.matrix[i][j], expected, 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_3x3_zeros) {
  matrix_t A, R;
  s21_create_matrix(3, 3, &A);
  // Нулевая матрица
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = 0.0;
    }
  }

  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  // Для нулевой матрицы все кофакторы = 0
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      ck_assert_double_eq_tol(R.matrix[i][j], 0.0, 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_3x3_negative) {
  matrix_t A, R;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = -1;
  A.matrix[0][1] = -2;
  A.matrix[0][2] = -3;
  A.matrix[1][0] = -4;
  A.matrix[1][1] = -5;
  A.matrix[1][2] = -6;
  A.matrix[2][0] = -7;
  A.matrix[2][1] = -8;
  A.matrix[2][2] = -9;

  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  // Проверяем знаки кофакторов
  ck_assert_double_eq_tol(R.matrix[0][0], -3.0,
                          1e-6);  // (-1)^(1+1) * det([[-5,-6],[-8,-9]])
  ck_assert_double_eq_tol(R.matrix[0][1], 6.0,
                          1e-6);  // (-1)^(1+2) * det([[-4,-6],[-7,-9]])
  ck_assert_double_eq_tol(R.matrix[0][2], -3.0,
                          1e-6);  // (-1)^(1+3) * det([[-4,-5],[-7,-8]])

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_4x4_basic) {
  matrix_t A, R;
  s21_create_matrix(4, 4, &A);
  // Простая матрица 4x4
  double counter = 1.0;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      A.matrix[i][j] = counter++;
    }
  }

  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  // Проверяем что результат создан и имеет правильные размеры
  ck_assert_int_eq(R.rows, 4);
  ck_assert_int_eq(R.columns, 4);
  ck_assert_ptr_nonnull(R.matrix);

  // Проверяем несколько известных значений
  ck_assert_double_eq_tol(R.matrix[0][0], 0.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[3][3], 0.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_large_matrix_5x5) {
  matrix_t A, R;
  s21_create_matrix(5, 5, &A);

  // Заполняем диагональную матрицу для простоты проверки
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      A.matrix[i][j] = (i == j) ? (i + 1.0) : 0.0;
    }
  }

  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  // Для диагональной матрицы кофакторная тоже диагональная
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (i == j) {
        // Кофактор диагонального элемента = произведению остальных диагональных
        // элементов
        double expected = 1.0;
        for (int k = 0; k < 5; k++) {
          if (k != i) expected *= (k + 1.0);
        }
        ck_assert_double_eq_tol(R.matrix[i][j], expected, 1e-6);
      } else {
        ck_assert_double_eq_tol(R.matrix[i][j], 0.0, 1e-6);
      }
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(comp_memory_allocation_failure) {
  matrix_t A, R;
  s21_create_matrix(10, 10, &A);

  // Заполняем матрицу значениями
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      A.matrix[i][j] = i * 10 + j + 1;
    }
  }

  // Этот тест проверяет что функция корректно обрабатывает создание матрицы
  // (если бы мы могли симулировать ошибку выделения памяти)
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);

  // Проверяем что результат создан
  ck_assert_int_eq(R.rows, 10);
  ck_assert_int_eq(R.columns, 10);
  ck_assert_ptr_nonnull(R.matrix);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

Suite *s21_calc_complements_suite(void) {
  Suite *s = suite_create("s21_calc_complements");
  TCase *tc_core = tcase_create("Core");
  TCase *tc_errors = tcase_create("Errors");
  TCase *tc_special = tcase_create("Special Cases");
  TCase *tc_large = tcase_create("Large Matrices");

  // Ошибки и граничные случаи
  tcase_add_test(tc_errors, comp_null_A);
  tcase_add_test(tc_errors, comp_null_result);
  tcase_add_test(tc_errors, comp_null_inner_ptr);
  tcase_add_test(tc_errors, comp_invalid_dims_nonpositive);
  tcase_add_test(tc_errors, comp_invalid_dims_zero);
  tcase_add_test(tc_errors, comp_not_square_rectangular);
  tcase_add_test(tc_errors, comp_not_square_1x2);
  tcase_add_test(tc_errors, comp_not_square_3x2);

  // Основные функциональные тесты
  tcase_add_test(tc_core, comp_1x1_identity);
  tcase_add_test(tc_core, comp_1x1_zero);
  tcase_add_test(tc_core, comp_1x1_negative);
  tcase_add_test(tc_core, comp_2x2_basic);
  tcase_add_test(tc_core, comp_2x2_negative);
  tcase_add_test(tc_core, comp_2x2_fractional);
  tcase_add_test(tc_core, comp_2x2_zero_det);
  tcase_add_test(tc_core, comp_3x3_known);
  tcase_add_test(tc_core, comp_3x3_identity);
  tcase_add_test(tc_core, comp_3x3_zeros);
  tcase_add_test(tc_core, comp_3x3_negative);

  // Специальные случаи
  tcase_add_test(tc_special, comp_4x4_basic);

  // Большие матрицы
  tcase_add_test(tc_large, comp_large_matrix_5x5);
  tcase_add_test(tc_large, comp_memory_allocation_failure);

  suite_add_tcase(s, tc_errors);
  suite_add_tcase(s, tc_core);
  suite_add_tcase(s, tc_special);
  suite_add_tcase(s, tc_large);

  return s;
}