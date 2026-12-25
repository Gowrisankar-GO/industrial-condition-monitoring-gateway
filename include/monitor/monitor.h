#ifndef MONITOR_H
#define MONITOR_H

#include "sensor/sensor.h"
#include "config/monitor.h"

typedef enum{
    STATUS_NORMAL,
    STATUS_ALERT
} monitor_status_t;

monitor_status_t monitor_evaluate(const sensor_reading_t *reading, const monitor_configs *config);

#endif