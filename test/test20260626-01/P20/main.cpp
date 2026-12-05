#include <iostream>
#include <cstdio>
#include <queue>
#include <vector>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    while (scanf("%d%d",&n,&m)==2 && !(n==0 && m==0)) {
        priority_queue<int, vector<int>, greater<int> > qs, lt;
        for (int i=0; i<n; ++i) {
            int tmp;
            scanf("%d",&tmp);
            lt.push(tmp);
        }
        for (int i=0; i<m;++i) {
            int tmp;
            scanf("%d",&tmp);
            qs.push(tmp);
        }
        ll ans=0;
        while (!qs.empty() && !lt.empty()) {
            int q = qs.top();qs.pop();
            int l = lt.top();
            if (q>=l) {
                lt.pop();
                ans+=q;
            }
        }
        if (lt.empty()) printf("%lld\n",ans);
        else printf("Loowater is doomed!\n");
    }
    return 0;
}