// 头文件
#include <iostream>
#include <cstdio>

// 状态声明
#define OK 1
#define ERROR 0
#define OVERFLOW -2
#define TRUE 1
#define FALSE 0
#define MAXSIZE 100         //原始数组最大长度
#define SEGTREE_SIZE 400    //线段树空间（4倍原始数组长度）
#define MAX(a, b) (a>b ? a:b)
#define MIN(a, b) (a<b ? a:b)
using namespace std;

// 变量声明
typedef int Status;     //函数状态类型
typedef int KeyType;    //关键字数据类型

// 线段树元素结构
typedef struct DataType {
    KeyType key;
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
    DataType data[MAXSIZE];         //原始数据数组
    DataType tree[SEGTREE_SIZE];    //线段树存储数组
    int lazy[SEGTREE_SIZE];         //懒标记，记录往下传的增量，0代表无标记
    int n;                          //有效元素个数
}SegmentTree, *SegTree;

// 功能函数声明
Status InitSegTree(SegTree &T);                             //初始化线段树
Status BuildSegTree(SegTree &T, DataType arr[], int len);   //构建线段树
Status InsertSegTree(SegTree &T, int pos, DataType e);      //线段树单点更新
Status DeleteSegTree(SegTree &T, int pos);                  //线段树元素删除，置0
DataType QuerySegTree(SegTree &T, int l, int r);            //线段树区间求和查询统计
Status AddRange(SegTree &T, int l, int r, KeyType val);     //对区间内的所有元素进行加操作
void print(SegTree T);                                      //用于测试遍历原始数组
// 内部函数
void build(SegTree T, int node, int l, int r);              //线段树递归构建
void pushdown(SegTree T, int node, int l, int r);           //懒标记下传
void updateRange(SegTree T, int node, int l, int r, int ul, int ur, KeyType val);   //区间更新
void updatePoint(SegTree T, int node, int l, int r, int pos, KeyType val);          //单点更新
DataType queryRange(SegTree T, int node, int l, int r, int ql, int qr);             //区间求和查询

// 主函数
int main() {
    // 初始化线段树
    SegTree st;
    InitSegTree(st);
    
    int choice;
    while (1) {
        printf("1 构建线段树\n2 线段树求和\n3 单点修改\n4 区间修改\n5 删除元素\n6 遍历原始数组\n0 退出\n");
        scanf("%d", &choice);
        if (choice == 0) break;
        switch (choice) {
            case 1: {
                // 构建原始数组
                DataType arr[MAXSIZE]={};
                printf("构建原始数组\n");
                printf("请输入数组元素个数：");
                int n;
                scanf("%d", &n);
                printf("请依次输入数组元素：");
                for (int i=0; i<n; ++i) {
                    scanf("%d", &arr[i]);
                }
                
                // 构建线段树
                BuildSegTree(st, arr, n);

                printf("构建成功！\n");
                break;
            }
            case 2: {
                //线段树查询
                printf("请输入查询区间：");
                int ql, qr;
                scanf("%d%d", &ql, &qr);
                DataType res = QuerySegTree(st, ql, qr);
                printf("%d~%d总和：%d\n", ql, qr, res.key);
                break;
            }
            case 3: {
                //单点修改
                printf("请输入修改元素下标：");
                int pos;
                scanf("%d", &pos);
                printf("请输入修改后的元素关键字：");
                DataType ins;
                scanf("%d", &ins.key);
                InsertSegTree(st, pos, ins);
                printf("修改成功！\n");
                break;
            }
            case 4: {
                printf("请输入修改区间：");
                int ul, ur;
                scanf("%d%d", &ul, &ur);
                printf("请输入区间内元素增量：");
                int val;
                scanf("%d", &val);
                AddRange(st, ul, ur, val);
                printf("修改成功！\n");
                break;
            }
            case 5: {
                printf("请输入删除元素下标：");
                int pos;
                scanf("%d", &pos);
                DeleteSegTree(st, pos);
                break;
            }
            case 6: {
                printf("遍历原始数组：");
                print(st);
                break;
            }
            default:
                printf("输入不合法\n");
                break;
        }
    }
    return 0;
}

// 初始化线段树
Status InitSegTree(SegTree &T) {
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
void build(SegTree T, int node, int l, int r) {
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
void pushdown(SegTree T, int node, int l, int r)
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

//区间 [ul,ur] 每个元素增加val
void updateRange(SegTree T, int node, int l, int r, int ul, int ur, KeyType val)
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

//单点更新
void updatePoint(SegTree T, int node, int l, int r, int pos, KeyType val)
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

//遍历原始数组
void print(SegTree T) {
    for (int i=0; i<T->n; ++i) {
        DataType tmp = QuerySegTree(T,i,i);
        printf("%d ", tmp.key);
    }
    printf("\n");
}

//区间查询求和
DataType queryRange(SegTree T, int node, int l, int r, int ql, int qr)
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
Status BuildSegTree(SegTree &T, DataType arr[], int len) {  //构建线段树
    if (len<0 || len>MAXSIZE) return ERROR;
    T->n = len;
    for (int i=0; i<len; ++i) {
        T->data[i] = arr[i];
    }
    build(T, 1, 0, len-1);
    return OK;
}

Status InsertSegTree(SegTree &T, int pos, DataType e)       //线段树单点更新
{
    if(pos<0 || pos >= T->n) return ERROR;
    updatePoint(T,1,0,T->n-1,pos,e.key);
    return OK;
}

Status DeleteSegTree(SegTree &T, int pos)                   //线段树元素删除，置0
{
    if(pos<0 || pos >= T->n) return ERROR;
    DataType zero;
    zero.key = 0;
    updatePoint(T,1,0,T->n-1,pos,zero.key);
    return OK;
}

DataType QuerySegTree(SegTree &T, int l, int r)             //线段树求和查询
{
    return queryRange(T,1,0,T->n-1,l,r);
}

Status AddRange(SegTree &T, int l, int r, KeyType val)      //线段树区间修改
{
    if(l<0||r>=T->n||l>r) return ERROR;
    updateRange(T,1,0,T->n-1,l,r,val);
    return OK;
}