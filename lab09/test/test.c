/**
 * @file test.c
 * @brief Модульні тести функцій з lib.c (бібліотека Check).
 */
#include "lib.h"

#include <check.h>
#include <stdlib.h>

/** Допустима похибка для порівняння речових чисел */
#define EPSILON 1e-9

START_TEST(test_count_banknotes)
{
#define DATA_SIZE_BANKNOTES 7
	const int input_data[] = { 0, 1, 3, 8, 13, 18, 28 };
	const int expected_values[] = { 0, 1, 2, 3, 3, 4, 5 };

	for (int index = 0; index < DATA_SIZE_BANKNOTES; index++) {
		int actual_value = count_banknotes(input_data[index]);
		ck_assert_int_eq(expected_values[index], actual_value);
	}
}
END_TEST

START_TEST(test_incremental_mean)
{
#define DATA_SIZE_MEAN 4
#define MAX_LEN 5
	const double input_data[DATA_SIZE_MEAN][MAX_LEN] = {
		{ 12.5, 48.0, 7.5, 30.0, 22.0 },
		{ 5.0, 62.0, 13.0, 7.0, 1.0 },
		{ 10.0 },
		{ -4.0, 4.0 },
	};
	const size_t lengths[DATA_SIZE_MEAN] = { 5, 5, 1, 2 };
	const double expected_values[DATA_SIZE_MEAN] = { 24.0, 17.6, 10.0, 0.0 };

	for (int index = 0; index < DATA_SIZE_MEAN; index++) {
		double actual_value = incremental_mean(input_data[index], lengths[index]);
		ck_assert_double_eq_tol(expected_values[index], actual_value, EPSILON);
	}
}
END_TEST

START_TEST(test_incremental_mean_empty)
{
	double actual_value = incremental_mean(NULL, 0);

	ck_assert_double_eq_tol(0.0, actual_value, EPSILON);
}
END_TEST

START_TEST(test_parse_double)
{
#define DATA_SIZE_PARSE 7
	const char *input_data[] = { "3.5", "-12", "abc", "12x", "", "1e999", "nan" };
	const int expected_results[] = { 1, 1, 0, 0, 0, 0, 0 };
	const double expected_values[] = { 3.5, -12.0, 0.0, 0.0, 0.0, 0.0, 0.0 };

	for (int index = 0; index < DATA_SIZE_PARSE; index++) {
		double actual_value = 0.0;
		int actual_result = parse_double(input_data[index], &actual_value);

		ck_assert_int_eq(expected_results[index], actual_result);
		if (actual_result == 1) {
			ck_assert_double_eq_tol(expected_values[index], actual_value, EPSILON);
		}
	}
}
END_TEST

int main(void)
{
	Suite *suite = suite_create("Programing");
	TCase *tc_core = tcase_create("lab09");

	tcase_add_test(tc_core, test_count_banknotes);
	tcase_add_test(tc_core, test_incremental_mean);
	tcase_add_test(tc_core, test_incremental_mean_empty);
	tcase_add_test(tc_core, test_parse_double);
	suite_add_tcase(suite, tc_core);

	SRunner *runner = srunner_create(suite);
	srunner_run_all(runner, CK_VERBOSE);
	int number_failed = srunner_ntests_failed(runner);
	srunner_free(runner);
	return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
