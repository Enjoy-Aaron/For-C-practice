#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 300005;
const ll INF = (ll)4e18;

struct Edge {
    int to;
    ll w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<vector<Edge> > g(N + 1);
    g.reserve(N + 1);
    for (int i = 1; i <= M; ++i) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
    }

    vector<ll> dist(N + 1, INF);
    dist[1] = 0;
    priority_queue<pair<int ,ll>, vector<pair<int, ll>>, greater<pair<int, ll>> > pq;
    pq.push({1, 0});

    while (!pq.empty()) {
        int u = pq.top().first;
        ll d = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;
        for (auto &e : g[u]) {
            ll nd = d + e.w;
            if (nd < dist[e.to]) {
                dist[e.to] = nd;
                pq.push({e.to, nd});
            }
        }
    }

    for (int i = 1; i <= N; ++i) {
        if (dist[i] >= INF / 2) printf("-1 ");
        else printf("%lld ", dist[i]);
    }
    return 0;
}