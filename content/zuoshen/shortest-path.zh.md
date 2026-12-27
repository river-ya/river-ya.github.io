# Floyd

```cpp
#include <bits/stdc++.h>
using namespace std;
const int maxn = 100;
void floyd(int n){
    //枚举每个跳点
    int distance[maxn][maxn] = {0};
    //注意 ： 跳点要最先枚举
    for (int bridge = 0; bridge < n; bridge++){
        for (int i = 0;i<n;i++){
            for (int j = 0;j<n;j++){
                // i -> …… bridge …… -> j
                // distance[i][j] 能不能缩短
                if (distance[i][bridge] != INT_MAX && distance[bridge][j] != INT_MAX && distance[i][j] > distance[i][bridge] + distance[bridge][j]){
                    distance[i][j] = distance[i][bridge] + distance[bridge][j];
                }
            }
        }
    }
}
```

# Dijkstra算法，分层图最短路

Dijkstra算法：给定一个源点，求解从源点到每个点的最短路径长度，单源最短路径算法

适用范围：**有向图/无向图，边的权值没有负数**

普通堆使用的Dijkstra算法，最普遍，最常用

算法核心过程：

1. 节点弹出就忽略

2. 节点没弹出过,处理所有边，让其他没弹出的节点，距离变小的记录加入堆

普通堆实现的Dijkstra算法，时间复杂度O(m * log m)，m为边数

1. distance[i]表示从源点到i点的最短距离，visited[i]表示i节点是否从小根堆弹出过

2. 准备好小根堆，小根堆存放记录，（x点，源点到x点的距离),小根堆根据距离组织

3. 另distance[源点] = 0，（源点，0）进入小根堆

4. 从小根堆弹出（u点，源点到u点的距离）

   * 如果visited[u] == true,不做任何处理，重复步骤4

   * 如果visited[u] == false,令visited[u] = true，u就算弹出过了

     然后考察u的每一条边，假设某边去往v，边权为w

     * 如果visited[v] == false && distance[u] + w < distance [v]

       令distance[v]  = distance[u] + w,把（v, distance[u] + w）加入小根堆

     * 处理完u的每一条边之后，重复步骤4

5. 小根堆为空过程结束，distance表记录了源点到每个节点的最短距离

## [leetcode 743 网络延迟时间](https://leetcode.cn/problems/network-delay-time/description/)

有 `n` 个网络节点，标记为 `1` 到 `n`。

给你一个列表 `times`，表示信号经过 **有向** 边的传递时间。 `times[i] = (ui, vi, wi)`，其中 `ui` 是源节点，`vi` 是目标节点， `wi` 是一个信号从源节点传递到目标节点的时间。

现在，从某个节点 `K` 发出一个信号。需要多久才能使所有节点都收到信号？如果不能使所有节点收到信号，返回 `-1` 。



**示例 1：**

![img](https://assets.leetcode.com/uploads/2019/05/23/931_example_1.png)

```
输入：times = [[2,1,1],[2,3,1],[3,4,1]], n = 4, k = 2
输出：2
```

**示例 2：**

```
输入：times = [[1,2,1]], n = 2, k = 1
输出：1
```

**示例 3：**

```
输入：times = [[1,2,1]], n = 2, k = 2
输出：-1
```



**提示：**

- `1 <= k <= n <= 100`
- `1 <= times.length <= 6000`
- `times[i].length == 3`
- `1 <= ui, vi <= n`
- `ui != vi`
- `0 <= wi <= 100`
- 所有 `(ui, vi)` 对都 **互不相同**（即，不含重复边）

```cpp
const int maxn = 101;
const int maxm = 6001;
int head[maxn];
int nxt[maxm];
int to[maxm];
int cnt;
int weight[maxm];
class Solution {
public:
	struct cmp{
		bool operator()(const pair<int, int> & a, const pair<int, int> & b) const {
			return a.second > b.second;
		}
	};
	void init(int n){
		cnt = 1;
		for (int i = 1;i<=n;i++){
			head[i] = 0;
		}
	}
	void addEdge(int u, int v, int w){
		nxt[cnt] = head[u];
		to[cnt] = v;
		weight[cnt] = w;
		head[u] = cnt++;
	}
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        int m = times.size();
        init(n);
        for (auto & edge : times){
        	addEdge(edge[0], edge[1], edge[2]);
		}
		vector<int> distance(n+1, INT_MAX);
		distance[k]= 0;
		vector<bool> visited(n+1, false);
		priority_queue<pair<int, int>, vector<pair<int, int>>, cmp> heap;
		heap.push({k, 0});
        while (!heap.empty()){
        	auto [u, _] = heap.top(); // devc++尽量不要这么写，不支持c++17
        	heap.pop();
        	if(visited[u]){
        		continue;
			}
			visited[u] = true;
			for (int ei = head[u]; ei > 0; ei = nxt[ei]){
				int v = to[ei];
				int w = weight[ei];
				if(visited[v] == false && distance[u] + w < distance[v]){
					distance[v] = distance[u] + w;
					heap.push({v, distance[v]});
				}
			}
		}
		int ans = 0;
		for(int i = 1; i <= n;i++){
			ans = max(ans, distance[i]);
		}
		return ans == INT_MAX ? -1 : ans;
    }
};
```

## [leetcode 1631 最小体力消耗路径](https://leetcode.cn/problems/path-with-minimum-effort/)

你准备参加一场远足活动。给你一个二维 `rows x columns` 的地图 `heights` ，其中 `heights[row][col]` 表示格子 `(row, col)` 的高度。一开始你在最左上角的格子 `(0, 0)` ，且你希望去最右下角的格子 `(rows-1, columns-1)` （注意下标从 **0** 开始编号）。你每次可以往 **上**，**下**，**左**，**右** 四个方向之一移动，你想要找到耗费 **体力** 最小的一条路径。

一条路径耗费的 **体力值** 是路径上相邻格子之间 **高度差绝对值** 的 **最大值** 决定的。

请你返回从左上角走到右下角的最小 **体力消耗值** 。



**示例 1：**

![img](https://assets.leetcode.cn/aliyun-lc-upload/uploads/2020/10/25/ex1.png)

```
输入：heights = [[1,2,2],[3,8,2],[5,3,5]]
输出：2
解释：路径 [1,3,5,3,5] 连续格子的差值绝对值最大为 2 。
这条路径比路径 [1,2,2,2,5] 更优，因为另一条路径差值最大值为 3 。
```

**示例 2：**

![img](https://assets.leetcode.cn/aliyun-lc-upload/uploads/2020/10/25/ex2.png)

```
输入：heights = [[1,2,3],[3,8,4],[5,3,5]]
输出：1
解释：路径 [1,2,3,4,5] 的相邻格子差值绝对值最大为 1 ，比路径 [1,3,5,3,5] 更优。
```

**示例 3：**

![img](https://assets.leetcode.cn/aliyun-lc-upload/uploads/2020/10/25/ex3.png)

```
输入：heights = [[1,2,1,1,1],[1,2,1,2,1],[1,2,1,2,1],[1,2,1,2,1],[1,1,1,2,1]]
输出：0
解释：上图所示路径不需要消耗任何体力。
```



**提示：**

- `rows == heights.length`
- `columns == heights[i].length`
- `1 <= rows, columns <= 100`
- `1 <= heights[i][j] <= 106`

乍一看以为是普通dp，但是由于题目允许上下左右四个方向移动，状态之间存在循环依赖。需要使用dj算法的dp

```cpp
int dx[] = {0, 0, -1, 1};
int dy[] = {1, -1, 0, 0};
struct node{
	int x, y, w;
};
class Solution {
public:
	struct cmp{
		bool operator()(const node & a, const node & b) const {
			return a.w > b.w;
		}
	};
    int minimumEffortPath(vector<vector<int>>& heights) {
        int n = heights.size();
        int m = heights[0].size();// (i, j) 当成原来的点
		vector<vector<int>> distance(n, vector<int> (m, INT_MAX));
		vector<vector<bool>> visited(n, vector<bool> (m, false));
		priority_queue<node, vector<node>, cmp> heap;
		distance[0][0] = 0;
		heap.push({0, 0, 0});
		while (!heap.empty()){
			node ele = heap.top();
            heap.pop();
			int x = ele.x;
			int y = ele.y;
			int c = ele.w;
			if(visited[x][y]){
				continue;
			}
			if (x == n - 1 && y == m - 1){
				return c;
			}
			visited[x][y] = true;
			for (int i = 0, nx, ny;i<4;i++){
				nx = x + dx[i];
				ny = y + dy[i];
				if (nx >= 0 && nx < n && ny >= 0 && ny < m && visited[nx][ny] == false){
					int nc = max(c, abs(heights[nx][ny] - heights[x][y]));
					if (nc < distance[nx][ny]){
						distance[nx][ny] = nc;
						heap.push({nx, ny, nc});
					}
				}
			}
		}
		return -1;
    }
};
//二分答案 + BFS/DFS
class Solution {
public:
    int dx[4] = {0, 0, -1, 1};
    int dy[4] = {1, -1, 0, 0};
    bool check(vector<vector<int>>& heights, int limit) {
        int n = heights.size();
        int m = heights[0].size();
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        queue<pair<int, int>> que;
        que.push({0, 0});
        visited[0][0] = true;
        while (!que.empty()) {
            int x = que.front().first;
            int y = que.front().second;
            que.pop();
            if (x == n - 1 && y == m - 1)
                return true;
            for (int i = 0; i < 4; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];
                if (nx >= 0 && nx < n &&
                    ny >= 0 && ny < m &&
                    !visited[nx][ny] &&
                    abs(heights[nx][ny] - heights[x][y]) <= limit) {
                    visited[nx][ny] = true;
                    que.push({nx, ny});
                }
            }
        }
        return false;
    }
    int minimumEffortPath(vector<vector<int>>& heights) {
        int l = 0, r = 1000000;
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (check(heights, mid)) {
                r = mid;
            }
            else {
                l = mid + 1;
            }
        }
        return l;
    }
};
//Kruskal（并查集）
//将每一个格子视为图中的一个节点，相邻格子的高度差视为无向边的权值。
//1. 建立所有相邻格子之间的边。
//2. 按照边权从小到大排序。
//3. 使用并查集依次合并边的两个端点。
//4. 当起点和终点首次连通时，当前边的权值就是答案。
class Solution {
public:
    struct Edge {
        int u, v, w;
    };
    vector<int> father;
    vector<int> setsize;
    void initSet(int n) {
        father.resize(n);
        setsize.resize(n, 1);
        for (int i = 0; i < n; i++) {
            father[i] = i;
        }
    }
    int findSet(int x) {
        if (father[x] != x) {
            father[x] = findSet(father[x]);
        }
        return father[x];
    }
    void unionSet(int x, int y) {
        int fx = findSet(x);
        int fy = findSet(y);
        if (fx == fy) return;
        if (setsize[fx] >= setsize[fy]) {
            father[fy] = fx;
            setsize[fx] += setsize[fy];
        }
        else {
            father[fx] = fy;
            setsize[fy] += setsize[fx];
        }
    }
    static bool cmp(const Edge& a, const Edge& b) {
        return a.w < b.w;
    }
    int minimumEffortPath(vector<vector<int>>& heights) {
        int n = heights.size();
        int m = heights[0].size();
        if (n * m == 1) return 0;
        initSet(n * m);
        vector<Edge> edges;
        // 建立所有无向边
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                int u = i * m + j;
                // 向右建边
                if (j + 1 < m) {
                    int v = i * m + j + 1;
                    int w = abs(heights[i][j] - heights[i][j + 1]);
                    edges.push_back({u, v, w});
                }
                // 向下建边
                if (i + 1 < n) {
                    int v = (i + 1) * m + j;
                    int w = abs(heights[i][j] - heights[i + 1][j]);
                    edges.push_back({u, v, w});
                }
            }
        }
        sort(edges.begin(), edges.end(), cmp);
        for (int i = 0; i < edges.size(); i++) {
            unionSet(edges[i].u, edges[i].v);
            if (findSet(0) == findSet(n * m - 1)) {
                return edges[i].w;
            }
        }
        return -1;
    }
};
```

## [leetcode 778 水位上升的泳池中游泳](https://leetcode.cn/problems/swim-in-rising-water/description/)

在一个 `n x n` 的整数矩阵 `grid` 中，每一个方格的值 `grid[i][j]` 表示位置 `(i, j)` 的平台高度。

当开始下雨时，在时间为 `t` 时，水池中的水位为 `t` 。你可以从一个平台游向四周相邻的任意一个平台，但是前提是此时水位必须同时淹没这两个平台。假定你可以瞬间移动无限距离，也就是默认在方格内部游动是不耗时的。当然，在你游泳的时候你必须待在坐标方格里面。

你从坐标方格的左上平台 `(0，0)` 出发。返回 *你到达坐标方格的右下平台 `(n-1, n-1)` 所需的最少时间 。*



**示例 1:**

![img](https://assets.leetcode.com/uploads/2021/06/29/swim1-grid.jpg)

```
输入: grid = [[0,2],[1,3]]
输出: 3
解释:
时间为0时，你位于坐标方格的位置为 (0, 0)。
此时你不能游向任意方向，因为四个相邻方向平台的高度都大于当前时间为 0 时的水位。
等时间到达 3 时，你才可以游向平台 (1, 1). 因为此时的水位是 3，坐标方格中的平台没有比水位 3 更高的，所以你可以游向坐标方格中的任意位置
```

**示例 2:**

![img](https://assets.leetcode.com/uploads/2021/06/29/swim2-grid-1.jpg)

```
输入: grid = [[0,1,2,3,4],[24,23,22,21,5],[12,13,14,15,16],[11,17,18,19,20],[10,9,8,7,6]]
输出: 16
解释: 最终的路线用加粗进行了标记。
我们必须等到时间为 16，此时才能保证平台 (0, 0) 和 (4, 4) 是连通的
```



**提示:**

- `n == grid.length`
- `n == grid[i].length`
- `1 <= n <= 50`
- `0 <= grid[i][j] < n2`
- `grid[i][j]` 中每个值 **均无重复**

```cpp
int dx[] = {0, 0, -1, 1};
int dy[] = {1, -1, 0, 0};
struct node{
	int x, y, w;
};
class Solution {
public:
	struct cmp{
		bool operator()(const node & a, const node & b) const {
			return a.w > b.w;
		}
	};
    int swimInWater(vector<vector<int>>& heights) {
        int n = heights.size();
        int m = heights[0].size();// (i, j) 当成原来的点
		vector<vector<int>> distance(n, vector<int> (m, INT_MAX));
		vector<vector<bool>> visited(n, vector<bool> (m, false));
		priority_queue<node, vector<node>, cmp> heap;
		distance[0][0] = heights[0][0];
		heap.push({0, 0, distance[0][0]});
		while (!heap.empty()){
			node ele = heap.top();
            heap.pop();
			int x = ele.x;
			int y = ele.y;
			int c = ele.w;
			if(visited[x][y]){
				continue;
			}
			if (x == n - 1 && y == m - 1){
				return c;
			}
			visited[x][y] = true;
			for (int i = 0, nx, ny;i<4;i++){
				nx = x + dx[i];
				ny = y + dy[i];
				if (nx >= 0 && nx < n && ny >= 0 && ny < m && visited[nx][ny] == false){
					int nc = max(c, heights[nx][ny]);
					if (nc < distance[nx][ny]){
						distance[nx][ny] = nc;
						heap.push({nx, ny, nc});
					}
				}
			}
		}
		return -1;
    }
};
```

## [leetcode 864 获取所有钥匙的最短路径](https://leetcode.cn/problems/shortest-path-to-get-all-keys/description/)

给定一个二维网格 `grid` ，其中：

- '.' 代表一个空房间
- '#' 代表一堵墙
- '@' 是起点
- 小写字母代表钥匙
- 大写字母代表锁

我们从起点开始出发，一次移动是指向四个基本方向之一行走一个单位空间。我们不能在网格外面行走，也无法穿过一堵墙。如果途经一个钥匙，我们就把它捡起来。除非我们手里有对应的钥匙，否则无法通过锁。

假设 k 为 钥匙/锁 的个数，且满足 `1 <= k <= 6`，字母表中的前 `k` 个字母在网格中都有自己对应的一个小写和一个大写字母。换言之，每个锁有唯一对应的钥匙，每个钥匙也有唯一对应的锁。另外，代表钥匙和锁的字母互为大小写并按字母顺序排列。

返回获取所有钥匙所需要的移动的最少次数。如果无法获取所有钥匙，返回 `-1` 。



**示例 1：**

![img](https://assets.leetcode.com/uploads/2021/07/23/lc-keys2.jpg)

```
输入：grid = ["@.a..","###.#","b.A.B"]
输出：8
解释：目标是获得所有钥匙，而不是打开所有锁。
```

**示例 2：**

![img](https://assets.leetcode.com/uploads/2021/07/23/lc-key2.jpg)

```
输入：grid = ["@..aA","..B#.","....b"]
输出：6
```

**示例 3:**

![img](https://assets.leetcode.com/uploads/2021/07/23/lc-keys3.jpg)

```
输入: grid = ["@Aa"]
输出: -1
```



**提示：**

- `m == grid.length`
- `n == grid[i].length`
- `1 <= m, n <= 30`
- `grid[i][j]` 只含有 `'.'`, `'#'`, `'@'`, `'a'-'f'` 以及 `'A'-'F'`
- 钥匙的数目范围是 `[1, 6]`
- 每个钥匙都对应一个 **不同** 的字母
- 每个钥匙正好打开一个对应的锁

```cpp
const int maxn = 31;
const int maxm = 31;
const int maxk = 6;
int dx[] = {0, 0, -1, 1};
int dy[] = {1, -1, 0, 0};
bool visited[maxn][maxn][1<<maxk];
int que[maxn * maxn * (1 << maxk)][3];
int l, r, key;
class Solution {
public:
    int shortestPathAllKeys(vector<string>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        l = 0, r = 0, key = 0;
        for (int i = 0;i<n;i++){
        	for (int j = 0; j<m;j++){
        		for(int k = 0;k<(1 << maxk);k++){
        			visited[i][j][k] = false;
				}
				if (grid[i][j] == '@'){
					que[r][0] = i;
					que[r][1] = j;
					que[r++][2] = 0;
					visited[i][j][0] = true;
				}
				if (grid[i][j] >= 'a' && grid[i][j] <= 'f'){
					key |= 1 << (grid[i][j] - 'a');
				}
			}
		}
		int level = 1;
		while (l< r){
			for (int k = 0, sz = r - l; k < sz; k++){
				int x = que[l][0], y = que[l][1], s = que[l++][2];
				for (int i = 0, nx, ny, ns;i <4;i++){
					nx = x + dx[i];
					ny = y + dy[i];
					ns = s;
					if (nx < 0 || nx >= n || ny < 0 || ny >= m || grid[nx][ny] == '#'){
						continue;
					}
					if(grid[nx][ny] >= 'A' && grid[nx][ny] <= 'F'&& ((ns & (1 << (grid[nx][ny] - 'A'))) == 0)){
						continue;
					}
					if(grid[nx][ny] >= 'a' && grid[nx][ny] <= 'f'){
						ns |= 1 << (grid[nx][ny] - 'a');
					}
					if (ns == key){
						return level;
					}
					if(!visited[nx][ny][ns]){
						visited[nx][ny][ns] = true;
						que[r][0] = nx;
						que[r][1] = ny;
						que[r++][2] = ns;
					}

				}
			}
			level++;
		}
		return -1;
    }
};
```

## [leetcode LCP35 电动车游城市](https://leetcode.cn/problems/DFPeFJ/description/)

小明的电动车电量充满时可行驶距离为 `cnt`，每行驶 1 单位距离消耗 1 单位电量，且花费 1 单位时间。小明想选择电动车作为代步工具。地图上共有 N 个景点，景点编号为 0 ~ N-1。他将地图信息以 `[城市 A 编号,城市 B 编号,两城市间距离]` 格式整理在在二维数组 `paths`，表示城市 A、B 间存在双向通路。初始状态，电动车电量为 0。每个城市都设有充电桩，`charge[i]` 表示第 i 个城市每充 1 单位电量需要花费的单位时间。请返回小明最少需要花费多少单位时间从起点城市 `start` 抵达终点城市 `end`。

**示例 1：**

```
输入：paths = [[1,3,3],[3,2,1],[2,1,3],[0,1,4],[3,0,5]], cnt = 6, start = 1, end = 0, charge = [2,10,4,1]
输出：43
解释：最佳路线为：1->3->0。 在城市 1 仅充 3 单位电至城市 3，然后在城市 3 充 5 单位电，行驶至城市 0。 充电用时共 3*10 + 5*1= 35 行驶用时 3 + 5 = 8，此时总用时最短 43。
```

![image.png](https://pic.leetcode.cn/1616125304-mzVxIV-image.png?x-oss-process=image%2Fformat%2Cwebp)

**示例 2：**

```
输入：paths = [[0,4,2],[4,3,5],[3,0,5],[0,1,5],[3,2,4],[1,2,8]], cnt = 8, start = 0, end = 2, charge = [4,1,1,3,2]
输出：38
解释：最佳路线为：0->4->3->2。 城市 0 充电 2 单位，行驶至城市 4 充电 8 单位，行驶至城市 3 充电 1 单位，最终行驶至城市 2。 充电用时 4*2+2*8+3*1 = 27 行驶用时 2+5+4 = 11，总用时最短 38。
```

**提示：**

- `1 <= paths.length <= 200`
- `paths[i].length == 3`
- `2 <= charge.length == n <= 100`
- `0 <= path[i][0],path[i][1],start,end < n`
- `1 <= cnt <= 100`
- `1 <= path[i][2] <= cnt`
- `1 <= charge[i] <= 100`
- 题目保证所有城市相互可以到达

```cpp
const int maxn = 101;
const int maxm = 401;
int head[maxn];
int nxt[maxm];
int to[maxm];
int weight[maxm];
int cnt;
class Solution {
public:
	void init(int n){
		for (int i = 0;i<n;i++){
			head[i] = 0;
		}
		cnt = 1;
	}
	void addEdge(int u, int v, int w){
		nxt[cnt] = head[u];
		to[cnt] = v;
		weight[cnt] = w;
		head[u] = cnt++;
	}
	struct node{
		int cost, city, power;
	};
	struct cmp{
		bool operator()(const node & a, const node & b) const {
			return a.cost > b.cost;
		}
	};
    int electricCarPlan(vector<vector<int>>& paths, int cnt, int start, int end, vector<int>& charge) {
    	int n = charge.size();
		init(n);
		for (auto & edge : paths){
			addEdge(edge[0], edge[1], edge[2]);
            addEdge(edge[1], edge[0], edge[2]);
		}
		vector<vector<int>> distance(n+1, vector<int> (cnt+1, INT_MAX));
		vector<vector<bool>> visited(n+1, vector<bool> (cnt+1, false));
		priority_queue<node, vector<node> , cmp> heap;
		heap.push({0, start, 0});
		while(!heap.empty()){
			node tmp = heap.top();
			int cost = tmp.cost, cur = tmp.city, power = tmp.power;
			heap.pop();
			if (visited[cur][power]){
				continue;
			}
			if(cur == end){
				return cost;
			}
			visited[cur][power] = true;
			if(power < cnt){
				//充一格电
				if(!visited[cur][power+1] && cost + charge[cur] < distance[cur][power+1]){
					distance[cur][power+1] = cost + charge[cur];
					heap.push({distance[cur][power+1], cur, power + 1});
				}
			}
			for(int ei = head[cur]; ei > 0; ei = nxt[ei]){
				//不充电直接去下一个点
				int v = to[ei];
				int w = weight[ei];
				if (power >= w && !visited[v][power - w] && cost + w < distance[v][power-w]){
					distance[v][power-w] = cost + w;
					heap.push({distance[v][power-w], v, power-w});
				}
			}
		}
		return -1;
    }
};
```

# A*，Floyd，Bellman-Ford与SPFA

## A*算法

指定源点，指定目标点，求源点到目标点的最短距离

相比于DJ算法，增加了当前点到终点的预估函数

在堆中根据 从源点出发到达当前点的距离 + 当前点到终点的预估距离 来进行排序

剩下的所有细节和Dijkstra算法完全一致



预估函数要求：当前点到终点的预估距离 <= 当前点到终点的真实最短距离

预估函数是一种吸引力

1）合适的吸引力会提升算法的速度，吸引力过强会出现错误

2）保证预估距离 <= 真实最短距离的情况下，尽量接近真实最短距离，可以做到功能正确且最快

预估距离经常选择：

曼哈顿距离，欧式距离，对角线距离（行列差值最大值）

## Floyd算法

得到图中任意两点之间的最短距离

时间复杂度O(n^3)， 空间复杂度O(n ^ 2)，常数时间小，容易实现

适用于任何图，不管有向无向，不管边权正负、但是不能有负环（保证最短路存在）

过程简述：

distance[i] [j] 表示i和j之间的最短距离

distance[i] [j] = min(distance[i] [j], distance[i] [k] + distance[k] [j]])，枚举所有的k即可

```cpp
void floyd(){
	//注意，跳板要最先枚举
	for (int bridge = 0;bridge < n;bridge++){
		for (int i = 0;i<n;i++){
			for (int j = 0;j<n;j++){
				// distance[i][j] 能不能缩短
				if (distance[i][bridge] != INT_MAX && distance[bridge][j] != INT_MAX && distance[i][bridge] + distance[bridge][j] < distance[i][j]){
					distance[i][j] = distance[i][bridge] + distance[bridge][j];
				}
			}
		}
	}
}
```

## Bellman-Ford算法

解决可以有负权边但是不能有负环（保证最短路存在）的图，单源最短路算法

松弛操作

假设源点为A，从A到任意点F的最短距离为distance[F]

假设从点P出发某条边，去往点S,边权为W

如果发现，distance[P] + W < distance[S]，也就是通过该边可以让distance[S]变小

那么就说，P出发的这条边对点S进行了松弛操作

Bellman-Ford过程

1. 每一轮考察每条边，每条边都尝试进行松弛操作，那么若干点的distance会变小
2. 当某一轮发现不再有松弛操作出现后，算法停止

时间复杂度

假设点的数量为N，边的数量为M，每一轮的时间复杂度为O(M)

最短路存在的情况下，因为1次松弛操作会在前驱节点对应的路径上增加一条边

如果有限的最短路存在，那么一定能找到一条不重复经过节点的最短路径（简单路径）。

假设路径中存在环：

- 正权环：删除后路径更短。
- 零权环：删除后路径长度不变。
- 负权环：如果它能够从起点到达且能够通向目标节点，那么不存在有限的最短距离。

因此，在有限最短路存在的情况下，可以选择一条不包含环的最短路径。

图中只有 n 个节点，不重复经过节点的路径最多包含 $n-1$ 条边。

而从源点出发到任何点的最短路最多走过全部的n个点，所以松弛的轮数必然是 <= n - 1

所以Bellman-Ford时间复杂度为O（M * N）



重要推广，判断从某个点出发能不能到达负环

轮数超过n-1说明到达了负环

如果发现从A出发，在第n轮时松弛操作仍然存在，说明从A点出发能够到达一个负环

## [leetcode 787 K 站中转内最便宜的航班](https://leetcode.cn/problems/cheapest-flights-within-k-stops/description/)

有 `n` 个城市通过一些航班连接。给你一个数组 `flights` ，其中 `flights[i] = [fromi, toi, pricei]` ，表示该航班都从城市 `fromi` 开始，以价格 `pricei` 抵达 `toi`。

现在给定所有的城市和航班，以及出发城市 `src` 和目的地 `dst`，你的任务是找到出一条最多经过 `k` 站中转的路线，使得从 `src` 到 `dst` 的 **价格最便宜** ，并返回该价格。 如果不存在这样的路线，则输出 `-1`。



**示例 1：**

![img](https://assets.leetcode.com/uploads/2022/03/18/cheapest-flights-within-k-stops-3drawio.png)

```
输入:
n = 4, flights = [[0,1,100],[1,2,100],[2,0,100],[1,3,600],[2,3,200]], src = 0, dst = 3, k = 1
输出: 700
解释: 城市航班图如上
从城市 0 到城市 3 经过最多 1 站的最佳路径用红色标记，费用为 100 + 600 = 700。
请注意，通过城市 [0, 1, 2, 3] 的路径更便宜，但无效，因为它经过了 2 站。
```

**示例 2：**

![img](https://assets.leetcode.com/uploads/2022/03/18/cheapest-flights-within-k-stops-1drawio.png)

```
输入:
n = 3, edges = [[0,1,100],[1,2,100],[0,2,500]], src = 0, dst = 2, k = 1
输出: 200
解释:
城市航班图如上
从城市 0 到城市 2 经过最多 1 站的最佳路径标记为红色，费用为 100 + 100 = 200。
```

**示例 3：**

![img](https://assets.leetcode.com/uploads/2022/03/18/cheapest-flights-within-k-stops-2drawio.png)

```
输入：n = 3, flights = [[0,1,100],[1,2,100],[0,2,500]], src = 0, dst = 2, k = 0
输出：500
解释：
城市航班图如上
从城市 0 到城市 2 不经过站点的最佳路径标记为红色，费用为 500。
```

**提示：**

- `2 <= n <= 100`
- `0 <= flights.length <= (n * (n - 1) / 2)`
- `flights[i].length == 3`
- `0 <= fromi, toi < n`
- `fromi != toi`
- `1 <= pricei <= 104`
- 航班没有重复，且不存在自环
- `0 <= src, dst, k < n`
- `src != dst`

```cpp
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int start, int target, int k) {
        vector<int> cur(n, INT_MAX); // 老表
        cur[start] = 0;
        for (int i = 0; i <= k; i++) {
            vector<int> nxt = cur; //新表
            for (auto & edge : flights) {
                // a -> b, 权重 w
                if (cur[edge[0]] != INT_MAX) {
                    nxt[edge[1]] = min(nxt[edge[1]], cur[edge[0]] + edge[2]);
                }
            }
            cur = move(nxt);
        }
        return cur[target] == INT_MAX ? -1 : cur[target];
    }
};
```

## SPFA

很轻易就能发现，每一轮考察所有的边看看能否做松弛操作时不必要的

因为只有上一次被某条松弛过的节点，所连接的边，才有可能引起下一次的松弛操作

所以用队列来维护“这一轮哪些节点的distance变小了”

下一轮只需要对这些点的所有边，考察有没有松弛操作即可



SPFA只优化了常数时间，时间复杂度还是O(n * m)

没有负权边还是用DJ算法



1）适用于小图

2）解决有负边的图的单源最短路径问题

3）可以判断从某个点出发是否能遇到负环，**如果想判断整张有向图有没有负环，需要设置虚拟源点**（超级源点到所有点的距离为0）

4）并行计算时会有很大优势，因为每一轮多点判断松弛操作时相互独立的，可以交给多线程处理

## [luogu P3385 负环](https://www.luogu.com.cn/problem/P3385)

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, m;
using ll = long long;
const int maxn = 2001;
const int maxm = 6001;
const int maxq = 4000001;
int head[maxn];
int nxt[maxm];
int to[maxm];
int weight[maxm];
ll dis[maxn];
int updatecnt[maxn]; //节点被松弛的次数
bool enter[maxn];
int que[maxq];
int l, r, cnt;
void addEdge(int u, int v, int w){
	nxt[cnt] = head[u];
	to[cnt] = v;
	weight[cnt] = w;
	head[u] = cnt++;
}
// 返回从顶点 1 出发是否存在可达负环
bool spfa(){
	dis[1] = 0;
	updatecnt[1]++;
	que[r++] = 1;
	enter[1] = true;
	while (l < r){
		int u = que[l++];
		enter[u] = false;
		for (int ei = head[u]; ei > 0; ei = nxt[ei]){
			int v = to[ei];
			int w = weight[ei];
			if (dis[v] > dis[u] + w){
				dis[v] = dis[u] + w;
				if (!enter[v]){
					if (++updatecnt[v] >= n){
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
	int cases;
	cin >> cases;
	while(cases--){
		cnt = 1, l = 0, r = 0;
		cin >> n >> m;
		fill(head + 1, head + n + 1, 0);
		fill(dis + 1, dis + n + 1, LLONG_MAX);
		fill(enter + 1, enter + n + 1, 0);
		fill(updatecnt + 1, updatecnt + n + 1, 0);
		for (int i = 0;i<m;i++){
			int u, v, w;
			cin >> u >> v >> w;
			addEdge(u, v, w);
			if (w >= 0){
				addEdge(v, u, w);
			}
		}
		cout << (spfa() ? "YES" : "NO" )<< '\n';

	}

}
```
