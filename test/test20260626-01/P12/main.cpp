#include <iostream>
#include <cstdio>
using namespace std;
const int MAXN = 1e6+10;
int a[MAXN];

int main() {
    int n;
    scanf("%d",&n);
    for (int i=1; i<=n; ++i) {
        scanf("%d",&a[i]);
    }
    int m;
    scanf("%d",&m);
    for (int i=0; i<m; ++i) {
        int tmp;
        scanf("%d",&tmp);
        int j;
        for (j=n; j>0 && a[j]>tmp; j--) {
            a[j+1] = a[j];
        }
        a[j+1] = tmp;
        n++;
        if (n%2==0) {
            if ((a[n/2]+a[n/2+1])%2==1) {
                double ans = 1.0*(a[n/2] + a[n/2+1])/2;
                printf("%.1lf\n", ans);
            }
            else {
                int ans = (a[n/2] + a[n/2+1])/2;
                printf("%d\n",ans);
            }
        }
        else {
            int ans = a[n/2+1];
            printf("%d\n",ans);
        }
    }
    return 0;
}