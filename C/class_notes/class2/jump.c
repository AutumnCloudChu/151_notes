#include <stdio.h>
int main() {
    int i=0;
    printf("I am at position %d\n",i);
    i++;
    goto hat;
    // below codes won't be executed
        i++;
    printf("I am at position %d\n",i);
    // above codes  won't be executed
    hat:
        i++;
        printf("It all ends here, at position %d\n",i);
    return 0;
    // below codes won't be executed
    i++;
    printf("Unless it's here at position %d\n",i);
}