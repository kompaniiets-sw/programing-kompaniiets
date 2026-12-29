/**
 * @file main.c
 * @brief Лабораторна робота № 9. Модульне тестування.
 *
 * Програма запускає функції з lib.c на завідомо відомих даних.
 * Середнє значення масиву, округлене до гривні, набирається купюрами
 * номіналом 10, 5, 2 та 1 грн. Перевірка функцій виконується модульними
 * тестами з файлу test/test.c.
 *
 * Точка входу програми -- функція main().
 */
#include "lib.h"

#include <stdio.h>

/** Розмір масивів */
#define ARRAY_LEN 5

/**
 * @brief Точка входу програми.
 * @retval 0 успішне завершення
 */
int main(void)
{
	const double first_values[ARRAY_LEN] = { 12.5, 48.0, 7.5, 30.0, 22.0 };
	const double second_values[ARRAY_LEN] = { 5.0, 62.0, 13.0, 7.0, 1.0 };

	printf("--- Перший набір (середнє 24) ---\n");
	show_result(first_values, ARRAY_LEN);
	printf("--- Другий набір (середнє 17.6) ---\n");
	show_result(second_values, ARRAY_LEN);
	return 0;
}
