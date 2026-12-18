#include "process.h"
#include <stdio.h>

/**
 * @brief Заглушка чтения данных (КТ3).
 */
int read_data(void) {
    return 0;
}

/**
 * @brief Преобразование X в Q по формуле варианта 9 (КТ2).
 */
double convert_x_to_q(double x) {
    if (x < 180.0) {
        return 1.2 * x;
    } else if (x <= 230.0) {
        return 0.9 * x + 54.0;
    } else {
        return 0.6 * x + 123.0;
    }
}

/**
 * @brief Заглушка оперативного контроля (КТ3).
 */
ProcessState check_control(void) {
    return STATE_NORMAL;
}

/**
 * @brief Вывод состояния процесса.
 */
void print_state(ProcessState state) {
    if (state == STATE_DEVIATION) {
        printf("Состояние: ОТКЛОНЕНИЕ\n");
    } else {
        printf("Состояние: Норма\n");
    }
}

/**
 * @brief Заглушка статистики (КТ4).
 */
int calculate_statistics(void) {
    return 0;
}
