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
