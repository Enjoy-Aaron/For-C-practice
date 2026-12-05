#include <iostream>
#include <cstdio>
#include <vector>
#include <queue>
#include <cstring>
#define MIN(a, b) (a<b? a:b)
#define MAX(a, b) (a>b? a:b)
#define MaxInt 1e9
using namespace std;
const int MAXN = 1e6+10;
int n, vis[MAXN];
long long dist[MAXN];
typedef struct {
    int v;
    int w;
}arc;
vector<arc> adj[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n;
    long long ans = 0;
    for (int i=1; i<=n;++i) dist[i] = MaxInt;
    for (int i=1; i<n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        ans += w;
    }
    queue<int> q;
    q.push(1);
    dist[1] = 0;
    vis[1] = 1;
    while (!q.empty()) {
        int u = q.front();q.pop();
        if (adj[u].size() == 1) {
        }
        for (int i=0; i<adj[u].size(); ++i) {
            int v = adj[u][i].v;
            int w = adj[u][i].w;
            if (!vis[v]) {
                q.push(v);
                vis[v] = 1;
                dist[v] = MIN(dist[v], dist[u] + w);
            }
        }
    }
    long long tot=0;
    for (int i=2; i<=n; ++i) {
        tot += dist[i];
    }
    long long maxn=0;
    for (int i=2; i<=n; ++i) {
        maxn = MAX(maxn, dist[i]);
    }
    printf("%lld %lld\n",tot, 2*ans-maxn);
    return 0;
}