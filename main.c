#include <stdio.h>
#include <locale.h>
#include <stdlib.h> 
#include <time.h>  

int read_data(double X[], int max_size);
double convert_X_to_Q(double X);
int check_control(double Q_current, double Q_previous);
void print_state(int status_code, double Q_value);

int main() {

    double X[50];
    int N = 50;
    int status_code = 0;
    double Q_current = 0.0;
    double Q_previous = 0.0;
    int i;

    setlocale(LC_ALL, "RUS");
    printf("Программа моделирует цифровой двойник генератора:\n");
    printf("по значению напряжения X вычисляет параметр Q\n");
    printf("и выполняет оперативный контроль потока данных.\n\n");

    int count = read_data(X, N);
    if (count == 0) {
        printf("Ошибка: данные не были получены.\n");
        return 1;
    }

    printf("--- Результаты контроля потока данных ---\n");
    for (i = 0; i < count; i++) {
        Q_current = convert_X_to_Q(X[i]);
        status_code = check_control(Q_current, Q_previous);

        print_state(status_code, Q_current);

        Q_previous = Q_current;
    }

    return 0;
}

int read_data(double X[], int max_size) {
    int i;
    srand(time(NULL));

    for (i = 0; i < max_size; i++) {
 
        X[i] = 100.0 + (rand() % 201);
    }
    return max_size;
}

double convert_X_to_Q(double X) {
    double Q = 0.0;

    if (X < 180.0) {
        Q = 1.2 * X;
    }
    else if (X >= 180.0 && X <= 230.0) {
        Q = 0.9 * X + 54.0;
    }
    else if (X > 230.0) {
        Q = 0.6 * X + 123.0;
    }

    return Q;
}

int check_control(double Q_current, double Q_previous) {
    (void)Q_previous; 
    if (Q_current > 250.0) {
        return 1;
    }
    return 0;
}

void print_state(int status_code, double Q_value) {
    if (status_code == 1) {
        printf("Q = %.2f -> [!] ОТКЛОНЕНИЕ (превышение Smax)\n", Q_value);
    }
    else {
        printf("Q = %.2f -> Норма\n", Q_value);
    }
}
