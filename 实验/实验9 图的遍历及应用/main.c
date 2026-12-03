#include<stdio.h>
#include<stdlib.h>

typedef struct {
    char v1 , v2;
    int weight;
} ArcInfo;

typedef struct{
    char *vexs;
    int **arcs;
    int n , a;
} *MGraph;

MGraph MakeGraph(char *v , int n , ArcInfo *A , int e){
    MGraph G = (MGraph*)malloc(sizeof(*G));
    int i , j , k;
    G -> n = n;
    G -> a = e;

    G -> vexs = (char*)malloc(n * sizeof(char));
    G -> arcs = (int **)malloc(n * sizeof(int*));
    for(i = 0 ; i < n ; i++)
        G -> arcs[i] = (int *)malloc(n * sizeof(int));

    for(i = 0 ; i < n ; i++)
        G ->vexs[i] = v[i];
    for(i = 0 ; i < n ; i++){
        for(j = 0 ; j < n ; j++){
            if(i == j)
                G ->arcs[i][j] = 0;
            else
                G ->arcs[i][j] = 10000;
        }
    }
    for(k = 0 ; k < e ; k++){
        i = A[k].v1 - 'A';
        j = A[k].v2 - 'A';
        G -> arcs[i][j] = A[k].weight;
    }
    
    return G;
}

void PrintGraph(MGraph G){
    int n = G -> n;
    printf("顶点集合为:\n");
    for(int i = 0 ; i < n ; i++)
        printf("%10c" , G ->vexs[i]);
    printf("\n");
    printf("权值集合为:\n");
    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < n ; j++)
            printf("%10d" , G ->arcs[i][j]);
        printf("\n");
    }


}

int main(){
    char v[6] = {'A' , 'B' , 'C' , 'D' , 'E' , 'F'};
    ArcInfo A[9] ={
        {'A', 'C', 5},
        {'A', 'D', 30},
        {'B', 'A', 2},
        {'B', 'E', 8},
        {'C', 'B', 15},
        {'C', 'F', 7},
        {'E', 'D', 4},
        {'F', 'D', 10},      
        {'F', 'E', 18}
    };
    MGraph G = MakeGraph(v , 6 , A , 9);
    PrintGraph(G);
    return 0;
}