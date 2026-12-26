# 最小生成树

在**无向带权图**中选择一些边，在**保证连通性**的情况下，**边的总权值最小**

最小生成树可能不止一棵，只要保证边的总权值最小，就都是正确的最小生成树

如果无向带权图有n个点，那么最小生成树一定有n-1条边

Kruskal算法（最常用）

1. 把所有的边，根据权值从小到大排序，从权值最小的边开始考虑
2. 如果连接当前的边不会形成环，就选择当前的边
3. 如果连接当前的边会形成环，就不要当前的边
4. 考察完所有边之后，最小生成树也就得到了

## [luogu P3366 最小生成树](https://www.luogu.com.cn/problem/P3366)

```cpp
// 时间复杂度O(m*log m + n + m)
#include <bits/stdc++.h>
using namespace std;
int n, m;
const int maxn = 5001;
const int maxm = 200001;
int father[maxn];
int setsize[maxn];
int stk[maxn];
void init(int n){
	for (int i = 1; i<=n;i++){
		father[i] = i;
		setsize[i] = 1;
	}
}
int findSet(int i){
	int stksize = 0;
	while (i != father[i]){
		stk[stksize++] = i;
		i = father[i];
	}
	while(stksize){
		father[stk[--stksize]] = i;
	}
	return i;
}
bool unionSet(int x, int y){
	int fx = findSet(x);
	int fy = findSet(y);
	if(fx != fy){
		setsize[fx] += setsize[fy];
		father[fy] = fx;
		return true;
	}
	return false;
}
bool cmp(vector<int> & a, vector<int> & b){
	return a[2] < b[2];
}
int main(){
	cin >> n >> m;
	init(n);
    // O(n)
	vector<vector<int>> edges(m+1, vector<int> (3));
	for(int i = 1;i<=m;i++){
		cin >> edges[i][0] >> edges[i][1] >> edges[i][2];
	}
	sort(edges.begin() + 1, edges.end(), cmp);
    // O(m * log m)
	int ans = 0;
	int edgecnt = 0;
	for (auto & edge : edges){
		if (unionSet(edge[0], edge[1])){
			edgecnt++;
			ans += edge[2];
		}
	}
	if(edgecnt == n-1){
		cout << ans;
	}
	else{
		cout << "orz";
	}
}
```

Prim算法

1. 解锁的点的集合叫set（普通集合），解锁的边的集合是heap（小根堆），set和heap都为空
2. 可从任意点开始，开始点加入到set，开始点的所有边加入到heap
3. 从heap中弹出权值最小的边e，查看边e所去往的点x
   * 如果x已经在set中，边e舍弃，重复步骤3
   * 如果x不在set中，边e属于最小生成树，把x加入set，重复步骤3
4. 当heap为空，最小生成树也就得到了

```cpp
//O(n+m) + O(m * log m)
#include <bits/stdc++.h>
using namespace std;
int n, m;
const int maxn = 5001;
const int maxm = 400002; // 无向图边扩倍
int head[maxn];
int nxt[maxm];
int to[maxm];
int weight[maxm];
int cnt;
void init(int n){
	cnt = 1;
	for (int i =1;i<=n;i++){
		head[i] = 0;
	}
}
void addEdge(int u, int v, int w){
	nxt[cnt] = head[u];
	to[cnt] = v;
	weight[cnt] = w;
	head[u] = cnt++;
}
int main(){
	cin>> n >> m;
	init(n);
	for (int i = 1, u, v, w;i<=m;i++){
		cin >> u >> v >> w;
		addEdge(u, v, w);
		addEdge(v, u, w);
	}
	vector<bool> visited(n+1, false);
	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> > heap;
	heap.emplace(0, 1); // (weight, v),因为比较器优先比较first
	long long ans = 0;
	int counts = 0;
	while(!heap.empty()){
		int w = heap.top().first;
		int v = heap.top().second;
		heap.pop();
		if(visited[v]){
			continue;
		}
		visited[v] = true;
		counts++;
		ans += w;
		if(counts == n){
			break;
		}
		for (int ei = head[v]; ei > 0; ei = nxt[ei]){
			if (!visited[to[ei]]){
				heap.emplace(weight[ei], to[ei]);
			}
		}
	}
	if (counts == n){
		cout << ans;
	}
	else{
		cout << "orz";
	}
}
```

之后有三道简单变形题，之后总结
