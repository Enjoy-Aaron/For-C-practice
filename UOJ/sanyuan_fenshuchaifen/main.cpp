#include <iostream>
#include <cstdio>
using namespace std;
typedef long long ll;

int main() {
    ll k;
    while (scanf("%lld",&k) && k!=0) {
        for (ll z=k+1; z<=3*k; ++z) {
            ll den1=z-k;
            ll s=z*k/den1;
            if (s>=z && k*(s+z)==s*z) {
                printf("1/%lld=1/%lld+1/%lld\n",k,s,z);
            }
            for (ll y=s+1; y<=2*z*k/den1; ++y) {
                ll den2 = y*z-k*y-k*z;
                if (den2<=0) continue;
                ll x = k*y*z/den2;
                if (x*den2 == k*y*z) {
                    printf("1/%lld=1/%lld+1/%lld+1/%lld\n",k,x,y,z);
                }
            }
        }
    }
    return 0;
}