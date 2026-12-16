
#include <stdio.h>
#include <locale.h>
#include "process.h"

int main(void) {
    FILE *fin;
    double x;
    double q;
    double Q0 = 240.0;
    double S_max = 250.0;
    ProcessState state;

    setlocale(LC_ALL, "");

    printf("Программа моделирует цифровой двойник генератора:\n");
    printf("Считывает значения X из файла, вычисляет параметр Q,\n");
    printf("и выполняет оперативный контроль по типу C.\n\n");

    fin = fopen("input.txt", "r");

    if (fin == NULL) {
        printf("Ошибка: не удалось открыть файл input.txt\n");
        return 1;
    }

    printf("--- Результаты контроля потока данных ---\n");

    while (fscanf(fin, "%lf", &x) == 1) {
        q = convert_x_to_q(x);

        state = check_control(q, Q0, S_max);

        print_state(state, q);
    }

    fclose(fin);

    printf("\nОбработка потока завершена.\n");

    return 0;
}
