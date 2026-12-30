/***********************************************************************
 * 实验五：链栈的实现与应用
 * 第2题：利用栈判断括号字符串是否有效
 * 课程：数据结构
 * 姓名：邱杰    学号：20250153074
 * 实验日期：2026.11.9
 * 运行环境：Dev-C++ / Visual Studio
 ***********************************************************************/

#include <iostream>
#include <cstdlib>
#include <string>
using namespace std;

typedef char DataType;
struct LinkStack
{
    DataType data;
    LinkStack* next;
};

void InitStack(LinkStack*& top)
{
    top = nullptr;
}

bool StackEmpty(LinkStack* top)
{
    return top == nullptr;
}

bool Push(LinkStack*& top, DataType x)
{
    LinkStack* p = new LinkStack;
    if (p == nullptr)
        return false;
    p->data = x;
    p->next = top;
    top = p;
    return true;
}

bool Pop(LinkStack*& top, DataType& e)
{
    if (StackEmpty(top))
        return false;
    LinkStack* p = top;
    e = p->data;
    top = top->next;
    delete p;
    return true;
}

bool GetTop(LinkStack* top, DataType& e)
{
    if (StackEmpty(top))
        return false;
    e = top->data;
    return true;
}

bool IsValid(string s)
{
    LinkStack* st;
    InitStack(st);
    bool flag = true;
    int i = 0;
    char ch;
    char topCh;

    while (i < s.size() && flag)
    {
        ch = s[i];
        if (ch == '(' || ch == '[' || ch == '{')
        {
            Push(st, ch);
        }
        else if (ch == ')')
        {
            if (!StackEmpty(st) && GetTop(st, topCh) && topCh == '(')
            {
                Pop(st, topCh);
            }
            else
            {
                flag = false;
            }
        }
        else if (ch == ']')
        {
            if (!StackEmpty(st) && GetTop(st, topCh) && topCh == '[')
            {
                Pop(st, topCh);
            }
            else
            {
                flag = false;
            }
        }
        else if (ch == '}')
        {
            if (!StackEmpty(st) && GetTop(st, topCh) && topCh == '{')
            {
                Pop(st, topCh);
            }
            else
            {
                flag = false;
            }
        }
        i++;
    }
    bool res = flag && StackEmpty(st);
    // 清理内存
    while (!StackEmpty(st))
    {
        Pop(st, topCh);
    }
    return res;
}

int main()
{
    string str;
    cout << "输入括号串：";
    cin >> str;
    if (IsValid(str))
        cout << "有效" << endl;
    else
        cout << "无效" << endl;
    system("pause");
    return 0;
}
