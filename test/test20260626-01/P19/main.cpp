#include <iostream>
#include <cstdio>
#include <map>
#include <algorithm>
using namespace std;
const int MAXN = 1e6+10;
int a[MAXN],n,cnt, A[MAXN];
map<int, int> vis;

void dfs(int dep) {
    if (dep == n) {
        for (int i=0; i<n;++i) {
            printf("%d ", a[A[i]]);
        }
        printf("\n");
        return;
    }
    for (int i=0; i<cnt; ++i) {
        if (vis[a[i]]==0) continue;
        if (dep>0 && a[i]%2==1 && a[A[dep-1]]%2 ==1) continue;
        vis[a[i]]--;
        A[dep] = i;
        dfs(dep+1);
        vis[a[i]]++;
    }
}

int main() {
    scanf("%d",&n);
    for (int i=0; i<n;++i) {
        int tmp;
        scanf("%d",&tmp);
        if (vis.find(tmp) == vis.end()) {
            vis[tmp] = 1;
            a[cnt++] = tmp;
        }
        else vis[tmp]++;
    }
    sort(a, a+cnt);
    dfs(0);
    return 0;
}