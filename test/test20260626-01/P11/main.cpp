#include <iostream>
#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
const int MAXN = 110;
int n,k,a[MAXN],A[MAXN],flag,vis[MAXN];

void solve(int dep) {
    if (flag==1) return;
    if (dep == n) {
        ll res = 0;
        for (int i=0; i<n; ++i) {
            res = (res<<3) + (res<<1) + a[A[i]];
        }
        if (res % k == 0) {
            printf("%lld\n",res);
            flag=1;
        }
        return;
    }
    for (int i=0; i<n; ++i) {
        if (n>1 && dep==0 && a[i]==0) continue;
        if (vis[i]==1) continue;
        vis[i] = 1;
        A[dep] = i;
        solve(dep+1);
        vis[i] = 0;
    }
    return;
}

int main() {
    scanf("%d%d",&n,&k);
    for (int i=0; i<n; ++i) {
        scanf("%d",&a[i]);
    }
    sort(a, a+n);
    solve(0);
    if (flag==0) {
        printf("-1\n");
    }
    return 0;
}