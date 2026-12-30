/***********************************************************************
 * 实验一：顺序表及其基本操作
 * 题目：顺序表的初始化、创建、判空、求长、输出、取值、查找、插入、删除
 * 课程：数据结构
 * 姓名：邱杰    学号：20250153074
 * 实验日期：2026.10.12
 * 运行环境：Dev-C++ / Visual Studio
 ***********************************************************************/

#include <stdio.h>
#include <stdbool.h>
#define MAXSIZE 100 
//顺序表结构体
typedef struct {
    int data[MAXSIZE];
    int length;
} SqList;
//1. 初始化顺序表
void InitList(SqList *L)
{
    L->length = 0;
}
//2. 创建顺序表，输入n个元素
void CreateList(SqList *L, int n)
{
    int i;
    if(n < 0 || n > MAXSIZE)
    {
        printf("创建失败，元素个数非法！\n");
        return;
    }
    L->length = n;
    printf("请输入%d个元素：", n);
    for(i = 0; i < n; i++)
    {
        scanf("%d", &L->data[i]);
    }
}
//3. 判断顺序表是否为空
bool ListEmpty(SqList *L)
{
    return L->length == 0;
}
//4. 计算顺序表的长度
int ListLength(SqList *L)
{
    return L->length;
}
//5. 输出顺序表的内容
void PrintList(SqList *L)
{
    int i;
    if(ListEmpty(L))
    {
        printf("顺序表为空！\n");
        return;
    }
    printf("顺序表元素：");
    for(i = 0; i < L->length; i++)
    {
        printf("%d ", L->data[i]);
    }
    printf("\n");
}
//6. 获取顺序表位置为position的元素值，成功返回true，e保存元素
bool GetElem(SqList *L, int position, int *e)
{
    if(position < 1 || position > L->length)
    {
        return false;
    }
    *e = L->data[position - 1];
    return true;
}
//7.1 顺序查找：查找value，返回逻辑位置(从1)，找不到返回0
int Search_Seq(SqList *L, int value)
{
    int i;
    for(i = 0; i < L->length; i++)
    {
        if(L->data[i] == value)
        {
            return i + 1;
        }
    }
    return 0;
}
//7.2 二分查找（仅升序有序表可用），找到返回位置，找不到返回0
int Search_Bin(SqList *L, int value)
{
    int low = 0, high = L->length - 1;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(L->data[mid] == value)
        {
            return mid + 1;
        }
        else if(L->data[mid] < value)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return 0;
}
//8. 在position位置之前插入新元素x，position是逻辑位置(从1)
bool ListInsert(SqList *L, int position, int x)
{
    int i;
    if(L->length >= MAXSIZE)
    {
        printf("顺序表已满，无法插入！\n");
        return false;
    }
    if(position < 1 || position > L->length + 1)
    {
        printf("插入位置非法！\n");
        return false;
    }
    for(i = L->length; i >= position; i--)
    {
        L->data[i] = L->data[i - 1];
    }
    L->data[position - 1] = x;
    L->length++;
    return true;
}

//9. 删除指定位置position的元素，e保存被删元素
bool ListDelete_Pos(SqList *L, int position, int *e)
{
    int i;
    if(ListEmpty(L))
    {
        printf("顺序表为空，不能删除！\n");
        return false;
    }
    if(position < 1 || position > L->length)
    {
        printf("删除位置非法！\n");
        return false;
    }
    *e = L->data[position - 1];
    for(i = position; i < L->length; i++)
    {
        L->data[i - 1] = L->data[i];
    }
    L->length--;
    return true;
}
//10. 删除所有值等于value的元素（多个相同元素全部删除）
void ListDelete_AllValue(SqList *L, int value)
{
    int i, j = 0;
    for(i = 0; i < L->length; i++)
    {
        if(L->data[i] != value)
        {
            L->data[j++] = L->data[i];
        }
    }
    L->length = j;
}
int main()
{
    SqList L;
    InitList(&L);
    int op, n, pos, x, e, val, res;

    while(1)
    {
        printf("\n====顺序表菜单====\n");
        printf("1 创建顺序表\n");
        printf("2 判断是否为空\n");
        printf("3 求顺序表长度\n");
        printf("4 输出顺序表\n");
        printf("5 获取指定位置元素\n");
        printf("6 顺序查找\n");
        printf("7 二分查找(表需要升序有序)\n");
        printf("8 在指定位置前插入元素\n");
        printf("9 删除指定位置元素\n");
        printf("10 删除所有等于value的元素\n");
        printf("0 退出程序\n");
        printf("请输入操作号：");
        scanf("%d", &op);

        switch(op)
        {
            case 1:
                printf("请输入要创建的元素个数：");
                scanf("%d", &n);
                CreateList(&L, n);
                break;
            case 2:
                if(ListEmpty(&L))
                    printf("顺序表为空\n");
                else
                    printf("顺序表不为空\n");
                break;
            case 3:
                printf("顺序表长度 = %d\n", ListLength(&L));
                break;
            case 4:
                PrintList(&L);
                break;
            case 5:
                printf("输入要获取元素的位置：");
                scanf("%d", &pos);
                if(GetElem(&L, pos, &e))
                    printf("第%d个元素值为：%d\n", pos, e);
                else
                    printf("位置非法\n");
                break;
            case 6:
                printf("输入要查找的值：");
                scanf("%d", &val);
                res = Search_Seq(&L, val);
                if(res != 0)
                    printf("顺序查找成功，位置：%d\n", res);
                else
                    printf("未找到该元素\n");
                break;
            case 7:
                printf("输入要二分查找的值：");
                scanf("%d", &val);
                res = Search_Bin(&L, val);
                if(res != 0)
                    printf("二分查找成功，位置：%d\n", res);
                else
                    printf("未找到（检查表是否升序有序）\n");
                break;
            case 8:
                printf("输入插入位置position，插入值x：");
                scanf("%d %d", &pos, &x);
                if(ListInsert(&L, pos, x))
                    printf("插入成功\n");
                break;
            case 9:
                printf("输入删除位置：");
                scanf("%d", &pos);
                if(ListDelete_Pos(&L, pos, &e))
                    printf("成功删除元素：%d\n", e);
                break;
            case 10:
                printf("输入要全部删除的值value：");
                scanf("%d", &val);
                ListDelete_AllValue(&L, val);
                printf("已删除所有值为%d的元素\n", val);
                break;
            case 0:
                printf("程序退出\n");
                return 0;
            default:
                printf("输入错误，请重新选择！\n");
        }
    }
    return 0;
}
