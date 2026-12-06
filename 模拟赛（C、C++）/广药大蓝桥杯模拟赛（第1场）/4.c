#include<stdio.h>
#include<stdlib.h>
int main(){
    int N;
    scanf("%d" , &N);
    int arr;
    int* cnt = calloc(10,sizeof(int));
    for(int i = 0 ; i < N ; i++){
        scanf("%d" , &arr);
        cnt[arr]++;
    }
    int a = 0;
    for(int i = 1 ; i < 10 ; i++){
        if(cnt[i]>a){
            a=cnt[i];
        }  
            
    }
    printf("%d",N-a);
    free(cnt);
    return 0;
}

