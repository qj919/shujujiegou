/***********************************************************************
 * 实验九：图的创建和遍历
 * 第4题：邻接矩阵存储下的广度优先搜索（BFS）遍历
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

typedef struct {
    int data[MAX];
    int front, rear;
} Queue;

void InitQueue(Queue* q)
{
    q->front = q->rear = 0;
}
int QueueEmpty(Queue* q)
{
    return q->front == q->rear;
}
void EnQueue(Queue* q, int x)
{
    q->data[q->rear++] = x;
}
int DeQueue(Queue* q)
{
    return q->data[q->front++];
}

// BFS 单起点
void BFS(MGraph* G, int v)
{
    Queue q;
    InitQueue(&q);
    printf("%c ", G->vexs[v]);
    visited[v] = 1;
    EnQueue(&q, v);

    while (!QueueEmpty(&q))
    {
        int u = DeQueue(&q);
        for (int w = 0; w < G->vexnum; w++)
        {
            if (G->edges[u][w] != INF && visited[w] == 0)
            {
                printf("%c ", G->vexs[w]);
                visited[w] = 1;
                EnQueue(&q, w);
            }
        }
    }
}

// 完整广度优先遍历
void BFSTraverse(MGraph* G)
{
    for (int i = 0; i < G->vexnum; i++)
        visited[i] = 0;
    printf("广度优先遍历结果：");
    for (int i = 0; i < G->vexnum; i++)
    {
        if (!visited[i])
        {
            BFS(G, i);
        }
    }
    printf("\n");
}

// 初始化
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
    BFSTraverse(&G);
    system("pause");
    return 0;
}
