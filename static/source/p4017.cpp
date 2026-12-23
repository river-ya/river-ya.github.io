#include <bits/stdc++.h>
using namespace std;
int n, m;
const int maxn = 5005;
const int maxm = 500005;
const int mod = 80112002;
int to[maxm];
int nxt[maxm];
int head[maxn];
int message[maxn];
int cnt = 0;
void addEdge(int u, int v){
	nxt[cnt] = head[u];
	to[cnt] = v;
	head[u] = cnt++;
}
int main(){
	cnt = 1;
	cin >> n >> m;
	vector<int> indegree(n + 1, 0);
	for (int i = 0;i<m;i++){
		int x, y;
		cin >> x >> y;
		addEdge(x, y);
		indegree[y]++;
	}
	vector<int> que(n, 0);
	int l = 0, r = 0;
	for (int i = 1;i<=n;i++){
		if (indegree[i] == 0){
			que[r++] = i;
			message[i] = 1;//最底层开始有1条链
		}
	}
	int ans = 0;
	while (l < r){
		int cur = que[l++];
		if (head[cur] == 0){
			//当前节点出度为0
			ans = (ans + message[cur]) % mod;
		}
		for (int ei = head[cur]; ei > 0; ei = nxt[ei]){
			message[to[ei]] = (message[to[ei]] + message[cur]) % mod;
			if (--indegree[to[ei]] == 0){
				que[r++] = to[ei];
			}
		}
	}
	cout << ans;
}
