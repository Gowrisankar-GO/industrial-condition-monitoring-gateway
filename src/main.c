#include <stdio.h>
#include "sensor/sensor.h"
#include "monitor/monitor.h"
#include "config/monitor.h"
#include "config/common.h"

int main(void){
    printf("=======INITIALIZING INDUSTRIAL CONDITION MONITORING GATEWAY=======\n");

    printf("=======STARTING LOADING THE MONITORING CONFIGURATIONS=======\n");
    char *filepath = "config/config.conf";
    int res = config_init(filepath);
     if (res == -1){
        printf("failed to load the monitor config file");
        return 1;
    }

    monitor_configs monitor_config;
    res = monitor_config_get(&monitor_config);
    if (res == -1){
        printf("failed to get the monitor config details");
        return 1;
    }

    printf("Temperature Threshold: %.2f\n", monitor_config.temperature_threshold);
    printf("Vibration Threshold: %.2f\n", monitor_config.vibration_threshold);

    printf("========STARTING SENSOR READING========\n");
    sensor_reading_t sensor_reading;
    res = sensor_read(&sensor_reading);

    if (res ==-1){
        printf("failed to read sensor data\n");
        return 1;
    }

    printf("Tempertaure Reading: %.2f\n", sensor_reading.temperature_c);
    printf("Vibration Reading: %.2f\n", sensor_reading.vibration_g);
    printf("Timestamp: %ld\n", (long)sensor_reading.timestamp);

    printf("=======STARTING SENSOR READING EVALUATION MONITORING=======\n");
    monitor_status_t monitor_status = monitor_evaluate(&sensor_reading, &monitor_config);
    printf("monitor_status_int <%d>\n", monitor_status);

    if (monitor_status == STATUS_ALERT){
        printf("Monitor status: ALERT\n");
    }else if (monitor_status == STATUS_NORMAL){
        printf("Monitor status: NORMAL\n");
    }

    config_cleanup();
    return 0;
}