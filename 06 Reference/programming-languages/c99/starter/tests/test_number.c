#include "number.h"

#include <assert.h>
#include <limits.h>
#include <stdio.h>

int main(void)
{
    int out = 77;
    char boundary[sizeof(int) * CHAR_BIT + 3];
    const char *invalid[] = {
        "", "+", "-", " 1", "1 ", "1x", "0x10", "1\n",
        "999999999999999999999999999999999999999999999999999999999999"
    };

    assert(number_parse("42", &out) == 0 && out == 42);
    assert(number_parse("-12", &out) == 0 && out == -12);
    assert(number_parse("+0", &out) == 0 && out == 0);
    assert(snprintf(boundary, sizeof boundary, "%d", INT_MAX) > 0);
    assert(number_parse(boundary, &out) == 0 && out == INT_MAX);
    assert(snprintf(boundary, sizeof boundary, "%d", INT_MIN) > 0);
    assert(number_parse(boundary, &out) == 0 && out == INT_MIN);

    for (size_t i = 0; i < sizeof invalid / sizeof invalid[0]; ++i) {
        out = 77;
        assert(number_parse(invalid[i], &out) == -1);
        assert(out == 77);
    }
    puts("number tests passed");
    return 0;
}
