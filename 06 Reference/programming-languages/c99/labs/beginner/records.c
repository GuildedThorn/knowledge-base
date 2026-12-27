#include <stdio.h>

enum sensor_state { SENSOR_OK, SENSOR_FAILED };
struct sample {
    unsigned id;
    double temperature;
    enum sensor_state state;
};

int main(void)
{
    struct sample reading = { .id = 2, .temperature = 21.5, .state = SENSOR_OK };
    printf("sensor=%u temperature=%.1f ok=%d\n",
           reading.id, reading.temperature, reading.state == SENSOR_OK);
    return 0;
}
