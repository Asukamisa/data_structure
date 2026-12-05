#include<stdio.h>

int main(){
    int A , B , C , D;
    scanf("%d %d %d %d" , &A , &B , &C , &D);
    int cnt = 0;
    while(C>=A && D>=B){
        C -= A;
        D -= B;
        cnt += 1;
    }
    printf("%d\n", cnt);
    return 0;
}