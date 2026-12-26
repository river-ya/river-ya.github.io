[洛谷 P1111](https://www.luogu.com.cn/problem/P1111)

## 题目背景

A 地区在地震过后，连接所有村庄的公路都造成了损坏而无法通车。政府派人修复这些公路。

## 题目描述

给出 A 地区的村庄数 $N$，和公路数 $M$，公路是双向的。并告诉你每条公路的连着哪两个村庄，并告诉你什么时候能修完这条公路。问最早什么时候任意两个村庄能够通车，即最早什么时候任意两个村庄都存在至少一条修复完成的道路（可以由多条公路连成一条道路）。

## 输入格式

第 $1$ 行两个正整数 $N,M$。

下面 $M$ 行，每行 $3$ 个正整数 $x,y,t$，告诉你这条公路连着 $x,y$ 两个村庄，在时间 $t$ 时能修复完成这条公路。

## 输出格式

如果全部公路修复完毕仍然存在两个村庄无法通车，则输出 $-1$，否则输出最早什么时候任意两个村庄能够通车。

## 输入输出样例 #1

### 输入 #1

```
4 4
1 2 6
1 3 4
1 4 5
4 2 3
```

### 输出 #1

```
5
```

## 说明/提示

$1\leq x, y\leq N \le 10 ^ 3$，$1\leq M, t \le 10 ^ 5$。

```cpp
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
```

<a href="/assets/source/p1111.cpp" download>下载 C++ 源码</a>
