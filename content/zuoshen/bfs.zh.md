# BFS及其扩展

bfs的特点是逐层扩散，从源头点到目标点扩散了基几层，最短路就是多少

bfs可以使用的特征是 **任意两个节点之间的相互距离相同（无向图）**

bfs开始时，可以是**单个源头或多个源头**

bfs频繁使用队列，形式可以是**单点弹出或整层弹出**

bfs进行时，**进入队列的节点需要标记状态，防止同一个节点重复进出队列**

bfs进行时，可能会包含 **剪枝策略的设计**

bfs是一个理解难度很低的算法， 难点在于 **节点如何找到路，路的展开和剪枝设计**

## [leetcode 1162 地图分析](https://leetcode.cn/problems/as-far-from-land-as-possible/description/)

你现在手里有一份大小为 `n x n` 的 网格 `grid`，上面的每个 单元格 都用 `0` 和 `1` 标记好了。其中 `0` 代表海洋，`1` 代表陆地。

请你找出一个海洋单元格，这个海洋单元格到离它最近的陆地单元格的距离是最大的，并返回该距离。如果网格上只有陆地或者海洋，请返回 `-1`。

我们这里说的距离是「曼哈顿距离」（ Manhattan Distance）：`(x0, y0)` 和 `(x1, y1)` 这两个单元格之间的距离是 `|x0 - x1| + |y0 - y1|` 。



**示例 1：**

**![img](https://assets.leetcode.cn/aliyun-lc-upload/uploads/2019/08/17/1336_ex1.jpeg)**

```
输入：grid = [[1,0,1],[0,0,0],[1,0,1]]
输出：2
解释：
海洋单元格 (1, 1) 和所有陆地单元格之间的距离都达到最大，最大距离为 2。
```

**示例 2：**

**![img](https://assets.leetcode.cn/aliyun-lc-upload/uploads/2019/08/17/1336_ex2.jpeg)**

```
输入：grid = [[1,0,0],[0,0,0],[0,0,0]]
输出：4
解释：
海洋单元格 (2, 2) 和所有陆地单元格之间的距离都达到最大，最大距离为 4。
```



**提示：**



- `n == grid.length`
- `n == grid[i].length`
- `1 <= n <= 100`
- `grid[i][j]` 不是 `0` 就是 `1`

```cpp
const int maxn = 101;
int que[maxn * maxn][2];
int l, r;
bool visited[maxn][maxn];
int dx[] = {0, 0, -1, 1};
int dy[] = {1, -1, 0, 0};
class Solution {
public:
    int maxDistance(vector<vector<int>>& grid) {
    	l = r = 0;
        int n = grid.size();
        int seas = 0;
        for(int i = 0;i<n;i++){
        	for(int j = 0;j<n;j++){
        		if (grid[i][j] == 1){
        			visited[i][j] = true;
        			que[r][0] = i;
        			que[r++][1] = j;
				}
				else{
					visited[i][j] = false;
					seas++;
				}
			}
		}
		if (seas == 0 || seas == n * n){
			return -1;
		}
		int level = 0;
		while(l < r){
			level++;
			int sz = r - l; // 不能写进for循环判断里面
			for (int k = 0, x, y, nx, ny; k<sz;k++){
				x = que[l][0];
				y = que[l++][1];
				for (int i = 0;i<4;i++){
					nx = x + dx[i];
					ny = y + dy[i];
					if(nx >= 0 && nx < n && ny >= 0 && ny < n && visited[nx][ny] == false){
						visited[nx][ny] = true;
						que[r][0] = nx;
						que[r++][1] = ny;
					}
				}
			}
		}
		return level - 1;
    }
};
```

## [leetcode 691 贴纸拼词](https://leetcode.cn/problems/stickers-to-spell-word/description/)

我们有 `n` 种不同的贴纸。每个贴纸上都有一个小写的英文单词。

您想要拼写出给定的字符串 `target` ，方法是从收集的贴纸中切割单个字母并重新排列它们。如果你愿意，你可以多次使用每个贴纸，每个贴纸的数量是无限的。

返回你需要拼出 `target` 的最小贴纸数量。如果任务不可能，则返回 `-1` 。

**注意：**在所有的测试用例中，所有的单词都是从 `1000` 个最常见的美国英语单词中随机选择的，并且 `target` 被选择为两个随机单词的连接。



**示例 1：**

```
输入： stickers = ["with","example","science"], target = "thehat"
输出：3
解释：
我们可以使用 2 个 "with" 贴纸，和 1 个 "example" 贴纸。
把贴纸上的字母剪下来并重新排列后，就可以形成目标 “thehat“ 了。
此外，这是形成目标字符串所需的最小贴纸数量。
```

**示例 2:**

```
输入：stickers = ["notice","possible"], target = "basicbasic"
输出：-1
解释：我们不能通过剪切给定贴纸的字母来形成目标“basicbasic”。
```



**提示:**

- `n == stickers.length`
- `1 <= n <= 50`
- `1 <= stickers[i].length <= 10`
- `1 <= target.length <= 15`
- `stickers[i]` 和 `target` 由小写英文单词组成

```cpp
const int maxn = 500;
string que[maxn];
int l, r;
vector<string> graph[26];//对应含有某个小写字符的所有字符串
unordered_set<string> visited;
class Solution {
public:
	string next(string t, string s){
		// 用已排序贴纸 s 消去已排序目标串 t 中的公共字符，返回剩余有序串
		string res;
		int n = t.size(), m = s.size();
		for (int i = 0, j = 0;i<n;){
			if (j == m){
				res.push_back(t[i++]);
			}
			else if(t[i] < s[j]){
				res.push_back(t[i++]);
			}
			else if(t[i] > s[j]){
				j++;
			}
			else{
				i++;
				j++;
			}
		}
		return res;
	}
    int minStickers(vector<string>& stickers, string target) {
        for(int i = 0;i<26;i++){
        	graph[i].clear();
		}
		visited.clear();

		for (string str : stickers){
			sort(str.begin(), str.end());
			for (int i =0 ;i<str.size();i++){
				if (i == 0 || str[i] != str[i-1]){
					graph[str[i] - 'a'].push_back(str);
				}
			}
		}
		sort(target.begin(), target.end());
		visited.insert(target);
		l = 0, r = 0;
		que[r++] = target;
		int level = 1;
		while (l < r){
			int sz = r - l;
			for (int k = 0;k<sz;k++){
				string cur = que[l++];
				for (auto & s : graph[cur[0] - 'a']){
					string nxt = next(cur, s);
					if (nxt.empty()){
						return level;
					}
					else if(!visited.count(nxt)){
						visited.insert(nxt);
						que[r++] = nxt;
					}
				}
			}
			level++;
		}
		return -1;
    }
};
```

01bfs,适用于 图中所有边的权重只有0和1两种值，求源点到目标点的最短距离

时间复杂度为O(节点数量+边的数量)，不能用传统bfs

过程

1. distance[i]表示从源点到i点的最短距离，初始时所有点的distance设置为无穷大

2. 源点进入双端队列，distance[源点] = 0

3. 双端队列**头部弹出**x

   * 如果x是目标点，返回distance[x]表示源点到目标点的最短距离

   * 考察从x出发的每一条边，假设某边去y点，边权为w

     * 如果distance[y] > distance[x] + w，处理该边，否则忽略该边

     * 处理时，更新distance[y] = distance[x]  +w

       如果w==0，**y从头部进入双端队列**，继续重复步骤3

       如果w==1，**y从尾部进入双端队列**，继续重复步骤3

4. 双端队列为空停止

**正确性证明 以及为什么不需要visited来标记节点**

## [leetcode 2290 到达角落需要移除障碍物的最小数目](https://leetcode.cn/problems/minimum-obstacle-removal-to-reach-corner/description/)

给你一个下标从 **0** 开始的二维整数数组 `grid` ，数组大小为 `m x n` 。每个单元格都是两个值之一：

- `0` 表示一个 **空** 单元格，
- `1` 表示一个可以移除的 **障碍物** 。

你可以向上、下、左、右移动，从一个空单元格移动到另一个空单元格。

现在你需要从左上角 `(0, 0)` 移动到右下角 `(m - 1, n - 1)` ，返回需要移除的障碍物的 **最小** 数目。



**示例 1：**

![img](https://assets.leetcode.com/uploads/2022/04/06/example1drawio-1.png)

```
输入：grid = [[0,1,1],[1,1,0],[1,1,0]]
输出：2
解释：可以移除位于 (0, 1) 和 (0, 2) 的障碍物来创建从 (0, 0) 到 (2, 2) 的路径。
可以证明我们至少需要移除两个障碍物，所以返回 2 。
注意，可能存在其他方式来移除 2 个障碍物，创建出可行的路径。
```

**示例 2：**

![img](https://assets.leetcode.com/uploads/2022/04/06/example1drawio.png)

```
输入：grid = [[0,1,0,0,0],[0,1,0,1,0],[0,0,0,1,0]]
输出：0
解释：不移除任何障碍物就能从 (0, 0) 到 (2, 4) ，所以返回 0 。
```



**提示：**

- `m == grid.length`
- `n == grid[i].length`
- `1 <= m, n <= 105`
- `2 <= m * n <= 105`
- `grid[i][j]` 为 `0` **或** `1`
  - `grid[0][0] == grid[m - 1][n - 1] == 0`

```cpp
//01bfs模板题
int dx[] = {0,0,-1,1};
int dy[] = {1,-1,0,0};
class Solution {
public:
    int minimumObstacles(vector<vector<int>>& grid) {
        int m = grid.size();
        int n =grid[0].size();
        vector<vector<int>> distance(m, vector<int> (n, INT_MAX));
        deque<pair<int, int>> dq;
        dq.push_front({0, 0});
        distance[0][0] = 0;
        while (!dq.empty()){
        	auto [x, y] = dq.front();
        	dq.pop_front();
        	if (x == m - 1 && y == n - 1){
        		return distance[x][y];
			}
			for (int i = 0; i<4;i++){
				int nx = x + dx[i];
				int ny = y + dy[i];
				if (nx >= 0 && nx < m && ny >= 0 && ny < n && distance[x][y] + grid[nx][ny] < distance[nx][ny]){
					distance[nx][ny] = distance[x][y] + grid[nx][ny];
					if (grid[nx][ny] == 0){
						dq.push_front({nx, ny});
					}
					else{
						dq.push_back({nx, ny});
					}
				}
			}
		}
		return -1;
    }
};
```

## [leetcode 1368 使网格图至少有一条有效路径的最小代价](https://leetcode.cn/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/description/)

给你一个 m x n 的网格图 `grid` 。 `grid` 中每个格子都有一个数字，对应着从该格子出发下一步走的方向。 `grid[i][j]` 中的数字可能为以下几种情况：

- **1** ，下一步往右走，也就是你会从 `grid[i][j]` 走到 `grid[i][j + 1]`
- **2** ，下一步往左走，也就是你会从 `grid[i][j]` 走到 `grid[i][j - 1]`
- **3** ，下一步往下走，也就是你会从 `grid[i][j]` 走到 `grid[i + 1][j]`
- **4** ，下一步往上走，也就是你会从 `grid[i][j]` 走到 `grid[i - 1][j]`

注意网格图中可能会有 **无效数字** ，因为它们可能指向 `grid` 以外的区域。

一开始，你会从最左上角的格子 `(0,0)` 出发。我们定义一条 **有效路径** 为从格子 `(0,0)` 出发，每一步都顺着数字对应方向走，最终在最右下角的格子 `(m - 1, n - 1)` 结束的路径。有效路径 **不需要是最短路径** 。

你可以花费 `cost = 1` 的代价修改一个格子中的数字，但每个格子中的数字 **只能修改一次** 。

请你返回让网格图至少有一条有效路径的最小代价。



**示例 1：**

![img](https://assets.leetcode.cn/aliyun-lc-upload/uploads/2020/02/29/grid1.png)

```
输入：grid = [[1,1,1,1],[2,2,2,2],[1,1,1,1],[2,2,2,2]]
输出：3
解释：你将从点 (0, 0) 出发。
到达 (3, 3) 的路径为： (0, 0) --> (0, 1) --> (0, 2) --> (0, 3) 花费代价 cost = 1 使方向向下 --> (1, 3) --> (1, 2) --> (1, 1) --> (1, 0) 花费代价 cost = 1 使方向向下 --> (2, 0) --> (2, 1) --> (2, 2) --> (2, 3) 花费代价 cost = 1 使方向向下 --> (3, 3)
总花费为 cost = 3.
```

**示例 2：**

![img](https://assets.leetcode.cn/aliyun-lc-upload/uploads/2020/02/29/grid2.png)

```
输入：grid = [[1,1,3],[3,2,2],[1,1,4]]
输出：0
解释：不修改任何数字你就可以从 (0, 0) 到达 (2, 2) 。
```

**示例 3：**

![img](https://assets.leetcode.cn/aliyun-lc-upload/uploads/2020/02/29/grid3.png)

```
输入：grid = [[1,2],[4,3]]
输出：1
```

**示例 4：**

```
输入：grid = [[2,2,2],[2,2,2]]
输出：3
```

**示例 5：**

```
输入：grid = [[4]]
输出：0
```



**提示：**

- `m == grid.length`
- `n == grid[i].length`
- `1 <= m, n <= 100`

```cpp
class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        // 格子数值对应方向：1 右，2 左，3 下，4 上
        static const int move[5][2] = { { 0, 0 }, { 0, 1 }, { 0, -1 }, { 1, 0 }, { -1, 0 } };
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<int>> distance(m, vector<int>(n, INT_MAX));
        deque<pair<int, int>> dq;
        dq.push_front({ 0, 0 });
        distance[0][0] = 0;
        while (!dq.empty()) {
            auto [x, y] = dq.front();
            dq.pop_front();
            if (x == m - 1 && y == n - 1) {
                return distance[x][y];
            }
            for (int i = 1; i <= 4; i++) {
                int nx = x + move[i][0];
                int ny = y + move[i][1];
                int weight = grid[x][y] != i ? 1 : 0;
                if (nx >= 0 && nx < m && ny >= 0 && ny < n &&
                    distance[x][y] + weight < distance[nx][ny]) {
                    distance[nx][ny] = distance[x][y] + weight;
                    if (weight == 0) {
                        dq.push_front({ nx, ny });
                    } else {
                        dq.push_back({ nx, ny });
                    }
                }
            }
        }
        return -1;
    }
};
```

## [leetcode 42 接雨水](https://leetcode.cn/problems/trapping-rain-water/description/)

给定 `n` 个非负整数表示每个宽度为 `1` 的柱子的高度图，计算按此排列的柱子，下雨之后能接多少雨水。



**示例 1：**

![img](https://assets.leetcode.cn/aliyun-lc-upload/uploads/2018/10/22/rainwatertrap.png)

```
输入：height = [0,1,0,2,1,0,1,3,2,1,2,1]
输出：6
解释：上面是由数组 [0,1,0,2,1,0,1,3,2,1,2,1] 表示的高度图，在这种情况下，可以接 6 个单位的雨水（蓝色部分表示雨水）。
```

**示例 2：**

```
输入：height = [4,2,0,3,2,5]
输出：9
```



**提示：**

- `n == height.length`
- `1 <= n <= 2 * 104`
- `0 <= height[i] <= 105`

```cpp
class Solution {
public:
    int trap(vector<int>& nums) {
        int n =nums.size();
        vector<int> lmax(n);
        vector<int> rmax(n);
        lmax[0] = nums[0];
        for(int i = 1;i<n;i++){
            lmax[i] = max(lmax[i-1], nums[i]);
        }
        rmax[n-1] = nums[n-1];
        for (int i= n-2;i>=0;i--){
            rmax[i] = max(rmax[i+1], nums[i]);
        }
        int ans = 0;
        for (int i = 1;i<n-1;i++){
            ans += max(0, min(lmax[i-1] , rmax[i+1] )- nums[i]);
        }
        return ans;
    }
};
```

## [leetcode 407 接雨水II](https://leetcode.cn/problems/trapping-rain-water-ii/description/)

给你一个 `m x n` 的矩阵，其中的值均为非负整数，代表二维高度图每个单元的高度，请计算图中形状最多能接多少体积的雨水。



**示例 1:**

![img](https://assets.leetcode.com/uploads/2021/04/08/trap1-3d.jpg)

```
输入: heightMap = [[1,4,3,1,3,2],[3,2,1,3,2,4],[2,3,3,2,3,1]]
输出: 4
解释: 下雨后，雨水将会被上图蓝色的方块中。总的接雨水量为1+2+1=4。
```

**示例 2:**

![img](https://assets.leetcode.com/uploads/2021/04/08/trap2-3d.jpg)

```
输入: heightMap = [[3,3,3,3,3],[3,2,2,2,3],[3,2,1,2,3],[3,2,2,2,3],[3,3,3,3,3]]
输出: 10
```



**提示:**

- `m == heightMap.length`
- `n == heightMap[i].length`
- `1 <= m, n <= 200`
- `0 <= heightMap[i][j] <= 2 * 104`

```cpp
class Solution {
public:
    int trapRainWater(vector<vector<int>>& height) {
        static const int move[5] = { -1, 0, 1, 0, -1 };
        int n = height.size();
        int m = height[0].size();
        // 小根堆三元组：{水线, 行, 列}
        priority_queue<array<int, 3>, vector<array<int, 3>>, greater<array<int, 3>>> heap;
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (i == 0 || i == n - 1 || j == 0 || j == m - 1) {
                    heap.push({ height[i][j], i, j });
                    visited[i][j] = true;
                }
            }
        }
        int ans = 0;
        while (!heap.empty()) {
            auto [w, r, c] = heap.top();
            heap.pop();
            ans += w - height[r][c];
            for (int i = 0; i < 4; i++) {
                int nr = r + move[i];
                int nc = c + move[i + 1];
                if (nr >= 0 && nr < n && nc >= 0 && nc < m && !visited[nr][nc]) {
                    heap.push({ max(height[nr][nc], w), nr, nc });
                    visited[nr][nc] = true;
                }
            }
        }
        return ans;
    }
};
```

# 双向广搜

特征：全量样本不允许递归完全展开，但是半量样本可以完全展开

过程：把数据分成两部分，每部分各自展开计算结果，然后设计两部分结果的整合逻辑

## [luogu P4799 世界冰球锦标赛](https://www.luogu.com.cn/problem/P4799)

第一行，两个正整数 *N* 和 *M*(1≤*N*≤40,1≤*M*≤1018)，表示比赛的个数和 Bobek 那家徒四壁的财产。

第二行，*N* 个以空格分隔的正整数，均不超过 1016，代表每场比赛门票的价格。

输出一行，表示方案的个数。由于 *N* 十分大，注意：答案 ≤240。

由于M太大了，所以不能使用背包解决，复杂度太大

使用双向广搜

```cpp
#include <bits/stdc++.h>
using namespace std;

constexpr int MAXN = 40;
constexpr int MAXM = 1 << 20;

long long arr[MAXN];
long long lsum[MAXM];
long long rsum[MAXM];
int n;
long long w;

// arr[i..e-1] 范围上展开，到达 e 就停止
// 返回值：ans 数组填到了什么位置
int f(int i, int e, long long s, long long limit, long long ans[], int j) {
    if (s > limit) {
        return j;
    }
    if (i == e) {
        ans[j++] = s;
    } else {
        // 不要 arr[i]
        j = f(i + 1, e, s, limit, ans, j);
        // 要 arr[i]
        j = f(i + 1, e, s + arr[i], limit, ans, j);
    }
    return j;
}

long long compute() {
    int lsize = f(0, n >> 1, 0, w, lsum, 0);
    int rsize = f(n >> 1, n, 0, w, rsum, 0);
    sort(lsum, lsum + lsize);
    sort(rsum, rsum + rsize);
    long long ans = 0;
    for (int i = lsize - 1, j = 0; i >= 0; i--) {
        while (j < rsize && lsum[i] + rsum[j] <= w) {
            j++;
        }
        ans += j;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n >> w) {
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }
        cout << compute() << '\n';
    }
    return 0;
}
//dp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int n;
ll m;
const int maxn = 40;
const int maxm = 1 << 20;
ll arr[maxn];
vector<ll> getSum(int l, int r){
	vector<ll> dp = {0};
	for (int i = l; i<r;i++){
		int sz = dp.size();
		for (int j = 0;j<sz;j++){
			ll sum = dp[j] + arr[i];
			if (sum <= m){
				dp.push_back(sum);
			}
		}
	}
	return dp;
}
int main(){
	cin >> n >> m;
	for(int i = 0;i<n;i++){
		cin >> arr[i];
	}
	vector<ll> A = getSum(0, n/2);
	vector<ll> B = getSum(n/2, n);
	sort(B.begin(), B.end());
	ll ans = 0;
	for (auto a : A){
		ans += upper_bound(B.begin(), B.end(), m - a) - B.begin();
	}
	cout << ans;
}
```

## [leetcode 1755 最接近目标值的子序列和](https://leetcode.cn/problems/closest-subsequence-sum/description/)

给你一个整数数组 `nums` 和一个目标值 `goal` 。

你需要从 `nums` 中选出一个子序列，使子序列元素总和最接近 `goal` 。也就是说，如果子序列元素和为 `sum` ，你需要 **最小化绝对差** `abs(sum - goal)` 。

返回 `abs(sum - goal)` 可能的 **最小值** 。

注意，数组的子序列是通过移除原始数组中的某些元素（可能全部或无）而形成的数组。



**示例 1：**

```
输入：nums = [5,-7,3,5], goal = 6
输出：0
解释：选择整个数组作为选出的子序列，元素和为 6 。
子序列和与目标值相等，所以绝对差为 0 。
```

**示例 2：**

```
输入：nums = [7,-9,15,-2], goal = -5
输出：1
解释：选出子序列 [7,-9,-2] ，元素和为 -4 。
绝对差为 abs(-4 - (-5)) = abs(1) = 1 ，是可能的最小值。
```

**示例 3：**

```
输入：nums = [1,2,3], goal = -7
输出：7
```



**提示：**

- `1 <= nums.length <= 40`
- `-107 <= nums[i] <= 107`
- `-109 <= goal <= 109`

```cpp
const int maxn = 41;
const int maxm = 1 << 20;
using ll = long long;
ll lsum[maxm];
ll rsum[maxm];
class Solution {
public:
	int f(vector<int> & nums, int i, int e, int s, ll ans[], int j){
		if(i == e){
			ans[j++] = s;
		}
		else{
			//不要nums[i]
			j = f(nums, i+1, e, s, ans, j);
			// 要nums[i]
			j = f(nums, i+1, e, s + nums[i], ans, j);
		}
		return j;
	}
    int minAbsDifference(vector<int>& nums, int goal) {
        int n = nums.size();
        int lsize = f(nums, 0, n>>1, 0, lsum, 0);
        int rsize = f(nums, n>>1, n, 0, rsum, 0);
        sort(lsum, lsum+lsize);
        sort(rsum, rsum+rsize);
        ll ans = abs((ll)goal);
        int i = 0, j = rsize - 1;
        while(i < lsize && j >= 0){
        	ll sum = lsum[i] + rsum[j];
        	ans = min(ans, abs(sum - goal));
        	if (sum < goal){
        		i++;
			}
			else if(sum > goal){
				j--;
			}
			else{
				return 0;
			}
		}
		return ans;
    }
};
```
