/**
 * Лабораторна робота № 6. Масиви.
 *
 * Завдання 21 (*): дано масив з N речових чисел. Знайти середнє
 * значення елементів масиву методом інкрементального середнього.
 *
 * Хід роботи програми :
 *  1. Ввести N речових чисел у масив з перевіркою кожного введення.
 *  2. Обчислити середнє інкрементально: на кожному елементі
 *     mean = mean + (x - mean) / k, де k -- номер елемента з 1.
 *  3. Для контролю обчислити звичайне середнє (сума / N).
 *  4. Вивести обидва результати.
 *
 * Точка входу програми -- функція main.
 */
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_LEN 5

// введення речового числа з перевіркою
static int read_double(const char *prompt, double *out)
{
	char buf[64];
	char *end = NULL;
	double val = 0.0;

	printf("%s", prompt);
	if (fgets(buf, sizeof buf, stdin) == NULL) {
		return 0;
	}
	errno = 0;
	val = strtod(buf, &end);
	if (end == buf || errno != 0 || !isfinite(val) || (*end != '\n' && *end != '\0')) {
		return 0;
	}
	*out = val;
	return 1;
}

// інкрементальне середнє: mean += (x - mean) / k
static double incremental_mean(const double values[], int len)
{
	double mean = 0.0;
	for (int index = 0; index < len; index++) {
		mean += (values[index] - mean) / (double)(index + 1);
	}
	return mean;
}
// звичайне середнє: сума / кількість
static double classic_mean(const double values[], int len)
{
	double sum = 0.0;
	for (int index = 0; index < len; index++) {
		sum += values[index];
	}
	return sum / (double)len;
}
int main(void)
{
	double values[ARRAY_LEN] = { 0.0 };
	// 1: введення елементів масиву
	for (int index = 0; index < ARRAY_LEN; index++) {
		printf("Елемент %d з %d. ", index + 1, ARRAY_LEN);
		if (!read_double("Введіть число: ", &values[index])) {
			printf("Помилка: потрібно ввести речове число!\n");
			return 1;
		}
	}
	// 2: обчислення та виведення середніх
	printf("Середнє (інкрементальне): %.4f\n", incremental_mean(values, ARRAY_LEN));
	printf("Середнє (сума / N): %.4f\n", classic_mean(values, ARRAY_LEN));
	return 0;
}
