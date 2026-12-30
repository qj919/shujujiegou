/***********************************************************************
 * 实验四：顺序栈的实现
 * 第1题：顺序栈的初始化、判空、判满、入栈、出栈、取栈顶
 * 课程：数据结构
 * 姓名：邱杰    学号：20250153074
 * 实验日期：2026.11.2
 * 运行环境：Dev-C++ / Visual Studio
 ***********************************************************************/

#include <iostream>
using namespace std;

typedef int DataType;
struct Stack
{
    int top;
    int maxsize;
    DataType* elements;
};

void InitStack(Stack& s, int size)
{
    s.maxsize = size;
    s.elements = new DataType[s.maxsize];
    s.top = -1;
}

bool StackEmpty(const Stack& s)
{
    return s.top == -1;
}

bool StackFull(const Stack& s)
{
    return s.top == s.maxsize - 1;
}

bool Push(Stack& s, DataType val)
{
    if (StackFull(s))
        return false;
    s.top++;
    s.elements[s.top] = val;
    return true;
}

bool Pop(Stack& s, DataType& val)
{
    if (StackEmpty(s))
        return false;
    val = s.elements[s.top];
    s.top--;
    return true;
}

bool GetTop(const Stack& s, DataType& val)
{
    if (StackEmpty(s))
        return false;
    val = s.elements[s.top];
    return true;
}

void DestroyStack(Stack& s)
{
    delete[] s.elements;
    s.elements = nullptr;
    s.top = -1;
    s.maxsize = 0;
}

int main()
{
    Stack st;
    InitStack(st, 10);

    Push(st, 10);
    Push(st, 20);
    Push(st, 30);

    int x;
    GetTop(st, x);
    cout << "Top element: " << x << endl;

    Pop(st, x);
    cout << "Pop element: " << x << endl;

    if (StackEmpty(st))
        cout << "Stack is empty" << endl;
    else
        cout << "Stack is not empty" << endl;

    DestroyStack(st);

    system("pause");
    return 0;
}
