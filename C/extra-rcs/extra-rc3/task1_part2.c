#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define MEMORY 10000
#define DIM 500
#define min(a,b) (((a)>(b))?(b):(a))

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
    if ((*square)[row][col] == 0){
        return;
    }
    int min_dist = 0;
    for (int i = 0; i < DIM; i++){
        for (int j = 0; j < DIM; j++){
            if ((*square)[i][j] == 0){
                int dist = min(abs(row-i), DIM - abs(row-i)) + min(abs(col - j), DIM - abs(col - j));
                if (dist < min_dist || min_dist == 0){
                    min_dist = dist;
                }
                if (dist == 1){
                    (*square)[row][col] = 1;
                    (*cnt)++;
                    return;
                }
            }
        }
    }
    (*square)[row][col] = min_dist;
    (*cnt) += min_dist;

}

void writefile(int ***square, FILE *fid){
    for (int i = 0; i < DIM; i++){
        for (int j = 0; j < DIM; j++){
            if ((*square)[i][j] == 0){
                fprintf(fid, ".");
            } else {
                fprintf(fid, "%d", (*square)[i][j]);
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
    printf("%d\n", cnt);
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
