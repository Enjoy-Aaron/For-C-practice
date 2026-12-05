#include <iostream>
#include <cstdio>
using namespace std;
typedef long long ll;

ll gcd(ll a, ll b) {
    if (a==0) return b;
    if (b==0) return a;
    ll n = a%b;
    while (n) {
        a = b;
        b = n;
        n = a % b;
    }
    return b;
}

int main() {
    int T;
    ll x, y;
    scanf("%d",&T);
    while (T--) {
        scanf("%lld%lld",&x,&y);
        ll res = x*y / gcd(x,y);
        printf("%lld\n",res);
    }
    printf("group 1 done\n");
    while (scanf("%lld%lld",&x,&y)==2 && !(x==0 && y==0)) {
        ll res = x*y / gcd(x,y);
        printf("%lld\n",res);
    }
    printf("group 2 done\n");
    while (scanf("%lld%lld",&x,&y)==2) {
        ll res = x*y / gcd(x,y);
        printf("%lld\n",res);
    }
    printf("group 3 done\n");
    return 0;
}