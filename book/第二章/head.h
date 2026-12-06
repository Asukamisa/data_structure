#ifndef HEAD_H
#define HEAD_H
#define ElemType int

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