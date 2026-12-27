#include <stdio.h>

static double to_fahrenheit(double celsius)
{
    return celsius * 9.0 / 5.0 + 32.0;
}

int main(void)
{
    printf("0 C = %.1f F\n", to_fahrenheit(0.0));
    printf("100 C = %.1f F\n", to_fahrenheit(100.0));
    return 0;
}
