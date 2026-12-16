#include "process.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/**
 * @brief Преобразует X в Q по кусочно-заданной формуле варианта 9.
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
 * @brief Проверка отклонения по типу C.
 */
ProcessState check_control(double q, double q0, double smax) {
    if (fabs(q - q0) > smax) {
        return STATE_DEVIATION;
    }
    return STATE_NORMAL;
}

/**
 * @brief Вывод состояния процесса.
 */
void print_state(ProcessState state, double q) {
    if (state == STATE_DEVIATION) {
        printf("Q = %.2f -> [!] ОТКЛОНЕНИЕ (|Q - Q0| > Smax)\n", q);
    } else {
        printf("Q = %.2f -> Норма\n", q);
    }
}

/**
 * @brief Чтение одного числа из потока.
 */
int read_number(FILE *fin, double *value) {
    char line[256];
    char *end;
    double number;

    while (fgets(line, sizeof(line), fin) != NULL) {
        char *start = line;
        while (isspace((unsigned char)*start)) start++;

        if (*start == '\0') continue;

        number = strtod(start, &end);
        if (start == end || !isfinite(number)) return -1;

        while (isspace((unsigned char)*end)) end++;
        if (*end != '\0') return -1;

        *value = number;
        return 1;
    }
    return 0;
}

/**
 * @brief Статистика по файлу или stdin.
 */
int calculate_statistics(const char *filename, Statistics *stats) {
    FILE *fin;
    double x, q;
    double sum = 0.0, sum_squared = 0.0, tolerance;
    int count = 0, within = 0, res;

    if (stats == NULL || filename == NULL) return 0;

    if (strcmp(filename, "-") == 0) {
        double values[1000];
        int n = 0;

        while ((res = read_number(stdin, &x)) == 1) {
            if (n < 1000) {
                q = convert_x_to_q(x);
                values[n++] = q;
            }
        }
        if (res < 0 || n == 0) return 0;

        count = n;
        stats->min = stats->max = values[0];
        for (int i = 0; i < n; i++) {
            sum += values[i];
            if (values[i] < stats->min) stats->min = values[i];
            if (values[i] > stats->max) stats->max = values[i];
        }

        stats->count = count;
        stats->mean = sum / count;
        stats->range = stats->max - stats->min;
        tolerance = fabs(stats->mean) * 0.05;

        for (int i = 0; i < n; i++) {
            sum_squared += (values[i] - stats->mean) * (values[i] - stats->mean);
            if (fabs(values[i] - stats->mean) <= tolerance) within++;
        }

        stats->variance = sum_squared / count;
        stats->within_5_percent = within;
        return 1;
    }

    fin = fopen(filename, "r");
    if (fin == NULL) return 0;

    while ((res = read_number(fin, &x)) == 1) {
        q = convert_x_to_q(x);
        if (count == 0) {
            stats->min = stats->max = q;
        } else {
            if (q < stats->min) stats->min = q;
            if (q > stats->max) stats->max = q;
        }
        sum += q;
        count++;
    }
    fclose(fin);
    if (res < 0 || count == 0) return 0;

    stats->count = count;
    stats->mean = sum / count;
    stats->range = stats->max - stats->min;

    fin = fopen(filename, "r");
    if (fin == NULL) return 0;

    tolerance = fabs(stats->mean) * 0.05;
    while ((res = read_number(fin, &x)) == 1) {
        q = convert_x_to_q(x);
        sum_squared += (q - stats->mean) * (q - stats->mean);
        if (fabs(q - stats->mean) <= tolerance) within++;
    }
    fclose(fin);
    if (res < 0) return 0;

    stats->variance = sum_squared / count;
    stats->within_5_percent = within;
    return 1;
}

/**
 * @brief Вывод статистики.
 */
void show_statistics(const Statistics *stats) {
    printf("\n--- СТАТИСТИКА ---\n");
    printf("Количество значений: %d\n", stats->count);
    printf("Среднее значение Q: %.2f\n", stats->mean);
    printf("Дисперсия: %.2f\n", stats->variance);
    printf("Минимум Q: %.2f\n", stats->min);
    printf("Максимум Q: %.2f\n", stats->max);
    printf("Размах: %.2f\n", stats->range);
    printf("В пределах ±5%% от среднего: %d\n", stats->within_5_percent);
}

/**
 * @brief Оперативный контроль.
 */
void run_control(const char *filename, double q0, double smax) {
    FILE *fin;
    double x, q;
    int count = 0, res;

    if (strcmp(filename, "-") == 0) {
        fin = stdin;
    } else {
        fin = fopen(filename, "r");
        if (fin == NULL) {
            printf("Не удалось открыть файл %s.\n", filename);
            return;
        }
    }

    printf("\n--- ОПЕРАТИВНЫЙ КОНТРОЛЬ ---\n");

    while ((res = read_number(fin, &x)) == 1) {
        q = convert_x_to_q(x);
        print_state(check_control(q, q0, smax), q);
        count++;
    }

    if (res < 0) printf("Ошибка: обнаружены некорректные данные.\n");
    if (count == 0) printf("Файл пуст или не содержит числовых данных.\n");

    if (fin != stdin) fclose(fin);
    printf("Обработано значений: %d\n", count);
}

/**
 * @brief Полный анализ.
 */
void run_full_analysis(const char *filename, double q0, double smax) {
    Statistics stats;
    printf("\n========== ПОЛНЫЙ АНАЛИЗ ==========\n");
    run_control(filename, q0, smax);

    if (calculate_statistics(filename, &stats)) {
        show_statistics(&stats);
    } else {
        printf("Не удалось выполнить статистический анализ.\n");
    }
}

/**
 * @brief Вывод меню.
 */
void show_menu(void) {
    printf("\n========== ЦИФРОВОЙ ДВОЙНИК ГЕНЕРАТОРА ==========\n");
    printf("1. Оперативный контроль\n");
    printf("2. Статистический анализ\n");
    printf("3. Полный анализ\n");
    printf("4. Настройка Q0 и Smax\n");
    printf("5. Выбор входного файла (или '-' для stdin)\n");
    printf("6. Выход\n");
    printf("=================================================\n");
}
