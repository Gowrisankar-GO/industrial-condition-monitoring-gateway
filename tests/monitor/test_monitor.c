#include <stdio.h>
#include <assert.h>
#include "monitor/monitor.h"
#include "config/config.h"

int main(void){
    
    char *filepath = "config/monitor.conf";
    monitor_configs config;
    int conf_res = monitor_config_read(filepath, &config);
    if (conf_res ==-1){
        printf("Failed to read the monitoring config\n");
        return 1;
    }

    sensor_reading_t sensor_reading;
    /* Test Case-001: Normal Reading */
    sensor_reading.temperature_c = 32.9;
    sensor_reading.vibration_g = 0.65;
    assert(monitor_evaluate(&sensor_reading, &config)==STATUS_NORMAL);
    printf("Test case-001 passed: Normal Reading\n");

    /* Test Case-002: High Temperature */
    sensor_reading.temperature_c = 41.4;
    sensor_reading.vibration_g = 0.85;
    assert(monitor_evaluate(&sensor_reading, &config)==STATUS_ALERT);
    printf("Test case-002 passed: High Temperature\n");

    /* Test Case-003: High Vibration */
    sensor_reading.temperature_c = 37.8;
    sensor_reading.vibration_g = 1.05;
    assert(monitor_evaluate(&sensor_reading, &config)==STATUS_ALERT);
    printf("Test case-003 passed: High Vibration\n");

    /* Test Case-004: Readings @ threshold */
    sensor_reading.temperature_c = 40.0;
    sensor_reading.vibration_g = 1.0;
    assert(monitor_evaluate(&sensor_reading, &config)==STATUS_NORMAL);
    printf("Test case-004 passed: Readings @ threshold\n");

    /* Test Case-005: High Temperature & High vibration */
    sensor_reading.temperature_c = 45.8;
    sensor_reading.vibration_g = 1.24;
    assert(monitor_evaluate(&sensor_reading, &config)==STATUS_ALERT);
    printf("Test case-004 passed: High Temperature & High vibration\n");

    printf("\n=======All test cases are passed=======\n");

    return 0;
}