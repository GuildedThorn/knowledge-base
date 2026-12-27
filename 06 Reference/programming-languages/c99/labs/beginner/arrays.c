#include <stddef.h>
#include <stdio.h>

int main(void)
{
    int readings[] = { 10, 20, 30 };
    size_t count = sizeof readings / sizeof readings[0];
    int sum = 0;
    for (size_t i = 0; i < count; ++i) {
        sum += readings[i];
    }
    printf("count=%zu mean=%.1f\n", count, (double)sum / (double)count);
    return 0;
}
