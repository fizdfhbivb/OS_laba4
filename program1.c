#include <stdio.h>
#include <math.h>
#include <windows.h>
#include "functions.h"

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    char line[256], extra;
    int command, x;
    float a, b, step, result;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (sscanf(line, "%d", &command) != 1) {
            continue;
        }
        if (command == 1 && sscanf(line, "%*d %f %f %f %c", &a, &b, &step, &extra) == 3) {
            result = sin_integral(a, b, step);
        } else if (command == 2 && sscanf(line, "%*d %d %c", &x, &extra) == 1) {
            result = e(x);
        } else {
            puts("Введите 1 A B шаг или 2 x");
            continue;
        }

        if (isnan(result)) {
            puts("Проверьте шаг и аргументы функции");
        } else {
            printf("%.6f\n", result);
        }
    }
    return 0;
}
