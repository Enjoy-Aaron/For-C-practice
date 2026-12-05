#include <iostream>
#include <cstdio>
#include <algorithm>
using namespace std;
const int MAXN = 110;

void solve(int dep, int n, int a[], int A[], bool vis[]) {
    if (dep == n) {
        for (int i=0; i<n; ++i) {
            printf("%d ",a[A[i]]);
        }
        printf("\n");
        return;
    }
    for (int i=0; i<n; ++i) {
        if (vis[i] == 1) continue;
        vis[i] = 1;
        A[dep] = i;
        solve(dep+1, n, a, A, vis);
        vis[i] = 0;
    }
    return;
}

int main() {
    int n,a[MAXN]={}, A[MAXN]={};
    bool vis[MAXN]={};
    scanf("%d",&n);
    for (int i=0; i<n; ++i) {
        scanf("%d",&a[i]);
    }
    sort(a, a+n);
    solve(0, n, a, A, vis);
    return 0;
}