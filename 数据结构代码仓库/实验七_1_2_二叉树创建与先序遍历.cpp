/***********************************************************************
 * 实验七：二叉树的建立和遍历
 * 第1、2题：先序序列递归创建二叉树 + 先序遍历
 * 课程：数据结构
 * 姓名：邱杰    学号：20250153074
 * 实验日期：2026.11.23
 * 运行环境：Dev-C++ / Visual Studio
 ***********************************************************************/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct BiTNode {
    char data;
    struct BiTNode* lchild, * rchild;
} BiTNode, * BiTree;

void CreateBiTree(BiTree* T, char str[], int* p)
{
    char ch = str[(*p)++];
    if (ch == '#')
    {
        *T = NULL;
    }
    else
    {
        *T = (BiTree)malloc(sizeof(BiTNode));
        (*T)->data = ch;
        CreateBiTree(&(*T)->lchild, str, p);
        CreateBiTree(&(*T)->rchild, str, p);
    }
}

// 先序遍历，严格匹配题目算法
void PreOrder(BiTree T)
{
    if (T == NULL)
    {
        return;
    }
    printf("%c ", T->data);      // 访问根结点
    PreOrder(T->lchild);         // 递归遍历左子树
    PreOrder(T->rchild);         // 递归遍历右子树
}

int main()
{
    BiTree T;
    char s[] = "ABC##D##EF###";
    int pos = 0;
    CreateBiTree(&T, s, &pos);

    printf("先序遍历结果：");
    PreOrder(T);
    printf("\n");

    system("pause");
    return 0;
}
