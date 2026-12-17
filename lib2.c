#include <math.h>
#include "functions.h"

float sin_integral(float a, float b, float e)
{
    if (!isfinite(a) || !isfinite(b) || !isfinite(e) || e <= 0) {
        return NAN;
    }
    if (a > b) {
        return -sin_integral(b, a, e);
    }

    double sum = 0;
    double left = a;
    while (left < b) {
        double right = fmin(left + e, b);
        if (right == left) {
            return NAN;
        }
        double height = (sin(left) + sin(right)) / 2;
        sum += height * (right - left);
        left = right;
    }
    return sum;
}

float e(int x)
{
    if (x < 0) {
        return NAN;
    }
    double sum = 1;
    double term = 1;
    for (int n = 1; n <= x && term > 0; n++) {
        term /= n;
        sum += term;
    }
    return sum;
}
