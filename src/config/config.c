#include "config/config.h"
#include <errno.h>
#include <stdio.h>

int monitor_config_read(const char *filepath, monitor_configs *config){
    if (filepath == NULL || config == NULL){
        return -1;
    }

    FILE *file = fopen(filepath, "r");
    if (file == NULL){
        perror("fopen");
        return -1;
    }

    char line[256];
    while(fgets(line, sizeof(line), file) != NULL){
        printf("line <%s>\n", line);
    }
    
    return 0;
}