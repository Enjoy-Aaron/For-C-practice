#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ll;

typedef struct STU{
    int num;
    int time;
    char name[50];
    int order;
    bool operator<(const STU& other) const{
        if (this->num != other.num) return num <other.num;
        return order > other.order;
    }
}STU;

struct cmp{
    bool operator()(const STU& a, const STU& b) {
        return a.order > a.order;
    }
};

priority_queue<STU, vector<STU>, cmp> pq;



int main()
{
    
    return 0;
}
