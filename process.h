#ifndef PROCESS_H
#define PROCESS_H

#include <stdio.h>

/**
 * @brief Состояние технологического процесса.
 */
typedef enum {
    STATE_NORMAL = 0,
    STATE_DEVIATION = 1
} ProcessState;

/**
 * @brief Статистические характеристики выборки.
 */
typedef struct {
    int count;
    double mean;
    double variance;
    double min;
    double max;
    double range;
    int within_5_percent;
} Statistics;

/**
 * @brief Преобразует X в Q по кусочно-заданной формуле варианта 9.
 * @param x значение напряжения, В
 * @return вычисленное значение Q
 */
double convert_x_to_q(double x);

/**
 * @brief Проверка отклонения по типу C: |Q - Q0| > Smax.
 * @param q текущее Q
 * @param q0 базовое значение
 * @param smax предельное отклонение
 * @return STATE_NORMAL или STATE_DEVIATION
 */
ProcessState check_control(double q, double q0, double smax);

/**
 * @brief Вывод состояния процесса.
 * @param state состояние
 * @param q значение Q
 */
void print_state(ProcessState state, double q);

/**
 * @brief Чтение одного числа из потока с проверкой формата.
 * @param fin входной поток
 * @param value указатель для результата
 * @return 1 — успех, 0 — конец файла, -1 — ошибка формата
 */
int read_number(FILE *fin, double *value);

/**
 * @brief Расчёт статистики по файлу.
 * @param filename имя файла (или "-" для stdin)
 * @param stats структура статистики
 * @return 1 при успехе, 0 при ошибке
 */
int calculate_statistics(const char *filename, Statistics *stats);

/**
 * @brief Вывод статистики.
 * @param stats структура статистики
 */
void show_statistics(const Statistics *stats);

/**
 * @brief Оперативный контроль потока.
 * @param filename имя файла (или "-" для stdin)
 * @param q0 базовое значение
 * @param smax предельное отклонение
 */
void run_control(const char *filename, double q0, double smax);

/**
 * @brief Полный анализ: контроль + статистика.
 * @param filename имя файла (или "-" для stdin)
 * @param q0 базовое значение
 * @param smax предельное отклонение
 */
void run_full_analysis(const char *filename, double q0, double smax);

/**
 * @brief Вывод меню.
 */
void show_menu(void);

#endif
