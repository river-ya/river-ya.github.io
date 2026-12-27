[洛谷 P1993](https://www.luogu.com.cn/problem/P1993)

## 题目描述

小 K 在 MC 里面建立很多很多的农场，总共 $n$ 个，以至于他自己都忘记了每个农场中种植作物的具体数量了，他只记得一些含糊的信息（共 $m$ 个），以下列三种形式描述：  
- 农场 $a$ 比农场 $b$ 至少多种植了 $c$ 个单位的作物；
- 农场 $a$ 比农场 $b$ 至多多种植了 $c$ 个单位的作物；
- 农场 $a$ 与农场 $b$ 种植的作物数一样多。  

但是，由于小 K 的记忆有些偏差，所以他想要知道存不存在一种情况，使得农场的种植作物数量与他记忆中的所有信息吻合。

## 输入格式

第一行包括两个整数 $n$ 和 $m$，分别表示农场数目和小 K 记忆中的信息数目。  

接下来 $m$ 行：  
- 如果每行的第一个数是 $1$，接下来有三个整数 $a,b,c$，表示农场 $a$ 比农场 $b$ 至少多种植了 $c$ 个单位的作物；  
- 如果每行的第一个数是 $2$，接下来有三个整数 $a,b,c$，表示农场 $a$ 比农场 $b$ 至多多种植了 $c$ 个单位的作物;  
- 如果每行的第一个数是 $3$，接下来有两个整数 $a,b$，表示农场 $a$ 种植的的数量和 $b$ 一样多。

## 输出格式

如果存在某种情况与小 K 的记忆吻合，输出 `Yes`，否则输出 `No`。

## 输入输出样例 #1

### 输入 #1

```
3 3
3 1 2
1 1 3 1
2 2 3 2

```

### 输出 #1

```
Yes

```

## 说明/提示

对于 $100\%$ 的数据，保证 $1 \le n,m,a,b,c \le 5 \times 10^3$。

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, m;
const int maxn = 5002;
const int maxm = 20001;
const int maxq = 25000002;
int head[maxn];
int nxt[maxm];
int to[maxm];
int weight[maxm];
int cnt, l, r;
int que[maxq];
bool enter[maxn];
int updatecnt[maxn];
void addEdge(int u, int v, int w){
	nxt[cnt] = head[u];
	to[cnt] = v;
	weight[cnt] = w;
	head[u] = cnt++;
}
int main(){
	cnt = 1, l = 0, r = 0;
	cin >> n >> m;
	for (int i =0, u, v, w;i<m;i++){
		int op;
		cin >> op;
		if(op == 1){
			cin >> u >> v >> w;
			addEdge(u, v, -w); 
		}
		else if(op == 2){
			cin >> u >> v >> w;
			addEdge(v, u, w);
		}
		else if(op == 3){
			cin >> u >> v;
			addEdge(u, v, 0);
			addEdge(v, u, 0);
		}
	}
	for (int i = 1;i<=n;i++){
		addEdge(0, i, 0);
	}
	vector<int> distance(n+2, INT_MAX); 
	distance[0] = 0;
	que[r++] = 0;
	enter[0] = 1;
	updatecnt[0]++;
	while (l < r){
		int u = que[l++];
		enter[u] = false;
		for(int ei = head[u]; ei > 0; ei = nxt[ei]){
			int v = to[ei];
			int w = weight[ei];
			if(distance[v] > distance[u] + w){
				distance[v] = distance[u] + w;
				if (!enter[v]){
					if(++updatecnt[v] == n+1){
						cout << "No";
						return 0; 
					}
					que[r++] = v;
					enter[v] = true;
				}
			}
		}
	}
	cout << "Yes";
}
```

<a href="/assets/source/p1993.cpp" download>下载 C++ 源码</a>
