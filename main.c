#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>    
#include <locale.h>
#include <windows.h> 

int read_next_value(FILE* fin, double* x);
double convert_x_to_q(double x);
int check_control(double q_current, double q_previous, double q0, double smax);
void print_state(int status_code, double q_value);

int main() {
 
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, "RUS");

    FILE* fin = NULL;
    double x = 0.0;
    double q_current = 0.0;
    double q_previous = 0.0;
    int status_code = 0;
    double Q0 = 240.0;
    double S_max = 250.0;

    printf("Программа моделирует цифровой двойник генератора:\n");
    printf("считывает значения X из файла, вычисляет параметр Q,\n");
    printf("и выполняет оперативный контроль по типу C.\n\n");

    fin = fopen("input.txt", "r");
    if (fin == NULL) {
        printf("Ошибка: не удалось открыть файл input.txt\n");
        return 1;
    }

    printf("--- Результаты контроля потока данных ---\n");

    while (read_next_value(fin, &x) == 1) {

        q_current = convert_x_to_q(x);
        status_code = check_control(q_current, q_previous, Q0, S_max);
        print_state(status_code, q_current);
        q_previous = q_current;
    }

    fclose(fin);
    printf("\nОбработка потока завершена.\n");

    return 0;
}

int read_next_value(FILE* fin, double* x) {
    if (fscanf(fin, "%lf", x) == 1) {
        return 1;
    }
    return 0;
}

double convert_x_to_q(double x) {
    double q = 0.0;
    if (x < 180.0) {
        q = 1.2 * x;
    }
    else if (x >= 180.0 && x <= 230.0) {
        q = 0.9 * x + 54.0;
    }
    else if (x > 230.0) {
        q = 0.6 * x + 123.0;
    }
    return q;
}

int check_control(double q_current, double q_previous, double q0, double smax) {
    (void)q_previous; 

    if (fabs(q_current - q0) > smax) {
        return 1; 
    }
    return 0; 
}

void print_state(int status_code, double q_value) {
    if (status_code == 1) {
        printf("Q = %.2f -> [!] ОТКЛОНЕНИЕ (|Q - Q0| > Smax)\n", q_value);
    }
    else {
        printf("Q = %.2f -> Норма\n", q_value);
    }
}
