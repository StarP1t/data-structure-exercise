#include <stdio.h>
#include <stdlib.h>
#define MAX_VERTEX_NUM 20

// 图
typedef enum {DG, DN, UDG, UDN} GType;
typedef int AdjMat[MAX_VERTEX_NUM][MAX_VERTEX_NUM];
typedef char VexType;

// 图（数组法）
typedef struct 
{
    VexType Vexs[MAX_VERTEX_NUM];
    AdjMat arcs;
    int vexnum, arcnum;
} MGraph, *pMG;

/*
函数名称：locate_vex_MG
输入：const MGraph *G, VexType val
输出：int index
说明：查找数组法图的点，失败返回-1
*/
int locate_vex_MG(const MGraph *G, VexType val)
{
    for (int i = 0; i < G->vexnum; i++)
        if (G->Vexs[i] == val)
            return i;

    printf("Error val!\n");
    return -1;
}

/*
函数名称：create_MGraph
输入：MGraph* G
说明：TODO 错误检查；创建一个有向/无向数组图
*/
void create_MGraph(MGraph* G)
{
    int type;
    printf("Graph type (0:DG, 1:UDG): ");
    scanf("%d", &type);

    printf("Input vexnum and arcnum: ");
    scanf("%d %d", &G->vexnum, &G->arcnum);
    printf("Input Vertices: ");
    scanf("%s", G->Vexs);

    for (int i = 0; i < G->vexnum; i++)
        for (int j = 0; j < G->vexnum; j++)
            G->arcs[i][j] = 0;

    for (int i = 0; i < G->arcnum; i++)
    {
        int r, c;
        char v1, v2;
        int w;

        while (1)
        {
            while (getchar() != '\n')
                ;
            printf("Input arcs (v1 v2 w): \n");
            scanf("%c %c %d", &v1, &v2, &w);
            r = locate_vex_MG(G, v1);
            c = locate_vex_MG(G, v2);
            if (G->arcs[r][c] == 0)
            {
                G->arcs[r][c] = w;
                if (type == 1)
                    G->arcs[c][r] = w;
                break;
            }
            else
                printf("Arc has been set!\n");
        }
    }
}

/*
函数名称：print_MGraph
输入：const MGraph* G
说明：打印数组图节点及关系矩阵
*/
void print_MGraph(const MGraph* G)
{
    printf("Output Vertices: ");
    printf("%s\n", G->Vexs);
    printf("Output AdjMatrix:\n");
    for (int i = 0; i < G->vexnum; i++)
    {
        for (int j = 0; j < G->vexnum; j++)
            printf("%4d", G->arcs[i][j]);
        putchar('\n');
    }
}

// 普里姆算法辅助结构定义
#define INFINITY 2147483647
typedef int VRType;
struct 
{
    VexType adjvex;
    VRType lowcost;
} closedge[MAX_VERTEX_NUM];

/*
函数名称：MST_Prim_MGraph
输入：const MGraph* G, const VexType start
说明：普利姆算法，打印最小生成树的边
*/
void MST_Prim_MGraph(const MGraph* G, const VexType start)
{
    // 起始点下标确定
    int k = locate_vex_MG(G, start);
    if (k == -1)
    {
        printf("Invalid start node!\n");
        return;
    }

    // 初始化辅助数组
    for (int i = 0; i < G->vexnum; i++) 
        if (i != k)
        {
            closedge[i].adjvex = start;
            closedge[i].lowcost = (G->arcs[k][i] == 0) ? INFINITY : G->arcs[k][i];
        }
    closedge[k].lowcost = 0;

    for (int i = 1; i < G->vexnum; i++) // 循环直到所有点都加入集合
    {
        int mincost = INFINITY;
        
        for (int j = 0; j < G->vexnum; j++) // 寻找当前辅助数组权最小边
            if (closedge[j].lowcost < mincost && closedge[j].lowcost != 0)
            {
                mincost = closedge[j].lowcost;
                k = j;
            }

        printf("(%c, %c)\n", closedge[k].adjvex, G->Vexs[k]);
        closedge[k].lowcost = 0;

        // 更新辅助数组
        for (int j = 0; j < G->vexnum; j++)
            if (G->arcs[k][j] < closedge[j].lowcost && G->arcs[k][j] != 0)
            {
                closedge[j].adjvex = G->Vexs[k];
                closedge[j].lowcost = G->arcs[k][j];
            }
    }
}

/*
函数名称：find_shortest_path_all_DIJ_MG
输入：const MGraph* G, const VexType start, int** pathM, int* shortest
说明：Dijkstra算法寻找数组表图给定点到各点的最短路径
*/
void find_shortest_path_all_DIJ_MG(const MGraph* G, const VexType start, int** pathM, int* shortest)
{
    // #define INFINITY 2147483647
    int need_path = (pathM != NULL);

    int src = locate_vex_MG(G, start);
    if (src == -1)
    {
        printf("错误起点！\n");
        return;
    }
    
    int* final = (int*)calloc(G->vexnum, sizeof(int));
    if (final == NULL)
    {
        printf("内存分配失败！\n");
        return -1;
    }

    // 初始化
    for (int v = 0; v < G->vexnum; v++)
    {
        final[v] = 0;

        if (G->arcs[src][v] == 0 && v != src)
            shortest[v] = INFINITY;
        else 
            shortest[v] = G->arcs[src][v];

        if (need_path)
        {
            for (int w = 0; w < G->vexnum; w++)
                pathM[v][w] = 0;
            
            if (shortest[v] < INFINITY)
            {
                pathM[v][src] = 1;
                pathM[v][v] = 1;
            }
        }
    }
    shortest[src] = 0;
    final[src] = 1;
    if (need_path)
        pathM[src][src] = 1;

    for (int i = 1; i < G->vexnum; i++) // 遍历剩余n-1个顶点
    {
        int min = INFINITY, minvex = -1;

        for (int j = 0; j < G->vexnum; j++)
            if (!final[j] && shortest[j] < min)
            {
                minvex = j;
                min = shortest[j];
            }
        if (minvex == -1)
            break;
        final[minvex] = 1;

        for (int k = 0; k < G->vexnum; k++)
            if (G->arcs[minvex][k] == 0)
                continue;
            else if (!final[k] && (min + G->arcs[minvex][k] < shortest[k]))
            {
                shortest[k] = min + G->arcs[minvex][k];

                if (need_path)
                {
                    for (int j = 0; j < G->vexnum; j++)
                        pathM[k][j] = pathM[minvex][j];
                        
                    pathM[k][k] = 1;
                }
            }
    }

    free(final);
}

/*
函数名称：find_shortest_path_DIJ_MG
输入：const MGraph* G, const VexType start, const VexType end, int* path, int* len
输出：int (status) 0/-1
说明：Dijkstra算法寻找数组表图起点到终点的最短路径
*/
int find_shortest_path_DIJ_MG(const MGraph* G, const VexType start, const VexType end, int* path, int* len)
{
    // #define INFINITY 2147483647

    int src = locate_vex_MG(G, start);
    if (src == -1)
    {
        printf("错误起点！\n");
        return -1;
    }

    int dst = locate_vex_MG(G, end);
    if (dst == -1)
    {
        printf("错误终点！\n");
        return -1;
    }
    
    int* final = (int*)calloc(G->vexnum, sizeof(int));
    if (final == NULL)
    {
        printf("内存分配失败！\n");
        return -1;
    }

    int* shortest = (int*)calloc(G->vexnum, sizeof(int));
    if (shortest == NULL)
    {
        free(final);
        return -1;
    }

    // 初始化
    for (int v = 0; v < G->vexnum; v++)
    {
        final[v] = 0;

        if (G->arcs[src][v] == 0 && v != src)
            shortest[v] = INFINITY;
        else 
            shortest[v] = G->arcs[src][v];
    }
    shortest[src] = 0;
    final[src] = 1;
    path[src] = 1;

    for (int i = 1; i < G->vexnum; i++) // 遍历剩余n-1个顶点
    {
        int min = INFINITY, minvex;

        for (int j = 0; j < G->vexnum; j++)
            if (!final[j] && shortest[j] < min)
            {
                minvex = j;
                min = shortest[j];
            }
        final[minvex] = 1;
        path[minvex] = 1;

        if (minvex == dst) // 找到目标点最短路径
        {
            *len = shortest[dst];

            free(final);
            free(shortest);
            return 0;
        }

        for (int k = 0; k < G->vexnum; k++)
            if (!final[k] && (min + G->arcs[minvex][k] < shortest[k]))
                shortest[k] = min + G->arcs[minvex][k];
    }
}

/*
函数名称：find_shortest_path_Floyd_MG
输入：const MGraph* G, int*** pathM, int** shortest
说明：Floyd算法寻找数组表图给定点到各点的最短路径
*/
void find_shortest_path_Floyd_MG(const MGraph* G, int*** pathM, int** shortest)
{
    // 初始化
    for (int v = 0; v < G->vexnum; v++)
        for (int w = 0; w < G->vexnum; w++)
        {
            if (G->arcs[v][w] == 0 && v != w)
                shortest[v][w] = INFINITY;
            else
                shortest[v][w] = G->arcs[v][w];

            for (int u = 0; u < G->vexnum; u++)
                pathM[v][w][u] = 0;
            
            if (shortest[v][w] != 0 && shortest[v][w] < INFINITY) // v->w有直接路径
                pathM[v][w][v] = pathM[v][w][w] = 1;
        }

    for (int u = 0; u < G->vexnum; u++)
        for (int v = 0; v < G->vexnum; v++)
            for (int w = 0; w < G->vexnum; w++)
                if (shortest[v][u] < shortest[v][w] - shortest[u][w]) // 避免inf+溢出
                {
                    shortest[v][w] = shortest[v][u] + shortest[u][w];

                    for (int i = 0; i < G->vexnum; i++)
                        pathM[v][w][i] = pathM[v][u][i] || pathM[u][w][i];
                }
}

int main()
{
    pMG g = (pMG)malloc(sizeof(MGraph));

    create_MGraph(g);
    print_MGraph(g);
    MST_Prim_MGraph(g, 'a');

    free(g);
    return 0;
}