# 最长递增子序列问题与扩展

## [leetcode 300 最长递增子序列](https://leetcode.cn/problems/longest-increasing-subsequence/)

给你一个整数数组 `nums` ，找到其中最长严格递增子序列的长度。

**子序列** 是由数组派生而来的序列，删除（或不删除）数组中的元素而不改变其余元素的顺序。例如，`[3,6,2,7]` 是数组 `[0,3,1,6,2,2,7]` 的子序列。



**示例 1：**

```
输入：nums = [10,9,2,5,3,7,101,18]
输出：4
解释：最长递增子序列是 [2,3,7,101]，因此长度为 4 。
```

**示例 2：**

```
输入：nums = [0,1,0,3,2,3]
输出：4
```

**示例 3：**

```
输入：nums = [7,7,7,7,7,7,7]
输出：1
```



**提示：**

- `1 <= nums.length <= 2500`
- `-104 <= nums[i] <= 104`

 ```cpp
 class Solution {
 public:
     int lengthOfLIS(vector<int>& nums) {
         // dp[i] 以i位置的数做结尾的最长递增子序列长度
         //O(n^2)
         int n = nums.size();
         vector<int> dp(n, 0);
         int ans = 0;
         for (int i = 0; i<n;i++){
             dp[i] = 1;
             for (int j = 0; j<i;j++){
                 if (nums[j] < nums[i]){
                     dp[i] = max(dp[i], dp[j] + 1);
                 }
             }
             ans = max(ans, dp[i]);
         }
         return ans;
     }
 };
 // 最优解，时间复杂度O(n * log n)
 class Solution {
 public:
 	int bs1(vector<int> & ends, int len, int num){
 		// 找到>=num的最左位置，如果不存在返回-1
         // 严格递增 -> >=，因为如果取大于的话，当出现相等的情况时，还是会更新ends[len++]，不符合严格递增
 		int l = 0, r = len - 1, m, ans = -1;
 		while (l <= r){
 			m = l + (r - l) / 2;
 			if (num <= ends[m]){
 				ans = m;
 				r = m - 1;
 			}
 			else{
 				l = m + 1;
 			}
 		}
 		return ans;
 	}
     int lengthOfLIS(vector<int>& nums) {
         //O(n * log n)
         // ends[i] : 长度为i+1的递增子序列的最小末尾
         int n = nums.size();
         vector<int> ends(n, 0);
         int len = 0;
         // len 表示有效区长度， 有效区内的数字一定严格升序
         int ans = 0;
         for (int i = 0, find; i<n;i++){
             find = bs1(ends, len, nums[i]);
             if(find == -1){
             	ends[len++] = nums[i];
 			}
 			else{
 				ends[find] = nums[i];
 			}
         }
         return len;
     }
 };
 ```

如果是最长不下降子序列

```cpp
class Solution{
public:
    //只需要改成>num的最左位置
	int bs2(vector<int> & ends, int len, int num){
		int l = 0, r = len - 1, m, ans = -1;
		while(l <= r){
			m = l + (r - l) / 2;
			if (ends[m] > num){
				ans = m;
				r = m - 1;
			}
			else{
				l = m + 1;
			}
		}
		return ans;
	}
	int lengthOfLIS(vector<int>& nums){
		int n = nums.size();
		vector<int> ends(n, 0);
		int len = 0;
		for(int i = 0, find; i<n;i++){
			find = bs2(ends, len, nums[i]);
			if (find == -1){
				ends[len++] = nums[i];
			}
			else{
				ends[find] = nums[i];
			}
		}
		return len;
	}
};
```

## [leetcode 354 俄罗斯套娃信封问题](https://leetcode.cn/problems/russian-doll-envelopes/description/)

给你一个二维整数数组 `envelopes` ，其中 `envelopes[i] = [wi, hi]` ，表示第 `i` 个信封的宽度和高度。

当另一个信封的宽度和高度都比这个信封大的时候，这个信封就可以放进另一个信封里，如同俄罗斯套娃一样。

请计算 **最多能有多少个** 信封能组成一组“俄罗斯套娃”信封（即可以把一个信封放到另一个信封里面）。

**注意**：不允许旋转信封。



**示例 1：**

```
输入：envelopes = [[5,4],[6,4],[6,7],[2,3]]
输出：3
解释：最多信封的个数为 3, 组合为: [2,3] => [5,4] => [6,7]。
```

**示例 2：**

```
输入：envelopes = [[1,1],[1,1],[1,1]]
输出：1
```



**提示：**

- `1 <= envelopes.length <= 105`
- `envelopes[i].length == 2`
- `1 <= wi, hi <= 105`

```cpp
class Solution {
public:
	static bool cmp(const vector<int> & a, const vector<int> & b){
		if (a[0] == b[0]){
			return a[1] > b[1];
		}
		else{
			return a[0] < b[0];
		}
	}
	int bs1(vector<int> & ends, int len, int num){
		int l = 0, r = len - 1, m, ans = -1;
		while(l <= r){
			m = l + (r - l) / 2;
			if(ends[m] >= num){
				ans = m;
				r = m - 1;
			}
			else{
				l = m + 1;
			}
		}
		return ans;
	}
    int maxEnvelopes(vector<vector<int>>& envelopes) {
        sort(envelopes.begin(), envelopes.end(), cmp);
        int n = envelopes.size();
        vector<int> ends(n, 0);
        int len = 0;
        for (int i = 0, find; i<n;i++){
        	find = bs1(ends, len, envelopes[i][1]);
        	if (find == -1){
        		ends[len++] = envelopes[i][1];
			}
			else{
				ends[find] = envelopes[i][1];
			}
		}
		return len;
    }
};
```

## [leetcode 2111 使数组K递增的最少操作次数](https://leetcode.cn/problems/minimum-operations-to-make-the-array-k-increasing/description/)

给你一个下标从 **0** 开始包含 `n` 个正整数的数组 `arr` ，和一个正整数 `k` 。

如果对于每个满足 `k <= i <= n-1` 的下标 `i` ，都有 `arr[i-k] <= arr[i]` ，那么我们称 `arr` 是 **K** **递增** 的。

- 比方说，

  ```
  arr = [4, 1, 5, 2, 6, 2]
  ```

   对于

  ```
  k = 2
  ```

   是 K 递增的，因为：

  - `arr[0] <= arr[2] (4 <= 5)`
  - `arr[1] <= arr[3] (1 <= 2)`
  - `arr[2] <= arr[4] (5 <= 6)`
  - `arr[3] <= arr[5] (2 <= 2)`

- 但是，相同的数组 `arr` 对于 `k = 1` 不是 K 递增的（因为 `arr[0] > arr[1]`），对于 `k = 3` 也不是 K 递增的（因为 `arr[0] > arr[3]` ）。

每一次 **操作** 中，你可以选择一个下标 `i` 并将 `arr[i]` **改成任意** 正整数。

请你返回对于给定的 `k` ，使数组变成 K 递增的 **最少操作次数** 。



**示例 1：**

```
输入：arr = [5,4,3,2,1], k = 1
输出：4
解释：
对于 k = 1 ，数组最终必须变成非递减的。
可行的 K 递增结果数组为 [5,6,7,8,9]，[1,1,1,1,1]，[2,2,3,4,4] 。它们都需要 4 次操作。
次优解是将数组变成比方说 [6,7,8,9,10] ，因为需要 5 次操作。
显然我们无法使用少于 4 次操作将数组变成 K 递增的。
```

**示例 2：**

```
输入：arr = [4,1,5,2,6,2], k = 2
输出：0
解释：
这是题目描述中的例子。
对于每个满足 2 <= i <= 5 的下标 i ，有 arr[i-2] <= arr[i] 。
由于给定数组已经是 K 递增的，我们不需要进行任何操作。
```

**示例 3：**

```
输入：arr = [4,1,5,2,6,2], k = 3
输出：2
解释：
下标 3 和 5 是仅有的 3 <= i <= 5 且不满足 arr[i-3] <= arr[i] 的下标。
将数组变成 K 递增的方法之一是将 arr[3] 变为 4 ，且将 arr[5] 变成 5 。
数组变为 [4,1,5,4,6,5] 。
可能有其他方法将数组变为 K 递增的，但没有任何一种方法需要的操作次数小于 2 次。
```



**提示：**

- `1 <= arr.length <= 105`
- `1 <= arr[i], k <= arr.length`

```cpp
class Solution {
public:
	int bs2(vector<int> & ends, vector<int> & len, int remain, int num){
		int l = 0, r = len[remain] - 1, m, ans = -1;
		while (l <= r){
			m = l + (r - l) / 2;
			if(ends[m] > num){
				ans = m;
				r = m - 1;
			}
			else{
				l = m+1;
			}
		}
		return ans;
	}
    int kIncreasing(vector<int>& arr, int k) {
        int n =arr.size();
        if(n < k){
        	return 0;
		}
		vector<int> ends(n, 0); //可以复用
		vector<int> len(k, 0);
		for (int r = 0; r < k; r++){
			for(int i = r, find; i < n;i += k){
				find = bs2(ends, len, r, arr[i]);
				if (find == -1){
					ends[len[r]++] = arr[i];
				}
				else{
					ends[find] = arr[i];
				}
			}
		}
		int sum = 0;
		for (int i = 0; i<k;i++){
			sum += len[i];
		}
		return n - sum;
    }
};
```

## [leetcode 646 最长数对链](https://leetcode.cn/problems/maximum-length-of-pair-chain/description/)

给你一个由 `n` 个数对组成的数对数组 `pairs` ，其中 `pairs[i] = [lefti, righti]` 且 `lefti < righti` 。

现在，我们定义一种 **跟随** 关系，当且仅当 `b < c` 时，数对 `p2 = [c, d]` 才可以跟在 `p1 = [a, b]` 后面。我们用这种形式来构造 **数对链** 。

找出并返回能够形成的 **最长数对链的长度** 。

你不需要用到所有的数对，你可以以任何顺序选择其中的一些数对来构造。



**示例 1：**

```
输入：pairs = [[1,2], [2,3], [3,4]]
输出：2
解释：最长的数对链是 [1,2] -> [3,4] 。
```

**示例 2：**

```
输入：pairs = [[1,2],[7,8],[4,5]]
输出：3
解释：最长的数对链是 [1,2] -> [4,5] -> [7,8] 。
```



**提示：**

- `n == pairs.length`
- `1 <= n <= 1000`
- `-1000 <= lefti < righti <= 1000`

```cpp
class Solution {
public:
	static bool cmp(const vector<int> & a, const vector<int> & b){
		return a[0] < b[0];
	}
	int bs1(vector<int> & ends, int len, int num){
		int l = 0, r = len -1,m,ans= -1;
		while(l<=r){
			m = l+(r-l)/2;
			if(ends[m] >= num){
				ans =m;
				r = m -1;
			}
			else{
				l  =m+1;
			}
		}
		return ans;
	}
    int findLongestChain(vector<vector<int>>& pairs) {
    	// 分离查询和记录
        int n = pairs.size();
        sort(pairs.begin(), pairs.end(), cmp);
        vector<int> ends(n, 0);
        int len = 0;
        for (int i = 0, find; i<n;i++){
        	find = bs1(ends, len, pairs[i][0]);
        	if(find == -1){
        		ends[len++] = pairs[i][1];
			}
			else{
				ends[find] = min(ends[find], pairs[i][1]);
			}
		}
		return len;
    }
};
//这道题倒是可以直接贪心
```

## [luogu P8776 最长不下降子序列](https://www.luogu.com.cn/problem/P8776)

给定一个长度为 *N* 的整数序列：*A*1,*A*2,⋯,*AN*。现在你有一次机会，将其中连续的 *K* 个数修改成任意一个相同值。请你计算如何修改可以使修改后的数列的最长不下降子序列最长，请输出这个最长的长度。

最长不下降子序列是指序列中的一个子序列，子序列中的每个数不小于在它之前的数。

输入格式

输入第一行包含两个整数 *N* 和 *K* 。

第二行包含 *N* 个整数 *A*1,*A*2,⋯,*AN* 。

输出格式

输出一行包含一个整数表示答案。

说明/提示

对于 20% 的评测用例, 1≤*K*≤*N*≤100;

对于 30% 的评测用例, 1≤*K*≤*N*≤1000;

对于 50% 的评测用例, 1≤*K*≤*N*≤10000;

对于所有评测用例, 1≤*K*≤*N*≤105,1≤*A**i*≤106 。

蓝桥杯 2022 省赛 A 组 G 题。

```cpp
#include <bits/stdc++.h>
using namespace std;
int bs2(vector<int> & ends, int len, int num){
	int l = 0, r=  len -1,m, ans= -1;
	while(l <= r){
		m = l + (r - l) /2;
		if (ends[m] > num){
			ans =m;
			r =m -1;
		}
		else{
			l = m+1;
		}
	}
	return ans;
}
int n, k;
int main(){
	cin >> n >> k;
	vector<int> nums(n);
	for (int i= 0;i<n;i++){
		cin >> nums[i];
	}
	vector<int> right(n, 0);
	vector<int> ends(n, 0);
	int len =0;
	// right[i] : 以nums[i]开头的最长不递减子序列长度
	// 之前的dp[i] 是以 nums[i] 结尾的最长不下降子序列长度 ，当时是从左往右
	// 这里right[i]是求 开头，遍历方向需要反过来
	for(int i =n -1;i>=0;i--){
		//这里取负数的原因是原来的不下降子序列，倒序后变为不上升子序列，再取负数，就恢复成了不下降子序列
		int find = bs2(ends, len, -nums[i]);
		if(find == -1){
			ends[len++] = -nums[i];
			right[i] = len;
		}
		else{
			ends[find] = -nums[i];
			right[i] = find + 1;
		}
	}
	// 重新维护左侧的ends数组
	len = 0;
	int ans = k;
	for (int i = k;i<=n;i++){
		if(i > k){
			int num = nums[i-k-1]; // 把每次新加入的元素加入ends处理
			int find = bs2(ends, len, num);
			if(find==-1){
				ends[len++] = num;
			}
			else{
				ends[find] = num;
			}
		}
		if(i == n){
			ans = max(ans, len + k);
			break;
		}
		// 查找能够与右侧子序列拼接的最长长度
		int find = bs2(ends, len, nums[i]);
		if(find == -1){
			ans = max(ans, len + k + right[i]);
		}
		else{
			ans = max(ans, find + k + right[i]);
		}

	}
    cout << ans;
}
```

## 最长递增子序列的数量问题

这个题比较适合树状数组
