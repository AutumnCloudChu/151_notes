/*
if-else:
if (condition) {
    statements;
}
else if(condition) {
    statements;
}
else {
    statements;
}
*/

/*
while loops:
loops1:
while(conditions){
    statements;
}

loops2:
do{
    statements;
}while(conditions);
*/

/*
for loops:

for (i=0;i<max;i++){
    statements;
}
*/

#include <stdio.h>
int main(){
    int i=0;
    while (++i<3){
        printf("%d",i);
    }
    // step1: i=i+1(1)
    // step2: determine,yes
    // step3: printf
    // step4: i=i+1(2)
    // determine, yes, printf, i=i+1, determine, no
    i=0;
    do{
        printf("%d",i);
    } while(++i<3);
    // printf, i=i+1(1),yes,printf,i=i+1(2),yes,printf,i=i+1(3),no,end
    i=0;
    while (i++<3){
        printf("%d",i);
    }
    // yes,i=i+1(1),printf,yes,i=i+1(2),printf,yes,i=i+1(3),printf,no,end
    int n;
     for(i=0;i<10;i++) {
        scanf("%d",&n);
        if(n==0) 
            break;
        else if(n>=10) 
            continue;
        printf("%d\n", n);
    }
}