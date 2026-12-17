#include "config/config.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

const ssize_t init_buf_cap = 32;

int monitor_config_read(const char *filepath, monitor_configs *config){
    if (filepath == NULL || config == NULL){
        return -1;
    }

    FILE *file = fopen(filepath, "r");
    if (file == NULL){
        perror("fopen");
        return -1;
    }

    char *line = (char *) malloc(init_buf_cap);
    char *fcptr = fgets(line, init_buf_cap, file);
    if (!fcptr){
        if (ferror(file))
            perror("ferror");
        else if (feof(file))
            perror("feof");

        fclose(file);
        free(line);
        return -1;
    }

    printf("\n=======File streaming has initialized=======\n\n");

    int i=1;
    do{
        printf("line number <%d>; line <%s>, length <%ld>\n", i, line, strlen(line));

        char *_nptr = strchr(line, '\n');
 
        if (_nptr==NULL && !feof(file)){
            printf("The number of characters in the line is greater than initial buffer capacity <%ld>\n", init_buf_cap);

            short capacity = init_buf_cap/2;
            char *temp = (char *) realloc(line, init_buf_cap + capacity);
            if (temp==NULL){
                perror("realloc");
                fclose(file);
                free(line);
                return -1;
            }
            line = temp;

            int j=1;
            do{
                printf("number of times the internal fgets ran <%d> with capacity <%d>\n", j, capacity);
                ssize_t len = strlen(line);
                if (fgets(line + len, capacity, file)==NULL){
                    perror("fegts");
                    fclose(file);
                    free(line);
                    return -1;
                }
                j++;
            }while(!strchr(line, '\n') && !feof(file));

        }else{
            printf("the line is less than or equal to  initial buffer capacity %ld bytes buffer limit\n", init_buf_cap);
        }
        i++;
        printf("Final full line output <%s>\n", line);

        int len = strlen(line);
        printf("Final length of the line <%d>\n", len);


        char *commentPtr = strchr(line, '#');
        if (commentPtr || *line == '\n'){
            continue;
        }

        char *delimiter = strchr(line, '=');
        if (!delimiter){
            printf("Syntax error at line: %d\n", i);
            perror("config_delimiter");
            fclose(file);
            free(line);
            return -1;
        }

        *delimiter = '\0';
        char *key = line;

        char *val = delimiter+1; 

        printf("key: <%s>; val: <%s>\n", key, val);
    }while(fgets(line, init_buf_cap, file)!=NULL);

    if (feof(file))
        printf("\n=======File streaming reached eof=======\n\n");

    fclose(file);
    free(line);
    return 0;
}