/**
 * @file main.c
 * @brief Лабораторна робота № 10. Вступ до показчиків.
 *
 * Завдання 14: дано квадратну матрицю N * N цілих чисел. Елементи головної
 * діагоналі записати в одновимірний масив і впорядкувати його за зростанням.
 * Матриця та масив зберігаються в динамічній пам'яті.
 *
 * Вхідні дані задано константами, функцій введення/виведення немає:
 * результат переглядається в відлагоднику (lldb).
 *
 * Виконання по пунктах:
 *  1. Створити матрицю в динамічній пам'яті та заповнити її константами.
 *  2. Записати головну діагональ в окремий динамічний масив.
 *  3. Впорядкувати масив за зростанням.
 *  4. Звільнити пам'ять.
 *
 * Точка входу програми -- функція main().
 */
#include "lib.h"

#include <stdlib.h>

/** Розмір матриці */
#define MATRIX_SIZE 5

/** Вхідні дані: елементи матриці по рядках */
static const int input_values[MATRIX_SIZE * MATRIX_SIZE] = { 65,  92,  80,  -24, -59, 50, 4,   68,  14, -89, -52, 30, 58,
							     -11, -68, -57, 40,	 0,   37, -28, -50, 13, -37, -96, -1 };

/**
 * @brief Точка входу програми.
 * @retval 0 успішне завершення
 * @retval 1 не вдалося виділити пам'ять
 */
int main(void)
{
	int **matrix = create_matrix(MATRIX_SIZE);
	int *diagonal = NULL;

	if (matrix == NULL) {
		return 1;
	}
	init_matrix(matrix, MATRIX_SIZE, input_values);

	diagonal = get_diagonal(matrix, MATRIX_SIZE);
	if (diagonal == NULL) {
		free_matrix(matrix, MATRIX_SIZE);
		return 1;
	}
	sort_ascending(diagonal, MATRIX_SIZE);

	// Тут у відлагоднику видно впорядковану діагональ (diagonal)
	free(diagonal);
	free_matrix(matrix, MATRIX_SIZE);
	return 0;
}
