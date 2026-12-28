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

时间复杂度O（n * n * m）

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

# 最大流建模

## 1. 供需与方案

## [CF546E 士兵移动](https://codeforces.com/problemset/problem/546/E)

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, m, k; 
const int maxn = 203;
const int maxm = 3001;
using ll = long long;
int head[maxn];
int nxt[maxm];
int to[maxm];
ll weight[maxm];
int cnt, l, r;
int que[maxn];
ll dis[maxn];
ll cur[maxn];
int arr[maxn];
ll ans[maxn][maxn];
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
	cin >> k >> m;
	//城市i移动前的状态节点为i，移动后的状态节点为i+k 
	n = k << 1;
	int s = ++n;
	int t = ++n;
	ll suma = 0;
	for(int i = 1;i<=k;i++){
		int weight;
		cin >> weight;
		suma += weight;
		arr[i] = weight;
		// 源点连向移动前，代表初始人数 
		addEdge(s, i, weight);
		addEdge(i, s, 0);
		// 移动前连向移动后，代表士兵不移动
		addEdge(i, i+k, weight);
		addEdge(i+k, i, 0); 
	}
	ll sumb = 0;
	for (int i = 1;i<=k;i++){
		int b;
		cin >> b;
		sumb += b;
		// 移动后连向汇点，代表最终目标 
		addEdge(i+k, t, b);
		addEdge(t, i+k, 0);
	}
	for(int i = 1;i<=m;i++){
		int u, v;
		cin >> u>> v;
		//城市u移动前连向城市v移动后，代表士兵从u到v移动 
		addEdge(u, v+k, arr[u]);
		addEdge(v+k, u, 0);
		//城市v移动前连向城市u移动后，代表士兵从v到u移动
		addEdge(v, u+k, arr[v]);
		addEdge(u+k, v, 0); 
	}
	// 源点到汇点每通过1的流量，代表某个城市的最终状态，成功获得一个士兵
	if(suma != sumb || maxflow(s, t) != suma){
		cout << "NO";
		return 0;
	} 
	for(int source = 1; source <= k;source++){
		for(int ei = head[source]; ei > 0; ei = nxt[ei]){
			int v = to[ei];
			int target = v - k;
			if(target >= 1 && target <= k){
				// 如果条件成立，说明v是城市target移动后的状态节点
				// 反向边的剩余容量等于正向边的实际流量，即移动人数
				ans[source][target] = weight[ei ^ 1]; 
			}
		}
	}
	cout << "YES" << '\n';
	for(int i = 1;i<=k;i++){
		for(int j = 1;j<=k;j++){
			cout << ans[i][j] << ' ';
		}
		cout << '\n';
	}
}
```

## [luogu P2763 试题库问题](https://www.luogu.com.cn/problem/P2763)

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, m, k; 
const int maxn = 1030;
const int maxm = 44000;
using ll = long long;
int head[maxn];
int nxt[maxm];
int to[maxm];
ll weight[maxm];
int cnt, l, r;
int que[maxn];
ll dis[maxn];
ll cur[maxn];
int arr[maxn];
ll ans[maxn][maxn];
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
	cin >> k >> n;
	ll sum = 0;
	for(int i = 1;i<=k;i++){
		int w;
		cin >> w;
		sum += w;
		addEdge(i + n, n + k + 2, w);
		addEdge(n + k + 2, i + n, 0);
	}
	for (int i = 1;i<=n;i++){
		int p;
		cin >> p;
		for (int j = 0;j<p;j++){
			int v;
			cin >> v;
			addEdge(i, n + v, 1);
			addEdge(n + v, i, 0);
		}
		addEdge(n + k + 1, i, 1);
		addEdge(i, n+k+1, 0);
	}
	int oldn = n;
	n += k;
	int s = ++n;
	int t = ++n; 
	
	// 源点到汇点每通过1的流量，代表某个城市的最终状态，成功获得一个士兵
	if(maxflow(s, t) != sum){
		cout << "No Solution!";
		return 0;
	} 
	for(int i = oldn + 1;i<=oldn + k;i++){
		cout << i - oldn <<": ";
		for(int ei = head[i]; ei > 0; ei = nxt[ei]){
			int v = to[ei];
			int w = weight[ei];
			if(v >= 1 && v <= oldn && w == 1){
				// 如果条件成立，说明v是题号 
				cout << v << ' ';
			}
		}
		cout << '\n';
	}
}
```

## [luogu P2756 飞行员配对方案问题](https://www.luogu.com.cn/problem/P2756)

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

## 2. 拆点技巧

## [luogu P2891 奶牛](https://www.luogu.com.cn/problem/P2891)

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, f, d;
const int maxn = 403; 
const int maxm = 40700;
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
	cin >> n >> f >> d;
	for(int i = 1;i<=n;i++){
		int fi, di;
		addEdge(f + i, f + n + i, 1);
		addEdge(f + n + i, f + i, 0);
		cin >> fi >> di;
		for (int j = 0;j<fi;j++){
			int u;
			cin >> u;
			addEdge(u, f + i, 1);
			addEdge(f + i, u, 0);
		}
		for (int j = 0; j<di;j++){
			int u;
			cin >> u;
			addEdge(f + n + i, f + 2 * n + u, 1);
			addEdge(f + 2 * n + u, f + n + i, 0);
		}
	} 
	for (int i = 1;i<=f;i++){
		addEdge(2 * n + f + d + 1, i, 1);
		addEdge(i, 2 * n + f + d + 1, 0);
	}
	for (int i = 1; i<=d; i++){
		addEdge(f + 2 * n + i, 2 * n + f + d + 2, 1);
		addEdge(2 * n + f + d + 2, f + 2 * n+ i, 0);
	}
	n = 2 * n + f + d;
	int s = ++n;
	int t = ++n;
	cout << maxflow(s, t);
}
```

## [luogu P2472 蜥蜴](https://www.luogu.com.cn/problem/P2472)

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int maxn = 805;
const int maxm = 325000;
const ll INF = 1e9;
int n, row, col, d;
int h[21][21];
int head[maxn];
int nxt[maxm];
int to[maxm];
ll weight[maxm];
int cnt, l, r;
int que[maxn];
int dis[maxn];
int cur[maxn];
void addEdge(int u, int v, ll w){
    nxt[cnt] = head[u];
    to[cnt] = v;
    weight[cnt] = w;
    head[u] = cnt++;
}
void bfs(int s, int t){
    for(int i = 1; i <= n; i++){
        dis[i] = n;
        cur[i] = head[i];
    }
    l = 0, r = 0;
    que[r] = s;
    r = (r + 1) % maxn;
    dis[s] = 0;
    while(l != r){
        int u = que[l];
        l = (l + 1) % maxn;
        for(int ei = head[u]; ei > 0; ei = nxt[ei]){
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
    for(int ei = cur[u]; ei > 0; ei = nxt[ei]){
        int v = to[ei];
        ll w = weight[ei];
        if(dis[v] == dis[u] + 1 && w > 0){
            ll k = dfs(v, min(rest, w), t);
            flow += k;
            rest -= k;
            weight[ei] -= k;
            weight[ei ^ 1] += k;
            if(rest == 0){
                break;
            }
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
// 二维坐标转一维节点编号
int id(int i, int j){
    return (i - 1) * col + j;
}
int main(){
    cnt = 2;
    cin >> row >> col >> d;
    int N = row * col;
    int s = 2 * N + 1;
    int t = 2 * N + 2;
    n = 2 * N + 2;
    for(int i = 1; i <= row; i++){
        for(int j = 1; j <= col; j++){
            char ch;
            cin >> ch;
            h[i][j] = ch - '0';
        }
    }
    // 石柱拆点，并连接汇点
    for(int i = 1; i <= row; i++){
        for(int j = 1; j <= col; j++){
            if(h[i][j] == 0) continue;
            int u = id(i, j);
            // 入点 -> 出点
            addEdge(u, u + N, h[i][j]);
            addEdge(u + N, u, 0);
            // 出点 -> 汇点
            if(i <= d || j <= d || row - i + 1 <= d || col - j + 1 <= d){
                addEdge(u + N, t, INF);
                addEdge(t, u + N, 0);
            }
        }
    }
    // 连接可以相互跳跃的石柱
    for(int i = 1; i <= row; i++){
        for(int j = 1; j <= col; j++){
            if(h[i][j] == 0) continue;
            for(int x = 1; x <= row; x++){
                for(int y = 1; y <= col; y++){
                    if(h[x][y] == 0) continue;
                    if(i == x && j == y) continue;
                    int dx = i - x;
                    int dy = j - y;
                    if(dx * dx + dy * dy <= d * d){
                        int u = id(i, j) + N;
                        int v = id(x, y);
                        addEdge(u, v, INF);
                        addEdge(v, u, 0);
                    }
                }
            }
        }
    }
    // 源点连接蜥蜴所在石柱的入点
    int total = 0;
    for(int i = 1; i <= row; i++){
        for(int j = 1; j <= col; j++){
            char ch;
            cin >> ch;
            if(ch == 'L'){
                total++;
                int u = id(i, j);
                addEdge(s, u, 1);
                addEdge(u, s, 0);
            }
        }
    }
    cout << total - maxflow(s, t);
    return 0;
}
```

## [luogu P3171 网络吞吐量](https://www.luogu.com.cn/problem/P3171)

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int maxn = 1005;
const int maxm = 205000;
const ll INF = 1e18;
int n, m, N;
vector<pair<int, int>> graph[maxn];
ll dist[maxn];
bool visited[maxn];
struct Edge{
    int u, v, w;
};
Edge edges[100005];
int head[maxn];
int nxt[maxm];
int to[maxm];
ll weight[maxm];
int cnt, l, r;
int que[maxn];
int dis[maxn];
int cur[maxn];
void addEdge(int u, int v, ll w){
    nxt[cnt] = head[u];
    to[cnt] = v;
    weight[cnt] = w;
    head[u] = cnt++;
}
void dijkstra(int s){
    for(int i = 1; i <= n; i++){
        dist[i] = INF;
    }
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> heap;
    dist[s] = 0;
    heap.push({0, s});
    while(!heap.empty()){
        int u = heap.top().second;
        heap.pop();
        if(visited[u]) continue;
        visited[u] = true;
        for(auto & e : graph[u]){
            int v = e.first;
            int w = e.second;
            if(dist[v] > dist[u] + w){
                dist[v] = dist[u] + w;
                heap.push({dist[v], v});
            }
        }
    }
}
void bfs(int s, int t){
    for(int i = 1; i <= N; i++){
        dis[i] = N;
        cur[i] = head[i];
    }
    l = 0, r = 0;
    que[r] = s;
    r = (r + 1) % maxn;
    dis[s] = 0;
    while(l != r){
        int u = que[l];
        l = (l + 1) % maxn;
        for(int ei = head[u]; ei > 0; ei = nxt[ei]){
            int v = to[ei];
            ll w = weight[ei];
            if(w > 0 && dis[v] == N){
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
    for(int ei = cur[u]; ei > 0; ei = nxt[ei]){
        int v = to[ei];
        ll w = weight[ei];
        if(dis[v] == dis[u] + 1 && w > 0){
            ll k = dfs(v, min(rest, w), t);
            flow += k;
            rest -= k;
            weight[ei] -= k;
            weight[ei ^ 1] += k;
            if(rest == 0){
                break;
            }
        }
    }
    return flow;
}
ll maxflow(int s, int t){
    ll ans = 0;
    bfs(s, t);
    while(dis[t] != N){
        ans += dfs(s, LLONG_MAX, t);
        bfs(s, t);
    }
    return ans;
}
int main(){
    cnt = 2;
    cin >> n >> m;
    // 建立原始无向图
    for(int i = 0; i < m; i++){
        int u, v, w;
        cin >> u >> v >> w;
        edges[i] = {u, v, w};
        graph[u].emplace_back(v, w);
        graph[v].emplace_back(u, w);
    }
    N = 2 * n;
    // 路由器拆点
    for(int i = 1; i <= n; i++){
        ll c;
        cin >> c;
        if(i == 1 || i == n){
            c = INF;
        }
        addEdge(i, i + n, c);
        addEdge(i + n, i, 0);
    }
    dijkstra(1);
    // 筛选满足最短路条件的边
    for(int i = 0; i < m; i++){
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;
        if(dist[u] != INF && dist[u] + w == dist[v]){
            addEdge(u + n, v, INF);
            addEdge(v, u + n, 0);
        }
        if(dist[v] != INF && dist[v] + w == dist[u]){
            addEdge(v + n, u, INF);
            addEdge(u, v + n, 0);
        }
    }
    int s = 1 + n;
    int t = n;
    cout << maxflow(s, t);
    return 0;
}
```
