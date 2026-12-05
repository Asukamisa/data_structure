#include<stdio.h>

int main(){
    int N,L,R;
    scanf("%d %d %d",&N,&L,&R);
    int n = 0,k=0;
    int n1,n2;
    n1 = (L+1)/2;
    n2 = (R+1)/2;
    n = n2 - n1 + 1;
    if(L%2==0){
        k++;
    }
    if(R%2&&R!=N){
        k++;
    }
    printf("%d %d",n,k);
    return 0;
}