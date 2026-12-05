#include <iostream>
#include <cstdio>
using namespace std;

bool solve(int n, int idx) {
    if (n==1 || n==2) return 0;
    if (n==3) return 1;
    if (idx%2==1) return solve((n+1)/2, (idx+1)/2);
    return solve(n/2, idx/2);
}

int main() {
    int n;
    while (scanf("%d",&n)==1 && n!=0) {
        int flag=0;
        for (int i=1; i<=n; ++i) {
            if (!solve(n,i)) {
                printf("%d\n",i);
                flag=1;
                break;
            }
        }
        if (!flag) printf("0\n");
    }
    return 0;
}