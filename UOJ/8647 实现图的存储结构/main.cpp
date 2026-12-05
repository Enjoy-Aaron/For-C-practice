#include <iostream>
#include <cstdio>
using namespace std;

#define MaxInt 32767
#define MVNum 100
#define ERROR 0
#define OK 1
typedef int Status;
typedef int vertexType;
typedef int ArcType;
typedef int OtherInfo;
typedef struct AMGraph {
    vertexType vexs[MVNum];
    ArcType arcs[MVNum][MVNum];
    int vexnum, arcnum;
}AMGraph;
typedef struct ArcNode {
    int adjvex;
    ArcNode *nextarc;
    OtherInfo info;
}ArcNode;
typedef struct VNode {
    vertexType data;
    ArcNode *firstarc;
}VNode, AdjList[MVNum];
typedef struct ALGraph {
    AdjList vertices;
    int vexnum, arcnum;
}ALGraph;

int LocateVex(AMGraph G, vertexType v)
{
    for (int i=0; i<G.vexnum; ++i) {
        if (v == G.vexs[i]) return i;
    }
    return -1;
}

Status CreateUDN(AMGraph &G)
{
    cin >> G.vexnum >> G.arcnum;
    for (int i=0; i<G.arcnum; ++i) {
        G.vexs[i] = i+1;
    }
    for (int i=0; i<G.vexnum; ++i) {
        for (int j=0; j<G.vexnum; ++j) {
            G.arcs[i][j] = 0;
        }
    }
    for (int i=0; i<G.arcnum; ++i) {
        vertexType u, v;
        cin >> u >> v;
        int x = LocateVex(G, u);
        int y = LocateVex(G, v);
        G.arcs[x][y] = 1;
    }
    return OK;
}

Status printGraph(AMGraph G)
{
    for (int i=0; i<G.vexnum; ++i) {
        for (int j=0; j<G.vexnum; ++j) {
            cout << G.arcs[i][j] << " ";
        }
        cout << endl;
    }
    return OK;
}

int main()
{
    AMGraph G;
    CreateUDN(G);
    printGraph(G);
    return 0;
}
