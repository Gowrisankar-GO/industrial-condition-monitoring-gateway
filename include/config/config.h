#ifndef CONFIG_H
#define CONFIG_H

typedef struct{
    float temperature_threshold;
    float vibration_threshold; 
} monitor_configs;

typedef struct{
    char *key;
    char *val;
} config_container;

int monitor_config_read(const char *filepath, monitor_configs *configs);

#endif