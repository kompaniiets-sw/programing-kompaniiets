/**
 * @file test.c
 * @brief Модульні тести функцій з lib.c (бібліотека Check).
 */
#include "lib.h"

#include <check.h>
#include <stdlib.h>

/**
 * @brief Порівняння двох масивів поелементно.
 * @param expected очікуваний масив
 * @param actual отриманий масив
 * @param len кількість елементів
 */
static void assert_arrays_equal(const int *expected, const int *actual, size_t len)
{
	for (size_t index = 0; index < len; index++) {
		ck_assert_int_eq(*(expected + index), *(actual + index));
	}
}

START_TEST(test_create_matrix)
{
#define SIZE_CREATE 3
	int **matrix = create_matrix(SIZE_CREATE);

	ck_assert_ptr_nonnull(matrix);
	for (size_t row = 0; row < SIZE_CREATE; row++) {
		ck_assert_ptr_nonnull(*(matrix + row));
		for (size_t col = 0; col < SIZE_CREATE; col++) {
			ck_assert_int_eq(0, *(*(matrix + row) + col));
		}
	}
	free_matrix(matrix, SIZE_CREATE);
}
END_TEST

START_TEST(test_create_matrix_zero_size)
{
	ck_assert_ptr_null(create_matrix(0));
}
END_TEST

START_TEST(test_free_matrix_null)
{
	free_matrix(NULL, 3);
}
END_TEST

START_TEST(test_init_matrix)
{
#define SIZE_INIT 3
	const int values[SIZE_INIT * SIZE_INIT] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
	int **matrix = create_matrix(SIZE_INIT);

	ck_assert_ptr_nonnull(matrix);
	init_matrix(matrix, SIZE_INIT, values);
	for (size_t row = 0; row < SIZE_INIT; row++) {
		for (size_t col = 0; col < SIZE_INIT; col++) {
			ck_assert_int_eq(*(values + row * SIZE_INIT + col), *(*(matrix + row) + col));
		}
	}
	free_matrix(matrix, SIZE_INIT);
}
END_TEST

START_TEST(test_get_diagonal)
{
#define DATA_SIZE_DIAGONAL 3
	const size_t sizes[DATA_SIZE_DIAGONAL] = { 1, 2, 3 };
	const int values_1[] = { 7 };
	const int values_2[] = { 1, 2, 3, 4 };
	const int values_3[] = { -5, 1, 1, 2, 0, 2, 3, 3, -9 };
	const int *input_values[DATA_SIZE_DIAGONAL] = { values_1, values_2, values_3 };
	const int expected_1[] = { 7 };
	const int expected_2[] = { 1, 4 };
	const int expected_3[] = { -5, 0, -9 };
	const int *expected_values[DATA_SIZE_DIAGONAL] = { expected_1, expected_2, expected_3 };

	for (int index = 0; index < DATA_SIZE_DIAGONAL; index++) {
		size_t size = *(sizes + index);
		int **matrix = create_matrix(size);
		int *actual = NULL;

		ck_assert_ptr_nonnull(matrix);
		init_matrix(matrix, size, *(input_values + index));
		actual = get_diagonal(matrix, size);
		ck_assert_ptr_nonnull(actual);
		assert_arrays_equal(*(expected_values + index), actual, size);
		free(actual);
		free_matrix(matrix, size);
	}
}
END_TEST

START_TEST(test_sort_ascending)
{
#define DATA_SIZE_SORT 6
	int input_1[] = { 1, 2, 3, 4 };
	int input_2[] = { 4, 3, 2, 1 };
	int input_3[] = { 3, 1, 3, 2, 1 };
	int input_4[] = { -1, 5, -7, 0 };
	int input_5[] = { 42 };
	int input_6[] = { 65, 4, 58, 37, -1 };
	int *input_data[DATA_SIZE_SORT] = { input_1, input_2, input_3, input_4, input_5, input_6 };
	const size_t lengths[DATA_SIZE_SORT] = { 4, 4, 5, 4, 1, 5 };
	const int expected_1[] = { 1, 2, 3, 4 };
	const int expected_2[] = { 1, 2, 3, 4 };
	const int expected_3[] = { 1, 1, 2, 3, 3 };
	const int expected_4[] = { -7, -1, 0, 5 };
	const int expected_5[] = { 42 };
	const int expected_6[] = { -1, 4, 37, 58, 65 };
	const int *expected_values[DATA_SIZE_SORT] = { expected_1, expected_2, expected_3, expected_4, expected_5, expected_6 };

	for (int index = 0; index < DATA_SIZE_SORT; index++) {
		sort_ascending(*(input_data + index), *(lengths + index));
		assert_arrays_equal(*(expected_values + index), *(input_data + index), *(lengths + index));
	}
}
END_TEST

START_TEST(test_sort_ascending_empty)
{
	int value = 5;

	sort_ascending(&value, 0);
	ck_assert_int_eq(5, value);
}
END_TEST

int main(void)
{
	Suite *suite = suite_create("Programing");
	TCase *tc_core = tcase_create("lab10");

	tcase_add_test(tc_core, test_create_matrix);
	tcase_add_test(tc_core, test_create_matrix_zero_size);
	tcase_add_test(tc_core, test_free_matrix_null);
	tcase_add_test(tc_core, test_init_matrix);
	tcase_add_test(tc_core, test_get_diagonal);
	tcase_add_test(tc_core, test_sort_ascending);
	tcase_add_test(tc_core, test_sort_ascending_empty);
	suite_add_tcase(suite, tc_core);

	SRunner *runner = srunner_create(suite);
	srunner_run_all(runner, CK_VERBOSE);
	int number_failed = srunner_ntests_failed(runner);
	srunner_free(runner);
	return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
