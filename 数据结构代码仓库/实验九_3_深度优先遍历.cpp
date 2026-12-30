/***********************************************************************
 * 实验九：图的创建和遍历
 * 第3题：邻接矩阵存储下的深度优先搜索（DFS）遍历
 * 课程：数据结构
 * 姓名：邱杰    学号：20250153074
 * 实验日期：2026.12.7
 * 运行环境：Dev-C++ / Visual Studio
 ***********************************************************************/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define MAX 100
#define INF 99999

typedef struct {
    int vexnum;
    int arcnum;
    char vexs[MAX];
    int edges[MAX][MAX];
} MGraph;

int visited[MAX]; 

int LocateVex(MGraph* G, char ch)
{
    for (int i = 0; i < G->vexnum; i++)
    {
        if (G->vexs[i] == ch)
            return i;
    }
    return -1;
}

// DFS 递归
void DFS(MGraph* G, int v)
{
    printf("%c ", G->vexs[v]);
    visited[v] = 1;
    for (int j = 0; j < G->vexnum; j++)
    {
        if (G->edges[v][j] != INF && visited[j] == 0)
        {
            DFS(G, j);
        }
    }
}

// 深度优先遍历
void DFSTraverse(MGraph* G)
{
    for (int i = 0; i < G->vexnum; i++)
        visited[i] = 0;

    printf("深度优先遍历结果：");
    for (int i = 0; i < G->vexnum; i++)
    {
        if (!visited[i])
        {
            DFS(G, i);
        }
    }
    printf("\n");
}

void InitTestGraph(MGraph* G)
{
    G->vexnum = 6;
    G->arcnum = 8;
    G->vexs[0] = 'A';
    G->vexs[1] = 'B';
    G->vexs[2] = 'C';
    G->vexs[3] = 'D';
    G->vexs[4] = 'E';
    G->vexs[5] = 'F';

    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 6; j++)
            G->edges[i][j] = INF;

    G->edges[0][1] = G->edges[1][0] = 20;
    G->edges[0][4] = G->edges[4][0] = 51;
    G->edges[1][2] = G->edges[2][1] = 85;
    G->edges[1][3] = G->edges[3][1] = 21;
    G->edges[2][3] = G->edges[3][2] = 66;
    G->edges[2][5] = G->edges[5][2] = 37;
    G->edges[3][4] = G->edges[4][3] = 26;
    G->edges[4][5] = G->edges[5][4] = 43;
}

int main()
{
    MGraph G;
    InitTestGraph(&G);
    DFSTraverse(&G);
    system("pause");
    return 0;
}
