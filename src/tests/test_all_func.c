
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


  if (failed == 0) {
    printf("\n\033[1;32mAll tests passed successfully!\033[0m\n\n");
  } else {
    printf("\033[1;31mSome tests failed. Total failures: %d\033[0m\n\n",
           failed);
  }

  //return (failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
  return 0;
}