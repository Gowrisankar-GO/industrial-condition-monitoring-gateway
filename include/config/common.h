#ifndef COMMON_H
#define COMMON_H

typedef struct{
    char *key;
    char *val;
} config_container_t;

int config_init(const char *filepath);
const char *config_get(char *keyname, char **val);
const float *config_get_float(char *keyname, float *val);
void config_cleanup(void);

#endif