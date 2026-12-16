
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
    FILE *fin;
    double x;
    double q;
    double sum = 0.0;
    double sum_squared = 0.0;
    double tolerance;
    int count = 0;
    int within = 0;
    int result;

    if (filename == NULL || stats == NULL) {
        return 0;
    }

    /* Первый проход: количество, сумма, минимум и максимум */
    fin = fopen(filename, "r");

    if (fin == NULL) {
        return 0;
    }

    while ((result = fscanf(fin, "%lf", &x)) == 1) {
        q = convert_x_to_q(x);

        if (count == 0) {
            stats->min = q;
            stats->max = q;
        }
        else {
            if (q < stats->min) {
                stats->min = q;
            }

            if (q > stats->max) {
                stats->max = q;
            }
        }

        sum += q;
        count++;
    }

    if (!feof(fin)) {
        fclose(fin);
        return 0;
    }

    fclose(fin);

    if (count == 0) {
        return 0;
    }

    stats->count = count;
    stats->mean = sum / count;
    stats->range = stats->max - stats->min;

    /* Второй проход: дисперсия и значения в пределах ±5% */
    fin = fopen(filename, "r");

    if (fin == NULL) {
        return 0;
    }

    tolerance = fabs(stats->mean) * 0.05;

    while ((result = fscanf(fin, "%lf", &x)) == 1) {
        q = convert_x_to_q(x);

        sum_squared += (q - stats->mean) * (q - stats->mean);

        if (fabs(q - stats->mean) <= tolerance) {
            within++;
        }
    }

    if (!feof(fin)) {
        fclose(fin);
        return 0;
    }

    fclose(fin);

    stats->variance = sum_squared / count;
    stats->within_5_percent = within;

    return 1;
}

