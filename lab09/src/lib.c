/**
 * @file lib.c
 * @brief Реалізація функцій лабораторної роботи № 9.
 */
#include "lib.h"

#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/** Кількість номіналів купюр */
#define NOMINAL_COUNT 4

/** Номінали купюр від більшого до меншого, грн */
static const int nominals[NOMINAL_COUNT] = { 10, 5, 2, 1 };

int count_banknotes(int sum)
{
	int count = 0;

	for (int index = 0; index < NOMINAL_COUNT; index++) {
		count += sum / nominals[index];
		sum %= nominals[index];
	}
	return count;
}

double incremental_mean(const double values[], size_t len)
{
	double mean = 0.0;

	for (size_t index = 0; index < len; index++) {
		mean += (values[index] - mean) / (double)(index + 1);
	}
	return mean;
}

int parse_double(const char *text, double *out)
{
	char *end = NULL;
	double val = 0.0;

	errno = 0;
	val = strtod(text, &end);
	if (end == text || *end != '\0' || errno != 0 || !isfinite(val)) {
		return 0;
	}
	*out = val;
	return 1;
}

void show_result(const double values[], size_t len)
{
	double mean = incremental_mean(values, len);
	int sum = 0;

	printf("Масив:");
	for (size_t index = 0; index < len; index++) {
		printf(" %.2f", values[index]);
	}
	printf("\nСереднє: %.4f\n", mean);
	if (mean < 0.0 || mean > (double)INT_MAX - 1.0) {
		printf("Купюри не обчислюються: середнє поза допустимим діапазоном\n");
		return;
	}
	sum = (int)(mean + 0.5);
	printf("Округлено до %d грн, купюр: %d\n", sum, count_banknotes(sum));
}
