#include <stdio.h>
#include <stdlib.h>
#include "Graph.h"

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

    MGraph G = MakeGraph(v , 6 , A , 9 , 1);
    PrintGraph(G);

    printf("深度优先搜索序列为: ");
    DFS(G , 'A');
    printf("\n");
    printf("广度优先搜索序列为: ");
    BFS(G , 'A');
    printf("\n");

    int dist[6] , path[6];
    Dijkstra(G , 'A' , dist , path);

    printf("从顶点A到其他各顶点的最短距离为:\n");
    for(int i = 0 ; i < G->n ; i++)
        printf("到顶点%c的最短距离为%d\n" , G->vexs[i] , dist[i]);

    printf("path数组:\n");
    for(int i = 0 ; i < G->n ; i++)
        printf("%d " , path[i]);
    printf("\n");

    printf("A到其他各顶点的最短路径:\n");
    for(int i = 0 ; i < G->n ; i++){
        if(i == 0) continue;
        printf("A -> %c: " , G->vexs[i]);
        PrintPath(G , path , i);
        printf("\n");
    }

    DestroyGraph(G);
    system("pause");
    return 0;
}