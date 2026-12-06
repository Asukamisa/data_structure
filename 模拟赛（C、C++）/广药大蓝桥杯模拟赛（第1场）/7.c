#include<stdio.h>
int main(){
    int n,m,x;
    scanf("%d %d %d",&n,&m,&x);
    int movarr;
    int k = 0;
    for(int i = 0 ; i < n ; i++){
        scanf("%d",&movarr);
        x = (x+movarr)%m;
        if(!x)
            k++;
    }
    printf("%d",k);
    return 0;
}