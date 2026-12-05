// ============================================================================
//  index.h —— 线段树头文件（数据结构 + 数据结构自测）
//  ----------------------------------------------------------------------------
//  由项目目录下 index.cpp（课程设计报告《高级数据结构的学习与实现》附录代码）
//  改造而来：
//    1. 去掉 main() 入口（头文件不能包含入口函数，应用入口由引用本头文件的
//       应用代码负责）；
//    2. 全部数据结构与函数实现放入头文件，并声明为 inline，保证被多个 .cpp
//       同时包含时不会产生重复定义错误；
//    3. 新增自测函数 SegmentTreeTest()，把课程设计报告《三、调试分析》中的
//       4 个测试用例固化为可重复运行的自动比对测试，输出 PASS / FAIL。
//
//  本头文件包含两部分：
//  ① 线段树数据结构与全部功能函数（InitSegTree / BuildSegTree /
//     InsertSegTree / DeleteSegTree / QuerySegTree / AddRange / print）
//  ② 数据结构自测函数 SegmentTreeTest()
//
//  应用代码只需：
//      #include "index.h"
//  即可使用全部线段树接口，例如店铺营收统计应用。
// ============================================================================
#ifndef INDEX_H
#define INDEX_H

// 头文件
#include <iostream>
#include <cstdio>

// 状态声明
#define OK 1
#define ERROR 0
#define OVERFLOW -2
#define TRUE 1
#define FALSE 0
#define MAXSIZE 100         //原始数组最大长度（最多记录100天营收）
#define SEGTREE_SIZE 400    //线段树空间（4倍原始数组长度）
#define MAX(a, b) (a>b ? a:b)
#define MIN(a, b) (a<b ? a:b)
using namespace std;

// 变量声明
typedef int Status;     //函数状态类型
typedef int KeyType;    //关键字数据类型（营业额，单位：元）

// 线段树元素结构
typedef struct DataType {
    KeyType key;        //关键字，此处为当天营业额
    //InfoType otherInfo;  		//其他数据项
    //重载赋值运算
    DataType& operator=(const DataType& other_data) {
        if (this != &other_data) {
            this->key = other_data.key;
        }
        return *this;
    }
}DataType;

// 线段树数据结构
typedef struct SegmentTree {
    DataType data[MAXSIZE];         //原始数据数组（营收台账备份）
    DataType tree[SEGTREE_SIZE];    //线段树存储数组（各区间营收之和）
    int lazy[SEGTREE_SIZE];         //懒标记，记录往下传的补贴增量，0代表无标记
    int n;                          //有效元素个数（录入的天数）
}SegmentTree, *SegTree;

// 功能函数声明
Status InitSegTree(SegTree &T);                             //初始化线段树
Status BuildSegTree(SegTree &T, DataType arr[], int len);   //构建线段树
Status InsertSegTree(SegTree &T, int pos, DataType e);      //线段树单点更新（修正某天营业额）
Status DeleteSegTree(SegTree &T, int pos);                  //线段树元素删除，置0（作废异常日）
DataType QuerySegTree(SegTree &T, int l, int r);            //线段树区间求和查询（日期段总营收）
Status AddRange(SegTree &T, int l, int r, KeyType val);     //对区间内的所有元素进行加操作（统一加补贴）
void print(SegTree T);                                      //用于测试遍历原始数组（打印全部日营收）
void SegmentTreeTest();                                     //数据结构自测（报告测试用例1~4）
// 内部函数
void build(SegTree T, int node, int l, int r);              //线段树递归构建
void pushdown(SegTree T, int node, int l, int r);           //懒标记下传
void updateRange(SegTree T, int node, int l, int r, int ul, int ur, KeyType val);   //区间更新
void updatePoint(SegTree T, int node, int l, int r, int pos, KeyType val);          //单点更新
DataType queryRange(SegTree T, int node, int l, int r, int ql, int qr);             //区间求和查询

// ============================================================================
// 以下为线段树核心实现（与课程设计报告附录代码一致，仅加 inline 关键字
// 以便头文件被多个源文件包含时安全）
// ============================================================================

// 初始化线段树
inline Status InitSegTree(SegTree &T) {
    T = new SegmentTree;
    if (!T) return OVERFLOW;
    T->n = 0;   //有效元素个数初始化为0
    for (int i=0; i<SEGTREE_SIZE; ++i) {
        T->tree[i].key = 0;     //关键字初始化为0
        T->lazy[i] = 0;         //懒标记初始化为0
    }
    return OK;
}

// 递归构建线段树
inline void build(SegTree T, int node, int l, int r) {
    T->lazy[node] = 0;          //懒标记初始化为0
    if (l == r) {               //左界和右界重合，为叶子结点，赋值并返回
        T->tree[node] = T->data[l];
        return;
    }
    int mid = (l+r)/2;
    build(T, node*2, l, mid);       //递归处理左子树
    build(T, node*2+1, mid+1, r);   //递归处理右子树
    T->tree[node].key = T->tree[node*2].key + T->tree[node*2+1].key;    //父节点为左右子树相加
}

//懒标记下传函数
inline void pushdown(SegTree T, int node, int l, int r)
{
    if(T->lazy[node] == 0) return;  //无标记直接返回
    int mid = (l + r) / 2;
    int left = node*2;              //记录左孩子下标
    int right = node*2 + 1;         //记录右孩子下标

    //左孩子更新
    T->tree[left].key += T->lazy[node] * (mid - l + 1); //左孩子关键字更新
    T->lazy[left] += T->lazy[node]; //懒标记下传

    //右孩子更新
    T->tree[right].key += T->lazy[node] * (r - mid);    //右孩子关键字更新
    T->lazy[right] += T->lazy[node];//懒标记下传

    //清除当前节点懒标记
    T->lazy[node] = 0;
}

//区间 [ul,ur] 每个元素增加val（活动期间每天加补贴）
inline void updateRange(SegTree T, int node, int l, int r, int ul, int ur, KeyType val)
{
    if(ur < l || r < ul) return;
    if(ul <= l && r <= ur){   //区间 [ul,ur] 完全包含 [l,r]
        T->tree[node].key += val * (r - l + 1);
        T->lazy[node] += val;
        return;
    }
    pushdown(T, node, l, r);  //访问子节点前，先下传标记
    int mid = (l + r)/2;
    updateRange(T, node*2, l, mid, ul, ur, val);
    updateRange(T, node*2+1, mid+1, r, ul, ur, val);
    T->tree[node].key = T->tree[node*2].key + T->tree[node*2+1].key;
}

//单点更新（修正某天营业额）
inline void updatePoint(SegTree T, int node, int l, int r, int pos, KeyType val)
{
    if(l == r){
        T->tree[node].key = val;
        return;
    }
    pushdown(T, node, l, r);    //访问子节点前需要先下传标记
    int mid = (l + r)/2;
    if(pos <= mid)
        updatePoint(T, node*2, l, mid, pos, val);       //更新左子树
    else
        updatePoint(T, node*2+1, mid+1, r, pos, val);   //更新右子树
    T->tree[node].key = T->tree[node*2].key + T->tree[node*2+1].key;    //更新该节点
}

//遍历原始数组（逐个单点查询，读出含补贴后的真实营收）
inline void print(SegTree T) {
    for (int i=0; i<T->n; ++i) {
        DataType tmp = QuerySegTree(T,i,i);
        printf("%d ", tmp.key);
    }
    printf("\n");
}

//区间查询求和
inline DataType queryRange(SegTree T, int node, int l, int r, int ql, int qr)
{
    DataType res;
    res.key = 0;
    if(qr < l || r < ql){
        res.key = 0;
        return res;
    }
    if(ql <= l && r <= qr){     //查询区间完全包含 [l,r]
        return T->tree[node];
    }
    pushdown(T, node, l, r);
    int mid = (l + r)/2;
    DataType leftRes = queryRange(T, node*2, l, mid, ql, qr);       //左子树求和
    DataType rightRes = queryRange(T, node*2+1, mid+1, r, ql, qr);  //右子树求和
    res.key = leftRes.key + rightRes.key;       //求和结果
    return res;
}

// 对外接口
inline Status BuildSegTree(SegTree &T, DataType arr[], int len) {  //构建线段树（录入营收）
    if (len<0 || len>MAXSIZE) return ERROR;
    T->n = len;
    for (int i=0; i<len; ++i) {
        T->data[i] = arr[i];
    }
    build(T, 1, 0, len-1);
    return OK;
}

inline Status InsertSegTree(SegTree &T, int pos, DataType e)       //线段树单点更新（修正某天营业额）
{
    if(pos<0 || pos >= T->n) return ERROR;
    updatePoint(T,1,0,T->n-1,pos,e.key);
    return OK;
}

inline Status DeleteSegTree(SegTree &T, int pos)                   //线段树元素删除，置0（作废异常日）
{
    if(pos<0 || pos >= T->n) return ERROR;
    DataType zero;
    zero.key = 0;
    updatePoint(T,1,0,T->n-1,pos,zero.key);
    return OK;
}

inline DataType QuerySegTree(SegTree &T, int l, int r)             //线段树求和查询（日期段总营收）
{
    return queryRange(T,1,0,T->n-1,l,r);
}

inline Status AddRange(SegTree &T, int l, int r, KeyType val)      //线段树区间修改（活动期间统一加补贴）
{
    if(l<0||r>=T->n||l>r) return ERROR;
    updateRange(T,1,0,T->n-1,l,r,val);
    return OK;
}

// ============================================================================
// 数据结构自测：运行课程设计报告《三、调试分析》中的 4 个测试用例，
// 逐项比对预期结果并输出 PASS / FAIL。
// ============================================================================
inline void SegmentTreeTest() {
    int passCnt = 0, failCnt = 0;
    printf("\n================== 线段树自测（报告测试用例1~4） ==================\n");

    // ---- 测试用例1：基础功能测试 ----
    // 构建 [1 2 3 4 5]；查询[0,4]总和=15；下标2改10 → [1 2 10 4 5]；
    // 区间[1,3]每个+2 → [1 4 12 6 5]；删除下标2(置0) → [1 4 0 6 5]；查询总和=16
    {
        SegTree T;
        InitSegTree(T);
        DataType arr[5];
        int init[5] = {1, 2, 3, 4, 5};
        for (int i = 0; i < 5; ++i) arr[i].key = init[i];
        BuildSegTree(T, arr, 5);

        int ok = (QuerySegTree(T, 0, 4).key == 15);     // 初始总和15
        DataType e;
        e.key = 10;
        InsertSegTree(T, 2, e);          // [1 2 10 4 5]
        AddRange(T, 1, 3, 2);            // [1 4 12 6 5]
        DeleteSegTree(T, 2);             // [1 4 0 6 5]
        ok = ok && (QuerySegTree(T, 0, 4).key == 16);   // 最终总和16

        printf("用例1 基础功能（改/加/删后数组）：");
        print(T);
        printf("        预期 [1 4 0 6 5]，总和16：%s\n", ok ? "[PASS]" : "[FAIL]");
        ok ? ++passCnt : ++failCnt;
        delete T;
    }

    // ---- 测试用例2：边界区间更新 ----
    // 构建 [10 20 30 40]；整段区间[0,3]全部+5 → [15 25 35 45]；查询[0,3]总和=120
    {
        SegTree T;
        InitSegTree(T);
        DataType arr[4];
        int init[4] = {10, 20, 30, 40};
        for (int i = 0; i < 4; ++i) arr[i].key = init[i];
        BuildSegTree(T, arr, 4);

        AddRange(T, 0, 3, 5);            // 覆盖整棵树的边界区间更新
        int ok = (QuerySegTree(T, 0, 3).key == 120);

        printf("用例2 边界区间更新后数组：");
        print(T);
        printf("        预期 [15 25 35 45]，总和120：%s\n", ok ? "[PASS]" : "[FAIL]");
        ok ? ++passCnt : ++failCnt;
        delete T;
    }

    // ---- 测试用例3：删除边界下标、越界测试 ----
    // 构建 [2 4 6]；删0 → [0 4 6]；删2 → [0 4 0]；删100越界返回ERROR，无变化
    {
        SegTree T;
        InitSegTree(T);
        DataType arr[3];
        int init[3] = {2, 4, 6};
        for (int i = 0; i < 3; ++i) arr[i].key = init[i];
        BuildSegTree(T, arr, 3);

        DeleteSegTree(T, 0);             // [0 4 6]
        DeleteSegTree(T, 2);             // [0 4 0]
        Status s1 = DeleteSegTree(T, 100);   // 越界删除，应返回ERROR
        DataType e;
        e.key = 7;
        Status s2 = InsertSegTree(T, 100, e); // 越界修改，应返回ERROR
        Status s3 = AddRange(T, -1, 2, 1);    // 非法左界，应返回ERROR
        int ok = (s1 == ERROR && s2 == ERROR && s3 == ERROR)
              && (QuerySegTree(T, 0, 2).key == 4);   // 越界操作后数据不变，总和仍为4

        printf("用例3 删除边界与越界（删0、删2后数组）：");
        print(T);
        printf("        预期 [0 4 0]，越界操作返回ERROR：%s\n", ok ? "[PASS]" : "[FAIL]");
        ok ? ++passCnt : ++failCnt;
        delete T;
    }

    // ---- 测试用例4：多次区间更新叠加懒标记 ----
    // 构建 [1 1 1 1 1 1]；[0,2]加3 → [4 4 4 1 1 1]；[2,5]加2 → [4 4 6 3 3 3]；
    // 查询[0,5]总和=23（两次区间更新在区间[2,2]处叠加：1+3+2=6）
    {
        SegTree T;
        InitSegTree(T);
        DataType arr[6];
        int init[6] = {1, 1, 1, 1, 1, 1};
        for (int i = 0; i < 6; ++i) arr[i].key = init[i];
        BuildSegTree(T, arr, 6);

        AddRange(T, 0, 2, 3);            // [4 4 4 1 1 1]
        AddRange(T, 2, 5, 2);            // [4 4 6 3 3 3]
        int ok = (QuerySegTree(T, 0, 5).key == 23);

        printf("用例4 多次区间更新叠加懒标记后数组：");
        print(T);
        printf("        预期 [4 4 6 3 3 3]，总和23：%s\n", ok ? "[PASS]" : "[FAIL]");
        ok ? ++passCnt : ++failCnt;
        delete T;
    }

    printf("==================================================================\n");
    printf("自测完成：通过 %d 个用例，失败 %d 个用例。\n", passCnt, failCnt);
    printf("==================================================================\n");
}

#endif  // INDEX_H
