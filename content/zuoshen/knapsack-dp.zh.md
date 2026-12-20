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
