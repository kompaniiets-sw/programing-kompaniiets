/**
 * Лабораторна робота № 5. Циклічні конструкції.
 *
 * Завдання 21 (*): якою мінімальною кількістю купюр можна набрати
 * потрібну суму S, якщо є купюри номіналом 1, 2, 5 та 10 грн.
 *
 * Виконання по пунктах:
 *  1. Ввести суму S, перевірити, що це ціле число не менше нуля.
 *  2. Розглядати купюри від більшої до меншої: 10, 5, 2, 1.
 *  3. Для кожного номіналу додати до результату кількість купюр,
 *     що вміщаються в залишку суми, а в залишку лишити решту.
 *  4. Вивести відповідь.
 *
 * Підрахунок виконано циклом for, бо кількість номіналів відома заздалегідь.
 * Точка входу програми -- функція main.
 */
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define NOMINAL_COUNT 4

static const int nominals[NOMINAL_COUNT] = { 10, 5, 2, 1 };

// введення цілого числа з перевіркою
static int read_int(const char *prompt, int *out)
{
	char buf[64];
	char *end = NULL;
	long val = 0;

	printf("%s", prompt);
	if (fgets(buf, sizeof buf, stdin) == NULL) {
		return 0;
	}
	errno = 0;
	val = strtol(buf, &end, 10);
	if (end == buf || errno != 0 || val < INT_MIN || val > INT_MAX || (*end != '\n' && *end != '\0')) {
		return 0;
	}
	*out = (int)val;
	return 1;
}

int main(void)
{
	int sum = 0;
	int count = 0;

	// 1: введення суми з перевіркою
	if (!read_int("Введіть суму S (грн, S >= 0): ", &sum) || sum < 0) {
		printf("Помилка: сума має бути цілим числом, не менше нуля!\n");
		return 1;
	}

	// 2: підрахунок купюр циклом for (sum зменшується до залишку)
	for (int index = 0; index < NOMINAL_COUNT; index++) {
		count += sum / nominals[index];
		sum %= nominals[index];
	}

	// 3: виведення результату
	printf("Мінімальна кількість купюр: %d\n", count);
	return 0;
}
