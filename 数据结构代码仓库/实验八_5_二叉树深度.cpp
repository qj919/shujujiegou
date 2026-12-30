/***********************************************************************
 * 实验八：二叉树的层次遍历
 * 第5题：递归计算二叉树的深度（高度）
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

int TreeDepth(BiTree T)
{
    int leftdepth, rightdepth;
    if (T == NULL)
        return 0;
    leftdepth = TreeDepth(T->lchild);
    rightdepth = TreeDepth(T->rchild);
    if (leftdepth > rightdepth)
        return leftdepth + 1;
    else
        return rightdepth + 1;
}

int main()
{
    BiTree T;
    CreateBiTree(&T);
    printf("%d", TreeDepth(T));
    return 0;
}
