#include<stdio.h>

int main(){
    int i = 2025;
    while(1){
        if(i % 4 == 0 && i % 100 != 0 || i % 400 == 0){
            printf("%d\n", i);
            return 0;
        }
        i++;
    }
    return 0;
}