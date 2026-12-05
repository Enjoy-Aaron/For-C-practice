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
// 日期段输入采用"第1天~第N天"，内部线段树下标为 0~n-1，对齐线段树下标，返回下标 d-1；非法返回 -1
int dayToIndex(int d, int n) {
    if (d < 1 || d > n) return -1;
    return d - 1;
}

// 显示某天的营业额（单点查询），用于菜单项即时回显
int getDayRevenue(SegTree T, int day) {         //day为第几天
    int idx = dayToIndex(day, T->n);            //换算成线段树对应的下标
    if (idx < 0) return -1;                     //下标越界
    return QuerySegTree(T, idx, idx).key;       //查询某一天的数据
}

// 输出一条分隔线
void line() {
    printf("------------------------------------------------------------\n");
}

// 主菜单
void menu() {
    printf("\n=================== 店铺营收统计（线段树应用） ===================\n");
    printf("  1  录入营收数据（第1天~第N天的营业额）\n");
    printf("  2  修正某天营业额\n");
    printf("  3  活动期间统一加补贴或扣减\n");
    printf("  4  查询某日期段总营收、日均营收\n");
    printf("  5  作废异常日记录\n");
    printf("  6  打印全部日营收\n");
    printf("  0  退出\n");
    printf("================================================================\n");
    printf("请输入操作编号：");
}

// 主函数
int main() {
    // 初始化线段树
    SegTree st;
    InitSegTree(st);

    int choice;
    while (1) {
        menu();
        scanf("%d", &choice);
        if (choice == 0) {      //退出
            printf("程序结束，再见！\n");
            break;
        }
        switch (choice) {
            case 1: {
                // 录入营收数据并构建线段树
                DataType arr[MAXSIZE] = {};
                printf("录入营收数据\n");
                printf("请输入营收天数 N（1~%d）：", MAXSIZE);
                int n;
                scanf("%d", &n);
                if (n < 1 || n > MAXSIZE) {
                    printf("天数非法，应为 1~%d！\n", MAXSIZE);
                    break;
                }
                printf("请依次输入第1天~第%d天的营业额（空格分隔）：", n);
                for (int i = 0; i < n; ++i) {
                    scanf("%d", &arr[i].key);
                }
                BuildSegTree(st, arr, n);   //构建线段树
                line();                     //输出一条分割线
                printf("营收数据录入成功！当前第1~%d天营收：", n);
                print(st);                  //打印所有日营收
                break;
            }
            case 2: {
                // 修正某天营业额（单点更新）
                if (st->n == 0) { printf("请先执行操作1录入营收数据！\n"); break; }
                printf("修正某天营业额\n");
                printf("请输入要修正的天号（第1天~第%d天）：", st->n);
                int day, val;
                scanf("%d", &day);
                int idx = dayToIndex(day, st->n);
                if (idx < 0) {
                    printf("天号越界！应为 1~%d\n", st->n);
                    break;
                }
                printf("该天原营业额为：%d 元\n", getDayRevenue(st, day));  //单点查询，回显修改前营业额
                printf("请输入修正后的营业额（元）：");
                scanf("%d", &val);
                DataType e;
                e.key = val;
                if (InsertSegTree(st, idx, e) == OK) {      //单点更新
                    line();                                 //分割线
                    printf("修正成功！第%d天营业额修正为 %d 元\n", day, val);
                } else {
                    printf("修正失败！\n");
                }
                break;
            }
            case 3: {
                // 活动期间统一加补贴（区间更新）
                if (st->n == 0) { printf("请先执行操作1录入营收数据！\n"); break; }
                printf("活动期间统一加补贴或扣减\n");
                printf("请输入补贴活动覆盖的日期段（第l天~第r天，1<=l<=r<=%d）：", st->n);
                int l, r, val;
                scanf("%d%d", &l, &r);
                if (l > r) { int t = l; l = r; r = t; }   // 逆序区间自动修正，保证l<=r
                int il = dayToIndex(l, st->n), ir = dayToIndex(r, st->n);   //对齐线段树下标
                if (il < 0 || ir < 0) {
                    printf("日期段越界！应为 1~%d\n", st->n);
                    break;
                }
                printf("请输入每天补贴金额（元，负值表示扣减）：");
                scanf("%d", &val);
                if (AddRange(st, il, ir, val) == OK) {      //区间更新
                    line();
                    printf("补贴发放成功！第%d天~第%d天每天%s %d 元\n",
                           l, r, (val >= 0 ? "补贴" : "扣减"), (val >= 0 ? val : -val));
                    printf("当前日期段内各天营收：");
                    for (int d = l; d <= r; ++d)
                        printf("第%d天=%d  ", d, getDayRevenue(st, d));     //单点查询，从l~r遍历
                    printf("\n");
                } else {
                    printf("补贴发放失败！\n");
                }
                break;
            }
            case 4: {
                // 某日期段总营收、日均营收（区间求和）
                if (st->n == 0) { printf("请先执行操作1录入营收数据！\n"); break; }
                printf("查询日期段营收统计\n");
                printf("请输入查询日期段（第l天~第r天，1<=l<=r<=%d）：", st->n);
                int l, r;
                scanf("%d%d", &l, &r);
                if (l > r) { int t = l; l = r; r = t; }   // 逆序区间自动修正
                int il = dayToIndex(l, st->n), ir = dayToIndex(r, st->n);
                if (il < 0 || ir < 0) {
                    printf("日期段越界！应为 1~%d\n", st->n);
                    break;
                }
                int days = r - l + 1;                       // 区间天数
                DataType res = QuerySegTree(st, il, ir);    // 区间求和
                double avg = (double)res.key / days;        // 日均营收
                line();
                printf("第%d天~第%d天（共%d天）\n", l, r, days);
                printf("  总营收：%d 元\n", res.key);
                printf("  日均营收：%.2f 元/天\n", avg);
                break;
            }
            case 5: {
                // 作废异常日记录（置0）
                if (st->n == 0) { printf("请先执行操作1录入营收数据！\n"); break; }
                printf("作废异常日记录\n");
                printf("请输入要作废的天号（第1天~第%d天）：", st->n);
                int day;
                scanf("%d", &day);
                int idx = dayToIndex(day, st->n);       //对齐线段树下标
                if (idx < 0) {
                    printf("天号越界！应为 1~%d\n", st->n);
                    break;
                }
                printf("该天原营业额为：%d 元，确认作废（置0）？(1=是 0=否)：", getDayRevenue(st, day));    //单点查询
                int confirm;
                scanf("%d", &confirm);
                if (confirm != 1) {
                    printf("已取消作废。\n");
                    break;
                }
                if (DeleteSegTree(st, idx) == OK) {     //逻辑删除（置0）
                    line();
                    printf("作废成功！第%d天记录已置0\n", day);
                } else {
                    printf("作废失败！\n");
                }
                break;
            }
            case 6: {
                // 打印全部日营收（逐个单点查询）
                if (st->n == 0) { printf("请先执行操作1录入营收数据！\n"); break; }
                printf("全部日营收：");
                print(st);
                break;
            }
            default:
                printf("输入不合法，请重新输入！\n");
                break;
        }
    }
    return 0;
}
