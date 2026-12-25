#ifndef MONITOR_CONFIG_H
#define MONITOR_CONFIG_H

typedef struct{
    float temperature_threshold;
    float vibration_threshold; 
} monitor_configs;

int monitor_config_get(monitor_configs *configs);

#endif