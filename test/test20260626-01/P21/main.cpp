#include <iostream>
#include <cstdio>
using namespace std;
typedef long long ll;

ll H(ll n) {
    ll res = 0;
    ll l = 1;
    while (l<=n) {
        ll k = n/l;
        ll r = n/k;
        res += k * (r-l+1);
        l = r + 1;
    }
    return res;
}

int main() {
    int T;
    scanf("%d",&T);
    while (T--) {
        ll tmp;
        scanf("%lld",&tmp);
        printf("%lld\n",H(tmp));
    }
    return 0;
}