#include <stdio.h>
#include <locale.h>
#include "process.h"

int main(void) {
    
    double x1 = 100.0;
    double x2 = 200.0;
    double x3 = 250.0;
    double q1;
    double q2;
    double q3;

    setlocale(LC_ALL, "");

    printf("Программа моделирует цифровой двойник генератора:\n");
    printf("вычисляет параметр Q по значению напряжения X\n");
    printf("и выполняет оперативный контроль (заготовка).\n\n");

    
    (void)read_data();
    print_state(check_control());
    (void)calculate_statistics();

    q1 = convert_x_to_q(x1);
    q2 = convert_x_to_q(x2);
    q3 = convert_x_to_q(x3);

    printf("\n--- Контрольные примеры КТ2 ---\n");
    printf("X = %.0f -> Q = %.2f (ожидается 120.00)\n", x1, q1);
    printf("X = %.0f -> Q = %.2f (ожидается 234.00)\n", x2, q2);
    printf("X = %.0f -> Q = %.2f (ожидается 273.00)\n", x3, q3);

    return 0;
}
