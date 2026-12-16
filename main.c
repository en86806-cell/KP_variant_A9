#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "process.h"

#define MAX_FILENAME 256

/**
 * @brief Точка входа программы.
 * @return код завершения
 */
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
            printf("Ошибка ввода.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
        case 1:
            run_control(filename, q0, smax);
            break;
        case 2: {
            Statistics stats;
            if (calculate_statistics(filename, &stats))
                show_statistics(&stats);
            else
                printf("Ошибка расчёта статистики.\n");
            break;
        }
        case 3:
            run_full_analysis(filename, q0, smax);
            break;
        case 4:
            printf("Введите новое значение Q0: ");
            if (scanf("%lf", &q0) != 1) {
                printf("Некорректное значение.\n");
                while (getchar() != '\n');
                break;
            }
            printf("Введите новое значение Smax: ");
            if (scanf("%lf", &smax) != 1 || smax < 0.0) {
                printf("Некорректное значение Smax.\n");
                while (getchar() != '\n');
                break;
            }
            printf("Параметры успешно изменены.\n");
            break;
        case 5:
            printf("Введите имя файла (или '-' для stdin): ");
            if (scanf("%255s", filename) != 1) {
                printf("Ошибка чтения имени файла.\n");
                while (getchar() != '\n');
                break;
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
