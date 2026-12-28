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
