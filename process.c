
#include "process.h"
#include <math.h>

/*
 * Преобразует входное напряжение X
 * в параметр Q по кусочной функции варианта 9.
 */
double convert_x_to_q(double x) {
    if (x < 180.0) {
        return 1.2 * x;
    }
    else if (x <= 230.0) {
        return 0.9 * x + 54.0;
    }
    else {
        return 0.6 * x + 123.0;
    }
}

/*
 * Выполняет контроль типа C.
 * Отклонение фиксируется, если |Q - Q0| > Smax.
 */
ProcessState check_control(double q, double q0, double smax) {
    if (fabs(q - q0) > smax) {
        return STATE_DEVIATION;
    }

    return STATE_NORMAL;
}

/*
 * Выводит результат контроля текущего значения Q.
 */
void print_state(ProcessState state, double q) {
    if (state == STATE_DEVIATION) {
        printf("Q = %.2f -> [!] ОТКЛОНЕНИЕ (|Q - Q0| > Smax)\n", q);
    }
    else {
        printf("Q = %.2f -> Норма\n", q);
    }
}

/*
 * Временная заглушка для статистики.
 * Реализацию добавим на следующем этапе.
 */
int calculate_statistics(const char *filename, Statistics *stats) {
    (void)filename;
    (void)stats;

    return 0;
}
