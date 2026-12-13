#ifndef SENSOR_H
#define SENSOR_H

#include <time.h>

typedef struct{
    float temperature_c;
    float vibration_g;
    time_t timestamp;
} sensor_reading_t;

int sensor_read(sensor_reading_t *reading);

#endif