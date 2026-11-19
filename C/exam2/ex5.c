#include <stdio.h>
#include <stdlib.h>
#define MEMORY 100000

void readfile(char **commands){
    FILE *fid = fopen("input.bf", "r");
    if (fid == NULL){
        exit(EXIT_FAILURE);
    }
    if (fgets(*commands, MEMORY, fid) == NULL){
        exit(EXIT_FAILURE);
    }
    (void)fclose(fid);
}

void skip_meaningless(char **command){
    char *write = *command;
    char *read = *command;
    int idx = 0;
    while(*read != '\0'){
        if (*read != '+' && *read != '-' && *read != '<' && *read != '>' && *read != '.' && *read != '#' && *read != ']' && *read != '['){
            read++;
            continue;
        }
        (*command)[idx] = *read;
        write++;
        read++;
        idx++;
    }
    (*command)[idx] = '\0';
}

void a2f(const char command, char **ptr){
    if (command == '+'){
        (**ptr)++;
    } else if (command == '-'){
        (**ptr)--;
    } else if (command == '>'){
        (*ptr)++;
        if (ptr == NULL){
            fputs("error!", stderr);
            exit(EXIT_FAILURE);
        }
    } else if (command == '<'){
        (*ptr)--;
        if (ptr == NULL){
            fputs("error!", stderr);
            exit(EXIT_FAILURE);
        }
    } else if (command == '.'){
        printf("%c", **ptr);
    } else if (command == '#'){
        exit(EXIT_SUCCESS);
    }
}

void compile(char *command, char **ptr){
    char *read = command;
    int idx = 0;
    int *while_begin = calloc((size_t) MEMORY, sizeof(int));
    if (while_begin == NULL){
        exit(EXIT_FAILURE);
    }
    int len = 0;
    while (*read != '\0'){
        if (*read != ']' && *read != '['){
            a2f(*read, ptr);
            read++;
            idx++;
            continue;
        }
        if (*read == '['){
            while_begin[len] = idx;
            len++;
            read++;
            idx++;
        } else{
            if ((**ptr) == 0){
                len--;
                read++;
                idx++;
            } else {
                if (len == 0){
                    fputs("error!", stderr);
                    exit(EXIT_FAILURE);
                }
                idx = while_begin[len - 1] + 1;
                read = &command[idx];
            }
        }
    }
}

int main(void){
    char *ptr = calloc((size_t) MEMORY, sizeof(char));
    if (ptr == NULL){
        exit(EXIT_FAILURE);
    }
    char *command = calloc((size_t) MEMORY, sizeof(int));
    if (command == NULL){
        exit(EXIT_FAILURE);
    }
    readfile(&command);
    skip_meaningless(&command);
    compile(command, &ptr);
    free(ptr);
    return 0;
}