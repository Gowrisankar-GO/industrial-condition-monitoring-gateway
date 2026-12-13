#include "sensor/sensor.h"

int sensor_read(sensor_reading_t *reading){
    if (reading == NULL) { 
        return -1;
    }

    reading->temperature_c = 32.5;
    (*reading).vibration_g = 0.45;
    reading->timestamp = time(NULL);

    return 0;
}