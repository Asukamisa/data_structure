#include <stdio.h>

int main(){
    void stack(int a);
    int a = 100;
    while(1){
        int con = 0;
        scanf("%d",&con);
        if(con == 1)
            stackk(&a);
    }
    return;
}

void stackk(int* a){
    *a -=10;
    printf("a=%d\n", *a);
}