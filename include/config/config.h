#ifndef CONFIG_H
#define CONFIG_H

typedef struct{
    float temperature_threshold;
    float vibration_threshold; 
} monitor_configs;

int monitor_config_read(const char *filepath, monitor_configs *configs);

#endif