# 01背包，有依赖的背包

背包问题的时间复杂度是 O(物品个数 * 背包容量)

## [luogu P1048 采药](https://www.luogu.com.cn/problem/P1048)

辰辰是个天资聪颖的孩子，他的梦想是成为世界上最伟大的医师。为此，他想拜附近最有威望的医师为师。医师为了判断他的资质，给他出了一个难题。医师把他带到一个到处都是草药的山洞里对他说：“孩子，这个山洞里有一些不同的草药，采每一株都需要一些时间，每一株也有它自身的价值。我会给你一段时间，在这段时间里，你可以采到一些草药。如果你是一个聪明的孩子，你应该可以让采到的草药的总价值最大。”

如果你是辰辰，你能完成这个任务吗？

第一行有 2 个整数 *T*（1≤*T*≤1000）和 *M*（1≤*M*≤100），用一个空格隔开，*T* 代表总共能够用来采药的时间，*M* 代表山洞里的草药的数目。

接下来的 *M* 行每行包括两个在 1 到 100 之间（包括 1 和 100）的整数，分别表示采摘某株草药的时间和这株草药的价值。

输出在规定的时间内可以采到的草药的最大总价值。

```cpp
#include <bits/stdc++.h>
using namespace std;
int t, m;
int main(){
	cin >> t >> m;
	vector<int> cost(m+1, 0);
	vector<int> value(m+1, 0);
	for(int i = 1;i<=m;i++){
		cin >> cost[i] >> value[i];
	}
	vector<vector<int>> dp(m+1, vector<int> (t+1, 0));
	// dp[i][j] : 前i个物品 ，容量不超过j的最大价值
	for(int i = 1;i<=m;i++){
		for (int j = 0;j<=t;j++){
			dp[i][j] = dp[i-1][j];
			if(j - cost[i] >= 0){
				dp[i][j] = max(dp[i-1][j-cost[i]] + value[i], dp[i][j]);
			}
		}
	}
	cout << dp[m][t];
}
//滚动数组
#include <bits/stdc++.h>
using namespace std;
int t, m;
int main(){
    cin >> t >> m;
    vector<int> cost(m+1, 0);
    vector<int> value(m+1, 0);
    for(int i = 1; i <= m; i++){
        cin >> cost[i] >> value[i];
    }
    vector<vector<int>> dp(2, vector<int>(t+1, 0));
    for(int i = 1; i <= m; i++){
        for(int j = 0; j <= t; j++){
            dp[i%2][j] = dp[(i-1)%2][j];
            if(j >= cost[i]){
                dp[i%2][j] = max(dp[(i-1)%2][j-cost[i]] + value[i],dp[i%2][j]);
            }
        }
    }
    cout << dp[m%2][t];
}
```

## [leetcode bd6 夏季特惠](https://leetcode.cn/problems/tJau2o/description/)

某公司游戏平台的夏季特惠开始了，你决定入手一些游戏。现在你一共有X元的预算，该平台上所有的 n 个游戏均有折扣，标号为 i 的游戏的原价 *a**i* 元，现价只要 *b**i*元（也就是说该游戏可以优惠 *a**i*−*b**i* 元）并且你购买该游戏能获得快乐值为 *w**i*。由于优惠的存在，你可能做出一些冲动消费导致最终买游戏的总费用超过预算，但只要满足获得的总优惠金额不低于超过预算的总金额，那在心理上就不会觉得吃亏。现在你希望在心理上不觉得吃亏的前提下，获得尽可能多的快乐值。

**格式：**

```text
输入：
- 第一行包含两个数 n 和 X 。
- 接下来 n 行包含每个游戏的信息，原价 ai,现价 bi，能获得的快乐值为 wi 。
输出：
- 输出一个数字，表示你能获得的最大快乐值。
```

**示例 1：**

```text
输入：
     4 100
     100 73 60
     100 89 35
     30 21 30
     10 8 10
输出：100
解释：买 1、3、4 三款游戏，获得总优惠 38 元，总金额 102 元超预算 2 元，满足条件，获得 100 快乐值。
```

**示例 2：**

```text
输入：
     3 100
     100 100 60
     80 80 35
     21 21 30
输出：60
解释：只能买下第一个游戏，获得 60 的快乐值。
```

**示例 3：**

```text
输入：
     2 100
     100 30 35
     140 140 100
输出：135
解释：两款游戏都买，第一款游戏获得优惠 70 元，总开销 170 元，超过预算 70 元，超出预算金额不大于获得优惠金额满足条件，因此可以获得最大快乐值为 135。
```

**提示：**

- 所有输入均为整型数
- `1 <= n <= 500`
- `0 <= x <= 10,000`
- `0 <= b_i <= a_i <= 500`
- `1 <= w_i <= 1,000,000,000`
- 关于数据集：
  - 前 30% 的数据， 小数据集 (n<=15)
  - 中间 30% 的数据，中等数据集 (n<=100)
  - 后 40% 的数据，大数据集 (n<=500)

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, X;
int m;
using ll = long long;
int cost[501];
int val[501];
ll dp[501][100001];
// dp[i][j] : 前i个商品，总消耗不超过j时的最大快乐值
int main(){
	cin >> n >> X;
	m = 1;
	long long ans = 0;
	for (int i = 0;i<n;i++){
		int a, b, w;
        cin>>a>>b>>w;
		int well = a - 2 * b;
		if(well >= 0){
			X += well;
			ans += w;
		}
		else{
			cost[m] = -well;
			val[m++] = w;
		}
	}
	for(int i = 1;i<=m;i++){
		for(int j = 0;j<=X;j++){
			dp[i][j] = dp[i-1][j];
            if(j >= cost[i]){
                dp[i][j] = max(dp[i][j], dp[i-1][j - cost[i]] + val[i]);
            }
		}
	}
    cout << ans + dp[m][X];
}
```

## [leetcode LCR 102 目标和](https://leetcode.cn/problems/YaVDxD/)

给定一个正整数数组 `nums` 和一个整数 `target` 。

向数组中的每个整数前添加 `'+'` 或 `'-'` ，然后串联起所有整数，可以构造一个 **表达式** ：

- 例如，`nums = [2, 1]` ，可以在 `2` 之前添加 `'+'` ，在 `1` 之前添加 `'-'` ，然后串联起来得到表达式 `"+2-1"` 。

返回可以通过上述方法构造的、运算结果等于 `target` 的不同 **表达式** 的数目。



**示例 1：**

```
输入：nums = [1,1,1,1,1], target = 3
输出：5
解释：一共有 5 种方法让最终目标和为 3 。
-1 + 1 + 1 + 1 + 1 = 3
+1 - 1 + 1 + 1 + 1 = 3
+1 + 1 - 1 + 1 + 1 = 3
+1 + 1 + 1 - 1 + 1 = 3
+1 + 1 + 1 + 1 - 1 = 3
```

**示例 2：**

```
输入：nums = [1], target = 1
输出：1
```



**提示：**

- `1 <= nums.length <= 20`
- `0 <= nums[i] <= 1000`
- `0 <= sum(nums[i]) <= 1000`
- `-1000 <= target <= 1000`

```cpp
// 暴力解也能过
class Solution {
public:
    int f1(vector<int> & nums, int target, int i, int sum){
        if(i == nums.size()){
            return target == sum ? 1 : 0;
        }
        return f1(nums, target, i+1, sum + nums[i]) + f1(nums, target, i+1, sum - nums[i]);
    }
    int findTargetSumWays(vector<int>& nums, int target) {
        return f1(nums, target, 0, 0);
    }
};
// 对于位置依赖如果有负数的情况可以使用map哈希表作为缓存表
class Solution {
public:
    int f2(vector<int> & nums, int target, int i, int sum, map<int, map<int, int>> & dp){
        if(i == nums.size()){
            return target == sum ? 1 : 0;
        }
        if (dp.count(i) && dp[i].count(sum)){
        	return dp[i][sum];
		}
        int ans = f2(nums, target, i+1, sum + nums[i], dp) + f2(nums, target, i+1, sum - nums[i], dp);
        dp[i][sum] = ans;
        return ans;
    }
    int findTargetSumWays(vector<int>& nums, int target) {
    	map<int, map<int, int>> dp;
        return f2(nums, target, 0, 0, dp);
    }
};
// 平移技巧
class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
    	int s = 0;
    	for (int num : nums){
    		s += num;
		}
		if(target < -s || target > s){
			return 0;
		}
		int n = nums.size();
		int m = 2 * s + 1;
		vector<vector<int>> dp(n+1, vector<int> (m+1, 0));
		// 原本的dp[i][j]的含义：nums[0..i-1]范围上，已经形成的累加和是sum，nums[i...]范围上，每个数字可以标记+或-
		// 最终形成累加和为target的不同表达式的数目
		// 原本的dp[i][j] 平移为 dp[i][j+s]
		dp[n][target+s] = 1;
		for(int i = n-1;i>=0;i--){
			for (int j = -s; j<=s;j++){
                if(j + nums[i] + s < m){
                    dp[i][j+s] = dp[i+1][j + nums[i] + s];
                }
				if(j - nums[i] + s >=0){
					dp[i][j+s] +=  dp[i+1][j - nums[i] + s];
				}
			}
		}
		return dp[0][s];
    }
};

// 扩展：
// 虽说题目nums非负数组，但即使nums中有负数，因为能在前面使用+-，所以也可以把负数直接变成正数，不会影响结果
//剪枝思路：
// 1. 如果nums中都是非负数，并且所有数累加和是sum，那么如果target>sum,很明显没有任何方法可以达到target，可以直接返回0
// 2. nums内部中的数组，不管怎么+或-，最终的结果不改变奇偶性
//转换成01背包
//比如给定一个数组，nums[5] = {1,2,3,4,5},并且target = 3
//其中一个方案是  +1 -2 +3 -4 +5 =3
//该方案中取了正数的集合为A {1， 3， 5}
//该方案中去了负数的集合为B {2， 4}
//所以任何一种方案，都一定有 sum(A) - sum(B) = target
//左右两边都加sum(A)+sum(B)
//2 * sum(A) = target + 数组所有数的累加和
// sum(A) = (target + 数组所有数的累加和) / 2
//也就是说，任何一个集合，只要累加和是（target+数组所有数累加和）/2，那么就一定对应一种target的方式
class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
    	int n = nums.size();
    	int sum = 0;
    	for(int i = 0;i<n;i++){
    		sum+=nums[i];
		}
		if(sum % 2 != target % 2){
			return 0;
		}
		target = (target + sum) / 2;
		vector<vector<int>> dp(n+1, vector<int> (target+1, 0));
		// dp[i][j]:前i个数中，累加和等于j,nums[i...]，最终形成累加和为target的个数
		dp[n][target] = 1;
		for(int i = n-1;i>=0;i--){
			 for(int j = 0;j<=target;j++){
			 	dp[i][j] = dp[i+1][j];
			 	if(j + nums[i] <= target){
			 		dp[i][j] += dp[i+1][j + nums[i]];
				}
			 }
		}
		return dp[0][0];
    }
};
//滚动数组
class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
    	int n = nums.size();
    	int sum = 0;
    	for(int i = 0;i<n;i++){
    		sum+=nums[i];
		}
		if(sum % 2 != target % 2){
			return 0;
		}
		target = (target + sum) / 2;
		vector<vector<int>> dp(2, vector<int> (target+1, 0));
		// dp[i][j]:前i个数中，累加和等于j,nums[i...]，最终形成累加和为target的个数
		dp[n%2][target] = 1;
		for(int i = n-1;i>=0;i--){
			 for(int j = 0;j<=target;j++){
			 	dp[i%2][j] = dp[(i+1) % 2][j];
			 	if(j + nums[i] <= target){
			 		dp[i%2][j] += dp[(i+1) % 2][j + nums[i]];
				}
			 }
		}
		return dp[0][0];
    }
};
```

## [leetcode 1049 最后一块石头的重量 II](https://leetcode.cn/problems/last-stone-weight-ii/description/)

有一堆石头，用整数数组 `stones` 表示。其中 `stones[i]` 表示第 `i` 块石头的重量。

每一回合，从中选出**任意两块石头**，然后将它们一起粉碎。假设石头的重量分别为 `x` 和 `y`，且 `x <= y`。那么粉碎的可能结果如下：

- 如果 `x == y`，那么两块石头都会被完全粉碎；
- 如果 `x != y`，那么重量为 `x` 的石头将会完全粉碎，而重量为 `y` 的石头新重量为 `y-x`。

最后，**最多只会剩下一块** 石头。返回此石头 **最小的可能重量** 。如果没有石头剩下，就返回 `0`。



**示例 1：**

```
输入：stones = [2,7,4,1,8,1]
输出：1
解释：
组合 2 和 4，得到 2，所以数组转化为 [2,7,1,8,1]，
组合 7 和 8，得到 1，所以数组转化为 [2,1,1,1]，
组合 2 和 1，得到 1，所以数组转化为 [1,1,1]，
组合 1 和 1，得到 0，所以数组转化为 [1]，这就是最优值。
```

**示例 2：**

```
输入：stones = [31,26,33,21,40]
输出：5
```



**提示：**

- `1 <= stones.length <= 30`
- `1 <= stones[i] <= 100`

```cpp
class Solution {
public:
	int nearest(vector<int> & nums, int t){
		// 非负数组nums中，子集累加和不超过t，但是最接近t的累加和是多少
		//01背包问题（子集累加和尽可能接近t） + 空间压缩
		vector<int> dp(t+1, 0);
		for(int num : nums){
			for(int j = t; j>=num;j--){
				dp[j] = max(dp[j], dp[j-num]+num);
			}
		}
		return dp[t];
	}
    int lastStoneWeightII(vector<int>& stones) {
        int sum = 0;
        for(int num : stones){
        	sum += num;
		}
		// nums中随意选择数字，累加和一定要<= sum / 2,又尽量接近
		int near = nearest(stones, sum / 2);
		return sum - near - near;
    }

};
```

## [luogu P1064 金明的预算方案](https://www.luogu.com.cn/problem/P1064)

有依赖的背包（模板题）

多个物品**变成一个复合物品（互斥）**，每件复合物品 **不要和怎么要** 多种可能性展开

```cpp
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 33001;
const int MAXM = 61;
int cost[MAXM];
int val[MAXM];
bool king[MAXM]; // 是否是主商品
int fans[MAXM]; // 附件数量
int follows[MAXM][2]; // 附件编号
int n, m;
int main(){
	cin >> n >> m;
	for(int i = 1, v, w, q;i<=m;i++){
		cin >> v >> w >> q;
		cost[i] = v;
		val[i] = v * w;
		king[i] = q == 0;
		if(q != 0){
			follows[q][fans[q]++] = i;
		}
	}
	vector<vector<int>> dp(m+1, vector<int> (n+1, 0));
	// dp[0][..]:无商品的时候
	int p = 0;
	// p : 上次展开的主商品编号
	for(int i = 1, fan1,fan2;i<=m;i++){
		if(king[i]){
			for(int j = 0;j<=n;j++){
				// dp[i][j] : 0...i范围上，只关心主商品，并且进行展开，在花费不超过j的情况下，获得的最大收益
				// 可能性1 : 不考虑当前主商品
				dp[i][j] = dp[p][j];
				// 可能性2 ： 要当前的一件主商品
				if (j - cost[i] >= 0){
					dp[i][j] = max(dp[i][j], dp[p][j - cost[i]] + val[i]);
				}
				// 可能性3
				// fan1 : 如果有附件1商品，编号给fan1，如果没有fan1 = -1
				// fan2 : 如果有附件2商品，编号给fan2，如果没有fan2 = -1
				fan1 = fans[i] >= 1 ? follows[i][0] : -1;
				fan2 = fans[i] >= 2 ? follows[i][1] : -1;
				if(fan1 != -1 && j - cost[i] - cost[fan1] >= 0){
					dp[i][j] = max(dp[i][j], dp[p][j - cost[i] - cost[fan1]] + val[i] + val[fan1]);
				}
				if(fan2 != -1 && j - cost[i] - cost[fan2] >= 0){
					dp[i][j] = max(dp[i][j], dp[p][j - cost[i] - cost[fan2]] + val[i] + val[fan2]);
				}
				if(fan1 != -1 && fan2 != -1 && j - cost[i] - cost[fan1] - cost[fan2] >= 0){
					dp[i][j] = max(dp[i][j], dp[p][j - cost[i] - cost[fan1] - cost[fan2]] + val[i] + val[fan1] + val[fan2]);
				}
			}
			p = i;
		}
	}
	cout << dp[p][n];

}
//空间压缩
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 33001;
const int MAXM = 61;
int cost[MAXM];
int val[MAXM];
bool king[MAXM];
int fans[MAXM];
int follows[MAXM][2];
int n, m;
int main(){
    cin >> n >> m;
    for(int i = 1, v, w, q; i <= m; i++){
        cin >> v >> w >> q;
        cost[i] = v;
        val[i] = v * w;
        king[i] = q == 0;
        if(q != 0){
            follows[q][fans[q]++] = i;
        }
    }
    vector<int> dp(n+1, 0);
    for(int i = 1, fan1, fan2; i <= m; i++){
        if(king[i]){
            fan1 = fans[i] >= 1 ? follows[i][0] : -1;
            fan2 = fans[i] >= 2 ? follows[i][1] : -1;
            for(int j = n; j >= cost[i]; j--){
                // 只购买主商品
                dp[j] = max(dp[j],dp[j-cost[i]] + val[i]);
                // 主商品 + 附件1
                if(fan1 != -1 && j >= cost[i] + cost[fan1]){
                    dp[j] = max(dp[j], dp[j-cost[i]-cost[fan1]] + val[i] + val[fan1]);
                }
                // 主商品 + 附件2
                if(fan2 != -1 && j >= cost[i] + cost[fan2]){
                    dp[j] = max(dp[j], dp[j-cost[i]-cost[fan2]] + val[i] + val[fan2]);
                }
                // 主商品 + 两个附件
                if(fan1 != -1 && fan2 != -1 &&j >= cost[i] + cost[fan1] + cost[fan2]){
					dp[j] = max(dp[j], dp[j-cost[i]-cost[fan1]-cost[fan2]] + val[i] + val[fan1] + val[fan2]);
                }
            }
        }
    }
    cout << dp[n];
    return 0;
}
```

## 非负数组前k个最小的子序列累加和

给定一个数组nums，含有n个数字，都是非负数，给定一个正数k，返回所有子序列中累加和最小的前k个累加和，子序列是包含空集的

1 <= n <= 10^5

1 <= nums[i] <= 10^6

1 <=k <= 10 ^ 5

用01背包的时间复杂度太高了

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
vector<ll> minKSum(vector<int>& nums, int k){
    int n = nums.size();
    sort(nums.begin(), nums.end());
    priority_queue<pair<ll, int>,vector<pair<ll, int>>,greater<pair<ll, int>>> heap;
    vector<ll> ans;
    // 空集的累加和
    ans.push_back(0);
    // 最小的非空子序列
    heap.push({nums[0], 0});
    while(ans.size() < k && !heap.empty()){
        ll sum = heap.top().first;
        int i = heap.top().second;
        heap.pop();
        ans.push_back(sum);
        if(i + 1 < n){
            // 保留当前元素，再加入下一个元素
            heap.push({sum + nums[i+1], i+1});
            // 将当前元素替换为下一个元素
            heap.push({sum - nums[i] + nums[i+1], i+1});
        }
    }
    return ans;
}
```

# 分组背包，完全背包

## [luogu P1757 通天之分组背包](https://www.luogu.com.cn/problem/P1757)

自 01 背包问世之后，小 A 对此深感兴趣。一天，小 A 去远游，却发现他的背包不同于 01 背包，他的物品大致可分为 *k* 组，每组中的物品相互冲突，现在，他想知道最大的利用价值是多少。

输入格式：

两个数 *m*,*n*，表示一共有 *n* 件物品，背包能承受的最大重量为 *m*。

接下来 *n* 行，每行 3 个数 *a**i*,*b**i*,*c**i*，表示物品的重量，利用价值，所属组数。

输出格式：

一个数，最大的利用价值。

0≤*m*≤1000，1≤*n*≤1000，1≤*k*≤100，*a**i*,*b**i*,*c**i* 在 `int` 范围内。

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, m;
bool cmp(const vector<int> & a, const vector<int> & b){
	return a[2] < b[2];
}
int main(){
	cin >> m >> n;
	vector<vector<int>> arr(n+1, vector<int>(3));
	for(int i = 1;i<=n;i++){
		cin >> arr[i][0] >> arr[i][1] >> arr[i][2];
	}
	sort(arr.begin() + 1, arr.end(),cmp); // 分组的编号排序
	int teams = 1; //组数
	for (int i = 2;  i<=n;i++){
		if(arr[i-1][2] != arr[i][2]){
			teams++;
		}
	}
	vector<vector<int>> dp(teams+1, vector<int>(m+1, 0));
	// dp[i][j] : 1~i是组的范围，每个组的物品挑一件，容量不超过j的情况下的最大收益
	for(int start = 1, end = 2, i = 1; start <= n;i++){
		while(end <= n && arr[end][2] == arr[start][2]){
			end++;
		}
		for(int j = 0;j<=m;j++){
			dp[i][j] = dp[i-1][j];
			for(int k = start;k<end;k++){
				if(j - arr[k][0] >=0){
					dp[i][j] = max(dp[i][j], dp[i-1][j - arr[k][0]] + arr[k][1]);
				}
			}
		}
		start = end++;
	}
	cout << dp[teams][m];
}
//空间压缩
#include <bits/stdc++.h>
using namespace std;
int n, m;
bool cmp(const vector<int> & a, const vector<int> & b){
	return a[2] < b[2];
}
int main(){
	cin >> m >> n;
	vector<vector<int>> arr(n+1, vector<int>(3));
	for(int i = 1;i<=n;i++){
		cin >> arr[i][0] >> arr[i][1] >> arr[i][2];
	}
	sort(arr.begin() + 1, arr.end(),cmp); // 分组的编号排序
	int teams = 1; //组数
	for (int i = 2;  i<=n;i++){
		if(arr[i-1][2] != arr[i][2]){
			teams++;
		}
	}
	vector<int> dp(m+1, 0);
	for(int start = 1, end = 2, i = 1; start <= n;i++){
		while(end <= n && arr[end][2] == arr[start][2]){
			end++;
		}
		for(int j = m;j>=0;j--){
			for(int k = start;k<end;k++){
				if(j - arr[k][0] >=0){
					dp[j] = max(dp[j], dp[j - arr[k][0]] + arr[k][1]);
				}
			}
		}
		start = end++;
	}
	cout << dp[m];
}
```

## [leetcode 2218 从栈中取出 K 个硬币的最大面值和](https://leetcode.cn/problems/maximum-value-of-k-coins-from-piles/description/)

一张桌子上总共有 `n` 个硬币 **栈** 。每个栈有 **正整数** 个带面值的硬币。

每一次操作中，你可以从任意一个栈的 **顶部** 取出 1 个硬币，从栈中移除它，并放入你的钱包里。

给你一个列表 `piles` ，其中 `piles[i]` 是一个整数数组，分别表示第 `i` 个栈里 **从顶到底** 的硬币面值。同时给你一个正整数 `k` ，请你返回在 **恰好** 进行 `k` 次操作的前提下，你钱包里硬币面值之和 **最大为多少** 。



**示例 1：**

![img](https://assets.leetcode.com/uploads/2019/11/09/e1.png)

```
输入：piles = [[1,100,3],[7,8,9]], k = 2
输出：101
解释：
上图展示了几种选择 k 个硬币的不同方法。
我们可以得到的最大面值为 101 。
```

**示例 2：**

```
输入：piles = [[100],[100],[100],[100],[100],[100],[1,1,1,1,1,1,700]], k = 7
输出：706
解释：
如果我们所有硬币都从最后一个栈中取，可以得到最大面值和。
```



**提示：**

- `n == piles.length`
- `1 <= n <= 1000`
- `1 <= piles[i][j] <= 105`
- `1 <= k <= sum(piles[i].length) <= 2000`

```cpp
class Solution {
public:
    int maxValueOfCoins(vector<vector<int>>& piles, int m) {
        int n = piles.size();
        vector<vector<int>> dp(n+1, vector<int>(m+1, 0));
        // dp[i][j] : 从1~i个栈里选择或不选择一个方案，操作恰好为j次，获得的最大硬币面值之和
		for(int i = 1;i<=n;i++){
			vector<int> team = piles[i-1];
			int t = min((int)team.size(), m);
			// 预处理前缀和
			vector<int> presum(t+1);
			for(int j = 0, sum = 0;j<t;j++){
				sum += team[j];
				presum[j+1] = sum;
			}
			//更新动态规划表
			for(int j = 0;j<=m;j++){
				dp[i][j] = dp[i-1][j];
				for(int k = 1;k<=min(t, j);k++){
					dp[i][j] = max(dp[i][j], dp[i-1][j-k]+presum[k]);
				}
			}
		}
		return dp[n][m];
    }
};
//滚动数组
class Solution {
public:
    int maxValueOfCoins(vector<vector<int>>& piles, int m) {
        int n = piles.size();
        vector<vector<int>> dp(2, vector<int>(m+1, 0));
        // dp[i][j] : 从1~i个栈里选择或不选择一个方案，操作恰好为j次，获得的最大硬币面值之和
		for(int i = 1;i<=n;i++){
			vector<int> team = piles[i-1];
			int t = min((int)team.size(), m);
			// 预处理前缀和
			vector<int> presum(t+1);
			for(int j = 0, sum = 0;j<t;j++){
				sum += team[j];
				presum[j+1] = sum;
			}
			//更新动态规划表
			for(int j = 0;j<=m;j++){
				dp[i%2][j] = dp[(i-1)%2][j];
				for(int k = 1;k<=min(t, j);k++){
					dp[i%2][j] = max(dp[i%2][j], dp[(i-1)%2][j-k]+presum[k]);
				}
			}
		}
		return dp[n%2][m];
    }
};
//空间压缩
class Solution {
public:
    int maxValueOfCoins(vector<vector<int>>& piles, int m) {
        int n = piles.size();
        vector<int> dp(m+1, 0);
        // dp[i][j] : 从1~i个栈里选择或不选择一个方案，操作恰好为j次，获得的最大硬币面值之和
		for(int i = 1;i<=n;i++){
			vector<int> team = piles[i-1];
			int t = min((int)team.size(), m);
			// 预处理前缀和
			vector<int> presum(t+1);
			for(int j = 0, sum = 0;j<t;j++){
				sum += team[j];
				presum[j+1] = sum;
			}
			//更新动态规划表
			for(int j = m;j>=0;j--){
				for(int k = 1;k<=min(t, j);k++){
					dp[j] = max(dp[j], dp[j-k]+presum[k]);
				}
			}
		}
		return dp[m];
    }
};
```

## [luogu P1616 疯狂的采药](https://www.luogu.com.cn/problem/P1616)

LiYuxiang 是个天资聪颖的孩子，他的梦想是成为世界上最伟大的医师。为此，他想拜附近最有威望的医师为师。医师为了判断他的资质，给他出了一个难题。医师把他带到一个到处都是草药的山洞里对他说：“孩子，这个山洞里有一些不同种类的草药，采每一种都需要一些时间，每一种也有它自身的价值。我会给你一段时间，在这段时间里，你可以采到一些草药。如果你是一个聪明的孩子，你应该可以让采到的草药的总价值最大。”

如果你是 LiYuxiang，你能完成这个任务吗？

此题和原题的不同点：

1. 每种草药可以无限制地疯狂采摘。
2. 药的种类眼花缭乱，采药时间好长好长啊！师傅等得菊花都谢了！

输入格式

输入第一行有两个整数，分别代表总共能够用来采药的时间 *t* 和代表山洞里的草药的数目 *m*。

第 2 到第 (*m*+1) 行，每行两个整数，第 (*i*+1) 行的整数 *a**i*,*b**i* 分别表示采摘第 *i* 种草药的时间和该草药的价值。

输出格式

输出一行，这一行只包含一个整数，表示在规定的时间内，可以采到的草药的最大总价值。

数据规模与约定

- 对于 30% 的数据，保证 *m*≤103。
- 对于 100% 的数据，保证 1≤*m*≤104，1≤*t*≤107，且 1≤*m*×*t*≤107，1≤*a**i*,*b**i*≤104。

```cpp
//这道题卡空间，必须空间压缩
//注意对于完全背包，j必须正向遍历
#include <bits/stdc++.h>
using namespace std;
int t, m;
const int maxn = 10002;
using ll = long long;
int arr[maxn][2];
int main(){
	cin >> t >> m;
	vector<ll> dp(t+1, 0);
	for(int i = 1;i<=m;i++){
		cin >> arr[i][0] >> arr[i][1];
	}
	for(int i =1;i<=m;i++){
		for (int j = arr[i][0];j<=t;j++){
			dp[j] = max(dp[j], dp[j - arr[i][0]] + arr[i][1]);
		}
	}
	cout << dp[t];
}
```

## [leetcode 10 正则表达式匹配](https://leetcode.cn/problems/regular-expression-matching/description/)

给你一个字符串 `s` 和一个字符规律 `p`，请你来实现一个支持 `'.'` 和 `'*'` 的正则表达式匹配。

- `'.'` 匹配任意单个字符
- `'*'` 匹配零个或多个前面的那一个元素

返回一个布尔值，表示匹配是否覆盖整个输入字符串（而非部分）。



**示例 1：**

```
输入：s = "aa", p = "a"
输出：false
解释："a" 无法匹配 "aa" 整个字符串。
```

**示例 2:**

```
输入：s = "aa", p = "a*"
输出：true
解释：因为 '*' 代表可以匹配零个或多个前面的那一个元素, 在这里前面的元素就是 'a'。因此，字符串 "aa" 可被视为 'a' 重复了一次。
```

**示例 3：**

```
输入：s = "ab", p = ".*"
输出：true
解释：".*" 表示可匹配零个或多个（'*'）任意字符（'.'）。
```



**提示：**

- `1 <= s.length <= 20`
- `1 <= p.length <= 20`
- `s` 只包含从 `a-z` 的小写字母。
- `p` 只包含从 `a-z` 的小写字母，以及字符 `.` 和 `*`。
- 保证每次出现字符 `*` 时，前面都匹配到有效的字符

```cpp
//递归版好理解
class Solution {
public:
	bool f(string s, string p, int i, int j, vector<vector<int>> & dp){
		if(dp[i][j] != 0){
			return dp[i][j] == 1;
		}
		bool ans = false;
		if(i == s.size()){
			//s没了
			if(j == p.size()){
				//p没了
				ans = true;
			}
			else{
				//p还剩一些后缀
				//如果p[j+1]是'*'，那么p[j...j+1]可以消掉，然后看看p[j+2...]是不是都能消掉
				ans = (j+1)<p.size() && p[j+1] == '*' && f(s, p, i, j+2 ,dp);
			}
		}
		else if(j == p.size()){
			// s有
			// p没了
			ans = false;
		}
		else{
			// s有，p有
			if(j + 1 == p.size() || p[j+1] != '*'){
				ans = (s[i] == p[j] || p[j] == '.') && f(s, p, i+1, j+1, dp);
			}
			else{
				bool p1 = f(s, p, i, j+2, dp);
				bool p2 = (s[i] == p[j] || p[j] == '.') && f(s, p, i+1, j, dp);
				ans = p1 || p2;
			}
		}
		dp[i][j] = ans ? 1 : 2;
		return ans;
	}
    bool isMatch(string s, string p) {
    	int n = s.size();
    	int m = p.size();
    	vector<vector<int>> dp(n+1, vector<int> (m+1, 0));
        return f(s, p, 0, 0, dp);
    }
};
//严格位置依赖
class Solution {
public:
    bool isMatch(string s, string p) {
    	int n = s.size();
    	int m = p.size();
    	vector<vector<bool>> dp(n+1, vector<bool> (m+1, false));
        dp[n][m] = true;
        for(int j = m - 1;j>=0;j--){
        	dp[n][j] = j + 1 < m && p[j+1] == '*' && dp[n][j+2];
		}
		for(int i = n - 1;i>=0;i--){
			for(int j = m - 1;j>=0;j--){
				if(j + 1 == m || p[j+1] != '*'){
					dp[i][j] = (s[i] == p[j] || p[j] == '.') && dp[i+1][j+1];
				}
				else{
					dp[i][j] = dp[i][j+2] || ((s[i] == p[j] || p[j] == '.') && dp[i+1][j]);
				}
			}
		}
		return dp[0][0];
    }
};
```

## [luogu P2918](https://www.luogu.com.cn/problem/P2918)

约翰的干草库存已经告罄，他打算为奶牛们采购 *H*(1≤*H*≤50000) 磅干草。

他知道 *N*(1≤*N*≤100) 个干草公司，现在用 1 到 *N* 给它们编号。第 *i* 个公司卖的干草包重量为 *P**i*(1≤*P**i*≤5,000) 磅，需要的开销为 *C**i*(1≤*C**i*≤5,000) 美元。每个干草公司的货源都十分充足， 可以卖出无限多的干草包。

帮助约翰找到满足需要的最小开销，即采购到至少 *H* 磅干草。

输入格式

第 1 行：两个整数： *N* 与 *H* ，以空格分隔。

第 2 行至第 *N*+1 行：其中第 *i*+1 行包含两个整数： *P**i* 与 *C**i* ，以空格分隔。

输出格式

一个整数，表示 FJ 至少采购到 H 磅干草所需的最少花费。

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, h;
int arr[102][2];
int main(){
	cin >> n >> h;
	int maxele = 0;
	for(int i = 1;i<=n;i++){
		cin >> arr[i][0] >> arr[i][1];
		maxele = max(maxele, arr[i][0]);
	}
	int m = h + maxele;
	vector<vector<int>> dp(n+1, vector<int> (m+1, INT_MAX));
	// dp[i][j] : 1-i公司中严格拿到j份甘草最少需要花多少钱
	//实际上有两种定义dp的方法，还有一种是表示1~i公司中花钱不超过j的情况下最多买多少甘草
	for(int i = 0;i<=n;i++){
		dp[i][0] = 0;
	}
	for(int i = 1;i<=n;i++){
		for(int j = 0;j<=m;j++){
			dp[i][j] = dp[i-1][j];
			if(j - arr[i][0] >= 0 && dp[i][j-arr[i][0]] != INT_MAX){
				dp[i][j] = min(dp[i][j], dp[i][j-arr[i][0]] + arr[i][1]);
			}
		}
	}
	int ans = INT_MAX;
	for(int j = h;j<=m;j++){
		ans = min(ans, dp[n][j]);
	}
	cout << ans;
}
```

# 多重背包，混合背包

## [luogu P1776 宝物筛选](https://www.luogu.com.cn/problem/P1776)

终于，破解了千年的难题。小 FF 找到了王室的宝物室，里面堆满了无数价值连城的宝物。

这下小 FF 可发财了，嘎嘎。但是这里的宝物实在是太多了，小 FF 的采集车似乎装不下那么多宝物。看来小 FF 只能含泪舍弃其中的一部分宝物了。

小 FF 对洞穴里的宝物进行了整理，他发现每样宝物都有一件或者多件。他粗略估算了下每样宝物的价值，之后开始了宝物筛选工作：小 FF 有一个最大载重为 *W* 的采集车，洞穴里总共有 *n* 种宝物，每种宝物的价值为 *v**i*，重量为 *w**i*，每种宝物有 *m**i* 件。小 FF 希望在采集车不超载的前提下，选择一些宝物装进采集车，使得它们的价值和最大。

第一行为两个整数 *n* 和 *W*，分别表示宝物种数和采集车的最大载重。

接下来 *n* 行每行三个整数 *v**i*,*w**i*,*m**i*。

输出仅一个整数，表示在采集车不超载的情况下收集的宝物的最大价值。

对于 30% 的数据，1≤*m**i*，∑*m**i*≤104，0≤*W*≤103，1≤*w**i*，*v**i*≤100。

对于 100% 的数据，1≤*m**i*，∑*m**i*≤105，0≤*W*≤4×104，1≤*n*≤100，1≤*w**i*，*v**i*≤1000。

```cpp
//当成分组背包来做会超时
#include <bits/stdc++.h>
using namespace std;
int n, W;
const int maxn = 102;
int arr[maxn][3];
int main(){
	cin >> n >> W;
	for(int i = 1;i<=n;i++){
		cin >> arr[i][0] >> arr[i][1] >> arr[i][2];
	}
	vector<vector<int>> dp(n+1, vector<int> (W+1, 0));
	for(int i = 1;i<=n;i++){
		for(int j = 0;j<=W;j++){
			dp[i][j] = dp[i-1][j];
			for(int k = 1; k <= arr[i][2];k++){
				if(j - k * arr[i][1] >=0){
					dp[i][j] = max(dp[i][j], dp[i-1][j - k * arr[i][1]] + k * arr[i][0]);
				}
			}
		}
	}
	cout << dp[n][W];
}
//把每一种货物根据个数做二进制分组，去衍生商品
//时间复杂度为O(t * (log(第一种商品的个数) + log(第二种商品的个数)+...)
#include <bits/stdc++.h>
using namespace std;
int n, W, m;//m是衍生的商品数
const int MAXN = 1001;
int v[MAXN];
int w[MAXN];
int main(){
	cin >> n >> W;
	m = 0;
	for(int i = 1;i<=n;i++){
		int value, weight, cnt;
		cin >> value >> weight >> cnt;
        //二进制分组，虽然没有单调队列优，但是够用，而且好写
		for(int k = 1; k<=cnt; k<<=1){
			v[++m] = k * value;
			w[m] = k * weight;
			cnt -= k;
		}
		if (cnt > 0){
			v[++m] = cnt * value;
			w[m] = cnt * weight;
		}
	}
	vector<vector<int>> dp(2, vector<int> (W+1, 0));
	for(int i = 1;i<=m;i++){
		for(int j = 0;j<=W;j++){
			dp[i%2][j] = dp[(i-1)%2][j];
			if(j - w[i] >= 0){
				dp[i%2][j] = max(dp[(i-1)%2][j - w[i]] + v[i], dp[i%2][j]);
			}
		}
	}
	cout << dp[m%2][W];
}
```

## [luogu P1833 樱花](https://www.luogu.com.cn/problem/P1833)

爱与愁大神后院里种了 *n* 棵樱花树，每棵都有美学值 *C**i*(0<*C**i*≤200)。爱与愁大神在每天上学前都会来赏花。爱与愁大神可是生物学霸，他懂得如何欣赏樱花：一种樱花树看一遍过，一种樱花树最多看 *P**i*(0≤*P**i*≤100) 遍，一种樱花树可以看无数遍。但是看每棵樱花树都有一定的时间 *T**i*(0<*T**i*≤150)。爱与愁大神离去上学的时间只剩下一小会儿了。求解看哪几棵樱花树能使美学值最高且爱与愁大神能准时（或提早）去上学。

输入格式

共 *n*+1行：

第 1 行：现在时间 *T**s*（几时：几分），去上学的时间 *T**e*（几时：几分），爱与愁大神院子里有几棵樱花树 *n*。这里的 *T**s*，*T**e* 格式为：`hh:mm`，其中 0≤*hh*≤23，0≤*mm*≤59，且 *hh*,*mm*,*n* 均为非负整数。

第 2 行到第 *n*+1 行，每行三个非负整数：看完第 *i* 棵树的耗费时间 *T**i*，第 *i* 棵树的美学值 *C**i*，看第 *i* 棵树的次数 *P**i*（*P**i*=0 表示无数次，*P**i* 是其他数字表示最多可看的次数 *P**i*）。

输出格式

只有一个整数，表示最大美学值。

100% 数据：*T**e*−*T**s*≤1000（即开始时间距离结束时间不超过 1000 分钟），*n*≤10000。保证 *T**e*,*T**s* 为同一天内的时间。

```cpp
#include <bits/stdc++.h>
using namespace std;
const int maxn = 100001;
int h1, m1, h2, m2;
int n, t, m;
int v[maxn];
int w[maxn];
int main(){
	char ch;
	m = 0;
	cin >> h1 >> ch >> m1 >> h2 >> ch >> m2 >> n;
	t = (h2 - h1) * 60 + (m2 - m1);
	for(int i = 1, weight, value, cnt;i<=n;i++){
		cin >> weight >> value >> cnt;
		if (cnt == 0) cnt = 1000; //虽然是无限次，但是最长不能超过1000次，所以直接设置成1000即可
		for(int k = 1; k<=cnt;k<<=1){
			v[++m] = k * value;
			w[m] = k * weight;
			cnt -= k;
		}
		if (cnt > 0){
			v[++m] = cnt * value;
			w[m] = cnt * weight;
		}
	}
	vector<vector<int>> dp(2, vector<int> (t+1, 0));
	for(int i =1;i<=m;i++){
		for(int j = 0;j<=t;j++){
			dp[i%2][j] = dp[(i-1)%2][j];
			if(j >= w[i]){
				dp[i%2][j] = max(dp[i%2][j], dp[(i-1)%2][j - w[i]] + v[i]);
			}
		}
	}
	cout << dp[m%2][t];
}
```
