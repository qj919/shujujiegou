/***********************************************************************
 * 实验八：二叉树的层次遍历
 * 第4题：递归统计二叉树的叶子结点数
 * 课程：数据结构
 * 姓名：邱杰    学号：20250153074
 * 实验日期：2026.11.30
 * 运行环境：Dev-C++ / Visual Studio
 ***********************************************************************/

#include <stdio.h>
#include <stdlib.h>

typedef struct BiTNode
{
    char data;
    struct BiTNode* lchild, * rchild;
} BiTNode, * BiTree;

char str[] = "ABC##D##EF###";
int idx = 0;
void CreateBiTree(BiTree* T)
{
    char ch = str[idx++];
    if (ch == '#')
        *T = NULL;
    else
    {
        *T = (BiTree)malloc(sizeof(BiTNode));
        (*T)->data = ch;
        CreateBiTree(&(*T)->lchild);
        CreateBiTree(&(*T)->rchild);
    }
}

int CountLeaf(BiTree T)
{
    if (T == NULL)
        return 0;
    if (T->lchild == NULL && T->rchild == NULL)
        return 1;
    return CountLeaf(T->lchild) + CountLeaf(T->rchild);
}

int main()
{
    BiTree T;
    CreateBiTree(&T);
    printf("%d", CountLeaf(T));
    return 0;
}
