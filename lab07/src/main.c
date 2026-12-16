/**
 * Лабораторна робота № 7. Функції.
 *
 * Завдання: переробити програми з тем "Масиви" (середнє значення
 * масиву методом інкрементального середнього) та "Цикли" (мінімальна
 * кількість купюр 1, 2, 5, 10 грн для суми) так, щоб результат
 * обчислювали функції, які викликаються з різними вхідними даними.
 * Програми об'єднано: середнє значення масиву, округлене до гривні,
 * береться як сума, яку треба набрати купюрами.
 *
 * Виконання по пунктах:
 *  1. Прочитати аргументи командного рядка (числа масиву). Якщо їх
 *     немає, взяти масив за замовчуванням.
 *  2. Для кожного масиву викликати incremental_mean() і знайти середнє.
 *  3. Округлити середнє до цілих гривень і викликати count_banknotes().
 *  4. Виконати пункти 2-3 для трьох масивів: з аргументів (або за
 *     замовчуванням), фіксованого та випадкового (random()).
 *
 * Точка входу програми -- функція main.
 */
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NOMINAL_COUNT 4
#define MAX_VALUES 10
#define ARRAY_LEN 5

static const int nominals[NOMINAL_COUNT] = { 10, 5, 2, 1 };
static const double default_values[ARRAY_LEN] = { 12.5, 48.0, 7.5, 30.0, 22.0 };
static const double fixed_values[ARRAY_LEN] = { 5.0, 62.0, 13.0, 7.0, 1.0 };

// мінімальна кількість купюр для суми
static int count_banknotes(int sum)
{
	int count = 0;

	for (int index = 0; index < NOMINAL_COUNT; index++) {
		count += sum / nominals[index];
		sum %= nominals[index];
	}
	return count;
}

// середнє значення масиву: mean += (x - mean) / k
static double incremental_mean(const double values[], size_t len)
{
	double mean = 0.0;

	for (size_t index = 0; index < len; index++) {
		mean += (values[index] - mean) / (double)(index + 1);
	}
	return mean;
}

// перетворення рядка на речове число
static int parse_double(const char *text, double *out)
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

// середнє значення масиву та купюри для нього
static void show_result(const double values[], size_t len)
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

int main(int argc, char *argv[])
{
	double values[MAX_VALUES] = { 0.0 };
	double random_values[ARRAY_LEN] = { 0.0 };
	size_t len = 0;

	// 1: дані з аргументів командного рядка або за замовчуванням
	if (argc - 1 > MAX_VALUES) {
		printf("Помилка: чисел має бути не більше %d!\n", MAX_VALUES);
		return 1;
	}
	for (int arg = 1; arg < argc; arg++) {
		if (!parse_double(argv[arg], &values[len])) {
			printf("Помилка: '%s' не є речовим числом!\n", argv[arg]);
			return 1;
		}
		len++;
	}
	if (len == 0) {
		for (; len < ARRAY_LEN; len++) {
			values[len] = default_values[len];
		}
	}

	// 2: три виклики з різними даними
	printf("--- Дані з аргументів або за замовчуванням ---\n");
	show_result(values, len);
	printf("--- Фіксовані дані ---\n");
	show_result(fixed_values, ARRAY_LEN);
	printf("--- Випадкові дані (random) ---\n");
	srandom((unsigned int)time(NULL));
	for (size_t index = 0; index < ARRAY_LEN; index++) {
		random_values[index] = (double)(random() % 1000) / 10.0;
	}
	show_result(random_values, ARRAY_LEN);
	return 0;
}
