/**
 * Лабораторна робота № 4. Розробка програм, що розгалужуються.
 *
 * Завдання 20 (**): за заданим радіусом r та командою ('l', 's' або 'v')
 * користувача обчислити:
 *  - довжину окружності, якщо команда 'l';
 *  - площу кола, якщо команда 's';
 *  - об'єм кулі, якщо команда 'v'.
 *
 * Хід роботи:
 *  1. Ввести радіус r та перевірити, що це число більше нуля.
 *  2. Ввести команду та перевірити, що це один символ.
 *  3. Вибрати формулу за командою (оператор switch):
 *       'l' -> 2 * PI * r;
 *       's' -> PI * r^2;
 *       'v' -> 4/3 * PI * r^3.
 *  4. Вивести результат; для невідомої команди вивести помилку.
 *
 * Точка входу програми -- функція main.
 */

#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define PI 3.14159265358979323846
// фукнція введення та пеервірки змінних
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
	if (end == buf || errno != 0 || !isfinite(val)) {
		return 0;
	}
	while (*end == ' ' || *end == '\t') {
		++end;
	}
	if (*end != '\n' && *end != '\0') {
		return 0;
	}
	*out = val;
	return 1;
}
//  функція введення та перевірки команди
static int read_command(const char *prompt, char *out)
{
	char buf[64];

	printf("%s", prompt);
	if (fgets(buf, sizeof buf, stdin) == NULL) {
		return 0;
	}
	if (buf[0] == '\n' || (buf[1] != '\n' && buf[1] != '\0')) {
		return 0;
	}
	*out = buf[0];
	return 1;
}

int main(void)
{
	// 1: оголошуємо змінні
	double radius = 0.0;
	double result = 0.0;
	char command = '\0';

	// 2: вводимо радіус з перевіркою
	if (!read_double("Введіть радіус r (r > 0): ", &radius) || radius <= 0.0) {
		printf("Помилка: радіус має бути додатним числом!\n");
		return 1;
	}

	// 3: тепер вводимо команду з перевіркою
	if (!read_command("Введіть команду (l, s або v): ", &command)) {
		printf("Помилка: команда має бути одним символом!\n");
		return 1;
	}

	// 4: вибір формули за командою
	switch (command) {
	case 'l':
		result = 2.0 * PI * radius;
		printf("Довжина окружності: %.4f\n", result);
		break;
	case 's':
		result = PI * radius * radius;
		printf("Площа кола: %.4f\n", result);
		break;
	case 'v':
		result = 4.0 / 3.0 * PI * radius * radius * radius;
		printf("Об'єм кулі: %.4f\n", result);
		break;
	default:
		printf("Помилка: невідома команда '%c'!\n", command);
		return 1;
	}

	return 0;
}
