#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MEMORY 100000

void add24(int ***square, int len){
    for (int i = 0; i < len; i++){
        for (int j = 0; j < len; j++){
            if ((*square)[i][j] == 0 && rand()%5 == 0){
                if (rand()%2 == 0){
                    (*square)[i][j] = 2;
                } else{
                    (*square)[i][j] = 4;
                }
            }
        }
    }
}

void incline_left(int **row, int len, int *point){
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
            *point += (*row)[idx2];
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

void printf_square(int ***square, int len){
    for (int i = 0; i < len; i++){
        for (int j = 0; j < len; j++){
            printf("%4d", (*square)[i][j]);
        }
        printf("\n");
    }
}

int can_move(int **square, int len){
    for (int i = 0; i < len; i++){
        for (int j = 0; j < len; j++){
            if (square[i][j] == 0){
                return 1;
            }
        }
    }
    for (int i = 0; i < len; i++){
        for (int j = 0; j < len; j++){
            if (j + 1 < len && square[i][j] == square[i][j + 1]){
                return 1;
            }
            if (i + 1 < len && square[i][j] == square[i + 1][j]){
                return 1;
            }
        }
    }
    return 0;
}

int main(void){
    srand((unsigned int) time(NULL));
    int len = 0, operation = 0, ch = 0;
    printf("input a integer of the length of the square: ");
    while (scanf("%d", &len) != 1){
        printf("\nerror input, try again: ");
        while (((ch = getchar()) != EOF) && (ch != '\n'));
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
    int point = 0;
    while(can_move(square, len) == 1){
        add24(&square, len);
        printf("current square:\n");
        printf_square(&square, len);
        printf("input a command: ");
        while (scanf("%d", &operation) != 1){
            printf("\nerror input, try again: ");
            while (((ch = getchar()) != EOF) && (ch != '\n'));
        }
        if (operation == 1){
            for (int i = 0; i < len; i++){
                incline_left(&square[i], len, &point);
            }
        } else if (operation == 2){
            for (int i = 0; i < len; i++){
                reverse(&square[i],len);
                incline_left(&square[i], len, &point);
                reverse(&square[i], len);
            }
        } else if (operation == 3){
            transpose(&square, len);
            for (int i = 0; i < len; i++){
                incline_left(&square[i], len, &point);
            }
            transpose(&square, len);
        } else{
            transpose(&square, len);
            for (int i = 0; i < len; i++){
                reverse(&square[i],len);
                incline_left(&square[i], len, &point);
                reverse(&square[i], len);
            }
            transpose(&square, len);
        }
    }
    printf("current square:\n");
    printf_square(&square, len);
    printf("game over, you got %d points\n", point);
    for (int i = 0; i < len; i++){
        free(square[i]);
    }
    free(square);
}
