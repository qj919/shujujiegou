/***********************************************************************
 * 实验九：图的创建和遍历
 * 第1题：用邻接矩阵存储结构创建一张无向网
 * 课程：数据结构
 * 姓名：邱杰    学号：20250153074
 * 实验日期：2026.12.7
 * 运行环境：Dev-C++ / Visual Studio
 ***********************************************************************/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define MAX 100
#define INF 99999

typedef struct {
    int vexnum;
    int arcnum;
    char vexs[MAX];
    int edges[MAX][MAX];
} MGraph;

void CreateUDN(MGraph* G)
{
    int i, j, k, w;
    char v1, v2;
    //①输入顶点数、边数
    printf("输入顶点数、边数：");
    scanf("%d%d", &G->vexnum, &G->arcnum);
    //②录入顶点信息
    for (i = 0; i < G->vexnum; i++)
    {
        scanf(" %c", &G->vexs[i]);
    }
    //③矩阵全部初始化为无穷大
    for (i = 0; i < G->vexnum; i++)
        for (j = 0; j < G->vexnum; j++)
            G->edges[i][j] = INF;
    //④录入每条边，无向网对称赋值
    for (k = 0; k < G->arcnum; k++)
    {
        printf("输入边 顶点1 顶点2 权值：");
        scanf(" %c %c %d", &v1, &v2, &w);
        for (i = 0; G->vexs[i] != v1; i++);
        for (j = 0; G->vexs[j] != v2; j++);
        G->edges[i][j] = w;
        G->edges[j][i] = w;
    }
    printf("无向网创建完成！\n");
}

int main()
{
    MGraph G;
    CreateUDN(&G);
    return 0;
}
