/**
 * @file lib.h
 * @brief Прототипи функцій лабораторної роботи № 10.
 *
 * Функції для роботи з квадратною матрицею, що зберігається в динамічній
 * пам'яті: створення, заповнення, вибір головної діагоналі та
 * впорядкування. Доступ до елементів виконується через розіменування
 * показчиків. Реалізація знаходиться у файлі lib.c.
 */
#ifndef LIB_H
#define LIB_H

#include <stddef.h>

/**
 * @brief Створення квадратної матриці в динамічній пам'яті.
 * @param size розмір матриці (кількість рядків і стовпців), не менше 1
 * @return вказівник на масив вказівників на рядки (усі елементи нульові)
 * @retval NULL розмір нульовий або не вдалося виділити пам'ять
 */
int **create_matrix(size_t size);

/**
 * @brief Звільнення пам'яті матриці.
 * @param matrix матриця, створена функцією create_matrix(), або NULL
 * @param size розмір матриці
 */
void free_matrix(int **matrix, size_t size);

/**
 * @brief Заповнення матриці значеннями з масиву (по рядках).
 * @param matrix матриця
 * @param size розмір матриці
 * @param values size * size значень: спочатку перший рядок, потім другий тощо
 */
void init_matrix(int *const *matrix, size_t size, const int *values);

/**
 * @brief Копіювання елементів головної діагоналі в новий масив.
 * @param matrix матриця
 * @param size розмір матриці
 * @return вказівник на новий масив з size елементів (звільняється через free())
 * @retval NULL не вдалося виділити пам'ять
 */
int *get_diagonal(int *const *matrix, size_t size);

/**
 * @brief Впорядкування масиву за зростанням (сортування вставками).
 * @param array масив
 * @param len кількість елементів масиву
 */
void sort_ascending(int *array, size_t len);

#endif /* LIB_H */
