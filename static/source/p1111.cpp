// 并查集+贪心（如果已经连通，就跳过）
#include <bits/stdc++.h>
using namespace std;
const int maxn = 200005;
int n, m, cnt;
int father[maxn];
int setsize[maxn];
int stk[maxn];
struct Edge{
    int x, y, t;
} edges[maxn];
bool cmp(Edge a, Edge b){
    return a.t < b.t;
}
void initSet(int n){
    cnt = n;
    for(int i = 1; i <= n; i++){
        father[i] = i;
        setsize[i] = 1;
    }
}
int findSet(int i){
    int stksize = 0;
    while(i != father[i]){
        stk[stksize++] = i;
        i = father[i];
    }
    while(stksize){
        father[stk[--stksize]] = i;
    }
    return i;
}
void unionSet(int x, int y){
    int fx = findSet(x);
    int fy = findSet(y);
    if(fx != fy){
        if(setsize[fx] >= setsize[fy]){
            setsize[fx] += setsize[fy];
            father[fy] = fx;
        }
        else{
            setsize[fy] += setsize[fx];
            father[fx] = fy;
        }
        cnt--;
    }
}
int main(){
    cin >> n >> m;
    initSet(n);
    for(int i = 0; i < m; i++){
        cin >> edges[i].x >> edges[i].y >> edges[i].t;
    }
    if(n == 1){
        cout << 0;
        return 0;
    }
    sort(edges, edges + m, cmp);
    for(int i = 0; i < m; i++){
        unionSet(edges[i].x, edges[i].y);
        if(cnt == 1){
            cout << edges[i].t;
            return 0;
        }
    }
    cout << -1;
}
