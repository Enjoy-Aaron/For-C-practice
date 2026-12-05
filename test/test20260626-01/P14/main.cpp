#include <iostream>
#include <cstdio>
#include <algorithm>
using namespace std;
const int MAXN = 5e6+10;

struct STU{
    int num;
    int time;
    char name[50];
    int order;
}stu[MAXN];

bool cmp(const STU &a, const STU &b) {
    if (a.num != b.num) return a.num > b.num;
    if (a.time != b.time) return a.time < b.time;
    return a.order < b.order;
}

int main() {
    int n;
    scanf("%d",&n);
    for (int i=0; i<n; ++i) {
        scanf("%d%d%s",&stu[i].num, &stu[i].time, stu[i].name);
        stu[i].order = i;
    }
    sort(stu, stu+n, cmp);
    for (int i=0; i<n; ++i) {
        printf("%s\n",stu[i].name);
    }
    return 0;
}