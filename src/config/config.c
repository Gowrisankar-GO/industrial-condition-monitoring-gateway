#include "config/config.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

void trim_whitespace(char *str){

}

int monitor_config_read(const char *filepath, monitor_configs *config){
    if (filepath == NULL || config == NULL){
        return -1;
    }

    FILE *file = fopen(filepath, "r");
    if (file == NULL){
        perror("fopen");
        return -1;
    }

    char *line = (char *) malloc(256);
    char *fcptr = fgets(line, sizeof(line), file);
    if (!fcptr){
        if (ferror(file))
            perror("ferror");
        else if (feof(file))
            perror("feof");

        fclose(file);
        return -1;
    }

    printf("\n=======File streaming has initialized=======\n\n");

    int i=0;
    do{
        printf("index <%d>; line <%s>\n", i, line);

        char *_nptr = strchr(line, '\n');
 
        if (_nptr==NULL && !feof(file)){
            printf("The line is too long...\n");

            char *temp = (char *) realloc(line, 16);
            if (temp==NULL){
                perror("realloc");
                fclose(file);
                return -1;
            }

            line = temp;

            do{
                temp = (char *) realloc(line, 16);
                if (temp==NULL){
                    perror("realloc");
                    fclose(file);
                    return -1;
                }
                line = temp;
            }while(strchr(line, '\n')==NULL && !feof(file));

        }else{
            printf("the line is less than or equal to 256 bytes buffer limit\n");
        }

        char *delimiter = strchr(line, '=');
        *delimiter = '\0';

        char *key = line;
        char *val= delimiter+1;

        i++;
    }while(fgets(line, sizeof(line), file) != NULL);

    if (feof(file))
        printf("\n=======File stream reached eof=======\n\n");

    fclose(file);

    return 0;
}