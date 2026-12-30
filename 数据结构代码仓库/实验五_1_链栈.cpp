/***********************************************************************
 * 实验五：链栈的实现与应用
 * 第1题：链栈的初始化、判空、入栈、出栈、取栈顶
 * 课程：数据结构
 * 姓名：邱杰    学号：20250153074
 * 实验日期：2026.11.9
 * 运行环境：Dev-C++ / Visual Studio
 ***********************************************************************/

#include <stdio.h>
#include <stdlib.h>

typedef int DataType;
struct LinkStack
{
    DataType data;
    struct LinkStack* next;
};
typedef struct LinkStack LinkStack;

void InitStack(LinkStack** top)
{
    *top = NULL;
}

int StackEmpty(LinkStack* top)
{
    return top == NULL;
}

int Push(LinkStack** top, DataType x)
{
    LinkStack* p = (LinkStack*)malloc(sizeof(LinkStack));
    if (p == NULL)
        return 0;
    p->data = x;
    p->next = *top;
    *top = p;
    return 1;
}

int Pop(LinkStack** top, DataType* e)
{
    if (StackEmpty(*top))
        return 0;
    LinkStack* p = *top;
    *e = p->data;
    *top = p->next;
    free(p);
    return 1;
}

int GetTop(LinkStack* top, DataType* e)
{
    if (StackEmpty(top))
        return 0;
    *e = top->data;
    return 1;
}

int main(void)
{
    LinkStack* st;
    int val;
    InitStack(&st);

    Push(&st, 10);
    Push(&st, 20);
    Push(&st, 30);

    if (GetTop(st, &val))
        printf("栈顶元素：%d\n", val);

    if (Pop(&st, &val))
        printf("出栈元素：%d\n", val);

    if (GetTop(st, &val))
        printf("新栈顶：%d\n", val);

    if (StackEmpty(st))
        printf("栈为空\n");
    else
        printf("栈不为空\n");

    while (!StackEmpty(st))
    {
        Pop(&st, &val);
    }

    system("pause");
    return 0;
}
