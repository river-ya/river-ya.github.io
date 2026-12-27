#include <bits/stdc++.h>
using namespace std;
const int maxn = 201;
const int maxm = 400001;
int k[maxn];
int que[maxm];
bool visited[maxn];
int a, b, n, l, r;
int main(){
	cin >> n >> a >> b;
	if (a == b){
		cout << 0;
		return 0;
	}
	for (int i = 1;i<=n;i++){
		cin >> k[i];
	}
	l = 0, r = 0;
	que[r++] = a;
	int level = 1;
	while (l < r){
		int sz = r - l;
		while (sz--){
			int cur = que[l++];
			int up = cur + k[cur], down = cur - k[cur];
			if (up == b || down == b){
				cout << level;
				return 0;
			}
			if(up <= n && !visited[up]){
				visited[up] = true;
				que[r++] = up;
			}
			if(down >= 1 && !visited[down]){
				visited[down] = true;
				que[r++] = down;
			}
		}
		level++;
	}
	cout << -1;
	return 0;
}
