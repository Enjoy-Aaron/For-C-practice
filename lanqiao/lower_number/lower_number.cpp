#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
ll ans;
const int MAXN = 5050;
int events[MAXN], odds[MAXN];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    int n = s.size();
    if (n <= 1) {
        printf("0\n");
        return 0;
    }
    for (int i=0; i<n-1; ++i) {
        if (s[i+1] < s[i]) {events[i] = 1; ans++;}
        else if (s[i+1] > s[i]) events[i] = -1;
        else events[i] = 0;
    }
    for (int len = 4; len <= n; len+=2) {
        int cnt = n - len + 1;
        for (int i=0; i<cnt; ++i) {
            int j = i + len - 1;
            if (s[j] < s[i]) {
                events[i] = 1;
                ans++;
                continue;
            }
            if (s[j] > s[i]) {
                events[i] = -1;
                continue;
            }
            events[i] = events[i+1];
            if (events[i] == 1) ans++;
        }
    }
    for (int len=3; len<=n; len+=2) {
        int cnt = n - len + 1;
        for (int i=0; i<cnt; ++i) {
            int j = i + len - 1;
            if (s[j] < s[i]) {
                odds[i] = 1;
                ans++;
                continue;
            }
            if (s[j] > s[i]) {
                odds[i] = -1;
                continue;
            }
            odds[i] = odds[i+1];
            if (odds[i] == 1) ans++;
        }
    }
    printf("%lld\n", ans);
    return 0;
}