/***********************************************************************
 * 实验八：二叉树的层次遍历
 * 第2题：借助链队列实现二叉树的层次遍历
 * 课程：数据结构
 * 姓名：邱杰    学号：20250153074
 * 实验日期：2026.11.30
 * 运行环境：Dev-C++ / Visual Studio
 ***********************************************************************/

#include <stdio.h>
#include <stdlib.h>

typedef struct BiTNode
{
    char data;
    struct BiTNode* lchild, * rchild;
} BiTNode, * BiTree;

typedef struct QNode
{
    BiTNode* data;
    struct QNode* next;
} QNode;

typedef struct
{
    QNode* front, * rear;
} LinkQueue;

void InitQueue(LinkQueue* q)
{
    q->front = q->rear = (QNode*)malloc(sizeof(QNode));
    q->front->next = NULL;
}

int EnQueue(LinkQueue* q, BiTNode* e)
{
    QNode* p = (QNode*)malloc(sizeof(QNode));
    p->data = e;
    p->next = NULL;
    q->rear->next = p;
    q->rear = p;
    return 1;
}

int DeQueue(LinkQueue* q, BiTNode** e)
{
    if (q->front == q->rear) return 0;
    QNode* p = q->front->next;
    *e = p->data;
    q->front->next = p->next;
    if (q->rear == p)
        q->rear = q->front;
    free(p);
    return 1;
}

int QueueEmpty(LinkQueue q)
{
    return q.front == q.rear;
}

char str[] = "ABC##D##EF###";
int idx = 0;
void CreateBiTree(BiTree* T)
{
    char ch = str[idx++];
    if (ch == '#')
        *T = NULL;
    else
    {
        *T = (BiTree)malloc(sizeof(BiTNode));
        (*T)->data = ch;
        CreateBiTree(&(*T)->lchild);
        CreateBiTree(&(*T)->rchild);
    }
}

void LevelOrder(BiTree T)
{
    LinkQueue q;
    InitQueue(&q);
    BiTNode* p;
    if (T) EnQueue(&q, T);
    while (!QueueEmpty(q))
    {
        DeQueue(&q, &p);
        printf("%c ", p->data);
        if (p->lchild) EnQueue(&q, p->lchild);
        if (p->rchild) EnQueue(&q, p->rchild);
    }
}

int main()
{
    BiTree T;
    CreateBiTree(&T);
    LevelOrder(T);
    return 0;
}
