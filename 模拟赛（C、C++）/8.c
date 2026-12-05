#include<stdio.h>

int main(){
    int n , d = 0;
    scanf("%d",&n);
    while(n>0){
        int temp = n;
        int x = 0;
        while(temp>0){
            x += temp%10;
            temp/=10;
        }
        n -= x;    
        d += 1;
    }
    printf("%d", d);
    return 0;
}