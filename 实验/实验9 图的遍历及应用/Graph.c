#include "Graph.h"

static int visited[MAXVEX];

/* 在顶点表中查找字符 v 的下标，找不到返回 -1 */
static int FindVex(const char *vexs, int n, char v) {
    for (int i = 0; i < n; i++) {
        if (vexs[i] == v) return i;
    }
    return -1;
}

static int VexIndex(MGraph G, char v) {
    return FindVex(G->vexs, G->n, v);
}

char FirstAdjVex(MGraph G, char v) {
    int j = VexIndex(G, v);
    if (j < 0) return '\0';
    for (int i = 0; i < G->n; i++) {
        if (G->arcs[j][i] > 0 && G->arcs[j][i] < INF) {
            return G->vexs[i];
        }
    }
    return '\0';
}

char NextAdjVex(MGraph G, char v, char w) {
    int j = VexIndex(G, v);
    int k = VexIndex(G, w);
    if (j < 0 || k < 0) return '\0';
    for (int i = k + 1; i < G->n; i++) {
        if (G->arcs[j][i] > 0 && G->arcs[j][i] < INF) {
            return G->vexs[i];
        }
    }
    return '\0';
}

MGraph MakeGraph(char *v , int n , ArcInfo *A , int e , int directed){
    MGraph G = (MGraph)malloc(sizeof(*G));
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
                G ->arcs[i][j] = INF;
        }
    }
    for(k = 0 ; k < e ; k++){
        /* 顶点名不一定是连续的 'A' 起始字母，必须查顶点表定位 */
        i = FindVex(G -> vexs , n , A[k].v1);
        j = FindVex(G -> vexs , n , A[k].v2);
        if(i < 0 || j < 0)        /* 端点不在顶点表中，忽略这条边 */
            continue;
        G -> arcs[i][j] = A[k].weight;
        if(!directed)
            G -> arcs[j][i] = A[k].weight;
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

    return;
}

static void DFSFrom(MGraph G, char v){
    int i = VexIndex(G, v);
    if(i < 0 || visited[i])
        return;
    printf("%c " , G->vexs[i]);
    visited[i] = 1;
    for(char w = FirstAdjVex(G , v) ; w != '\0' ; w = NextAdjVex(G , v , w)){
        if(!visited[VexIndex(G , w)])
            DFSFrom(G , w);
    }
}

void DFS(MGraph G, char v){
    for(int i = 0 ; i < G->n ; i++)
        visited[i] = 0;

    if(VexIndex(G , v) >= 0)            /* 先遍历 v 所在的连通分量 */
        DFSFrom(G , v);
    for(int i = 0 ; i < G->n ; i++){    /* 再处理其余连通分量 */
        if(!visited[i])
            DFSFrom(G , G->vexs[i]);
    }
}

void BFS(MGraph G, char v){
    int queue[MAXVEX];
    int front = 0 , rear = 0;
    int s = VexIndex(G , v);
    if(s < 0) return;

    for(int k = 0 ; k < G->n ; k++)
        visited[k] = 0;

    printf("%c " , G->vexs[s]);
    visited[s] = 1;
    queue[rear++] = s;
    while(front < rear){
        int u = queue[front++];
        char uu = G->vexs[u];
        for(char w = FirstAdjVex(G , uu) ; w != '\0' ; w = NextAdjVex(G , uu , w)){
            int j = VexIndex(G , w);
            if(j >= 0 && !visited[j]){
                printf("%c ", w);
                visited[j] = 1;
                queue[rear++] = j;
            }
        }
    }
}

void Dijkstra(MGraph G, char v , int *dist , int *path){
    int s = VexIndex(G, v);                /* 源点下标 */
    if(s < 0) return;
    int *done = (int*)malloc(G->n * sizeof(int));
    for(int i = 0 ; i < G->n ; i++){
        dist[i] = G -> arcs[s][i];
        path[i] = (dist[i] < INF) ? s : -1;
        done[i] = 0;
    }
    dist[s] = 0;
    path[s] = -1;
    done[s] = 1;

    for(int k = 1 ; k < G->n ; k++){
        int u = -1 , min = INF;
        for(int i = 0 ; i < G->n ; i++){
            if(!done[i] && dist[i] < min){
                min = dist[i];
                u = i;
            }
        }
        if(u == -1) break;
        done[u] = 1;
        for(int i = 0 ; i < G->n ; i++){
            if(!done[i] && G -> arcs[u][i] < INF
               && dist[u] + G -> arcs[u][i] < dist[i]){
                dist[i] = dist[u] + G -> arcs[u][i];
                path[i] = u;
            }
        }
    }
    free(done);
}

void PrintPath(MGraph G , int *path , int v){
    if(v < 0 || v >= G->n)
        return;
    if(path[v] == -1){
        printf("%c" , G->vexs[v]);
        return;
    }
    PrintPath(G , path , path[v]);
    printf(" %c" , G->vexs[v]);
}

void DestroyGraph(MGraph G){
    for(int i = 0 ; i < G->n ; i++)
        free(G -> arcs[i]);
    free(G -> arcs);
    free(G -> vexs);
    free(G);
}
