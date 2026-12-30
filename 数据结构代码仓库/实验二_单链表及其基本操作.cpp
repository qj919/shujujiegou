/***********************************************************************
 * 实验二：链表及其基本操作（一）
 * 题目：带头结点单链表的初始化、头插法、尾插法、判空、求长、输出
 * 课程：数据结构
 * 姓名：邱杰    学号：20250153074
 * 实验日期：2026.10.19
 * 运行环境：Dev-C++ / Visual Studio
 ***********************************************************************/

#include <stdio.h>
#include <stdlib.h>
typedef int DataType;
struct Node
{
    DataType data;
    struct Node * next;
};
typedef struct Node Node;
Node* InitList()
{
    Node *head = (Node*)malloc(sizeof(Node));
    if(head == NULL)
    {
        printf("内存分配失败!\n");
        exit(1);
    }
    head->next = NULL;
    return head;
}
void HeadInsert(Node *head, int arr[], int n)
{
    int i;
    for(i = 0; i < n; i++)
    {
        Node *p = (Node*)malloc(sizeof(Node));
        p->data = arr[i];
        p->next = head->next;
        head->next = p;
    }
}
void TailInsert(Node *head, int arr[], int n)
{
    int i;
    Node *r = head;
    while(r->next != NULL)
    {
        r = r->next;
    }
    for(i = 0; i < n; i++)
    {
        Node *p = (Node*)malloc(sizeof(Node));
        p->data = arr[i];
        p->next = NULL;
        r->next = p;
        r = p;
    }
}
int IsEmpty(Node *head)
{
    return head->next == NULL;
}
int ListLength(Node *head)
{
    int len = 0;
    Node *p = head->next;
    while(p != NULL)
    {
        len++;
        p = p->next;
    }
    return len;
}
void PrintList(Node *head)
{
    Node *p = head->next;
    if(IsEmpty(head))
    {
        printf("链表为空！\n");
        return;
    }
    printf("链表元素：");
    while(p != NULL)
    {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}
void FreeList(Node *head)
{
    Node *p, *q;
    p = head;
    while(p != NULL)
    {
        q = p;
        p = p->next;
        free(q);
    }
}
int main()
{
    Node *L = InitList();
    printf("初始化完成，链表是否为空：%s\n", IsEmpty(L)?"是":"否");

    int arr1[] = {10,20,30};
    HeadInsert(L, arr1, 3);
    printf("头插{10,20,30}后：");
    PrintList(L);
    printf("链表长度 = %d\n", ListLength(L));

    Node *L2 = InitList();
    int arr2[] = {1,2,3,4,5};
    TailInsert(L2, arr2, 5);
    printf("\n尾插{1,2,3,4,5}后：");
    PrintList(L2);
    printf("链表长度 = %d\n", ListLength(L2));
    printf("L2是否为空：%s\n", IsEmpty(L2)?"是":"否");
    FreeList(L);
    FreeList(L2);
    return 0;
}
