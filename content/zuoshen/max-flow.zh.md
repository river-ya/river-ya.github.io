# Ford-Fulkerson算法

## 网络可行流

有向图中，每条边都有容量限制，需要从源点向汇点输送流量，为每条边分配流量，使得流量不超过容量，并且中间节点的流入量等于流出量，这样得到的流量分配方案称为可行流

可以理解成一个输水网，边代表水管，边的容量表示每根水管最多允许通过多少水

源点负责供水，汇点负责收水，中间点不留下水，只负责转运

## 网络可行流的性质

1. 非负性，每条边的容量和流量不能为负
2. 容量限制，每条边的流量不能超过容量
3. 流守恒性，除源点和汇点之外，每个节点的总流入量等于总流出量

可行流的总流量 = 源点的净流出量 = 汇点的净流入量

网络最大流问题，就是在所有网络可行流中，找出总流量最大的方案

## 算法思路

边的编号技巧

2和3一组，4和5一组，...

i号边的反向边为 i ^ 1,得到反向边的编号很方便



Ford-Fulkerson算法核心，FF算法

1. 建立残量网络，每条原图边对应一组正反边
2. 初始时，总流量为0，正边的剩余容量为原图边容量，反向边的剩余容量为0
3. 在残量网路中寻找源点到汇点的增广路，只经过剩余容量大于0的边
4. 取路径上各条边剩余容量的最小值，作为本次增广量，累加到总流量上
5. 增广路径上的边，剩余容量减去增广量，对应的反向边剩余容量加上增广量（重要的反悔机制）
6. 重复寻找与增广，直到不存在增广路，此时累加得到的总流量就是最大流量

# 最大流最小割定理

FF算法的正确性证明

1. 增广路的合法性，FF算法的过程中，任何边的流量不超过容量，所以必然得到可行流
2. 非负整数容量下，每次增广至少增加1单位流量，因为总流量有上界，所以FF算法的过程必然能结束
3. 定义割，将所有节点划分为S组，T组，源点属于S，汇点属于T，此时形成s-t割
4. 定义割容量 = 原图所有从S指向T的边容量之和
5. 证明流量的上界，任意可行流的总流量，都不超过任意一个割的容量，最大流量 <= 最小割容量
6. 不再有增广路时，最后的残量网络中，从源点能到达的所有节点归入S，其余节点归入T
7. 可以证明原图中S到T的边全部满流，T到S的边全部零流，当前可行流的总流量 = 这个割的容量
8. 结合上界与等式，证明最优性，当前可行流是最大流，构造出的割是最小割

# Edmonds-Karp算法

1. 残量网络中，只能经过剩余容量大于0的边
2. 源点s到节点x的距离，定义为从s到x的最少边数，通过bfs求出
3. 每次通过bfs，寻找一条从源点s到汇点t的最短增广路
4. 该路径上的最小剩余容量作为增广量，更新沿途正向边和反向边的剩余容量
5. 重复上述过程，直到不存在增广路，得到最大流

时间复杂度计算：

一次增广之后，S到任意点u的最短距离不会减少

EK算法的增广次数O（n * m）

单次增广的代价O(m)（BFS）

总时间复杂度为O(n * m)

## [luogu 网络最大流](https://www.luogu.com.cn/problem/P3376)

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, m, s, t;
const int maxn = 203;
const int maxm = 10002;
using ll = long long;
int head[maxn];
int nxt[maxm];
int to[maxm];
ll weight[maxm];
int cnt, l, r;
int que[maxn];
ll flow[maxn];
ll pre[maxn];
void addEdge(int u, int v, ll w){
	nxt[cnt] = head[u];
	to[cnt] = v;
	weight[cnt] = w;
	head[u] = cnt++;
}
void bfs(int s, int t){
	fill(flow, flow + n + 1, -1);
	l = 0, r = 0;
	que[r] = s;
	r = (r + 1) % maxn;
	flow[s] = LLONG_MAX;
	while (l != r){
		int u = que[l];
		l = (l + 1) % maxn;
		for(int ei = head[u]; ei > 0;ei = nxt[ei]){
			int v = to[ei];
			ll w = weight[ei];
			if(w > 0 && flow[v] == -1){
				flow[v] = min(flow[u], w);
				pre[v] = ei;
				if(v == t){
					return;
				}
				que[r] = v;
				r = (r + 1) % maxn;
			}
			
		}
	}
	
}
int main(){
	cnt = 2, l = 0, r = 0;
	cin >> n >> m >> s >> t;
	for (int i = 0;i<m;i++){
		int u, v;
		ll w;
		cin >> u >> v >> w;
		addEdge(u, v, w);
		addEdge(v, u, 0);
	}
	ll ans = 0;
	bfs(s, t);
	while(flow[t] != -1){
		ans += flow[t];
		for(int u = t; u != s; u = to[pre[u] ^ 1]){
			weight[pre[u]] -= flow[t];
			weight[pre[u] ^ 1] += flow[t];
		}
		bfs(s, t);
	}
	cout << ans;
	return 0;	
}
```

# Dinic算法

进一步优化EK算法

一次bfs后，建立分层图，不断增广，直到形成阻塞流

Dinic算法的过程

1. 每一轮进行bfs，只经过剩余容量大于0的边，得到每个节点的深度，即分层图
2. 寻找增广路时，只经过剩余容量大于0，并且节点深度增加1的边，沿这些边不断增广
3. 增广始终使用本轮bfs得到的固定深度，当无法从s到达t时，认为形成了阻塞流
4. 进行下一轮bfs，重复上述过程，直到bfs无法从s到达t
5. 当前弧优化，每次bfs建立分层图，都会重置当前弧

时间复杂度

1）当前弧优化保证，已经跳过的边不重复遍历

2）一轮bfs中，新产生的反向边必然不会走

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, m, s, t;
const int maxn = 203;
const int maxm = 10002;
using ll = long long;
int head[maxn];
int nxt[maxm];
int to[maxm];
ll weight[maxm];
int cnt, l, r;
int que[maxn];
ll dis[maxn];
ll cur[maxn]; // 弧优化 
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
int main(){
	cnt = 2, l = 0, r = 0;
	cin >> n >> m >> s >> t;
	for (int i = 0;i<m;i++){
		int u, v;
		ll w;
		cin >> u >> v >> w;
		addEdge(u, v, w);
		addEdge(v, u, 0);
	}
	ll ans = 0;
	bfs(s, t);
	while(dis[t] != n){
		ans += dfs(s, LLONG_MAX, t);
		bfs(s, t);
	}
	cout << ans;
	return 0;	
}
```
