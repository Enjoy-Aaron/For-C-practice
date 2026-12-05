#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (1LL<<62);

struct State {
    ll f;
    ll g;
    int u;
    bool operator<(const State& other) const {
        if (f != other.f) return f > other.f;
        return g > other.g;
    }
};

struct Edge {
    int to;
    ll wage;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<vector<Edge> > graph(N + 1);
    vector<vector<Edge> > reverseGraph(N + 1);
    for (int i=0; i<M; ++i) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});
        reverseGraph[v].push_back({u, w});
    }

    int S, T, K;
    cin >> S >> T >> K;
    vector<ll> dist(N + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > dijkstraQueue;
    dijkstraQueue.push({0, T});
    dist[T] = 0;
    while (!dijkstraQueue.empty()) {
        ll d = dijkstraQueue.top().first;
        int u = dijkstraQueue.top().second;
        dijkstraQueue.pop();
        if (d != dist[u]) continue;
        for (Edge e : reverseGraph[u]) {
            int v = e.to;
            ll w = e.wage;
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                dijkstraQueue.push({dist[v], v});
            }
        }
    }
    if (dist[S] == INF) {
        printf("-1");
        return 0;
    }
    
    priority_queue<State> pq;
    vector<ll> cnt(N + 1, 0);
    pq.push({dist[S], 0, S});
    while (!pq.empty()) {
        State cur = pq.top();
        pq.pop();
        int u = cur.u;
        cnt[u]++;
        if (cnt[u] > K) continue;
        if (u == T && cnt[u] == K) {
            printf("%lld\n", cur.g);
            return 0;
        }
        for (Edge e :graph[u]) {
            int v = e.to;
            ll w = e.wage;
            if (dist[v] == INF) continue;
            ll newG = cur.g + w;
            ll newF = newG + dist[v];
            pq.push({newF, newG, v});
        }
    }
    printf("-1");
    return 0;
}