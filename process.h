
#ifndef PROCESS_H
#define PROCESS_H

#include <stdio.h>

/* Состояние технологического процесса */
typedef enum {
    STATE_NORMAL,
    STATE_DEVIATION
} ProcessState;

/* Структура для хранения статистики */
typedef struct {
    int count;
    double mean;
    double variance;
    double min;
    double max;
    double range;
    int within_5_percent;
} Statistics;

/* Преобразование входного значения X в параметр Q */
double convert_x_to_q(double x);

/* Проверка отклонения по типу C */
ProcessState check_control(double q, double q0, double smax);

/* Вывод состояния процесса */
void print_state(ProcessState state, double q);

/* Расчёт статистических характеристик */
int calculate_statistics(const char *filename, Statistics *stats);

#endif
