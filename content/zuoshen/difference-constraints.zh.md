# 负环，差分约束

差分约束的两种形式：

形式1，给定若干个不等式，类似xi - xj <= ci,判断所有不等式是否有解，有解给出变量的一组解，其中xi,xj均为变量，ci为常量

形式2，给定若干个不等式，类似xi - xj >= ci,判断所有不等式是否有解，有解给出变量的一组解，其中xi,xj均为变量，ci为常量

形式1和形式2可以相互转化，形式1判断负环（最短路），形式2判断无限增加的环（最长路）

设置一个超级源点，然后利用spfa算法实现判断，时间复杂度为O(m * n),n为节点数，m为边数

得到一组变量的解（ans1, ans2, .. ansn) 那么就有无穷多解(ans1 + d, ans2+ d, .. ,ansn + d)

spfa细节提醒：
从一个可以到达所有节点的源点出发，如果任意节点进入队列次数 > 节点总数 - 1，说明有负环

## [luogu P5960 差分约束](https://www.luogu.com.cn/problem/P5960)

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, m;
const int maxn = 5002;
const int maxm = 10002;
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
	for (int i =0;i<m;i++){
		int u, v, w;
		cin >> u >> v >> w;
		addEdge(v, u, w); // 看准方向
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
						cout << "NO";
						return 0;
					}
					que[r++] = v;
					enter[v] = true;
				}
			}
		}
	}
	for(int i = 1;i<=n;i++){
		cout << distance[i] << ' ';
	}

}
```

## [luogu P4878 奶牛](https://www.luogu.com.cn/problem/P4878)

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, ml, md;
const int maxn = 1001;
const int maxm = 22001;
const int maxq = 1002002;
int head[maxn];
int nxt[maxm];
int to[maxm];
int weight[maxm];
int cnt, l, r;
int que[maxq];
bool enter[maxn];
int updatecnt[maxn];
long long dis[maxn];
void addEdge(int u, int v, int w){
    nxt[cnt] = head[u];
    to[cnt] = v;
    weight[cnt] = w;
    head[u] = cnt++;
}
// 返回是否存在可达负环
bool spfa(int start){
    l = 0, r = 0;
    fill(dis, dis + n + 1, LLONG_MAX);
    fill(enter, enter + n + 1, false);
    fill(updatecnt, updatecnt + n + 1, 0);
    dis[start] = 0;
    que[r++] = start;
    enter[start] = true;
    updatecnt[start]++;
    while(l < r){
        int u = que[l++];
        enter[u] = false;
        for(int ei = head[u]; ei > 0; ei = nxt[ei]){
            int v = to[ei];
            int w = weight[ei];
            if(dis[v] > dis[u] + w){
                dis[v] = dis[u] + w;
                if(!enter[v]){
                    if(++updatecnt[v] >= n + 1){
                        return true;
                    }
                    que[r++] = v;
                    enter[v] = true;
                }
            }
        }
    }
    return false;
}
int main(){
    cin >> n >> ml >> md;
    cnt = 1;
    // 好朋友：b - a <= w
    for(int i = 0, a, b, w; i < ml; i++){
        cin >> a >> b >> w;
        addEdge(a, b, w);
    }
    // 情敌：b - a >= w
    for(int i = 0, a, b, w; i < md; i++){
        cin >> a >> b >> w;
        addEdge(b, a, -w);
    }
    // 排队顺序约束,题目强调从左至右，缺了这个会出问题
    for(int i = 1; i < n; i++){
        addEdge(i + 1, i, 0);
    }
    for(int i = 1; i <= n; i++){
        addEdge(0, i, 0);
    }
    // 第一次SPFA：判断全图是否存在负环
    if(spfa(0)){
        cout << -1;
        return 0;
    }
    // 第二次SPFA：求1到n的最短路
    spfa(1);
    if(dis[n] == LLONG_MAX){
        cout << -2;
    }
    else{
        cout << dis[n];
    }
    return 0;
}
```

若干变量确定的差分约束建图

如果有些变量直接确定了值，如何判断给定的不等式关系是否有解？

超级源点的设计

1. 连通超级源点，比如0号点，向所有节点连接权值为0的有向边，保证图的连通性
2. 限制超级源点，比如n+1号点，然后对直接确定了值得节点连接一组正、负的边
3. 利用spfa判断负环，如果出现了负环说明有矛盾
4. 特别注意，连通超级源点和限制超级源点，一定要分离

## [luogu P4926 倍杀测量者](https://www.luogu.com.cn/problem/P4926)

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, s, t;
const int maxn = 1003;
const int maxm = 5005;
const int maxq = 2001;
int head[maxn];
int nxt[maxm];
int to[maxm];
double weight[maxm];
int cnt, l ,r;
bool enter[maxn];
int que[maxq];
int store[maxn][4];
int updatecnt[maxn];
int known[maxn];
void addEdge(int u, int v, double w){
	nxt[cnt] = head[u];
	to[cnt] = v;
	weight[cnt] = w;
	head[u] = cnt++;
}
bool check(double limit, vector<double> & distance){
	cnt = 1, l = 0, r = 0;
	fill(enter, enter + n + 2, false);
	fill(head, head + n + 2, 0);
	fill(distance.begin(), distance.end(), INT_MAX);
	fill(updatecnt, updatecnt + n + 2, 0);
	for (int i = 0;i<s;i++){
		if (store[i][0] == 1){
			if ((double)store[i][3] - limit > 0){
				addEdge(store[i][1], store[i][2], -log((double)store[i][3] - limit) );
			}
		}
		else{
			addEdge(store[i][1], store[i][2], log((double)store[i][3] + limit));
		}
	}
	for(int i = 0;i<=n;i++){
		addEdge(0, i, 0);
	}
	for(int i = 1;i<=n;i++){
		if(known[i] != 0){
			int u = i, w = known[i];
			addEdge(n+1, u, log(w));
			addEdge(u, n+1, -log(w));
		}
	} 
	distance[0] = 0;
	que[r] = 0;
	r = (r + 1) % maxq;
	enter[0] = true;
	while(l != r){
		int u = que[l];
		l = (l + 1) % maxq;
		enter[u] = false;
		for (int ei = head[u]; ei > 0; ei = nxt[ei]){
			int v = to[ei];
			double w = weight[ei];
			if (distance[v] > distance[u] + w){
				distance[v] = distance[u] + w;
				if (!enter[v]){
					que[r] = v;
					r = (r + 1) % maxq;
					enter[v] = true;
					if (++updatecnt[v] >= n + 2){
						return false;
					}
				}
			}
		}
	}
	return true;
} 
int main(){
	cin >> n >>s >> t;
	
	vector<double> distance(n+2);
	double left = 0, right = pow(10, 10), m, ans = -1;
	for(int i = 0;i<s;i++){
		cin >> store[i][0] >> store[i][1] >>store[i][2] >> store[i][3];
	}
	for (int i = 0;i<t;i++){
		int u, w;
		cin >> u >> w;
		known[u] = w;
	}
	if(check(0, distance)){
		cout << -1;
		return 0;
	}
	while(right - left >= 1e-7){
		m = left + (right - left) / 2;
		if(check(m, distance)){
			ans = m;
			right = m - 1e-7;
		}
		else{
			left = m + 1e-7;
		}
	}
	printf("%.6lf", ans); //待会考虑-1 
} 
```
