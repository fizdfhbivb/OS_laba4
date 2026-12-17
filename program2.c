#include <stdio.h>
#include <math.h>
#include <windows.h>

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    int version = 1;
    char line[256], extra;
    int command, x;
    float a, b, step, result;

    while (version != 0) {
        const char *path = version == 1 ? ".\\lib1.dll" : ".\\lib2.dll";
        HMODULE lib = LoadLibraryA(path);
        if (lib == NULL) {
            printf("Не удалось загрузить %s\n", path);
            return 1;
        }

        float (*integral)(float, float, float) = (void *)GetProcAddress(lib, "sin_integral");
        float (*number_e)(int) = (void *)GetProcAddress(lib, "e");
        if (integral == NULL || number_e == NULL) {
            puts("В библиотеке нет нужных функций");
            FreeLibrary(lib);
            return 1;
        }

        printf("Библиотека %d\n", version);
        int next = 0;
        while (fgets(line, sizeof(line), stdin) != NULL) {
            int count = sscanf(line, "%d %c", &command, &extra);
            if (count < 1) {
                continue;
            }
            if (command == 0 && count == 1) {
                next = 3 - version;
                break;
            }
            if (command == 1 && sscanf(line, "%*d %f %f %f %c", &a, &b, &step, &extra) == 3) {
                result = integral(a, b, step);
            } else if (command == 2 && sscanf(line, "%*d %d %c", &x, &extra) == 1) {
                result = number_e(x);
            } else {
                puts("Введите 0, 1 A B шаг или 2 x");
                continue;
            }

            if (isnan(result)) {
                puts("Проверьте шаг и аргументы функции");
            } else {
                printf("%.6f\n", result);
            }
        }
        FreeLibrary(lib);
        version = next;
    }
    return 0;
}
