#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 100
typedef char ElemType;

// 线索二叉树
typedef enum {Link, Thread} ThrTag;
typedef struct ThreadedTreeNode
{
    ElemType data;
    ThrTag LTag;
    ThrTag RTag;
    ThreadedTreeNode *lchild;
    ThreadedTreeNode *rchild;
} ThreadedTreeNode, *TBiTree;

/*
函数名称：init_TTree
输出：TBiTree T
说明：动态初始化新线索二叉树节点并返回，不初始化Tag
*/
TBiTree init_TTree()
{
    TBiTree T = (TBiTree)malloc(sizeof(ThreadedTreeNode));
    T->data = NULL;
    T->lchild = NULL;
    T->rchild = NULL;

    return T;
}

/*
函数名称：trav_mid_TTree_1
输入：TBiTree T
说明：中序遍历线索二叉树
*/
void trav_mid_TTree_1(TBiTree T)
{
    TBiTree p = T;
    
    while (p->LTag == Link) // 找首节点
        p = p->lchild;
    printf("%c ", p->data);

    while (p->rchild)
    {
        if (p->RTag == Link)
        {
            p = p->rchild;
            while (p->LTag == Link)
                p = p->lchild;
        }
        else
            p = p->rchild;
        printf("%c ", p->data);
    }
}

/*
函数名称：trav_mid_TTree_2
输入：TBiTree T
说明：中序遍历线索二叉树
*/
void trav_mid_TTree_2(TBiTree T)
{
    TBiTree p = T;
    while (p)
    {
        while (p->LTag == Link)
            p = p->lchild;
        printf("%c ", p->data);
        while (p->RTag == Thread && p->rchild)
        {
            p = p->rchild;
            printf("%c ", p->data);
        }
        p = p->rchild;
    }
}

/*
函数名称：trav_pre_TTree
输入：TBiTree T
说明：先序遍历线索二叉树
*/
void trav_pre_TTree(TBiTree T)
{
    TBiTree p = T;
    printf("%c ", p->data);
    while (p->rchild)
    {
        if (p->LTag == Link)
            p = p->lchild;
        else 
            p = p->rchild;
        printf("%c ", p->data);
    }
}

/*
函数名称：trav_post_stack_TTree
输入：TBiTree T
说明：后序遍历线索二叉树（前序+栈逆序）
*/
void trav_post_stack_TTree(TBiTree T)
{
    ElemType Stack[MAX_SIZE];
    int top = 0;
    
    TBiTree p = T;
    Stack[top++] = p->data;
    while (p->rchild)
    {
        if (p->LTag == Link)
            p = p->lchild;
        else 
            p = p->rchild;
        Stack[top++] = p->data;
    }

    while (top)
        printf("%c ", Stack[--top]);
}

/*
函数名称：thrd_mid_TTree
输入：TBiTree N, TBiTree* pre
说明：中序线索化二叉树
*/
void thrd_mid_TTree_1(TBiTree N, TBiTree* pre)
{
    if (N)
    {
        // 前驱
        thrd_mid_TTree_1(N->lchild, pre);
        if (!N->lchild)
        {
            N->LTag = Thread;
            N->lchild = *pre;
        }

        // 后继
        if (!N->rchild)
            N->RTag = Thread;
        if (*pre && (*pre)->RTag == Thread)
            (*pre)->rchild = N;
        
        *pre = N;
        thrd_mid_TTree_1(N->rchild, pre);
    }
}

/*
函数名称：thrd_mid_TTree_2
输入：TBiTree N, TBiTree* pre
说明：中序线索化二叉树
*/
void thrd_mid_TTree_2(TBiTree N, TBiTree* pre)
{
    if (N)
    {
        thrd_mid_TTree_2(N->lchild, pre);
        if (!N->lchild)
        {
            N->LTag = Thread;
            N->lchild = *pre;
        }
        if (!N->rchild)
            N->RTag = Thread;
        if (*pre && (*pre)->RTag == Thread)
            (*pre)->rchild = N;
        *pre = N;
        thrd_mid_TTree_2(N->rchild, pre);
    }
}

/*
函数名称：thrd_pre_TTree
输入：TBiTree N, TBiTree* pre
说明：先序线索化二叉树
*/
void thrd_pre_TTree(TBiTree N, TBiTree* pre)
{
    if (N)
    {
        if (!N->lchild)
        {
            N->LTag = Thread;
            N->lchild = *pre;
        }
        if (!N->rchild)
            N->RTag = Thread;
        if (*pre && (*pre)->RTag == Thread)
            (*pre)->rchild = N;
        *pre = N;
        if (N->LTag == Link)
            thrd_pre_TTree(N->lchild, pre);
        if (N->RTag == Link)
            thrd_pre_TTree(N->rchild, pre);
    }
}

/*
函数名称：thrd_post_TTree
输入：TBiTree N, TBiTree* pre
说明：后序线索化二叉树
*/
void thrd_post_TTree(TBiTree N, TBiTree* pre)
{
    if (N)
    {
        thrd_post_TTree(N->lchild, pre);
        thrd_post_TTree(N->rchild, pre);
        if (!N->lchild)
        {
            N->LTag = Thread;
            N->lchild = *pre;
        }
        if (!N->rchild)
            N->RTag = Thread;
        if (*pre && (*pre)->RTag == Thread)
            (*pre)->rchild = N;
        *pre = N;
    }
}


/*
函数名称: create_prev_iter_TTree
输入: TBiTree* root
输出: int (status) 0
说明: 前序递归创建二叉树，输入空格为空结点
*/
int create_prev_iter_TTree(TBiTree* root)
{
    char ch;
    scanf("%c", &ch);

    if (ch == ' ')
        *root = NULL;
    else
    {
        *root = init_TTree();
        (*root)->data = ch;
        create_prev_iter_TTree(&(*root)->lchild);
        create_prev_iter_TTree(&(*root)->rchild);

        (*root)->LTag = (*root)->lchild ? Link : Thread;
        (*root)->RTag = (*root)->rchild ? Link : Thread;
    }
    return 0;
}
