
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#include "process.h"

#define MAX_FILENAME 256

void show_statistics(const Statistics *stats);
void run_control(const char *filename, double q0, double smax);
void run_full_analysis(const char *filename, double q0, double smax);
void show_menu(void);

int main(void) {
    char filename[MAX_FILENAME] = "input.txt";
    int choice;
    double q0 = 240.0;
    double smax = 250.0;

    setlocale(LC_ALL, "");

    while (1) {
        show_menu();

        printf("Выберите действие: ");

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода. Завершение программы.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                run_control(filename, q0, smax);
                break;

            case 2: {
                Statistics stats;

                if (calculate_statistics(filename, &stats)) {
                    show_statistics(&stats);
                }
                else {
                    printf("Ошибка расчёта статистики.\n");
                }
                break;
            }

            case 3:
                run_full_analysis(filename, q0, smax);
                break;

            case 4:
                printf("Введите новое значение Q0: ");

                if (scanf("%lf", &q0) != 1) {
                    printf("Некорректное значение.\n");
                    return 1;
                }

                printf("Введите новое значение Smax: ");

                if (scanf("%lf", &smax) != 1 || smax < 0.0) {
                    printf("Некорректное значение Smax.\n");
                    return 1;
                }

                printf("Параметры успешно изменены.\n");
                break;

            case 5:
                printf("Введите имя файла: ");

                if (scanf("%255s", filename) != 1) {
                    printf("Ошибка чтения имени файла.\n");
                    return 1;
                }

                printf("Выбран файл: %s\n", filename);
                break;

            case 6:
                printf("Завершение программы.\n");
                return 0;

            default:
                printf("Нет такого пункта меню.\n");
        }
    }
}

void show_menu(void) {
    printf("\n========== ЦИФРОВОЙ ДВОЙНИК ГЕНЕРАТОРА ==========\n");
    printf("1. Оперативный контроль\n");
    printf("2. Статистический анализ\n");
    printf("3. Полный анализ\n");
    printf("4. Настройка Q0 и Smax\n");
    printf("5. Выбор входного файла\n");
    printf("6. Выход\n");
    printf("=================================================\n");
}

void run_control(const char *filename, double q0, double smax) {
    FILE *fin;
    double x;
    double q;
    ProcessState state;
    int count = 0;

    fin = fopen(filename, "r");

    if (fin == NULL) {
        printf("Не удалось открыть файл %s.\n", filename);
        return;
    }

    printf("\n--- ОПЕРАТИВНЫЙ КОНТРОЛЬ ---\n");

    while (fscanf(fin, "%lf", &x) == 1) {
        q = convert_x_to_q(x);
        state = check_control(q, q0, smax);
        print_state(state, q);
        count++;
    }

    if (!feof(fin)) {
        printf("Ошибка: обнаружены некорректные данные.\n");
    }

    if (count == 0) {
        printf("Файл пуст или не содержит числовых данных.\n");
    }

    fclose(fin);
    printf("Обработано значений: %d\n", count);
}

void show_statistics(const Statistics *stats) {
    printf("\n--- СТАТИСТИКА ---\n");
    printf("Количество значений: %d\n", stats->count);
    printf("Среднее значение Q: %.2f\n", stats->mean);
    printf("Дисперсия: %.2f\n", stats->variance);
    printf("Минимум Q: %.2f\n", stats->min);
    printf("Максимум Q: %.2f\n", stats->max);
    printf("Размах: %.2f\n", stats->range);
    printf("В пределах ±5%% от среднего: %d\n",
           stats->within_5_percent);
}

void run_full_analysis(const char *filename, double q0, double smax) {
    Statistics stats;

    printf("\n========== ПОЛНЫЙ АНАЛИЗ ==========\n");

    run_control(filename, q0, smax);

    if (calculate_statistics(filename, &stats)) {
        show_statistics(&stats);
    }
    else {
        printf("Не удалось выполнить статистический анализ.\n");
    }
}
