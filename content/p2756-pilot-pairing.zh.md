[洛谷 P2756](https://www.luogu.com.cn/problem/P2756)

## 题目背景

第二次世界大战期间，英国皇家空军从沦陷国征募了大量外籍飞行员。由皇家空军派出的每一架飞机都需要配备在航行技能和语言上能互相配合的两名飞行员，其中一名是英国飞行员，另一名是外籍飞行员。在众多的飞行员中，每一名外籍飞行员都可以与其他若干名英国飞行员很好地配合。

## 题目描述

一共有 $n$ 个飞行员，其中有 $m$ 个外籍飞行员和 $(n - m)$ 个英国飞行员，**外籍飞行员从 $1$ 到 $m$ 编号**，**英国飞行员从 $m + 1$ 到 $n$ 编号**。 对于给定的外籍飞行员与英国飞行员的配合情况，试设计一个算法找出最佳飞行员配对方案，使皇家空军一次能派出最多的飞机。

## 输入格式

输入的第一行是用空格隔开的两个正整数，分别代表外籍飞行员的个数 $m$ 和飞行员总数 $n$。  
从第二行起到倒数第二行，每行有两个整数 $u, v$，代表外籍飞行员 $u$ 可以和英国飞行员 $v$ 配合。  
输入的最后一行保证为 `-1 -1`，代表输入结束。

## 输出格式

**本题存在 Special Judge**。  
请输出能派出最多的飞机数量，并给出一种可行的方案。  
输出的第一行是一个整数，代表一次能派出的最多飞机数量，设这个整数是 $k$。  
第 $2$ 行到第 $k + 1$ 行，每行输出两个整数 $u, v$，代表在你给出的方案中，外籍飞行员 $u$ 和英国飞行员 $v$ 配合。这 $k$ 行的 $u$ 与 $v$ 应该互不相同。

## 输入输出样例 #1

### 输入 #1

```
5 10
1 7
1 8
2 6
2 9
2 10
3 7
3 8
4 7
4 8
5 10
-1 -1

```

### 输出 #1

```
4
1 7
2 9
3 8
5 10

```

## 说明/提示

**【数据范围与约定】**

- 对于 $100\%$ 的数据，保证 $1 \leq m \leq n < 100$，$1 \leq u \leq m < v \leq n$。

同一组配对关系只会给出一次。

**【提示】**

- 请注意输入的第一行先读入 $m$，再读入 $n$。

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, m;
const int maxn = 110;
const int maxm = 6000;
using ll = long long;
int head[maxn];
int nxt[maxm];
int to[maxm];
ll weight[maxm];
int cnt, l, r;
int que[maxn];
ll dis[maxn];
ll cur[maxn];
void addEdge(int u, int v, ll w){
	nxt[cnt] = head[u];
	to[cnt] = v;
	weight[cnt] = w;
	head[u] = cnt++;
}
void bfs(int s, int t){
	for(int i = 1; i<=n;i++){
		dis[i] = n;
		cur[i] = head[i];
	} 
	l = 0, r = 0;
	que[r] = s;
	r = (r + 1) % maxn;
	dis[s] = 0;
	while (l != r){
		int u = que[l];
		l = (l + 1) % maxn;
		for(int ei = head[u]; ei > 0;ei = nxt[ei]){
			int v = to[ei];
			ll w = weight[ei];
			if(w > 0 && dis[v] == n){
				dis[v] = dis[u] + 1;
				que[r] = v;
				r = (r + 1) % maxn;
			}	
		}
	}
}
ll dfs(int u, ll rest, int t){
	if(u == t){
		return rest;
	}
	ll flow = 0;
	for(int ei = cur[u]; ei > 0 && rest > 0; ei = nxt[ei]){
		cur[u] = ei;
		int v = to[ei];
		ll w = weight[ei];
		if(dis[v] == dis[u] + 1 && w > 0){
			ll k = dfs(v, min(rest, w), t);
			flow += k;
			rest -= k;
			weight[ei] -= k;
			weight[ei ^ 1] += k;
		}
	}
	return flow;
}
ll maxflow(int s, int t){
	ll ans = 0;
	bfs(s, t);
	while(dis[t] != n){
		ans += dfs(s, LLONG_MAX, t);
		bfs(s, t);
	}
	return ans;
}
int main(){
	cnt = 2, l = 0, r = 0;
	cin >> m >> n;
	for(int i = 1;i<=m;i++){
		addEdge(n+1, i, 1);
		addEdge(i, n+1, 0);
	}
	for(int i = m+1;i<=n;i++){
		addEdge(i, n+2, 1);
		addEdge(n+2, i, 0);
	}
	int oldn = n;
	int s = ++n;
	int t = ++n; 
	while(1){
		int u, v;
		cin >> u >> v;
		if(u == -1 && v == -1){
			break;
		}
		addEdge(u, v, 1);
		addEdge(v, u, 0);
	}
	int k = maxflow(s, t);
	cout << k << '\n';
	for(int i = m + 1; i<=oldn;i++){
		for(int ei = head[i]; ei > 0;ei = nxt[ei]){
			int v = to[ei];
			int w = weight[ei];
			if (v >= 1 && v <= m && w == 1){
				cout << v << ' ' << i << '\n';
				break;
			}
		}
	}
}
```

<a href="/assets/source/p2756.cpp" download>下载 C++ 源码</a>
