#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD = 998244353;
const int MAXN = 1e5+10;

int p[MAXN];

ll modPow(ll a, ll e) {
    ll r = 1;
    while (e > 0) {
        if (e & 1)
            r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

ll culAModEx(int n, int m) {
    ll result = 1;
    for (int i = m; i >= m - n + 1; i--) {
        result = (result * i) % MOD;
    }
    return result;
}

ll culCModEx(int n, int m) {
    ll a = culAModEx(n, m);
    ll b = culAModEx(n, n);
    return a * modPow(b, MOD - 2) % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, tol_even = 0;
    cin >> n;
    for (int i=0; i<n; ++i) {
        cin >> p[i];
        if (p[i] % 2 == 0) tol_even++;
    }
    if (tol_even == n || tol_even == 0) {
        printf ("1\n"); 
        return 0;
    }
    ll result = culCModEx(tol_even, n);
    printf ("%lld\n", result);
    return 0;
}