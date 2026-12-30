/***********************************************************************
 * 实验七：二叉树的建立和遍历
 * 第4题：递归后序遍历二叉树（同时输出先序/中序/后序便于对照）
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

void PreOrder(BiTree T)
{
    if (T == NULL) return;
    printf("%c ", T->data);
    PreOrder(T->lchild);
    PreOrder(T->rchild);
}

void InOrder(BiTree T)
{
    if (T == NULL) return;
    InOrder(T->lchild);
    printf("%c ", T->data);
    InOrder(T->rchild);
}

void PostOrder(BiTree T)
{
    if (T == NULL) return;
    PostOrder(T->lchild);
    PostOrder(T->rchild);
    printf("%c ", T->data);
}

int main()
{
    BiTree T;
    char s[] = "ABC##D##EF###";
    int pos = 0;
    CreateBiTree(&T, s, &pos);

    printf("先序遍历：");
    PreOrder(T);
    printf("\n中序遍历：");
    InOrder(T);
    printf("\n后序遍历：");
    PostOrder(T);
    printf("\n");

    system("pause");
    return 0;
}
