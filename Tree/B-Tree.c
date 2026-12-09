#include <stdlib.h>

// B树
#define m 3  // 阶数
typedef int KeyType;
typedef struct BTNode{
    int keynum; // <= m - 1 && >= m / 2 - 1
    KeyType key[m + 1]; // 0号弃用
    struct BTNode *parent;
    struct BTNode *ptr[m + 1];
    // Record *recptr[m + 1]
} BTNode, *BTree;

typedef struct {
    BTNode *pt;
    int index;
    int tag; // Bool
} Result;

/*
函数名称: search_BTree
输入: const BTree T, const KeyType key
输出: Result res
说明: 查找B数关键字K，返回结果
*/
Result search_BTree(const BTree T, const KeyType key)
{
    BTree p = T, q = NULL;
    int found = 0, index = 0;

    while (p != NULL && !found)
    {
        index = 0;
        while (index < p->keynum && key >= p->key[index + 1])
            index++;
        
        if (index > 0 && key == p->key[index])
            found = 1;
        else
        {
            q = p;
            p = p->ptr[index];
        }
    }

    Result res;
    res.index = index;
    res.tag = found;
    res.pt = found ? p : q;

    return res;
}
