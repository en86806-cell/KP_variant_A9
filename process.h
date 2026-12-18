#ifndef PROCESS_H
#define PROCESS_H

/**
 * @brief Состояние технологического процесса.
 */
typedef enum {
    STATE_NORMAL = 0,
    STATE_DEVIATION = 1
} ProcessState;

/**
 * @brief Статистические характеристики выборки (заготовка для КТ4).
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
 * @brief Заглушка чтения данных (реализация — на КТ3).
 * @return 0 — данные пока не читаются.
 */
int read_data(void);

/**
 * @brief Преобразует напряжение X в параметр Q
 * по кусочно-заданной формуле варианта 9.
 * @param x значение напряжения, В
 * @return вычисленное значение Q
 */
double convert_x_to_q(double x);

/**
 * @brief Заглушка оперативного контроля (реализация — на КТ3).
 * @return STATE_NORMAL.
 */
ProcessState check_control(void);

/**
 * @brief Вывод состояния процесса.
 * @param state состояние процесса
 */
void print_state(ProcessState state);

/**
 * @brief Заглушка статистического анализа (реализация — на КТ4).
 * @return 0 — статистика пока не считается.
 */
int calculate_statistics(void);

#endif
