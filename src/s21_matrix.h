#ifndef S21_MATRIX_H
#define S21_MATRIX_H
#define SUCCESS 1
#define FAILURE 0

#include <math.h>
#include <stdlib.h>

typedef struct matrix_struct {
  double **matrix;
  int rows;
  int columns;
} matrix_t;

typedef enum {
  S21_OK = 0,
  S21_INCORRECT_MATRIX = 1,
  S21_CALCULATION_ERROR = 2
} s21_error_code;

// создание и удаление матрицы
int s21_create_matrix(int rows, int columns, matrix_t *result);
void s21_remove_matrix(matrix_t *A);

// сравнение матриц
int s21_eq_matrix(matrix_t *A, matrix_t *B);

// арифметические операции
int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int s21_mult_number(matrix_t *A, double number, matrix_t *result);
int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result);

// транспонирование матрицы
int s21_transpose(matrix_t *A, matrix_t *result);

// подсчет элементов
int s21_calc_complements(matrix_t *A, matrix_t *result);

// поиск детерминанта
int s21_determinant(matrix_t *A, double *result);

// переворот матрицы
int s21_inverse_matrix(matrix_t *A, matrix_t *result);

int build_minor(const matrix_t *A, int skip_row, int skip_col, matrix_t *out);

#endif
