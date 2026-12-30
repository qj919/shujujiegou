/***********************************************************************
 * 实验六：顺序队列和链队列的实现
 * 第1题：循环顺序队列的初始化、判空、判满、入队、出队、取队首
 * 课程：数据结构
 * 姓名：邱杰    学号：20250153074
 * 实验日期：2026.11.16
 * 运行环境：Dev-C++ / Visual Studio
 ***********************************************************************/

#include <iostream>
using namespace std;

typedef int Datatype;
struct SeqQueue
{
    int front;
    int rear;
    int maxsize;
    Datatype* elements;
};

// 1.初始化
bool InitQueue(SeqQueue& q, int size)
{
    q.elements = new Datatype[size];
    if (!q.elements)
        return false;
    q.maxsize = size;
    q.front = 0;
    q.rear = 0;
    return true;
}

// 2.判空
bool IsEmpty(SeqQueue& q)
{
    return q.front == q.rear;
}

// 3.判满
bool IsFull(SeqQueue& q)
{
    return (q.rear + 1) % q.maxsize == q.front;
}

// 4.入队
bool EnQueue(SeqQueue& q, Datatype x)
{
    if (IsFull(q))
        return false;
    q.elements[q.rear] = x;
    q.rear = (q.rear + 1) % q.maxsize;
    return true;
}

// 5.出队
bool DeQueue(SeqQueue& q, Datatype& x)
{
    if (IsEmpty(q))
        return false;
    x = q.elements[q.front];
    q.front = (q.front + 1) % q.maxsize;
    return true;
}

// 6.取队首
bool GetFront(SeqQueue& q, Datatype& x)
{
    if (IsEmpty(q))
        return false;
    x = q.elements[q.front];
    return true;
}

// 销毁队列（防止内存泄漏，VS重点！）
void DestroyQueue(SeqQueue& q)
{
    if (q.elements != nullptr)
    {
        delete[] q.elements;
        q.elements = nullptr;
    }
    q.front = 0;
    q.rear = 0;
    q.maxsize = 0;
}

int main()
{
    SeqQueue q;
    Datatype val;

    if (!InitQueue(q, 5))
    {
        cout << "init fail" << endl;
        return -1;
    }

    EnQueue(q, 10);
    EnQueue(q, 20);
    EnQueue(q, 30);

    if (GetFront(q, val))
        cout << "front: " << val << endl;

    if (DeQueue(q, val))
        cout << "dequeue: " << val << endl;

    if (GetFront(q, val))
        cout << "new front: " << val << endl;

    if (IsEmpty(q))
        cout << "queue empty" << endl;
    else
        cout << "queue not empty" << endl;

    DestroyQueue(q);
    system("pause"); // VS 加上这个，黑框不会一闪而过
    return 0;
}
