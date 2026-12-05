#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;
typedef long long ll;

int main() {
    ll n;
    char a[50]={};
    while (scanf("%lld",&n)==1 && n!=0) {
        for (ll y = 1; y<=98765; ++y) {
            ll x = n*y;
            sprintf(a, "%05lld%05lld", x, y);
            if (strlen(a) > 10) break;
            bool flag = 1;
            bool vis[256] = {};
            for (int i=0; i<10; ++i) {
                if (a[i]=='0') continue;
                if (vis[a[i]]==1) {
                    flag = 0;
                    break;
                }
                vis[a[i]]=1;
            }
            if (flag) {
                printf("%05lld/%05lld=%lld\n",x,y,n);
            }
        }
        printf("\n");
    }
    return 0;
}