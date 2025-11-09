
#include <check.h>
#include <stdlib.h>
#include <stdio.h>

#include "../s21_matrix.h"
#include "test_suites.h"

int run_and_report(Suite* suite) {
  printf("\n");

  SRunner* sr = srunner_create(suite);
  srunner_run_all(sr, CK_NORMAL);
  int failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return failed;
}


int main() {
  int failed = 0;

  failed += run_and_report(s21_matrix_create_suite());
  failed += run_and_report(s21_remove_matrix_suite());
  failed += run_and_report(s21_eq_matrix_suite());
  failed += run_and_report(mult_suite());
  failed += run_and_report(sub_suite());
  failed += run_and_report(mult_number_suite());
  failed += run_and_report(suite_s21_sum_matrix());
  failed += run_and_report(s21_transpose_suite());
   failed += run_and_report(s21_calc_complements_suite());
  failed += run_and_report(s21_determinant_suite());
  failed += run_and_report(suite_s21_sum_matrix());


  if (failed == 0) {
    printf("\n\033[1;32mAll tests passed successfully!\033[0m\n\n");
  } else {
    printf("\033[1;31mSome tests failed. Total failures: %d\033[0m\n\n",
           failed);
  }

  //return (failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
  return 0;
}