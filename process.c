#include "process.h"
#include <stdio.h>
#include <math.h>

/**
 * @brief Заглушка чтения данных.
 */
int read_data(void) {
    return 0;
}

/**
 * @brief Преобразование X в Q по формуле варианта 9.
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
 * @brief Оперативный контроль по типу C: |Q - Q0| > Smax.
 */
ProcessState check_control(double q, double q0, double smax) {
    if (fabs(q - q0) > smax) {
        return STATE_DEVIATION;
    }
    return STATE_NORMAL;
}

/**
 * @brief Строковое представление состояния.
 */
const char *state_to_string(ProcessState state) {
    if (state == STATE_DEVIATION) {
        return "Отклонение";
    }
    return "Норма";
}

/**
 * @brief Вывод состояния и Q.
 */
void print_state(ProcessState state, double q) {
    printf("Q = %.2f -> Состояние: %s\n", q, state_to_string(state));
}

/**
 * @brief Заглушка статистики.
 */
int calculate_statistics(void) {
    return 0;
}

/**
 * @brief Самопроверка формулы Q(x) и контроля.
 */
void run_self_test(void) {
    const double q0 = 240.0;
    const double smax = 250.0;
    double x1 = 100.0;
    double x2 = 200.0;
    double x3 = 250.0;
    double q1;
    double q2;
    double q3;

    printf("\n--- Контрольные примеры ---\n");

    q1 = convert_x_to_q(x1);
    printf("X = %.0f -> Q = %.2f (ожидается 120.00), ", x1, q1);
    print_state(check_control(q1, q0, smax), q1);

    q2 = convert_x_to_q(x2);
    printf("X = %.0f -> Q = %.2f (ожидается 234.00), ", x2, q2);
    print_state(check_control(q2, q0, smax), q2);

    q3 = convert_x_to_q(x3);
    printf("X = %.0f -> Q = %.2f (ожидается 273.00), ", x3, q3);
    print_state(check_control(q3, q0, smax), q3);
}
