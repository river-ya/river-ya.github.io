# 区间dp

区间dp：大范围的问题拆分成若干小范围的问题来求解

可能性展开的常见方式：

1）基于两侧端点讨论的可能性展开

2）基于范围上划分点的可能性展开

## [leetcode 1312 让字符串成为回文串的最少插入次数](https://leetcode.cn/problems/minimum-insertion-steps-to-make-a-string-palindrome/description/)

给你一个字符串 `s` ，每一次操作你都可以在字符串的任意位置插入任意字符。

请你返回让 `s` 成为回文串的 **最少操作次数** 。

「回文串」是正读和反读都相同的字符串。



**示例 1：**

```
输入：s = "zzazz"
输出：0
解释：字符串 "zzazz" 已经是回文串了，所以不需要做任何插入操作。
```

**示例 2：**

```
输入：s = "mbadm"
输出：2
解释：字符串可变为 "mbdadbm" 或者 "mdbabdm" 。
```

**示例 3：**

```
输入：s = "leetcode"
输出：5
解释：插入 5 个字符后字符串变为 "leetcodocteel" 。
```



**提示：**

- `1 <= s.length <= 500`
- `s` 中所有字符都是小写字母。

```cpp
class Solution {
public:
	int f(string & s, int l, int r, vector<vector<int>> & dp){
		// s[l...r] 这个范围的字符串，整体都变成回文串，返回至少需要插入几个字符
		// l <= r
		if(dp[l][r] != -1){
			return dp[l][r];
		}
        int ans = 0;
		if (l == r){
			//只有一个字符
			return 0;
		}
		if (l + 1 == r){
			return s[l] == s[r] ? 0 : 1;
		}
		//根据端点讨论
		if (s[l] == s[r]){
			ans = f(s, l+1, r-1, dp);
		}
		else{
			ans = min(f(s, l+1, r, dp) + 1, f(s, l, r-1, dp) + 1);
		}
		dp[l][r] = ans;
		return ans;
	}
    int minInsertions(string s) {
    	int n = s.size();
    	vector<vector<int>> dp(n, vector<int> (n, -1));
        return f(s, 0, n - 1, dp);
    }
};
//严格位置依赖
class Solution {
public:
    int minInsertions(string s) {
    	int n = s.size();
    	vector<vector<int>> dp(n, vector<int> (n, 0));
        for(int i = 0;i<n-1;i++){
        	dp[i][i+1] = s[i] == s[i+1] ? 0 : 1;
		}
		for(int l = n - 3; l>=0;l--){
			for(int r = l + 2; r<n;r++){
				if(s[l] == s[r]){
					dp[l][r] = dp[l+1][r-1];
				}
				else{
					dp[l][r] = min(dp[l+1][r], dp[l][r-1]) + 1;
				}
			}
		}
		return dp[0][n-1];
    }
};
//滚动数组
class Solution {
public:
    int minInsertions(string s) {
    	int n = s.size();
    	vector<vector<int>> dp(2, vector<int> (n, 0));
        for(int i = 0;i<n-1;i++){
        	dp[i%2][i+1] = s[i] == s[i+1] ? 0 : 1;
		}
		for(int l = n - 3; l>=0;l--){
			for(int r = l + 2; r<n;r++){
				if(s[l] == s[r]){
					dp[l%2][r] = dp[(l+1)%2][r-1];
				}
				else{
					dp[l%2][r] = min(dp[(l+1)%2][r], dp[l%2][r-1]) + 1;
				}
			}
		}
		return dp[0][n-1];
    }
};
```

## [leetcode 486 预测赢家](https://leetcode.cn/problems/predict-the-winner/description/)

给你一个整数数组 `nums`。

玩家 1 和玩家 2 基于这个数组设计了一个游戏。

玩家 1 和玩家 2 轮流进行自己的回合，玩家 1 先手。开始时，两个玩家的初始分值都是 `0` 。

每一回合，玩家从数组的 **任意一端** 取一个数字（即，`nums[0]` 或 `nums[nums.length - 1]`），取到的数字将会从数组中 **移除**（数组长度减 `1` ）。玩家选中的数字将会加到他的得分上。当数组中没有剩余数字可取时，游戏结束。

如果玩家 1 能成为赢家，返回 `true` 。

**注意**，如果两个玩家得分相等，同样认为玩家 1 是游戏的赢家。你可以假设每个玩家的玩法都会使他的分数最大化。



**示例 1：**

**输入：**nums = [1,5,2]

**输出：**false

**解释：**

- 玩家 1 必须先取 1 或 2，两种选择都会导致相同的结果。
- 如果玩家 1 取 1，数组变为 `[5, 2]`。玩家 2 取 5，剩下 2 给玩家 1。
- 如果玩家 1 取 2，数组变为 `[1, 5]`。玩家 2 取 5，剩下 1 给玩家 1。
- 无论哪种情况，玩家 1 最终得到 `1 + 2 = 3`，玩家 2 得到 `5`。玩家 1 永远无法获胜，所以返回 `false`。

**示例 2：**

**输入：**nums = [1,5,233,7]

**输出：**true

**解释：**

- 玩家 1 先取 1，剩下 `[5,233,7]`。然后玩家 2 必须在 5 和 7 之间选择，无论玩家 2 选择哪个数字，玩家 1 在下一次回合都可以取 233。
- 玩家 1 的得分（234）高于玩家 2（12），所以返回 `true`。



**提示：**

- `1 <= nums.length <= 20`
- `0 <= nums[i] <= 107`

```cpp
class Solution {
public:
	//nums[l...r] 范围上的数字进行游戏，轮到玩家1
	//返回玩家1最终能获得多少分数
	int f(vector<int> & nums, int l, int r, vector<vector<int>> &dp){
        if(l > r){
            return 0;
        }
		if (dp[l][r] != -1){
			return dp[l][r];
		}
		int ans = 0;
		if (l == r){
			ans = nums[l];
		}
		if (l + 1 == r){
			ans = max(nums[l], nums[r]);
		}
		// 不止两个数
		// 玩家1选择一个数之后，玩家2也会选择一个数，他一定会尽可能捣乱，使得玩家1剩余能获得的最大分数最小
		int p1 = nums[l] + min(f(nums, l+2, r, dp) , f(nums, l+1, r-1, dp));
		int p2 = nums[r] + min(f(nums, l+1, r-1, dp), f(nums, l, r-2, dp));
		ans = max(p1, p2);
		dp[l][r] = ans;
		return ans;
	}
    bool predictTheWinner(vector<int>& nums) {
        int sum = 0;
        for(int num : nums){
        	sum += num;
		}
		int n = nums.size();
		vector<vector<int>> dp(n+1, vector<int> (n+1, -1));
		int first = f(nums, 0, n-1, dp);
		int second = sum - first;
		return first >= second;
    }
};
//严格位置依赖
class Solution {
public:
    bool predictTheWinner(vector<int>& nums) {
        int sum = 0;
        for(int num : nums){
        	sum += num;
		}
		int n = nums.size();
		vector<vector<int>> dp(n+1, vector<int> (n+1, -1));
		for(int i = 0;i<n-1;i++){
			dp[i][i] = nums[i];
			dp[i][i+1] = max(nums[i], nums[i+1]);
		}
		dp[n-1][n-1] = nums[n-1];
		for(int l = n - 3; l>=0;l--){
			for(int r = l+2;r<n;r++){
				dp[l][r] = max(nums[l] + min(dp[l+2][r], dp[l+1][r-1]), nums[r] + min(dp[l+1][r-1], dp[l][r-2]));
			}
		}
		int first = dp[0][n-1];
		int second = sum - first;
		return first >= second;
    }
};
//空间压缩
class Solution {
public:
    bool predictTheWinner(vector<int>& nums) {
        int sum = 0;
        for(int num : nums){
        	sum += num;
		}
		int n = nums.size();
		vector<vector<int>> dp(2, vector<int> (n+1, -1));
		for(int i = 0;i<n-1;i++){
			dp[i%2][i] = nums[i];
			dp[i%2][i+1] = max(nums[i], nums[i+1]);
		}
		dp[(n-1)%2][n-1] = nums[n-1];
		for(int l = n - 3; l>=0;l--){
			for(int r = l+2;r<n;r++){
				dp[l%2][r] = max(nums[l] + min(dp[(l+2)%2][r], dp[(l+1)%2][r-1]), nums[r] + min(dp[(l+1)%2][r-1], dp[l%2][r-2]));
			}
		}
		int first = dp[0][n-1];
		int second = sum - first;
		return first >= second;
    }
};
```

## [leetcode 1039 多边形三角剖分的最低得分](https://leetcode.cn/problems/minimum-score-triangulation-of-polygon/)

你有一个凸的 `n` 边形，其每个顶点都有一个整数值。给定一个整数数组 `values` ，其中 `values[i]` 是按 **顺时针顺序** 第 `i` 个顶点的值。

假设将多边形 **剖分** 为 `n - 2` 个三角形。对于每个三角形，该三角形的值是顶点标记的**乘积**，三角剖分的分数是进行三角剖分后所有 `n - 2` 个三角形的值之和。

返回 *多边形进行三角剖分后可以得到的最低分* 。


**示例 1：**

**![img](https://assets.leetcode.com/uploads/2025/10/23/ex0-2.png)**

```
输入：values = [1,2,3]
输出：6
解释：多边形已经三角化，唯一三角形的分数为 6。
```

**示例 2：**

![img](https://assets.leetcode.com/uploads/2025/10/23/ex1-2.png)

```
输入：values = [3,7,4,5]
输出：144
解释：有两种三角剖分，可能得分分别为：3*7*5 + 4*5*7 = 245，或 3*4*5 + 3*4*7 = 144。最低分数为 144。
```

**示例 3：**

**![img](https://assets.leetcode.com/uploads/2025/10/23/ex2.png)**

```
输入：values = [1,3,1,4,1,5]
输出：13
解释：最低分数三角剖分的得分情况为 1*1*3 + 1*1*4 + 1*1*5 + 1*1*1 = 13。
```



**提示：**

- `n == values.length`
- `3 <= n <= 50`
- `1 <= values[i] <= 100`

```cpp
//记忆化搜索
class Solution {
public:
	int f(vector<int> & arr, int l, int r, vector<vector<int>> &dp){
		if (dp[l][r] != -1){
			return dp[l][r];
		}
		int ans = INT_MAX;
		if (l == r || l + 1 == r){
			ans = 0;
		}
		else{
			// l...r >= 3
			for(int m = l + 1; m<r;m++){
				ans = min(ans, f(arr, l, m, dp) + f(arr, m, r, dp) + arr[l] * arr[m] * arr[r]);
			}
		}
		dp[l][r] = ans;
		return ans;

	}
    int minScoreTriangulation(vector<int>& values) {
    	int n = values.size();
    	vector<vector<int>> dp(n+1, vector<int> (n+1, -1));
        return f(values, 0, n-1, dp);
    }
};
//严格位置依赖，和之前的遍历方式一样
class Solution {
public:
    int minScoreTriangulation(vector<int>& values) {
    	int n = values.size();
    	vector<vector<int>> dp(n, vector<int> (n, 0));
        for(int l = n - 3; l>=0;l--){
        	for(int r = l + 2; r < n;r++){
        		dp[l][r] = INT_MAX;
        		for(int m = l + 1; m<r;m++){
        			dp[l][r] = min(dp[l][r], dp[l][m] + dp[m][r] + values[l] * values[m] * values[r]);
				}
			}
		}
		return dp[0][n-1];
    }
};
```

## [leetcode 1547 切棍子的最小成本](https://leetcode.cn/problems/minimum-cost-to-cut-a-stick/description/)

有一根长度为 `n` 个单位的木棍，棍上从 `0` 到 `n` 标记了若干位置。例如，长度为 **6** 的棍子可以标记如下：

![img](https://assets.leetcode.cn/aliyun-lc-upload/uploads/2020/08/09/statement.jpg)

给你一个整数数组 `cuts` ，其中 `cuts[i]` 表示你需要将棍子切开的位置。

你可以按顺序完成切割，也可以根据需要更改切割的顺序。

每次切割的成本都是当前要切割的棍子的长度，切棍子的总成本是历次切割成本的总和。对棍子进行切割将会把一根木棍分成两根较小的木棍（这两根木棍的长度和就是切割前木棍的长度）。请参阅第一个示例以获得更直观的解释。

返回切棍子的 **最小总成本** 。



**示例 1：**

![img](https://assets.leetcode.cn/aliyun-lc-upload/uploads/2020/08/09/e1.jpg)

```
输入：n = 7, cuts = [1,3,4,5]
输出：16
解释：按 [1, 3, 4, 5] 的顺序切割的情况如下所示：

第一次切割长度为 7 的棍子，成本为 7 。第二次切割长度为 6 的棍子（即第一次切割得到的第二根棍子），第三次切割为长度 4 的棍子，最后切割长度为 3 的棍子。总成本为 7 + 6 + 4 + 3 = 20 。
而将切割顺序重新排列为 [3, 5, 1, 4] 后，总成本 = 16（如示例图中 7 + 4 + 3 + 2 = 16）。
```

**示例 2：**

```
输入：n = 9, cuts = [5,6,1,4,2]
输出：22
解释：如果按给定的顺序切割，则总成本为 25 。总成本 <= 25 的切割顺序很多，例如，[4, 6, 5, 2, 1] 的总成本 = 22，是所有可能方案中成本最小的。
```



**提示：**

- `2 <= n <= 106`
- `1 <= cuts.length <= min(n - 1, 100)`
- `1 <= cuts[i] <= n - 1`
- `cuts` 数组中的所有整数都 **互不相同**

```cpp
class Solution {
public:
	static bool cmp(int a, int b){
		return a < b;
	}
    int minCost(int n, vector<int>& cuts) {
        //需要加入棍子的两个端点
        cuts.push_back(0);
        cuts.push_back(n);
        sort(cuts.begin(), cuts.end(),cmp);
        //加完之后再算m
        int m = cuts.size();
        vector<vector<int>> dp(m, vector<int> (m, 0));
        for(int l = m - 3; l>=0;l--){
        	for(int r = l + 2; r<m;r++){
        		dp[l][r] = INT_MAX;
        		for(int k = l + 1; k<r;k++){
        			dp[l][r] = min(dp[l][r], dp[l][k] + dp[k][r] + cuts[r] - cuts[l]);
				}
			}
		}
		return dp[0][m-1];
    }
};
```

## [leetcode 312 戳气球](https://leetcode.cn/problems/burst-balloons/description/)

有 `n` 个气球，编号为`0` 到 `n - 1`，每个气球上都标有一个数字，这些数字存在数组 `nums` 中。

现在要求你戳破所有的气球。戳破第 `i` 个气球，你可以获得 `nums[i - 1] * nums[i] * nums[i + 1]` 枚硬币。 这里的 `i - 1` 和 `i + 1` 代表和 `i` 相邻的两个气球的序号。如果 `i - 1`或 `i + 1` 超出了数组的边界，那么就当它是一个数字为 `1` 的气球。

求所能获得硬币的最大数量。



**示例 1：**

```
输入：nums = [3,1,5,8]
输出：167
解释：
nums = [3,1,5,8] --> [3,5,8] --> [3,8] --> [8] --> []
coins =  3*1*5    +   3*5*8   +  1*3*8  + 1*8*1 = 167
```

**示例 2：**

```
输入：nums = [1,5]
输出：10
```



**提示：**

- `n == nums.length`
- `1 <= n <= 300`
- `0 <= nums[i] <= 100`

```cpp
//类似于时光倒流
//讨论最后爆炸的位置
//如果正向讨论，不好维护右边第一个没爆的位置
class Solution {
public:
    // 尝试维护气球最后爆炸的位置
	int f(vector<int> & nums, int l, int r, vector<vector<int>> &dp){
		if(l > r){
			return 0;
		}
		int ans = 0;
		if (dp[l][r] != -1){
			return dp[l][r];
		}
		if (l == r){
			ans = nums[l-1] * nums[l] * nums[l+1];
		}
		else{
			// 最后打爆l位置或最后打爆r位置
			ans = max(nums[l-1] * nums[l] * nums[r+1] + f(nums, l+1, r, dp), nums[l-1] * nums[r] * nums[r+1] + f(nums, l, r-1,dp));
			for(int k = l + 1; k<r;k++){
				ans = max(ans, nums[l-1] * nums[k] * nums[r+1] + f(nums, l, k-1, dp) + f(nums, k+1, r, dp));
			}
		}
		dp[l][r] = ans;
		return ans;
	}
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        //保证左右两侧一定有没爆的气球
        vector<int> arr(n+2, 1);
        for(int i = 1; i<=n;i++){
        	arr[i] = nums[i-1];
		}
		vector<vector<int>> dp(n+2, vector<int> (n+2, -1));
		return f(arr, 1, n, dp);
    }
};
//严格位置依赖
class Solution {
public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        vector<int> arr(n+2, 1);
        for(int i = 1; i<=n;i++){
        	arr[i] = nums[i-1];
		}
		vector<vector<int>> dp(n+2, vector<int> (n+2, 0));
		for(int i = 1;i<=n;i++){
			dp[i][i] = arr[i-1] * arr[i] * arr[i+1];
		}
		for(int l = n; l>=1;l--){
			for(int r = l + 1;r<=n;r++){
				dp[l][r] = max(arr[l-1] * arr[l] * arr[r+1] + dp[l+1][r], arr[l-1] * arr[r] * arr[r+1] + dp[l][r-1]);
				for(int m = l+1; m<r;m++){
					dp[l][r] = max(dp[l][r], arr[l-1] * arr[m] * arr[r+1] + dp[l][m-1] + dp[m+1][r]);
				}
			}
		}
		return dp[1][n];
    }
};
```

## [leetcode 08.14 布尔运算](https://leetcode.cn/problems/boolean-evaluation-lcci/)

给定一个布尔表达式和一个期望的布尔结果 result，布尔表达式由 `0` (false)、`1` (true)、`&` (AND)、 `|` (OR) 和 `^` (XOR) 符号组成。实现一个函数，算出有几种可使该表达式得出 result 值的括号方法。

**示例 1：**

```
输入：s = "1^0|0|1", result = 0

输出：2
解释：两种可能的括号方法是
1^(0|(0|1))
1^((0|0)|1)
```

**示例 2：**

```
输入：s = "0&0&0&1^1|0", result = 1

输出：10
```

**提示：**

- 运算符的数量不超过 19 个

```cpp
class Solution {
public:
	//s[l..r]是表达式的一部分，
	// 0/1	逻辑 	0/1 	逻辑 ........0/1
	// l	l+1 	l+2 	l+3..........r
	// s[l...r] 0:?
	// 			1:?
	// ans:int[2] ans[0] => false方法数 ans[1] => true方法数
	vector<int> f1(string s, int l, int r, vector<vector<vector<int>>> & dp){
		if (!dp[l][r].empty()){
			return dp[l][r];
		}
		int f = 0;
		int t = 0;
		if (l == r){
			// 只剩一个字符，0/1
			f = s[l] == '0' ? 1 : 0;
			t = s[l] == '1' ? 1 : 0;
		}
		else{
			vector<int> tmp;
			for(int k = l + 1, a, b, c, d; k<r;k+=2){
				//枚举每一个逻辑符号最后执行
				tmp = f1(s, l, k-1, dp);
				a = tmp[0];
				b = tmp[1];
				tmp = f1(s, k+1, r, dp);
				c = tmp[0];
				d = tmp[1];
				if (s[k] == '&'){
					f += a * c + a * d + b * c;
					t += b * d;
				}
				else if (s[k] == '|'){
					f += a * c;
					t += a * d + b * d + b* c;
				}
				else if(s[k] == '^'){
					f += a * c + b * d;
					t += a * d + b * c;
				}
			}
		}
		vector<int> ans = {f, t};
		dp[l][r] = ans;
		return ans;
	}
    int countEval(string s, int result) {
        int n = s.size();
        vector<vector<vector<int>>> dp(n, vector<vector<int>> (n));
        vector<int> ft = f1(s, 0, n-1, dp);
        return ft[result];
    }
};
```

## [nowcoder 括号区间匹配](https://www.nowcoder.com/practice/e391767d80d942d29e6095a935a5b96b)

给定一个由 '[' ，']'，'('，‘)’ 组成的字符串，请问最少插入多少个括号就能使这个字符串的所有括号左右配对。

例如当前串是 "([[])"，那么插入一个']'即可满足。

数据范围：字符串长度满足 1≤n≤100 1≤*n*≤100

输入：仅一行，输入一个字符串，字符串仅由 '[' ，']' ，'(' ，‘)’ 组成

输出最少插入多少个括号

```cpp
#include <bits/stdc++.h>
using namespace std;
string s;
int f(int l, int r, vector<vector<int>> & dp){
	if (l == r){
		return 1;
	}
	if (l + 1 == r){
		if ((s[l] == '(' && s[r] == ')') || (s[l] == '[' && s[r] == ']')){
			return 0;
		}
		return 2;
	}
	if (dp[l][r] != -1){
		return dp[l][r];
	}
	int ans = INT_MAX;
	if((s[l] == '(' && s[r] == ')') || (s[l] == '['  && s[r] == ']' )){
		ans = f(l+1, r-1, dp);
	}
	ans = min(min(ans, f(l, r-1, dp) + 1), f(l+1, r, dp) + 1);
	for (int k = l + 1; k<r;k++){
		ans = min(ans, f(l, k, dp) + f(k+1, r, dp));
	}
	dp[l][r] = ans;
	return ans;
}
int main(){
	cin >> s;
	int n = s.size();
	vector<vector<int>> dp(n, vector<int> (n, -1));
	//递归和并列
	//两端讨论和枚举点讨论
	cout << f(0, n-1, dp);
}
//严格位置依赖
#include <bits/stdc++.h>
using namespace std;
string s;
int main(){
	cin >> s;
	int n = s.size();
	vector<vector<int>> dp(n, vector<int> (n, INT_MAX));
	//递归和并列
	//两端讨论和枚举点讨论
	for(int i = 0;i<n-1;i++){
		dp[i][i] = 1;
		if((s[i] == '(' && s[i+1] == ')') || (s[i] == '[' && s[i+1] == ']' )){
			dp[i][i+1] = 0;
		}
		else{
			dp[i][i+1] = 2;
		}
	}
	dp[n-1][n-1] = 1;
	for(int l = n - 3; l>=0;l--){
		for (int r = l + 2;r<n;r++){
			if ((s[l] == '(' && s[r] == ')') || (s[l] == '[' && s[r] == ']')){
				dp[l][r] = dp[l+1][r-1];
			}
			dp[l][r] = min(min(dp[l][r], dp[l+1][r] + 1), dp[l][r-1] + 1);
			for (int k = l+1;k<r;k++){
				dp[l][r] = min(dp[l][r], dp[l][k] + dp[k+1][r]);
			}
		}
	}
	cout << dp[0][n-1];
}
```

## [luogu P4170 涂色](https://www.luogu.com.cn/problem/P4170)

假设你有一条长度为 *n* 的木板，初始时没有涂过任何颜色。你希望把它的 *n* 个单位长度涂上目标颜色，用一个长度为 *n* 的字符串表示这个目标。

每次你可以把一段连续的木板涂成一个给定的颜色，后涂的颜色覆盖先涂的颜色。

例如，对于目标字符串 RGBGR ，一种涂色方式为：第一次把木板涂成 RRRRR ，第二次涂成 RGGGR ，第三次涂成 RGBGR ，达到目标。

用尽量少的涂色次数达到目标。

输入格式；

输入仅一行，包含一个长度为 *n* 的字符串，即涂色目标。字符串中的每个字符都是一个大写字母，不同的字母代表不同颜色，相同的字母代表相同颜色。

输出格式：

仅一行，包含一个数，即最少的涂色次数。

40% 的数据满足 1≤*n*≤10。

100% 的数据满足 1≤*n*≤50。

和leetcode中的[664. 奇怪的打印机 - 力扣（LeetCode）](https://leetcode.cn/problems/strange-printer/description/)是一个题

有台奇怪的打印机有以下两个特殊要求：

- 打印机每次只能打印由 **同一个字符** 组成的序列。
- 每次可以在从起始到结束的任意位置打印新字符，并且会覆盖掉原来已有的字符。

给你一个字符串 `s` ，你的任务是计算这个打印机打印它需要的最少打印次数。



**示例 1：**

```
输入：s = "aaabbb"
输出：2
解释：首先打印 "aaa" 然后打印 "bbb"。
```

**示例 2：**

```
输入：s = "aba"
输出：2
解释：首先打印 "aaa" 然后在第二个位置打印 "b" 覆盖掉原来的字符 'a'。
```



**提示：**

- `1 <= s.length <= 100`
- `s` 由小写英文字母组成

```cpp
#include <bits/stdc++.h>
using namespace std;
string s;
int main(){
	cin >> s;
	int n = s.size();
	vector<vector<int>> dp(n, vector<int> (n, 0));
	//由于内部很可能会被顺带解决，不能直接把边缘全去掉，留前边缘或后边缘
	for(int i = 0;i<n;i++){
		dp[i][i] = 1;
	}
	for(int l = n - 2; l>=0;l--){
		for (int r = l + 1;r <n;r++){
			dp[l][r] = INT_MAX;
			if (s[l] == s[r]){
				dp[l][r] = dp[l][r-1];
			}
			for(int k = l;k<r;k++){
				dp[l][r] = min(dp[l][r], dp[l][k] + dp[k+1][r]);
			}
		}
	}
	cout << dp[0][n-1];
}
```

## [luogu P3205 合唱队](https://www.luogu.com.cn/problem/P3205)

```cpp
#include <bits/stdc++.h>
using namespace std;
const int mod = 19650827;
int n;
vector<int> arr;
int main(){
	cin>>n;
	arr.resize(n);
	for (int i = 0; i<n;i++){
		cin>> arr[i];
	}
	vector<vector<vector<int>>> dp(n, vector<vector<int>> (n, vector<int> (2, 0)));
	// dp[l][r][0] : 组成区间[l, r],最后加入的学生是arr[l]的方案数
	// dp[l][r][1] : 组成区间[l, r],最后加入的学生是arr[r]的方案数
	for (int i = 0;i<n;i++){
		dp[i][i][0] = 1;
	}
	for (int l = n - 2; l>=0;l--){
		for (int r = l + 1; r<n;r++){
			// 最后加入左端
			if (arr[l] < arr[l+1]){
				dp[l][r][0] += dp[l+1][r][0];
			}
			if (arr[l] < arr[r]){
				dp[l][r][0] += dp[l+1][r][1];
			}
			// 最后加入右端
			if(arr[r] > arr[l]){
				dp[l][r][1] += dp[l][r-1][0];
			}
			if (arr[r] > arr[r-1]){
				dp[l][r][1] += dp[l][r-1][1];
			}
			dp[l][r][0] %= mod;
			dp[l][r][1] %= mod;
		}
	}
	cout << (dp[0][n-1][0] + dp[0][n-1][1]) % mod;

}
```

## [leetcode 546 移除盒子（cf2400）](https://leetcode.cn/problems/remove-boxes/)

给出一些不同颜色的盒子 `boxes` ，盒子的颜色由不同的正数表示。

你将经过若干轮操作去去掉盒子，直到所有的盒子都去掉为止。每一轮你可以移除具有相同颜色的连续 `k` 个盒子（`k >= 1`），这样一轮之后你将得到 `k * k` 个积分。

返回 *你能获得的最大积分和* 。



**示例 1：**

```
输入：boxes = [1,3,2,2,2,3,4,3,1]
输出：23
解释：
[1, 3, 2, 2, 2, 3, 4, 3, 1]
----> [1, 3, 3, 4, 3, 1] (3*3=9 分)
----> [1, 3, 3, 3, 1] (1*1=1 分)
----> [1, 1] (3*3=9 分)
----> [] (2*2=4 分)
```

**示例 2：**

```
输入：boxes = [1,1,1]
输出：9
```

**示例 3：**

```
输入：boxes = [1]
输出：1
```



**提示：**

- `1 <= boxes.length <= 100`
- `1 <= boxes[i] <= 100`

跳了

## [leetcode 1000 合并石头的最低成本](https://leetcode.cn/problems/minimum-cost-to-merge-stones/description/)

有 `n` 堆石头排成一排，第 `i` 堆中有 `stones[i]` 块石头。

每次 **移动** 需要将 **连续的** `k` 堆石头合并为一堆，而这次移动的成本为这 `k` 堆中石头的总数。

返回把所有石头合并成一堆的最低成本。如果无法合并成一堆，返回 `-1` 。



**示例 1：**

```
输入：stones = [3,2,4,1], K = 2
输出：20
解释：
从 [3, 2, 4, 1] 开始。
合并 [3, 2]，成本为 5，剩下 [5, 4, 1]。
合并 [4, 1]，成本为 5，剩下 [5, 5]。
合并 [5, 5]，成本为 10，剩下 [10]。
总成本 20，这是可能的最小值。
```

**示例 2：**

```
输入：stones = [3,2,4,1], K = 3
输出：-1
解释：任何合并操作后，都会剩下 2 堆，我们无法再进行合并。所以这项任务是不可能完成的。.
```

**示例 3：**

```
输入：stones = [3,5,1,2,6], K = 3
输出：25
解释：
从 [3, 5, 1, 2, 6] 开始。
合并 [5, 1, 2]，成本为 8，剩下 [3, 8, 6]。
合并 [3, 8, 6]，成本为 17，剩下 [17]。
总成本 25，这是可能的最小值。
```



**提示：**

- `n == stones.length`
- `1 <= n <= 30`
- `1 <= stones[i] <= 100`
- `2 <= k <= 30`

跳了

## [leetcode 730 统计不同回文子序列](https://leetcode.cn/problems/count-different-palindromic-subsequences/description/)

给你一个字符串 `s` ，返回 `s` 中不同的非空回文子序列个数 。由于答案可能很大，请返回对 `109 + 7` **取余** 的结果。

字符串的子序列可以经由字符串删除 0 个或多个字符获得。

如果一个序列与它反转后的序列一致，那么它是回文序列。

如果存在某个 `i` , 满足 `ai != bi` ，则两个序列 `a1, a2, ...` 和 `b1, b2, ...` 不同。



**示例 1：**

```
输入：s = 'bccb'
输出：6
解释：6 个不同的非空回文子字符序列分别为：'b', 'c', 'bb', 'cc', 'bcb', 'bccb'。
注意：'bcb' 虽然出现两次但仅计数一次。
```

**示例 2：**

```
输入：s = 'abcdabcdabcdabcdabcdabcdabcdabcddcbadcbadcbadcbadcbadcbadcbadcba'
输出：104860361
解释：共有 3104860382 个不同的非空回文子序列，104860361 是对 109 + 7 取余后的值。
```



**提示：**

- `1 <= s.length <= 1000`
- `s[i]` 仅包含 `'a'`, `'b'`, `'c'` 或 `'d'`

```cpp
const int mod = 1000000007;
int last[256];
using ll = long long;
class Solution {
public:
    int countPalindromicSubsequences(string s) {
        int n = s.size();
        // left[i] : i位置左边和s[i]字符相等且最近的位置在哪，不存在就是-1
		vector<int> left(n, -1);
		memset(last, -1, sizeof(last));
		for (int i = 0;i<n;i++){
			left[i] = last[s[i]];
			last[s[i]] = i;
		}
		// right[i] ：i位置右边和s[i]字符相等且最近的位置在哪，不存在就是n
		vector<int> right(n, n);
		memset(last, n, sizeof(last));
		for(int i = n-1;i>=0;i--){
			right[i] = last[s[i]];
			last[s[i]] = i;
		}

        vector<vector<ll>> dp(n, vector<ll> (n, 0));
        for(int i = 0;i<n;i++){
        	dp[i][i] = 1;
		}
		for(int i = n - 2;i>=0;i--){
			for (int j = i+1;j<n;j++){
				if (s[i] != s[j]){
					dp[i][j] = dp[i+1][j] + dp[i][j-1] - dp[i+1][j-1] + mod;
				}
				else{
					int l = right[i];
					int r = left[j];
					if (l > r){
                        // 没有a
						dp[i][j] = dp[i+1][j-1] * 2 + 2;
					}
					else if(l == r){
                        //只有一个a
						dp[i][j] = dp[i+1][j-1] * 2 + 1;
					}
					else{
                        //超过1个a
						dp[i][j] = dp[i+1][j-1] * 2 - dp[l+1][r-1] + mod;
					}
				}
				dp[i][j] %= mod;
			}
		}
		return dp[0][n-1];
    }
};
```
