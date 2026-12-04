#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>

#define INF 10000   // 表示两个顶点之间没有边
#define MAXVEX 100  // 顶点数上限

typedef struct {
    char v1 , v2;
    int weight;
} ArcInfo;

typedef struct{
    char *vexs;
    int **arcs;
    int n , a;
} *MGraph;

char FirstAdjVex(MGraph G, char v);
char NextAdjVex(MGraph G, char v, char w);
MGraph MakeGraph(char *v , int n , ArcInfo *A , int e , int directed);
void PrintGraph(MGraph G);
void DFS(MGraph G, char v);
void BFS(MGraph G, char v);
void Dijkstra(MGraph G, char v , int *dist , int *path);
void PrintPath(MGraph G , int *path , int v);
void DestroyGraph(MGraph G);

#endif
