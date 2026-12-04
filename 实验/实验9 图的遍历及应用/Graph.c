#include "Graph.h"

static int visited[MAXVEX];

char FirstAdjVex(MGraph G, char v) {
    int j = v - 'A';
    if (j < 0 || j >= G->n) return '\0';
    for (int i = 0; i < G->n; i++) {
        char ch = G->vexs[i];
        int k = ch - 'A';
        if (G -> arcs[j][k] > 0 && G -> arcs[j][k] < INF) {
            return G->vexs[i];
        }
    }
    return '\0';
}

char NextAdjVex(MGraph G, char v, char w) {
    int j = v - 'A';
    int k = w - 'A';
    if (j < 0 || j >= G->n || k < 0 || k >= G->n) return '\0';
    for (int i = k + 1; i < G->n; i++) {
        int t = G->vexs[i] - 'A';
        if (G -> arcs[j][t] > 0 && G -> arcs[j][t] < INF) {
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
        i = A[k].v1 - 'A';
        j = A[k].v2 - 'A';
        G -> arcs[i][j] = A[k].weight;
        if(!directed)                       // 无向图两个方向都要存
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

static void DFSFrom(MGraph G, char v, int *first){
    printf("%s%c" , *first ? "" : " " , v);
    *first = 0;
    visited[v - 'A'] = 1;
    for(char w = FirstAdjVex(G , v) ; w != '\0' ; w = NextAdjVex(G , v , w)){
        if(!visited[w - 'A'])
            DFSFrom(G , w , first);
    }
}

void DFS(MGraph G, char v){
    int first = 1;
    for(int i = 0 ; i < G->n ; i++)
        visited[i] = 0;
    DFSFrom(G , v , &first);
}

void BFS(MGraph G, char v){
    int queue[MAXVEX];
    int front = 0 , rear = 0 , first = 1;
    int i = v - 'A';
    for(int k = 0 ; k < G->n ; k++)
        visited[k] = 0;

    printf("%c" , G->vexs[i]);
    first = 0;
    visited[i] = 1;
    queue[rear++] = i;
    while(front < rear){
        int u = queue[front++];
        char uu = G->vexs[u];
        for(char w = FirstAdjVex(G , uu) ; w != '\0' ; w = NextAdjVex(G , uu , w)){
            int j = w - 'A';
            if(!visited[j]){
                printf("%s%c" , first ? "" : " " , w);
                first = 0;
                visited[j] = 1;
                queue[rear++] = j;
            }
        }
    }
}

void Dijkstra(MGraph G, char v , int *dist , int *path){
    int s = v - 'A';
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
        if(u == -1) break;                  // 剩下的顶点都不可达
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