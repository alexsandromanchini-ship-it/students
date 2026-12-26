#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846
#define LN2 0.69314718055994530942

typedef struct {
    double value;
    double error;
} Result;

Result taylor(int choice, double x, int n)
{
    double sum = 0.0;
    double offset = 0.0;
    int power = 0;

    if (choice == 1 || choice == 2) {
        x = remainder(x, 2.0 * PI);
    } else if (choice == 3) {
        if (x < -746.0) {
            Result zero = {0.0, 0.0};
            return zero;
        }
        power = (int)round(x / LN2);
        x -= power * LN2;
    } else if (choice == 4 && fabs(x) > 1.0) {
        offset = x > 0.0 ? PI / 2.0 : -PI / 2.0;
        x = -1.0 / x;
    }

    double term = (choice == 1 || choice == 4) ? x : 1.0;

    for (int k = 1; k <= n; k++) {
        sum += term;

        if (choice == 1) {
            term *= -x * x / (2.0 * k * (2.0 * k + 1.0));
        } else if (choice == 2) {
            term *= -x * x / ((2.0 * k - 1.0) * 2.0 * k);
        } else if (choice == 3) {
            term *= x / k;
        } else {
            term *= -x * x * (2.0 * k - 1.0) / (2.0 * k + 1.0);
        }
    }

    double error = fabs(term);

    if (choice == 3) {
        double q = fabs(x) / (n + 1.0);
        error = ldexp(error / (1.0 - q), power);
        sum = ldexp(sum, power);
    }

    Result result = {sum + offset, error};
    return result;
}

int main(void)
{
    int mode, choice, N;
    double x, eps;

    double (*reference[])(double) = {sin, cos, exp, atan};

    puts("1 - Single calculation");
    puts("2 - Series experiment");
    printf("Enter mode: ");

    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        puts("Invalid mode.");
        return 1;
    }

    puts("1 - sin(x)");
    puts("2 - cos(x)");
    puts("3 - exp(x)");
    puts("4 - atan(x)");
    printf("Choose a function: ");

    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 4) {
        puts("Invalid function.");
        return 1;
    }

    printf("Enter x: ");
    if (scanf("%lf", &x) != 1 || !isfinite(x)) {
        puts("Invalid x.");
        return 1;
    }

    double ref = reference[choice - 1](x);

    if (!isfinite(ref)) {
        puts("The result is outside the double range.");
        return 1;
    }

    if (mode == 1) {
        printf("Enter epsilon (>= 0.000001): ");
        if (scanf("%lf", &eps) != 1 || !isfinite(eps) || eps < 1e-6) {
            puts("Invalid epsilon.");
            return 1;
        }

        printf("Enter N (1-1000): ");
        if (scanf("%d", &N) != 1 || N < 1 || N > 1000) {
            puts("Invalid N.");
            return 1;
        }

        Result result;
        int used = 0;

        for (int n = 1; n <= N; n++) {
            result = taylor(choice, x, n);
            used = n;

            if (isfinite(result.value) && result.error <= eps) {
                break;
            }
        }

        double difference = fabs(ref - result.value);

        printf("Reference:     %.15g\n", ref);
        printf("Approximation: %.15g\n", result.value);
        printf("Difference:    %.8e\n", difference);
        printf("Terms used:    %d\n", used);
        printf("Tail bound:    %.8e\n", result.error);

        if (result.error <= eps && difference <= eps) {
            puts("Required precision reached.");
        } else if (result.error > eps) {
            puts("Term limit reached before the required precision.");
        } else {
            puts("Required precision not reached due to rounding.");
        }
    } else {
        printf("Enter NMax (1-25): ");
        if (scanf("%d", &N) != 1 || N < 1 || N > 25) {
            puts("Invalid NMax.");
            return 1;
        }

        printf("Reference: %.15g\n", ref);
        printf("%5s %23s %18s\n", "N", "Approximation", "Difference");

        for (int n = 1; n <= N; n++) {
            Result result = taylor(choice, x, n);

            printf("%5d %23.15g %18.8e\n",
                   n, result.value, fabs(ref - result.value));
        }
    }

    return 0;
}