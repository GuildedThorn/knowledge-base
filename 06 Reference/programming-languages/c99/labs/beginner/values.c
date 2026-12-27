#include <stdio.h>

int main(void)
{
    int apples = 7;
    int people = 2;
    double share = (double)apples / people;
    printf("whole = %d, remainder = %d\n", apples / people, apples % people);
    printf("share = %.1f\n", share);
    apples = apples + 1;
    printf("now = %d\n", apples);
    return 0;
}
