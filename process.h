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
 * @brief Заглушка чтения потока данных (реализация — на КТ3).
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
 * @brief Проверяет отклонение Q от базового значения Q0 по типу C.
 * @param q текущее значение Q
 * @param q0 базовое значение
 * @param smax предельное допустимое отклонение
 * @return STATE_NORMAL или STATE_DEVIATION
 */
ProcessState check_control(double q, double q0, double smax);

/**
 * @brief Возвращает строковое представление состояния.
 * @param state состояние процесса
 * @return строка с названием состояния
 */
const char *state_to_string(ProcessState state);

/**
 * @brief Выводит состояние процесса и значение Q.
 * @param state состояние процесса
 * @param q значение Q
 */
void print_state(ProcessState state, double q);

/**
 * @brief Заглушка статистического анализа (реализация — на КТ4).
 * @return 0 — статистика пока не рассчитывается.
 */
int calculate_statistics(void);

/**
 * @brief Выполняет самопроверку формулы Q(x) и контроля (КТ2).
 */
void run_self_test(void);

#endif
