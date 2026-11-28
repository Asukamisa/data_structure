#ifndef HRAD_H
#define HEAD_H

typedef struct {
    ElemType *elem;
    int len;
    int size;
} *sqList;

typedef struct LNode{
    ElemType data;
    LNode *next;
} LNode , *LinkList;


#endif