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
        double middle = (left + right) / 2;
        sum += sin(middle) * (right - left);
        left = right;
    }
    return sum;
}

float e(int x)
{
    if (x <= 0) {
        return NAN;
    }
    return pow(1.0 + 1.0 / x, x);
}
