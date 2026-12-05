#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
ll N;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N;
    ll a, b, c, d, t=0;
    for (a=0;;++a) {
        t = a*a;
        if (t > N) break;
        for (b=a;;++b) {
            t = a*a + b*b;
            if (t > N) break;
            for(c=b;;++c) {
                t = a*a + b*b + c*c;
                if (t > N) break;
                for (d=c;;++d) {
                    t = a*a + b*b + c*c + d*d;
                    // printf("%lld %lld %lld %lld --- %lld\n", a, b, c, d, t);
                    if (t > N) break;
                    if (t == N) {
                        printf("%lld %lld %lld %lld\n", a, b, c, d);
                        return 0;
                    }
                }
            }
        }
    }
    return 0;
}