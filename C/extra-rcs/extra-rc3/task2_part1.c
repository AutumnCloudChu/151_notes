#include <stdio.h>
#include <stdlib.h>
#define MEMORY 100000

void read_square(FILE *fid, int ***square, int len){
    char line[MEMORY];
    for (int i = 0; i < len; i++){
        if (fgets(line, MEMORY, fid) == NULL){
            exit(EXIT_FAILURE);
        }
        char *ptr = line;
        int offset = 0, idx = 0;
        while (sscanf(ptr, "%d%n", &(*square)[i][idx], &offset) == 1){
            idx++;
            ptr += offset;
        }
    }
}

void incline_left(int **row, int len){
    int idx = 0;
    for (int i = 0; i < len; i++){
        if ((*row)[i] != 0){
            (*row)[idx] = (*row)[i];
            idx++;
        }
    }
    for (int i = idx; i < len; i++){
        (*row)[i] = 0;
    }
    int idx2 = 0;
    while(idx2 + 1 < idx){
        if ((*row)[idx2] == (*row)[idx2 + 1]){
            (*row)[idx2] *= 2;
            (*row)[idx2 + 1] = 0;
            idx2+=2;
        } else{
            idx2++;
        }
    }
    idx = 0;
    for (int i = 0; i < len; i++){
        if ((*row)[i] != 0){
            (*row)[idx] = (*row)[i];
            idx++;
        }
    }
    for (int i = idx; i < len; i++){
        (*row)[i] = 0;
    }
}

void reverse(int **row, int len){
    int *new_row = calloc((size_t) len, sizeof(int));
    if (new_row == NULL){
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < len; i++){
        new_row[i] = (*row)[len - i - 1];
    }
    for (int i = 0; i < len; i++){
        (*row)[i] = new_row[i];
    }
    free(new_row);
}

void transpose(int ***square, int len){
    int **new_square = calloc((size_t) len, sizeof(int *));
    if (new_square == NULL){
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < len; i++){
        new_square[i] = calloc((size_t) len, sizeof(int));
        if (new_square[i] == NULL){
            exit(EXIT_FAILURE);
        }
    }
    for (int i = 0; i < len; i++){
        for (int j = 0; j < len; j++){
            new_square[i][j] = (*square)[j][i];
        }
    }
    for (int i = 0; i < len; i++){
        free((*square)[i]);
    }
    free(*square);
    *square = new_square;
}

void write_file(int ***square, int len, FILE *fid){
    for (int i = 0; i < len; i++){
        for (int j = 0; j < len; j++){
            fprintf(fid, "%4d", (*square)[i][j]);
        }
        fprintf(fid, "\n");
    }
}

int main(void){
    char line[MEMORY];
    FILE *fid = fopen("extra-rc-3-ccc-in.txt", "r");
    if (fid == NULL){
        exit(EXIT_FAILURE);
    }
    int len = 0, oprs = 0;
    if (fgets(line, MEMORY, fid) == NULL){
        exit(EXIT_FAILURE);
    }
    if (sscanf(line, "%d", &len) != 1){
        exit(EXIT_FAILURE);
    }
    int **square = calloc((size_t) len, sizeof(int *));
    if (square == NULL){
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < len; i++){
        square[i] = calloc((size_t) len, sizeof(int));
        if (square[i] == NULL){
            exit(EXIT_FAILURE);
        }
    }
    read_square(fid, &square, len);
    if (fgets(line, MEMORY, fid) == NULL){
        exit(EXIT_FAILURE);
    }
    if (sscanf(line, "%d", &oprs) != 1){
        exit(EXIT_FAILURE);
    }
    int *operations = calloc((size_t) oprs, sizeof(int));
    if (operations == NULL){
        exit(EXIT_FAILURE);
    }
    if (fgets(line, MEMORY, fid) == NULL){
        exit(EXIT_FAILURE);
    }
    char *ptr = line;
    int offset = 0, idx = 0;
    while (sscanf(ptr, "%d%n", &operations[idx], &offset) == 1){
        idx++;
        ptr += offset;
    }
    for (int i = 0; i < oprs; i++){
        if (operations[i] == 1){
            for (int i = 0; i < len; i++){
                incline_left(&square[i], len);
            }
        } else if (operations[i] == 2){
            for (int i = 0; i < len; i++){
                reverse(&square[i],len);
                incline_left(&square[i], len);
                reverse(&square[i], len);
            }
        } else if (operations[i] == 3){
            transpose(&square, len);
            for (int i = 0; i < len; i++){
                incline_left(&square[i], len);
            }
            transpose(&square, len);
        } else{
            transpose(&square, len);
            for (int i = 0; i < len; i++){
                reverse(&square[i],len);
                incline_left(&square[i], len);
                reverse(&square[i], len);
            }
            transpose(&square, len);
        }
    }
    FILE *new_fid = fopen("result.txt", "w");
    if (new_fid == NULL){
        exit(EXIT_FAILURE);
    }
    write_file(&square, len, new_fid);
    (void)fclose(fid);
    free(operations);
    for (int i = 0; i < len; i++){
        free(square[i]);
    }
    free(square);
}
