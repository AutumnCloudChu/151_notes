#include <stdio.h>
#include <stdlib.h>
#define MEMORY 100000
#define EXF exit(EXIT_FAILURE)

typedef struct {
    int chunks;
    int *length;
    int *design;
    int design_len;
} design;

design read_file(FILE *fid){
    char line[MEMORY];
    int chunk = 0, offset = 0, idx = 0;
    char ch = 0;
    if (fgets(line, MEMORY, fid) == NULL){
        EXF;
    }
    if (sscanf(line, "%d", &chunk) != 1){
        EXF;
    }
    int *length = calloc((size_t) chunk, sizeof(int));
    if (length == NULL){
        EXF;
    }
    int *this_design = calloc((size_t) chunk, sizeof(int));
    if (this_design == NULL){
        EXF;
    }
    if (fgets(line, MEMORY, fid) == NULL){
        EXF;
    }
    char *ptr = line;
    while (sscanf(ptr, "%d%n", &length[idx], &offset) == 1){
        idx++;
        ptr+=offset;
    }
    if (fgets(line, MEMORY, fid) == NULL){
        EXF;
    }
    ptr = line;
    idx = 0;
    offset = 0;
    while (sscanf(ptr, "%c%n", &ch, &offset) == 1){
        if (ch == 'o'){
            this_design[idx] = 1;
        } else if (ch == '-'){
            this_design[idx] = -1;
        } else {}
        ptr += offset;
        idx++;
    }
    fgets(line, MEMORY, fid);
    design result = (design) {chunk, length, this_design, idx + 1};
    return result;
}

int *copy(int *src, int len){
    int *copied = calloc((size_t) len, sizeof(int));
    if (copied == NULL){
        EXF;
    }
    for (int i = 0; i < len; i++){
        copied[i] = src[i];
    }
    return copied;
}

int is_fixed(design discussing){
    int dot_exist = 0;
    for (int i = 0; i < discussing.design_len; i++){
        if (discussing.design[i] == 0){
            dot_exist == 1;
            break;
        }
    }
    if (dot_exist == 0){
        return 0;
    }
    return 1;
}

int is_legal(design discussing, int demo){
    if (demo == 1){
        discussing.design[discussing.design_len - 1] = 1;
    } else {
        discussing.design[discussing.design_len - 1] = -1;
    }

}

void count(design discussing, int *cnt){
    if (is_fixed){
        return;
    }
    int idx = discussing.design_len - 1;
    while (discussing.design[idx] != 0){
        if (discussing.design[idx] == -1){
            idx--;
            continue;
        } else{
            discussing.length[discussing.chunks - 1] --;
            if (discussing.length[discussing.chunks - 1] == 0){
                discussing.chunks--;
            }
        }
        idx--;
    }
    discussing.design_len = idx + 1;
    design brother1 = discussing;
    design brother2 = discussing;
    int *copy_design4bro1 = copy(discussing.design, discussing.design_len);
    int *copy_design4bro2 = copy(discussing.design, discussing.design_len);
    int *copy_length4bro1 = copy(discussing.length, discussing.chunks);
    int *copy_length4bro2 = copy(discussing.length, discussing.chunks);
    brother1.design = copy_design4bro1;
    brother1.length = copy_length4bro1;
    brother2.design = copy_design4bro2;
    brother2.length = copy_length4bro2;
    free(discussing.design);
    free(discussing.length);
    if (is_legal(brother1, 1)){
        (*cnt)++;
        count(brother1, cnt);
    }
    if (is_legal(brother2, 0)){
        (*cnt)++;
        count(brother2, cnt);
    }
}

int main(void){
    int num = 0;
    FILE *fid = fopen("extra-rc-4-electronic-calculator.txt", "r");
    char line[MEMORY];
    if (fgets(line, MEMORY, fid) == NULL){
        exit(EXIT_FAILURE);
    }
    if (sscanf(line, "%d", &num) != 1){
        exit(EXIT_FAILURE);
    }
    if (fgets(line, MEMORY, fid) == NULL){
        exit(EXIT_FAILURE);
    }
    design *designs = calloc((size_t) num, sizeof(design));
    if (designs == NULL){
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < num; i++){
        designs[i] = read_file(fid);
    }
    (void)fclose(fid);
    return 0;
}
