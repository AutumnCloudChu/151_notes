#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *disks;
    int len;
    int id;
} peg;

void move_disk(peg *destination, peg *src, FILE *fid, int *cnt){
    if (src->len == 0){
        return;
    }
    destination->disks[destination->len] = src->disks[src->len - 1];
    src->len --;
    destination->len ++;
    (*cnt)++;
    fprintf(fid, "Moving disc %d from Peg %d to Peg %d\n", destination->disks[destination->len - 1], src->id, destination->id);
}

void move_with_temp(peg *destination, peg *temp, peg *src, int num_tbm, FILE *fid, int *cnt){
    if (num_tbm == 1){
        move_disk(destination,src, fid, cnt);
        return;
    }
    move_with_temp(temp, destination, src, num_tbm - 1, fid, cnt);
    move_disk(destination, src, fid, cnt);
    move_with_temp(destination, src, temp, num_tbm - 1, fid, cnt);
}

int main(void){
    printf("Input a number of disks: ");
    int num = 0, ch = 0;
    while (scanf("%d", &num) != 1){
        printf("error input!\n");
        while (((ch = getchar()) != EOF) && (ch != '\n'));
        printf("try again: ");
    }
    printf("Details written in output.txt\n");
    int *peg1_array = calloc((size_t) num, sizeof(int));
    if (peg1_array == NULL){
        exit(EXIT_FAILURE);
    }
    int *peg2_array = calloc((size_t) num, sizeof(int));
    if (peg2_array == NULL){
        exit(EXIT_FAILURE);
    }
    int *peg3_array = calloc((size_t) num, sizeof(int));
    if (peg3_array == NULL){
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < num; i++){
        peg1_array[i] = num - i;
    }
    peg peg1 = (peg){peg1_array, num, 1};
    peg peg2 = (peg){peg2_array, 0, 2};
    peg peg3 = (peg){peg3_array, 0, 3};
    FILE *fid = fopen("output.txt", "w");
    if (fid == NULL){
        exit(EXIT_FAILURE);
    }
    int cnt = 0;
    move_with_temp(&peg2, &peg3, &peg1, num, fid, &cnt);
    printf("It took %d moves\n", cnt);
    (void)fclose(fid);
    free(peg1.disks);
    free(peg2.disks);
    free(peg3.disks);
    return 0;
}
