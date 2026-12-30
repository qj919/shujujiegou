/***********************************************************************
 * 实验七：二叉树的建立和遍历
 * 第3题：递归中序遍历二叉树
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

// 中序遍历，严格按照题目算法
void InOrder(BiTree T)
{
    if (T == NULL)
    {
        return;
    }
    InOrder(T->lchild);    // 递归遍历左子树
    printf("%c ", T->data);// 访问根结点
    InOrder(T->rchild);    // 递归遍历右子树
}

int main()
{
    BiTree T;
    char s[] = "ABC##D##EF###";
    int pos = 0;
    CreateBiTree(&T, s, &pos);

    printf("中序遍历结果：");
    InOrder(T);
    printf("\n");

    system("pause");
    return 0;
}
