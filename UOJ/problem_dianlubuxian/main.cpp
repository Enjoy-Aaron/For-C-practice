#include <iostream>
#include <cstdio>
#define MAX(a,b) (a>b? a:b)
using namespace std;
const int MAXN = 1e5+10;

int main() {
    int dp[MAXN], f[MAXN], pre[MAXN];
    int n;
    scanf("%d",&n);
    for (int i=1; i<=n;++i) {
        scanf("%d",&f[i]);
    }
    for (int i=1; i<=n; ++i) {
        dp[i]=1;    //初始化dp[]
        pre[i]=0;   //初始化pre[]
    }
    for (int i=1; i<=n; ++i) {
        for (int j=1; j<i; ++j) {
            if (f[j] < f[i]) {
                if (dp[j]+1 > dp[i]) {   //动态转移
                    dp[i] = dp[j]+1;
                    pre[i] = j;
                }
            }
        }
    }
    int maxn=1;
    for (int i=1; i<=n; ++i) {
        if (dp[i]>dp[maxn]) maxn=i;
    }
    int LIS[MAXN], cnt=0;  //LIS路径
    int idx=maxn;      //从最优位置开始遍历
    while (idx!=0) { //pre[i]为0时回溯结束
        LIS[cnt++] = idx;
        idx = pre[idx];
    }
    printf("%d\n",dp[maxn]);
    for (int i=cnt-1; i>=0; i--) {
        printf("%d ", f[LIS[i]]);
    }
    return 0;
}