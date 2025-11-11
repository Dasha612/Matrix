# ===== Toolchains / flags =====
CC          = gcc
GCOV        = gcov
FLAGS       = -std=c11 -Wall -Werror -Wextra
INCLUDES    = -I.
CHECK_INC   = -I/usr/include
CHECK_LIB   = -L/usr/lib/x86_64-linux-gnu
TEST_FLAGS  = -lcheck -lm -lsubunit
GCOV_FLAGS  = --coverage

# ===== Sources =====
# Библиотека (реализации функций матриц)
LIB_SRC_FILES := \
	s21_create_matrix.c \
	s21_remove_matrix.c \
	s21_eq_matrix.c \
	s21_sum_matrix.c \
	s21_sub_matrix.c \
	s21_mult_number.c \
	s21_mult_matrix.c \
	s21_transpose.c \
	s21_calc_complements.c \
	s21_determinant.c \
	s21_inverse_matrix.c \

LIB_OBJ_FILES  = $(LIB_SRC_FILES:.c=.o)
GCOV_OBJ_FILES = $(LIB_SRC_FILES:.c=.gcov.o)

# Тесты
TESTS_SRC_FILES := \
	tests/s21_create_matrix_tests.c \
	tests/s21_remove_matrix_tests.c \
	tests/s21_eq_matrix_tests.c \
	tests/s21_sum_matrix_tests.c \
	tests/s21_sub_matrix_tests.c \
	tests/s21_mult_number_tests.c \
	tests/s21_mult_matrix_tests.c \
	tests/s21_transpose_tests.c \
	tests/s21_calc_complements_tests.c \
	tests/s21_determinant_tests.c \
	tests/s21_inverse_matrix_tests.c \

TEST_MAIN      = tests/test_all_func.c
INCLUDES_TEST  = -I. -Itests $(CHECK_INC)


# ===== Artifacts =====
LIB_NAME      = s21_matrix.a
LIB_NAME_COV  = s21_matrix_gcov.a
TEST_EXEC     = test


# ===== Phony =====
.PHONY: all clean test test_coverage gcov_report clang dop_test dop_test_coverage

# ===== Default =====
all: $(LIB_NAME)

# ===== Build static lib (release) =====
$(LIB_NAME): $(LIB_OBJ_FILES)
	ar rcs $@ $^

%.o: %.c
	$(CC) $(FLAGS) $(INCLUDES) -c $< -o $@

# ===== Build static lib (coverage) =====
$(LIB_NAME_COV): $(GCOV_OBJ_FILES)
	ar rcs $@ $^

%.gcov.o: %.c
	$(CC) $(FLAGS) $(INCLUDES) $(GCOV_FLAGS) -c $< -o $@

# ===== Основные тесты =====
test: $(LIB_NAME)
	$(CC) $(FLAGS) $(INCLUDES_TEST) $(TESTS_SRC_FILES) $(TEST_MAIN) \
		-L. -l:$(LIB_NAME) $(CHECK_LIB) $(TEST_FLAGS) -o $(TEST_EXEC)
	./$(TEST_EXEC)

test_coverage: $(LIB_NAME_COV)
	$(CC) $(FLAGS) $(INCLUDES_TEST) $(GCOV_FLAGS) $(TESTS_SRC_FILES) $(TEST_MAIN) \
		-L. -l:$(LIB_NAME_COV) $(CHECK_LIB) $(TEST_FLAGS) -o $(TEST_EXEC)
	./$(TEST_EXEC)


# ===== Coverage report (lcov + genhtml) =====
gcov_report: test_coverage
	@echo "Generating gcov coverage report..."
	mkdir -p gcov_report
	lcov -t "coverage" -o coverage.info -c -d .
	genhtml coverage.info -o gcov_report
	@echo "Report generated at gcov_report/index.html"


# ===== Utilities =====
clean:
	@rm -rf *.o *.a *.gcno *.gcda *.gcov $(TEST_EXEC) $(DOP_TEST_EXEC) gcov_report gcov_report_full coverage.info coverage_full.info

valgrind:
	valgrind --tool=memcheck --leak-check=yes --log-file=valgrind_log.txt ./$(TEST_EXEC)
	# grep "ERROR SUMMARY" valgrind_log.txt | grep -v "0 errors"

cppcheck:
	cppcheck --enable=all --suppress=missingIncludeSystem $(LIB_SRC_FILES) $(TESTS_SRC_FILES)



clang:
	find . -name '*.c' -o -name '*.h' | xargs clang-format -i



# ===== Все тесты =====
all_tests: test dop_test
	@echo "All tests completed"