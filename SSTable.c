#include <stdio.h>

// 顺序键值表
typedef int KeyType;
typedef int ValType;
typedef struct {
    KeyType key;
    ValType val;
} Elem; // 元素
typedef struct {
    Elem* elems; // 0号哨兵
    int len;
} SSTable, *pSST; // 表头

/****************************
    查找
****************************/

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

/****************************
    排序
****************************/

/*
函数名称: insert_sort
输入: pSST pT
说明: 直接插入排序
*/
void insert_sort(pSST pT)
{
    if (pT->len < 2)
        return;

    for (int i = 2; i <= pT->len; i++)
        if (pT->elems[i].key < pT->elems[i - 1].key)
        {
            pT->elems[0] = pT->elems[i]; // 哨兵

            int j;
            for (j = i - 1; pT->elems[0].key < pT->elems[j].key; j--)
                pT->elems[j + 1] = pT->elems[j];
            pT->elems[j + 1] = pT->elems[0];
        }
}

/*
函数名称: bin_insert_sort
输入: pSST pT
说明: 折半插入排序
*/
void bin_insert_sort(pSST pT)
{
    if (pT->len < 2)
        return;

    for (int i = 2; i <= pT->len; i++)
    {
        pT->elems[0] = pT->elems[i];
        int l = 1, h = i - 1;

        while (l <= h)
        {
            int m = (l + h) / 2;
            if (pT->elems[0].key < pT->elems[m].key)
                h = m - 1;
            else
                l = m + 1;
        }

        for (int j = i - 1; j >= h + 1; j--)
            pT->elems[j + 1] = pT->elems[j];
        pT->elems[h + 1] = pT->elems[0];
    }
}

/*
函数名称: shell_sort
输入: pSST pT, const int delta[], const int t
说明: 希尔排序，delta为gap集合，t为gap个数
*/
void shell_sort(pSST pT, const int delta[], const int t)
{
    for (int k = 0; k < t; k++)
    {
        int gap = delta[k];
        if (gap >= pT->len)
            return;
        
        for (int i = gap + 1; i <= pT->len; i++)
            if (pT->elems[i].key < pT->elems[i - gap].key)
            {
                pT->elems[0] = pT->elems[i];

                int j;
                for (j = i - gap; j > 0 && pT->elems[0].key < pT->elems[j].key; j -= gap)
                    pT->elems[j + gap] = pT->elems[j];
                pT->elems[j + gap] = pT->elems[0];
            }
    }
}

/*
函数名称: bubble_sort
输入: pSST pT
说明: 冒泡排序（1号起始）
*/
void bubble_sort(pSST pT)
{
    if (pT->len < 2)
        return;

    for (int i = 1; i < pT->len; i++)
    {
        int swapped = 0;
        for (int j = 1; j < pT->len - i + 1; j++)
        {
            if (pT->elems[j + 1].key < pT->elems[j].key)
            {
                Elem tmp = pT->elems[j + 1];
                pT->elems[j + 1] = pT->elems[j];
                pT->elems[j] = tmp;

                swapped = 1;
            }
        }

        if (!swapped)
            break;
    }
}

/*
函数名称: quick_sort_partition
输入: pSST pT, int l, int h
输出: int pivotloc
说明: 单次快速排序
*/
int quick_sort_partition(pSST pT, int l, int h)
{
    pT->elems[0] = pT->elems[l];
    int pivotkey = pT->elems[l].key;

    while (l < h)
    {
        while (l < h && pT->elems[h].key >= pivotkey)
            h--;
        pT->elems[l] = pT->elems[h];

        while (l < h && pT->elems[l].key <= pivotkey)
            l++;
        pT->elems[h] = pT->elems[l];
    }
    pT->elems[l] = pT->elems[0];

    return l;
}

/*
函数名称: quick_sort_rec
输入: pSST pT, int l, int h
说明: 快速排序主体
*/
void quick_sort_rec(pSST pT, int l, int h)
{
    if (l < h)
    {
        int pivotloc = quick_sort_partition(pT, l, h);
        quick_sort_rec(pT, l, pivotloc - 1);
        quick_sort_rec(pT, pivotloc + 1, h);
    }
}

/*
函数名称: quick_sort
输入: pSST pT
说明: 快速排序调用
*/
void quick_sort(pSST pT)
{
    quick_sort_rec(pT, 1, pT->len);
}

/*
函数名称: select_sort
输入: pSST pT
说明: 简单选择排序
*/
void select_sort(pSST pT)
{
    for (int i = 0; i < pT->len; i++)
    {
        int k = i;
        for (int j = i + 1; j < pT->len; j++)
            if (pT->elems[k].key > pT->elems[j].key)
                k = j;
        
        if (i != k)
        {
            Elem tmp = pT->elems[i];
            pT->elems[i] = pT->elems[k];
            pT->elems[k] = tmp;
        }
    }
}

/*
函数名称: heap_adj
输入: pSST pH, int s, const int m
说明: 堆调整算法(大顶)
*/
void heap_adj(pSST pH, int s, const int m)
{
    Elem rc = pH->elems[s];
    for (int i = 2 * s; i <= m; i *= 2)
    {
        if (i < m && pH->elems[i].key < pH->elems[i + 1].key)
            i++;
        if (rc.key <= pH->elems[i].key)
            break;
        pH->elems[s] = pH->elems[i];
        s = i;
    }

    pH->elems[s] = rc;
}

/*
函数名称: heap_sort
输入: pSST pT
说明: 堆排序
*/
void heap_sort(pSST pT)
{
    for (int i = pT->len/2; i > 0; i--)
        heap_adj(pT, i, pT->len);
    
    for (int i = pT->len; i > 1; i--)
    {
        Elem tmp = pT->elems[1];
        pT->elems[1] = pT->elems[i];
        pT->elems[i] = tmp;

        heap_adj(pT, 1, i - 1);
    }   
}

/*
函数名称: merge_sort_merge
输入: pSST pT, pSST ptmp, int l, int r
说明: 归并排序归并
*/
void merge_sort_merge(pSST pT, pSST ptmp, int l, int r)
{
    int m = (l + r) / 2, k = l;
    int i, j;
    for (int i = l, j = m + 1; i <= m && j < r; k++)
    {
        if (pT->elems[i].key < pT->elems[j].key)
            ptmp->elems[k] = pT->elems[i++];
        else
            ptmp->elems[k] = pT->elems[i++];
    }

    while (i <= m)
        ptmp->elems[k++] = pT->elems[i++];
    while (j < r)
        ptmp->elems[k++] = pT->elems[j++];
}

/*
函数名称: merge_sort_rec
输入: pSST pT, pSST ptmp, int l, int r
说明: 归并排序主体
*/
void merge_sort_rec(pSST pT, pSST ptmp, int l, int r)
{
    if (r - l >= 1)
        return;
    
    int m = (l + r) / 2;
    merge_sort_rec(pT, ptmp, l, m);
    merge_sort_rec(pT, ptmp, m + 1, r);
    merge_sort_merge(pT, ptmp, l, r);
}

/*
函数名称: merge_sort
输入: pSST pT
说明: 归并排序调用
*/
void merge_sort(pSST pT)
{
    SSTable tmp;
    tmp.elems = (Elem*)calloc(sizeof(Elem), pT->len);

    merge_sort_rec(pT, &tmp, 0, pT->len);
}
