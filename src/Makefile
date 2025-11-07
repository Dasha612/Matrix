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
	s21_determinant.c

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
	tests/s21_determinant_tests.c

TEST_MAIN      = tests/test_all_func.c
INCLUDES_TEST  = -I. -Itests $(CHECK_INC)

# ===== Artifacts =====
LIB_NAME      = s21_matrix.a
LIB_NAME_COV  = s21_matrix_gcov.a

# ===== Phony =====
.PHONY: all clean test test_coverage gcov_report clang

# ===== Default =====
all: $(LIB_NAME)

# ===== Build static lib (release) =====
$(LIB_NAME): $(LIB_OBJ_FILES)
	ar rcs $@ $^

%.o: %.c
	$(CC) $(FLAGS) $(INCLUDES) -c $< -o $@

# ===== Tests (release) =====
test: $(LIB_NAME)
	$(CC) $(FLAGS) $(INCLUDES_TEST) $(TESTS_SRC_FILES) $(TEST_MAIN) \
		-L. -ls21_matrix $(CHECK_LIB) $(TEST_FLAGS) -o test
	./test

# ===== Build static lib (coverage) =====
$(LIB_NAME_COV): $(GCOV_OBJ_FILES)
	ar rcs $@ $^

%.gcov.o: %.c
	$(CC) $(FLAGS) $(INCLUDES) $(GCOV_FLAGS) -c $< -o $@

# ===== Tests (coverage) =====
test_coverage: $(LIB_NAME_COV)
	$(CC) $(FLAGS) $(INCLUDES_TEST) $(GCOV_FLAGS) $(TESTS_SRC_FILES) $(TEST_MAIN) \
		-L. -ls21_matrix_gcov $(CHECK_LIB) $(TEST_FLAGS) -o test
	./test

# ===== Coverage report (lcov + genhtml) =====
gcov_report: test_coverage
	@echo "Generating gcov coverage report..."
	mkdir -p gcov_report
	lcov -t "coverage" -o coverage.info -c -d .
	genhtml coverage.info -o gcov_report
	@echo "Report generated at gcov_report/index.html"

# ===== Utilities =====
clean:
	@rm -rf *.o *.a *.gcno *.gcda *.gcov test gcov_report coverage.info

clang:
	find . -name '*.c' -o -name '*.h' | xargs clang-format -i
