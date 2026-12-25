#include "config/common.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

static const ssize_t init_buf_cap = 32;
static const ssize_t extend_buf_cap = init_buf_cap/2;

static config_container_t *config_entries = NULL;
static int config_count = 0;

void trim_left(char **str){
    printf("string passed as argument in trim left is <%s>\n", *str);
    while(**str == ' '){
        (*str)++;
    }

    printf("the left trimmed string <%s>\n", *str);
}

void trim_leftV1(char *str){
    printf("string passed as argument in trim left is <%s>\n", str);
    char *start = str;
    while(*start == ' '){
        start++;
    }

    memmove(str, start, strlen(start)+1);
    printf("the left trimmed string <%s>\n", str);
}

void trim_right(char **str){
    printf("string passed as argument in trim right is <%s>\n", *str);

    char *end = *str + (strlen(*str) -1);
    while(end >= *str && isspace((unsigned char) *end)){
        *end = '\0';
        end--;
    }

    printf("the right trimmed string <%s>\n", *str);
}

void trim_rightV1(char *str){
    printf("string passed as argument in trim right is <%s>\n", str);
    int len = strlen(str);
    if (len == 0){
        return;
    }

    char *end = str + (len-1);
    while(end >= str && isspace((unsigned char) *end)){
        *end = '\0';
        end--;
    }

    printf("the right trimmed string <%s>\n", str);
}

void trim(char *str){
    trim_leftV1(str);
    trim_rightV1(str);
}

int config_init(const char *filepath){
    if (filepath == NULL){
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

            ssize_t extcap = extend_buf_cap + init_buf_cap;
            int j=1;
            do{
                char *temp = (char *) realloc(line, extcap);
                if (temp==NULL){
                    perror("realloc");
                    fclose(file);
                    free(line);
                    return -1;
                }
                line = temp;

                printf("number of times the internal fgets ran <%d> with capacity <%ld>\n", j, extcap);
                ssize_t len = strlen(line);
                if (fgets(line + len, extend_buf_cap, file)==NULL){
                    perror("fgets");
                    fclose(file);
                    free(line);
                    return -1;
                }
                extcap += extend_buf_cap;
                j++;
            }while(!strchr(line, '\n') && !feof(file));

        }else{
            printf("the line <%d> is less than or equal to  initial buffer capacity %ld bytes buffer limit\n", i, init_buf_cap);
        }
        i++;
        printf("Final full line output <%s>\n", line);

        int len = strlen(line);
        printf("Final length of the line <%d>\n", len);

        trim(line);

        printf("line after trimming <%s>\n", line);

        char *commentPtr = strchr(line, '#');
        if (commentPtr || *line == '\n' || *line == '\0'){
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

        char *key = strdup(line);

        trim_rightV1(key);

        char *val = strdup(delimiter+1); 

        trim_leftV1(val);

        printf("key: <%s>; val: <%s>\n", key, val);
    
        config_entries = (config_container_t *) realloc(config_entries, (config_count+1) * sizeof(config_container_t));

        if (!config_entries){
            perror("config entries realloc");
            fclose(file);
            free(line);
            return -1;
        }

        config_entries[config_count].key = key;
        config_entries[config_count].val = val;

        config_count++;

        //  char *endptr;
        // if (strcmp(key, "temperature_threshold")==0)
        //     config->temperature_threshold = strtof(val, &endptr);
        // else if (strcmp(key, "vibration_threshold")==0)
        //     config->vibration_threshold= strtof(val, &endptr);

    }while(fgets(line, init_buf_cap, file)!=NULL);

    if (feof(file))
        printf("\n=======File streaming reached eof=======\n\n");

    fclose(file);
    free(line);
    return 0;
}

const char *config_get(char *keyname, char **val){
    int i=0;
    while(i<config_count){
        if (strcmp(keyname, config_entries[i].key)){
            *val = config_entries[i].val;
            return config_entries[i].val;
        }
        i++;
    }
    return NULL;
}

const float *config_get_float(char *keyname, float *val){
    char *strval;
    config_get(keyname, &strval);
    printf("Returned raw string val in the config_get_float <%s>\n", strval);

    char *endptr;
    *val = strtof(strval, &endptr);

    return val;
}

void config_cleanup(void){
    for(int i =0; i<config_count; i++){
        free(config_entries[i].key);
        free(config_entries[i].val);

        config_entries[i].key = NULL;
        config_entries[i].val = NULL;
    }

    free(config_entries);
    config_entries = NULL;
    config_count = 0;
}