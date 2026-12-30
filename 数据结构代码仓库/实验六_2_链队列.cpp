/***********************************************************************
 * 实验六：顺序队列和链队列的实现
 * 第2题：链队列的初始化、判空、入队、出队、取队首（含顺序队列实现作对照）
 * 课程：数据结构
 * 姓名：邱杰    学号：20250153074
 * 实验日期：2026.11.16
 * 运行环境：Dev-C++ / Visual Studio
 ***********************************************************************/

#include <stdio.h>
#include <stdlib.h>

typedef int Datatype;

//==================== 顺序队列部分 ====================
struct SeqQueue
{
    int front;    //队首指针
    int rear;     //队尾指针
    int maxsize;  //顺序队列最大长度
    Datatype* elements; //数据指针
};

//初始化顺序队列
struct SeqQueue* InitSeqQueue(int size)
{
    struct SeqQueue *q = (struct SeqQueue*)malloc(sizeof(struct SeqQueue));
    if(q == NULL)
    {
        printf("内存分配失败\n");
        return NULL;
    }
    q->elements = (Datatype*)malloc(sizeof(Datatype)*size);
    if(q->elements == NULL)
    {
        printf("数组内存分配失败\n");
        free(q);
        return NULL;
    }
    q->front = 0;
    q->rear = 0;
    q->maxsize = size;
    return q;
}

//判断顺序队列是否为空
int IsSeqEmpty(struct SeqQueue *q)
{
    if(q->front == q->rear)
        return 1;
    return 0;
}

//判断顺序队列是否满
int IsSeqFull(struct SeqQueue *q)
{
    //牺牲一个位置区分空和满
    if((q->rear + 1) % q->maxsize == q->front)
        return 1;
    return 0;
}

//入队
int EnSeqQueue(struct SeqQueue *q, Datatype x)
{
    if(IsSeqFull(q))
    {
        printf("队列已满，无法入队\n");
        return 0;
    }
    q->elements[q->rear] = x;
    q->rear = (q->rear + 1) % q->maxsize;
    return 1;
}

//出队
int DeSeqQueue(struct SeqQueue *q, Datatype *x)
{
    if(IsSeqEmpty(q))
    {
        printf("队列为空，不能出队\n");
        return 0;
    }
    *x = q->elements[q->front];
    q->front = (q->front + 1) % q->maxsize;
    return 1;
}

//获取队首元素
int GetSeqFront(struct SeqQueue *q, Datatype *x)
{
    if(IsSeqEmpty(q))
    {
        printf("队列为空，无队首元素\n");
        return 0;
    }
    *x = q->elements[q->front];
    return 1;
}

//销毁顺序队列
void DestroySeqQueue(struct SeqQueue *q)
{
    if(q != NULL)
    {
        free(q->elements);
        free(q);
    }
}

//==================== 链队列部分 ====================
struct Node
{
    Datatype data;
    struct Node* next;
};

struct LinkQueue
{
    struct Node* front;  //队首指针
    struct Node* rear;   //队尾指针
};

//初始化链队列
struct LinkQueue* InitLinkQueue()
{
    struct LinkQueue *q = (struct LinkQueue*)malloc(sizeof(struct LinkQueue));
    if(q == NULL)
    {
        printf("链队列内存分配失败\n");
        return NULL;
    }
    //建立头结点
    struct Node *head = (struct Node*)malloc(sizeof(struct Node));
    head->next = NULL;
    q->front = head;
    q->rear = head;
    return q;
}

//判断链队列是否为空
int IsLinkEmpty(struct LinkQueue *q)
{
    if(q->front == q->rear)
        return 1;
    return 0;
}

//链队列入队
int EnLinkQueue(struct LinkQueue *q, Datatype x)
{
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    if(newNode == NULL)
    {
        printf("结点内存分配失败\n");
        return 0;
    }
    newNode->data = x;
    newNode->next = NULL;
    q->rear->next = newNode;
    q->rear = newNode;
    return 1;
}

//链队列出队
int DeLinkQueue(struct LinkQueue *q, Datatype *x)
{
    if(IsLinkEmpty(q))
    {
        printf("链队列为空，不能出队\n");
        return 0;
    }
    struct Node *p = q->front->next;
    *x = p->data;
    q->front->next = p->next;
    //如果删除后队列为空，rear要指向头结点
    if(q->rear == p)
    {
        q->rear = q->front;
    }
    free(p);
    return 1;
}

//获取链队列队首元素
int GetLinkFront(struct LinkQueue *q, Datatype *x)
{
    if(IsLinkEmpty(q))
    {
        printf("链队列为空，没有队首元素\n");
        return 0;
    }
    *x = q->front->next->data;
    return 1;
}

//销毁链队列
void DestroyLinkQueue(struct LinkQueue *q)
{
    struct Node *p = q->front;
    struct Node *tmp;
    while(p != NULL)
    {
        tmp = p;
        p = p->next;
        free(tmp);
    }
    free(q);
}

//==================== 主函数测试 ====================
int main()
{
    Datatype val;
    printf("========测试循环顺序队列========\n");
    struct SeqQueue *sq = InitSeqQueue(5);
    EnSeqQueue(sq,10);
    EnSeqQueue(sq,20);
    EnSeqQueue(sq,30);

    GetSeqFront(sq,&val);
    printf("顺序队列队首元素：%d\n",val);

    DeSeqQueue(sq,&val);
    printf("顺序队列出队元素：%d\n",val);

    GetSeqFront(sq,&val);
    printf("出队后队首：%d\n",val);

    DestroySeqQueue(sq);

    printf("\n========测试链队列========\n");
    struct LinkQueue *lq = InitLinkQueue();
    EnLinkQueue(lq,100);
    EnLinkQueue(lq,200);
    EnLinkQueue(lq,300);

    GetLinkFront(lq,&val);
    printf("链队列队首元素：%d\n",val);

    DeLinkQueue(lq,&val);
    printf("链队列出队元素：%d\n",val);

    GetLinkFront(lq,&val);
    printf("出队后队首：%d\n",val);

    DestroyLinkQueue(lq);
    return 0;
}
