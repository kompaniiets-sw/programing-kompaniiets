/**
 * @file lib.c
 * @brief Реалізація функцій лабораторної роботи № 10.
 */
#include "lib.h"

#include <stdlib.h>

int **create_matrix(size_t size)
{
	int **matrix = NULL;

	if (size == 0) {
		return NULL;
	}
	matrix = calloc(size, sizeof(*matrix));
	if (matrix == NULL) {
		return NULL;
	}
	for (size_t row = 0; row < size; row++) {
		*(matrix + row) = calloc(size, sizeof(**matrix));
		if (*(matrix + row) == NULL) {
			free_matrix(matrix, size);
			return NULL;
		}
	}
	return matrix;
}

void free_matrix(int **matrix, size_t size)
{
	if (matrix == NULL) {
		return;
	}
	for (size_t row = 0; row < size; row++) {
		free(*(matrix + row));
	}
	free(matrix);
}

void init_matrix(int *const *matrix, size_t size, const int *values)
{
	const int *source = values;

	for (size_t row = 0; row < size; row++) {
		int *line = *(matrix + row);

		for (size_t col = 0; col < size; col++) {
			*(line + col) = *source;
			source++;
		}
	}
}

int *get_diagonal(int *const *matrix, size_t size)
{
	int *diagonal = calloc(size, sizeof(*diagonal));

	if (diagonal == NULL) {
		return NULL;
	}
	for (size_t index = 0; index < size; index++) {
		*(diagonal + index) = *(*(matrix + index) + index);
	}
	return diagonal;
}

void sort_ascending(int *array, size_t len)
{
	for (size_t index = 1; index < len; index++) {
		int key = *(array + index);
		size_t pos = index;

		while (pos > 0 && *(array + pos - 1) > key) {
			*(array + pos) = *(array + pos - 1);
			pos--;
		}
		*(array + pos) = key;
	}
}
