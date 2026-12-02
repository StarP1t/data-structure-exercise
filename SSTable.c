#include <stdio.h>

// 顺序表
typedef int KeyType;
typedef int ValType;
typedef struct {
    KeyType key;
    ValType val;
} Elem; // 元素
typedef struct {
    Elem* elems;
    int len;
} SSTable, *pSST; // 表头

/*
函数名称：search_seq
输入：pSST pT, const KeyType key
输出：int pos
说明：顺序查找，0号作为哨兵
*/
int search_seq(pSST pT, const KeyType key)
{
    pT->elems[0].key = key;
    int i;
    for (i = pT->len; pT->elems[i].key != key; i--)
        ;
    return i;
}

/*
函数名称：search_bin
输入：pSST pT, const KeyType key
输出：int pos
说明：二分查找，不存在返回0
*/
int search_bin(pSST pT, const KeyType key)
{
    int l = 1, h = pT->len, m;

    while (l <= h)
    {
        m = (l + h) / 2;
        if (pT->elems[m].key == key)
            return m;
        else if (pT->elems[m].key > key)
            h = m - 1;
        else
            l = m + 1;
    }

    return 0;
}

// 分块查找
#define BLOCK_NUM 5
typedef struct {
    KeyType keymax;
    int next;  // 下一组起始下标
} BLKnode, IT[BLOCK_NUM];

/*
函数名称：search_block_bin
输入：pSST pT, IT iT, const KeyType key
输出：int pos
说明：二分块查找，不存在返回0
*/
int search_block_bin(pSST pT, IT iT, const KeyType key)
{
    if (key > iT[BLOCK_NUM - 1].keymax)
        return 0;

    int l = 0, h = BLOCK_NUM - 1;
    
    // 块查找
    while (l <= h)
    {
        int m = (l + h) / 2;
        if (iT[m].keymax >= key)
            h = m - 1;
        else
            l = m + 1;
    }

    // 块内查找
    pT->elems[0].key = key;
    int i, p = (l != BLOCK_NUM - 1) ? iT[l + 1].next : pT->len + 1;
    for (i = iT[l].next; pT->elems[i % p].key != key; i++)
        ;

    return i % p;
}
