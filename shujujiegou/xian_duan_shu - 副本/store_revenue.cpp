// ============================================================================
//  店铺营收统计（线段树具体应用）
//  ----------------------------------------------------------------------------
//  应用背景：某店铺每日产生一笔营业额，按天记录，形成营收台账。
//  数据结构：线段树  ——  下标 = 第 i 天（界面按第1天~第N天显示，内部存为0基下标），
//                       值   = 当天营业额（元）。
//  ----------------------------------------------------------------------------
//  数据来源：线段树数据结构与自测函数统一放在头文件 index.h 中
//           （由项目目录下 index.cpp 改造而来，本文件只包含应用层与主函数）。
//
//  功能菜单（对应课程要求）：
//    ① 录入营收数据：输入天数 N 与每天营业额，构建线段树
//    ② 修正某天漏记/错记的营业额：单点更新（InsertSegTree）
//    ③ 活动期间统一加补贴：区间更新 + 懒标记（AddRange）
//    ④ 某日期段总营收、日均营收：区间求和查询（QuerySegTree）
//    ⑤ 作废异常日记录（置0）：逻辑删除（DeleteSegTree）
//    ⑥ 打印全部日营收：逐个单点查询（print，用于测试）
//    ⑦ 运行线段树自测：调用 index.h 中的 SegmentTreeTest()（报告测试用例1~4）
//    0 退出
// ============================================================================

// 引入线段树头文件（数据结构 + 自测函数）
#include "index.h"

// ----------------------------------------------------------------------------
// 店铺应用层辅助函数
// ----------------------------------------------------------------------------

// 界面提示：日期段输入采用"第1天~第N天"，内部线段树下标为 0~n-1，这里做一次换算
// 输入：用户输入的天号 d（1~n），返回内部下标 d-1；非法返回 -1
int dayToIndex(int d, int n) {
    if (d < 1 || d > n) return -1;
    return d - 1;
}

// 界面提示：显示某天的营业额（单点查询），用于菜单项即时回显
int getDayRevenue(SegTree T, int day) {          // day 为界面天号（1基）
    int idx = dayToIndex(day, T->n);
    if (idx < 0) return -1;
    return QuerySegTree(T, idx, idx).key;
}

// 输出一条分隔线
void line() {
    printf("------------------------------------------------------------\n");
}

// 主菜单
void menu() {
    printf("\n=================== 店铺营收统计（线段树应用） ===================\n");
    printf("  1  录入营收数据（第1天~第N天的营业额）\n");
    printf("  2  修正某天营业额（漏记/错记）\n");
    printf("  3  活动期间统一加补贴（可为负值=扣减）\n");
    printf("  4  查询某日期段总营收、日均营收\n");
    printf("  5  作废异常日记录（置0）\n");
    printf("  6  打印全部日营收\n");
    printf("  7  运行线段树自测（报告测试用例1~4）\n");
    printf("  0  退出\n");
    printf("================================================================\n");
    printf("请输入操作编号：");
}

// ============================================================================
// 主函数
// ============================================================================
int main() {
    // 初始化线段树
    SegTree st;
    InitSegTree(st);

    int choice;
    while (1) {
        menu();
        scanf("%d", &choice);
        if (choice == 0) {
            printf("程序结束，再见！\n");
            break;
        }
        switch (choice) {
            case 1: {
                // ① 录入营收数据（构建线段树）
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
                BuildSegTree(st, arr, n);
                line();
                printf("营收数据录入成功！当前第1~%d天营收：", n);
                print(st);
                break;
            }
            case 2: {
                // ② 修正某天漏记/错记的营业额（单点更新）
                if (st->n == 0) { printf("请先执行操作1录入营收数据！\n"); break; }
                printf("修正某天营业额（漏记/错记）\n");
                printf("请输入要修正的天号（第1天~第%d天）：", st->n);
                int day, val;
                scanf("%d", &day);
                int idx = dayToIndex(day, st->n);
                if (idx < 0) {
                    printf("天号越界！应为 1~%d\n", st->n);
                    break;
                }
                printf("该天原营业额为：%d 元\n", getDayRevenue(st, day));
                printf("请输入修正后的营业额（元）：");
                scanf("%d", &val);
                DataType e;
                e.key = val;
                if (InsertSegTree(st, idx, e) == OK) {
                    line();
                    printf("修正成功！第%d天营业额修正为 %d 元\n", day, val);
                } else {
                    printf("修正失败！\n");
                }
                break;
            }
            case 3: {
                // ③ 活动期间统一加补贴（区间更新 + 懒标记）
                if (st->n == 0) { printf("请先执行操作1录入营收数据！\n"); break; }
                printf("活动期间统一加补贴\n");
                printf("请输入补贴活动覆盖的日期段（第l天~第r天，1<=l<=r<=%d）：", st->n);
                int l, r, val;
                scanf("%d%d", &l, &r);
                if (l > r) { int t = l; l = r; r = t; }   // 逆序区间自动修正
                int il = dayToIndex(l, st->n), ir = dayToIndex(r, st->n);
                if (il < 0 || ir < 0) {
                    printf("日期段越界！应为 1~%d\n", st->n);
                    break;
                }
                printf("请输入每天补贴金额（元，负值表示扣减）：");
                scanf("%d", &val);
                if (AddRange(st, il, ir, val) == OK) {
                    line();
                    printf("补贴发放成功！第%d天~第%d天每天%s %d 元\n",
                           l, r, (val >= 0 ? "补贴" : "扣减"), (val >= 0 ? val : -val));
                    printf("当前日期段内各天营收：");
                    for (int d = l; d <= r; ++d)
                        printf("第%d天=%d  ", d, getDayRevenue(st, d));
                    printf("\n");
                } else {
                    printf("补贴发放失败！\n");
                }
                break;
            }
            case 4: {
                // ④ 某日期段总营收、日均营收（区间求和查询）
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
                // ⑤ 作废异常日记录（置0）
                if (st->n == 0) { printf("请先执行操作1录入营收数据！\n"); break; }
                printf("作废异常日记录（置0）\n");
                printf("请输入要作废的天号（第1天~第%d天）：", st->n);
                int day;
                scanf("%d", &day);
                int idx = dayToIndex(day, st->n);
                if (idx < 0) {
                    printf("天号越界！应为 1~%d\n", st->n);
                    break;
                }
                printf("该天原营业额为：%d 元，确认作废（置0）？(1=是 0=否)：", getDayRevenue(st, day));
                int confirm;
                scanf("%d", &confirm);
                if (confirm != 1) {
                    printf("已取消作废。\n");
                    break;
                }
                if (DeleteSegTree(st, idx) == OK) {
                    line();
                    printf("作废成功！第%d天记录已置0（逻辑删除，天数不变）\n", day);
                } else {
                    printf("作废失败！\n");
                }
                break;
            }
            case 6: {
                // ⑥ 打印全部日营收（逐个单点查询）
                if (st->n == 0) { printf("请先执行操作1录入营收数据！\n"); break; }
                printf("全部日营收：");
                print(st);
                break;
            }
            case 7: {
                // ⑦ 运行线段树自测（index.h 中的 SegmentTreeTest）
                SegmentTreeTest();
                break;
            }
            default:
                printf("输入不合法，请重新输入！\n");
                break;
        }
    }
    return 0;
}
