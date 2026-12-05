#include <bits/stdc++.h>
#define MIN(a, b) (a < b ? a : b)
#define MAX(a, b) (a > b ? a : b)
using namespace std;

typedef long long ll;

// N <= 400; Q <= 1e3; 1 <= w <= 1e9;
const int MAXN = 405;
const ll INF = 1e18;

ll dist[MAXN][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, Q;
    cin >> N >> M >> Q;
    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= N; ++j) {
            if (i == j) {
                dist[i][j] = 0;
            }
            else dist[i][j] = INF;
        }
    }

    for (int i = 1; i <= M; ++i) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        dist[u][v] = MIN(dist[u][v], w);
        dist[v][u] = MIN(dist[v][u], w);
    }

    for (int k = 1; k <= N; ++k) {
        for (int i = 1; i<=N; ++i) {
            if (dist[i][k] == INF) continue;
            for (int j=1; j<=N; ++j) {
                if (dist[k][j] == INF) continue;
                dist[i][j] = MIN(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }

    while (Q--) {
        int st, ed;
        cin >> st >> ed;
        if (dist[st][ed] >= INF / 2) {
            cout << -1 << '\n';
        }
        else {
            cout << dist[st][ed] << '\n';
        }
    }
    return 0;
}