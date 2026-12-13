#include "monitor/monitor.h"

monitor_status_t monitor_evaluate(const sensor_reading_t *sensor_reading){
    if (sensor_reading==NULL){
        return STATUS_ALERT;
    }

    if(sensor_reading->temperature_c > 40.0 || sensor_reading->vibration_g > 1.0){
        return STATUS_ALERT;
    }

    return STATUS_NORMAL;
}