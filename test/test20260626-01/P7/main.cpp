#include <stdio.h>
#include <queue>
using namespace std;
typedef struct{
    int r; // row
    int c; // column
    int s; // step
}LOC;
int sr,sc,dr,dc;
int dir[4][2]={{1,0},{0,1},{-1,0},{0,-1}};
char d[100][100];
void solve(){
    int m,n,i,nr,nc;
    queue<LOC> q;
    scanf("%d%d",&m,&n);
    for(i=0;i<m;i++) scanf("%s",d[i]);
    scanf("%d%d%d%d",&sr,&sc,&dr,&dc);
    LOC first={sr,sc,0};
    q.push(first);
    while(!q.empty()) {
        LOC tmp = q.front();q.pop();
        for (int i=0; i<4; ++i) {
            nr = tmp.r + dir[i][0];
            nc = tmp.c + dir[i][1];
            if (nr<0 || nr>=m || nc<0 || nc>=n || d[nr][nc] == '1') continue;
            if (dr == nr && dc == nc) {
                printf("%d\n",tmp.s+1);
                return;
            }
            d[nr][nc] = '1';
            LOC temp;
            temp.r = nr;
            temp.c = nc;
            temp.s = tmp.s+1;
            q.push(temp);
        }
    }
    printf("die\n");

}
int main(){
    int n;
    scanf("%d",&n);
    while(n--) solve();
    return 0;
}