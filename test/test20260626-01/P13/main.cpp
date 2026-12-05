#include <iostream>
#include <cstdio>
using namespace std;
const int MAXN = 1e6+10;

bool solve(int n, int idx) {
    if (n==1 || n==2) return 0;
    if (n==3) return 1;
    if (idx%2==1) {
        return solve((n+1)/2, (idx+1)/2);
    }
    else return solve(n/2, idx/2);
}

int main() {
    int n, idx;
    while (scanf("%d%d",&n,&idx)==2 && n!=0 && idx!=0) {
        if (solve(n,idx)) {
            printf("Y\n");
        }
        else printf("N\n");
    }
    return 0;
}