#ifndef UFSET_H
#define UFSET_H

typedef struct PTNode{
    char data;
    int parent;
} PTNode;

typedef struct {
    PTNode *nodes;
    int n , r;
    int size;
} *PTree;

typedef PTree UFSet;

UFSet Initial(char ds[] , int n);





#endif