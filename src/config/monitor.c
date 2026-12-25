#include "config/monitor.h"
#include "config/common.h"

int monitor_config_get(monitor_configs *config){
    float temp_threshold;
    config_get_float("temperature_threshold", &temp_threshold);
    config->temperature_threshold = temp_threshold;

    float vib_threshold;
    config_get_float("vibration_threshold", &vib_threshold);
    config->temperature_threshold = vib_threshold;

    return 0;
}