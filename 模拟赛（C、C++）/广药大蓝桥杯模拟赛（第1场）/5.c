#include<stdio.h>
#include<stdlib.h>
int cmp(const void* a, const void* b) {
    return *(int*)b - *(int*)a;
}
int main(){
    int N;
    scanf("%d",&N);
    int *A = malloc(N*sizeof(int));
    int k = 0;
    int i = 0;
    for(i = 0 ; i < N ; i++){
        scanf("%d",&A[i]);
        k +=A[i];
    }
    qsort(A, N, sizeof(int), cmp);
    i = 0;
    while(i < N - 1){
        int j = i;
        while(j<N&&A[j]>=A[i]) j++;
        if(j == N ||A[j]+1!=A[i]){
            i = j;
            continue;
        }else{
            while(i<j)
                k -= A[i++];
        }
    }
    printf("%d",k);
    free(A);
    return 0;
}