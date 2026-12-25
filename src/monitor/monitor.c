#include "monitor/monitor.h"
#include <stdio.h>

monitor_status_t monitor_evaluate(const sensor_reading_t *sensor_reading, const monitor_configs *config){
    if (sensor_reading==NULL || config == NULL){
        return STATUS_ALERT;
    }

    printf("temp_threhold in monitor eval <%.2f>\n", config->temperature_threshold);
    printf("vib_threhold in monitor eval <%.2f>\n", config->vibration_threshold);
    printf("sensor temp reading in monitor eval <%.2f>\n", sensor_reading->temperature_c);
    printf("sensor vib reading in monitor eval <%.2f>\n", sensor_reading->vibration_g);

    if ((sensor_reading->temperature_c > config->temperature_threshold) || (sensor_reading->vibration_g > config->vibration_threshold)){
        printf("if exceeds threshold\n");
        return STATUS_ALERT;
    }

    return STATUS_NORMAL;
}