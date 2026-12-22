/**
 * @file main.c
 * @brief Лабораторна робота № 8.1. Вступ до документації коду.
 *
 * Програма об'єднує завдання з тем "Масиви" та "Цикли": середнє значення
 * масиву (метод інкрементального середнього), округлене до гривні,
 * береться як сума, яку набирають купюрами 1, 2, 5, 10 грн.
 *
 * Виконання по пунктах:
 *  1. Прочитати аргументи командного рядка (числа масиву). Якщо їх
 *     немає, взяти масив за замовчуванням.
 *  2. Для кожного масиву знайти середнє функцією incremental_mean().
 *  3. Округлити середнє до гривень і знайти кількість купюр
 *     функцією count_banknotes().
 *  4. Виконати пункти 2-3 для трьох масивів: з аргументів (або за
 *     замовчуванням), фіксованого та випадкового (random()).
 *
 * Точка входу програми -- функція main().
 */
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/** Кількість номіналів купюр */
#define NOMINAL_COUNT 4
/** Максимальна кількість чисел, що приймається з командного рядка */
#define MAX_VALUES 10
/** Розмір масивів за замовчуванням, фіксованого та випадкового */
#define ARRAY_LEN 5

/** Номінали купюр від більшого до меншого, грн */
static const int nominals[NOMINAL_COUNT] = { 10, 5, 2, 1 };
/** Масив за замовчуванням, якщо аргументи не передано */
static const double default_values[ARRAY_LEN] = { 12.5, 48.0, 7.5, 30.0, 22.0 };
/** Фіксований масив для демонстрації */
static const double fixed_values[ARRAY_LEN] = { 5.0, 62.0, 13.0, 7.0, 1.0 };

/**
 * @brief Мінімальна кількість купюр для суми.
 * @param sum сума в гривнях, не менше нуля
 * @return мінімальна кількість купюр номіналом 10, 5, 2 та 1 грн
 */
static int count_banknotes(int sum)
{
	int count = 0;

	for (int index = 0; index < NOMINAL_COUNT; index++) {
		count += sum / nominals[index];
		sum %= nominals[index];
	}
	return count;
}

/**
 * @brief Середнє значення масиву методом інкрементального середнього.
 *
 * На кожному елементі середнє оновлюється за формулою
 * mean = mean + (x - mean) / k, де k -- номер елемента з 1.
 *
 * @param values масив речових чисел
 * @param len кількість елементів масиву
 * @return середнє значення елементів масиву
 */
static double incremental_mean(const double values[], size_t len)
{
	double mean = 0.0;

	for (size_t index = 0; index < len; index++) {
		mean += (values[index] - mean) / (double)(index + 1);
	}
	return mean;
}

/**
 * @brief Перетворення рядка на речове число.
 * @param text рядок із числом
 * @param[out] out отримане число
 * @retval 1 рядок коректний
 * @retval 0 рядок не є речовим числом
 */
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

/**
 * @brief Виведення масиву, його середнього та кількості купюр.
 *
 * Якщо середнє від'ємне або завелике, купюри не обчислюються.
 *
 * @param values масив речових чисел
 * @param len кількість елементів масиву
 */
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

/**
 * @brief Точка входу програми.
 * @param argc кількість аргументів командного рядка
 * @param argv аргументи: числа масиву (необов'язково)
 * @retval 0 успішне завершення
 * @retval 1 некоректні аргументи
 */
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
