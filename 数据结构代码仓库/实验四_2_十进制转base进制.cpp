/***********************************************************************
 * 实验四：顺序栈的实现
 * 第2题：利用栈把十进制整数 number 转换为 base 进制（2≤base≤9）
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

void DestroyStack(Stack& s)
{
    delete[] s.elements;
    s.elements = nullptr;
    s.top = -1;
    s.maxsize = 0;
}

// 十进制转 base 进制
void DecToBase(int number, int base)
{
    if (base < 2 || base > 9)
    {
        cout << "Base must between 2 and 9!" << endl;
        return;
    }
    if (number == 0)
    {
        cout << 0;
        return;
    }

    Stack st;
    InitStack(st, 32);

    // 处理负数
    bool negative = false;
    if (number < 0)
    {
        negative = true;
        number = -number;
    }

    while (number > 0)
    {
        int rem = number % base;
        Push(st, rem);
        number = number / base;
    }

    if (negative)
        cout << "-";

    int temp;
    while (!StackEmpty(st))
    {
        Pop(st, temp);
        cout << temp;
    }

    DestroyStack(st);
}

int main()
{
    int num, b;
    cout << "Input decimal number: ";
    cin >> num;
    cout << "Input base (2~9): ";
    cin >> b;

    cout << "Result: ";
    DecToBase(num, b);
    cout << endl;

    system("pause");
    return 0;
}
