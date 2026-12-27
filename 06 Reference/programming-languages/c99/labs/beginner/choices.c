#include <stdio.h>

int main(void)
{
    int temperature = 18;
    if (temperature < 0) {
        puts("freezing");
    } else if (temperature < 20) {
        puts("cool");
    } else {
        puts("warm");
    }
    return 0;
}
