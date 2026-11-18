#include <stdio.h>
#include <stdlib.h>
#define STUDENT_NUM 11
#define MAX_NAME_LEN 10
#define MEMORY 10000

typedef struct {
    char name[MAX_NAME_LEN];
    int *grades;
    double mean;
} student;

double avg(int *grades){
    double sum = 0;
    for (int i = 0; i < 5; i++){
        sum += (double)grades[i];
    }
    return sum * 0.2;
}

void readfile(student **std_list, FILE *fid){
    char line[MEMORY];;
    for (int i = 0; i < STUDENT_NUM; i++){
        if (fgets(line, MEMORY, fid) == NULL){
            exit(EXIT_FAILURE);
        }
        if (sscanf(line, "%s %d %d %d %d %d;", (*std_list)[i].name, &(*std_list)[i].grades[0],&(*std_list)[i].grades[1],&(*std_list)[i].grades[2],&(*std_list)[i].grades[3],&(*std_list)[i].grades[4]) != 6){
            exit(EXIT_FAILURE);
        }
        (*std_list)[i].mean = avg((*std_list)[i].grades);
    }
}

void writefile(student *std_list){
    FILE *fid = fopen("final_grades.txt", "w");
    if (fid == NULL){
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < STUDENT_NUM; i++){
        fprintf(fid, "%s %d %d %d %d %d; %.1lf;\n", std_list[i].name, std_list[i].grades[0], std_list[i].grades[1], std_list[i].grades[2], std_list[i].grades[3], std_list[i].grades[4], std_list[i].mean);
    }
    (void)fclose(fid);
}

void best(student *std_list, char **best_name){
    student best = std_list[0];
    for (int i = 1; i < STUDENT_NUM; i++){
        if (std_list[i].mean > best.mean){
            best = std_list[i];
        }
    }
    *best_name = best.name;
}

int main(void){
    FILE *fid = fopen("grades.txt", "r");
    if (fid == NULL){
        exit(EXIT_FAILURE);
    }
    student *std_list = calloc((size_t) STUDENT_NUM, sizeof(student));
    for (int i = 0; i < STUDENT_NUM; i++){
        int *grades = calloc((size_t) 5, sizeof(int));
        if (grades == NULL){
            exit(EXIT_FAILURE);
        }
        std_list[i].grades = grades;
    }
    if (std_list == NULL){
        exit(EXIT_FAILURE);
    }
    readfile(&std_list, fid);
    writefile(std_list);
    (void)fclose(fid);
    for (int i = 0; i < STUDENT_NUM; i++){
        free(std_list[i].grades);
    }
    free(std_list);
    return 0;
}