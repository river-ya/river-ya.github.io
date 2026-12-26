#include <bits/stdc++.h>
using namespace std;
const int maxn = 30005;
int father[maxn];
int setsize[maxn];
int stk[maxn];
int dis[maxn];
int T;
void initSet(int n){
    for(int i = 1; i <= n; i++){
        father[i] = i;
        setsize[i] = 1;
        dis[i] = 0;
    }
}
int findSet(int i){
    int stksize = 0;
    while(i != father[i]){
        stk[stksize++] = i;
        i = father[i];
    }
    while(stksize){
        int x = stk[--stksize];
        dis[x] += dis[father[x]];
        father[x] = i;
    }
    return i;
}

bool isSameSet(int x, int y){
    return findSet(x) == findSet(y);
}
void unionSet(int x, int y){
    int fx = findSet(x);
    int fy = findSet(y);
    if(fx != fy){
        father[fx] = fy;
        dis[fx] = setsize[fy];
        setsize[fy] += setsize[fx];
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> T;
    initSet(30000);
    while(T--){
        char op;
        int x, y;
        cin >> op >> x >> y;
        if(op == 'M'){
            unionSet(x, y);
        }
        else{
            if(isSameSet(x, y)){
                cout << abs(dis[x] - dis[y]) - 1 << '\n';
            }
            else{
                cout << -1 << '\n';
            }
        }
    }
}
