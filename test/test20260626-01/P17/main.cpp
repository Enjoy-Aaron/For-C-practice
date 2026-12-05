#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;
const int MAXN = 110;
typedef long long ll;
ll ans;
int m,x,y,A[MAXN][3];

void dfs(int row) {
    if (row>m) {
        ans++;
        return;
    }
    for (int col=1; col<=m; ++col) {
        if (A[col][0]==1 || A[row+col][1]==1 || A[row-col+m][2]==1) continue;
        if (row==x  && col==y) continue;
        A[col][0] = A[row+col][1] = A[row-col+m][2] = 1;
        dfs(row+1);
        A[col][0] = A[row+col][1] = A[row-col+m][2] = 0;
    }
    return;
}

int main() {
    int T;
    scanf("%d",&T);
    while (T--) {
        scanf("%d%d%d",&m,&x,&y);
        ans=0;
        dfs(1);
        printf("%lld\n",ans);
    }
    return 0;
}