#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define MEMORY 10000
#define DIM 500

void readfile(int ***square, FILE *fid){
    char ch = 0;
    char line[MEMORY];
    for (int i = 0; i < DIM; i++){
        if (fgets(line, MEMORY, fid) == NULL){
            exit(EXIT_FAILURE);
        }
        char *ptr = line;
        int offset = 0;
        for (int j = 0; j < DIM; j++){
            if (sscanf(ptr, "%c%n", &ch, &offset) != 1){
                exit(EXIT_FAILURE);
            }
            ptr += offset;
            if (ch == 'X'){
                (*square)[i][j] = -1;
            }
        }
    }
}

void count(int ***square, int *cnt, int row, int col){
    if ((*square)[row][col] != -1){
        return;
    }
    int left = (col > 0)? col - 1 : col;
    int right = (col < DIM - 1)? col + 1: col;
    int up = (row > 0)? row - 1: row;
    int down = (row < DIM - 1)? row + 1: row;
    for (int i = up; i <= down; i++){
        for (int j = left; j <= right; j++){
            if ((*square)[i][j] != -1){
                if ((abs(i-row) + abs(j-col)) == 2){
                    (*square)[i][j]+=2;
                    (*cnt) += 2;
                } else{
                    (*square)[i][j]++;
                    (*cnt)++;
                }
            }
        }
    }
}

void writefile(int ***square, FILE *fid){
    for (int i = 0; i < DIM; i++){
        for (int j = 0; j < DIM; j++){
            if ((*square)[i][j] == -1){
                fprintf(fid, " X");
            } else if ((*square)[i][j] == 0){
                fprintf(fid, " .");
            } else {
                fprintf(fid, "%2d", (*square)[i][j]);
            }
        }
        fprintf(fid, "\n");
    }
}

int main(void){
    FILE *fid = fopen("extra-rc-3-sss.txt", "r");
    if (fid == NULL){
        exit(EXIT_FAILURE);
    }
    int **square = calloc((size_t) DIM, sizeof(int *));
    if (square == NULL){
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < DIM; i++){
        int *row = calloc((size_t)DIM, sizeof(int));
        if (row == NULL){
            exit(EXIT_FAILURE);
        }
        square[i] = row;
    }
    readfile(&square, fid);
    (void)fclose(fid);
    int cnt = 0;
    for (int i = 0; i < DIM; i++){
        for (int j = 0; j < DIM; j++){
            count(&square, &cnt, i, j);
        }
    }
    printf("%d\n",cnt);
    FILE *new_fid = fopen("new_map.txt", "w");
    if (new_fid == NULL){
        exit(EXIT_FAILURE);
    }
    writefile(&square, new_fid);
    (void)fclose(new_fid);
    for (int i = 0; i < DIM; i++){
        free(square[i]);
    }
    free(square);
    return 0;
}