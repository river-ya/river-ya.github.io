# 子数组最大累加和问题与扩展

## [leetcode 53 最大子数组和](https://leetcode.cn/problems/maximum-subarray/description/)

原初题目

给你一个整数数组 `nums` ，请你找出一个具有最大和的连续子数组（子数组最少包含一个元素），返回其最大和。

**子数组**是数组中的一个连续部分。



**示例 1：**

```
输入：nums = [-2,1,-3,4,-1,2,1,-5,4]
输出：6
解释：连续子数组 [4,-1,2,1] 的和最大，为 6 。
```

**示例 2：**

```
输入：nums = [1]
输出：1
```

**示例 3：**

```
输入：nums = [5,4,-1,7,8]
输出：23
```



**提示：**

- `1 <= nums.length <= 105`
- `-104 <= nums[i] <= 104`

```cpp
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n, 0);
        // dp[i] 以i位置结尾的子数组最大累加和
		dp[0] = nums[0];
        int ans = nums[0];
		for (int i = 1; i<n;i++){
			dp[i] = max(dp[i-1] + nums[i], nums[i]);
            ans = max(dp[i], ans);
		}
        return ans;
    }
};
//附加问题
子数组中找到拥有最大累加和的子数组，并返回如下三个信息：
1.最大累加和子数组的开头left
2.最大累加和子数组的结尾right
3.最大累加和子数组的累加和sum
如果不止一个子数组拥有最大累加和，找到哪一个都可以
int left, right, sum;
void extra(vector<int> & nums){
    sum = INT_MIN;
    for (int l = 0, r = 0, pre = INT_MIN; r < nums.size(); r++){
    	if (pre >= 0){
    		// 吸收前面的累加和有利可图
			// 不用换开头
			pre += nums[r];
		}
		else{
			// 吸收前面的累加和无利可图
			// 那就不换开头
			pre = nums[r];
			l = r;
		}
		if (pre > sum){
			sum = pre;
			left = l;
			right = r;
		}
	}
}
```

## [leetcode 198 打家劫舍](https://leetcode.cn/problems/house-robber/description/)

你是一个专业的小偷，计划偷窃沿街的房屋。每间房内都藏有一定的现金，影响你偷窃的唯一制约因素就是相邻的房屋装有相互连通的防盗系统，**如果两间相邻的房屋在同一晚上被小偷闯入，系统会自动报警**。

给定一个代表每个房屋存放金额的非负整数数组，计算你 **不触动警报装置的情况下** ，一夜之内能够偷窃到的最高金额。



**示例 1：**

```
输入：[1,2,3,1]
输出：4
解释：偷窃 1 号房屋 (金额 = 1) ，然后偷窃 3 号房屋 (金额 = 3)。
     偷窃到的最高金额 = 1 + 3 = 4 。
```

**示例 2：**

```
输入：[2,7,9,3,1]
输出：12
解释：偷窃 1 号房屋 (金额 = 2), 偷窃 3 号房屋 (金额 = 9)，接着偷窃 5 号房屋 (金额 = 1)。
     偷窃到的最高金额 = 2 + 9 + 1 = 12 。
```



**提示：**

- `1 <= nums.length <= 100`
- `0 <= nums[i] <= 400`

```cpp
class Solution {
public:
    int rob(vector<int>& nums) {
        int n = nums.size();
		vector<int> dp(n+1, 0);
		dp[0] = nums[0];
		int ans = nums[0];
		for (int i = 1; i<n;i++){
			if (i >= 2){
				dp[i] = max(max(dp[i-1], nums[i]), dp[i-2] + nums[i]);
			}
			else{
				dp[i] = max(dp[i-1], nums[i]);
			}
            ans = max(dp[i], ans);
		}
        return ans;
    }
};
```

## [leetcode 918 环形子数组的最大和](https://leetcode.cn/problems/maximum-sum-circular-subarray/description/)

给定一个长度为 `n` 的**环形整数数组** `nums` ，返回 *`nums` 的非空 **子数组** 的最大可能和* 。

**环形数组** 意味着数组的末端将会与开头相连呈环状。形式上， `nums[i]` 的下一个元素是 `nums[(i + 1) % n]` ， `nums[i]` 的前一个元素是 `nums[(i - 1 + n) % n]` 。

**子数组** 最多只能包含固定缓冲区 `nums` 中的每个元素一次。形式上，对于子数组 `nums[i], nums[i + 1], ..., nums[j]` ，不存在 `i <= k1, k2 <= j` 其中 `k1 % n == k2 % n` 。



**示例 1：**

```
输入：nums = [1,-2,3,-2]
输出：3
解释：从子数组 [3] 得到最大和 3
```

**示例 2：**

```
输入：nums = [5,-3,5]
输出：10
解释：从子数组 [5,5] 得到最大和 5 + 5 = 10
```

**示例 3：**

```
输入：nums = [3,-2,2,-3]
输出：3
解释：从子数组 [3] 和 [3,-2,2] 都可以得到最大和 3
```



**提示：**

- `n == nums.length`
- `1 <= n <= 3 * 104`
- `-3 * 104 <= nums[i] <= 3 * 104`

需要想清楚可能性，我们的最大累加和子数组

对于环形，大部分需要逆向思维

1） 不被隔断

* 就是正常的最大累加和数组

2） 被隔断（头一段，尾一段）

* 整个数组和 减去 最小累加和（一定是不被隔断的）

```cpp
class Solution {
public:
    int maxSubarraySumCircular(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n, 0);
        dp[0] = nums[0];
        int ans = nums[0];
        for (int i = 1; i<n;i++){
        	dp[i] = max(nums[i], nums[i] + dp[i - 1]);
        	ans = max(dp[i], ans);
		}
		vector<int> dp2(n, 0);
		int minsum = nums[0];
		dp2[0] = nums[0];
		int sum = nums[0];
		for (int i =1;i<n;i++){
			dp2[i] = min(nums[i], dp2[i - 1] + nums[i]);
			minsum = min(minsum, dp2[i]);
			sum += nums[i];
		}
        if (sum ==minsum){
            return ans;
        }
		ans = max(ans, sum - minsum);
		return ans;
    }
};
// 空间压缩
class Solution {
public:
    int maxSubarraySumCircular(vector<int>& nums) {
        //一种是连续的子数组求和max
		//一种是非连续的子数组求和max，可以转化为all - 连续子数组求和min
		int n = nums.size();
		int all = nums[0], maxsum = nums[0], minsum = nums[0];
		for (int i = 1, maxpre = nums[0], minpre = nums[0]; i < n; i++){
			all += nums[i];
			maxpre = max(nums[i], nums[i] + maxpre);
			maxsum = max(maxsum, maxpre);
			minpre = min(nums[i], nums[i] + minpre);
			minsum = min(minsum, minpre);
		}
        //不能有空数组
		return all == minsum ? maxsum : max(maxsum, all - minsum);
    }
};
```

## [leetcode LCR 90 打家劫舍II](https://leetcode.cn/problems/PzWKhm/description/)

（环形数组中不能选相邻元素的最大累加和）

一个专业的小偷，计划偷窃一个环形街道上沿街的房屋，每间房内都藏有一定的现金。这个地方所有的房屋都 **围成一圈** ，这意味着第一个房屋和最后一个房屋是紧挨着的。同时，相邻的房屋装有相互连通的防盗系统，**如果两间相邻的房屋在同一晚上被小偷闯入，系统会自动报警** 。

给定一个代表每个房屋存放金额的非负整数数组 `nums` ，请计算 **在不触动警报装置的情况下** ，今晚能够偷窃到的最高金额。

**示例 1：**

```
输入：nums = [2,3,2]
输出：3
解释：你不能先偷窃 1 号房屋（金额 = 2），然后偷窃 3 号房屋（金额 = 2）, 因为他们是相邻的。
```

**示例 2：**

```
输入：nums = [1,2,3,1]
输出：4
解释：你可以先偷窃 1 号房屋（金额 = 1），然后偷窃 3 号房屋（金额 = 3）。
     偷窃到的最高金额 = 1 + 3 = 4 。
```

**示例 3：**

```
输入：nums = [0]
输出：0
```



**提示：**

- `1 <= nums.length <= 100`
- `0 <= nums[i] <= 1000`

```cpp
// 0位置的数字要不要
// 要，1和n-1位置不能选，2~n-2
// 不要，1-n-1位置选
// 分类完之后基本和环形没啥关系了，和普通打家劫舍一样
class Solution {
public:
	int best(vector<int> & nums, int l, int r){
		if (l > r){
			return 0;
		}
		if (l == r)
		{
			return nums[l];
		}
		if (l + 1 == r){
			return max(nums[l], nums[r]);
		}
		int lastlast = nums[l];
		int last = max(nums[l], nums[l+1]);
		for (int i = l + 2, cur; i <= r; i++){
			cur = max(last, nums[i] + max(0, lastlast));
			lastlast = last;
			last = cur;
		}
		return last;
	}
    int rob(vector<int>& nums) {
		int n = nums.size();
		if (n == 1) return nums[0];
		return max(best(nums, 1, n-1), best(nums, 2, n-2) + nums[0]);
    }
}
```

## [leetcode 2560. 打家劫舍 IV](https://leetcode.cn/problems/house-robber-iv/description/)

沿街有一排连续的房屋。每间房屋内都藏有一定的现金。现在有一位小偷计划从这些房屋中窃取现金。

由于相邻的房屋装有相互连通的防盗系统，所以小偷 **不会窃取相邻的房屋** 。

小偷的 **窃取能力** 定义为他在窃取过程中能从单间房屋中窃取的 **最大金额** 。

给你一个整数数组 `nums` 表示每间房屋存放的现金金额。形式上，从左起第 `i` 间房屋中放有 `nums[i]` 美元。

另给你一个整数 `k` ，表示窃贼将会窃取的 **最少** 房屋数。小偷总能窃取至少 `k` 间房屋。

返回小偷的 **最小** 窃取能力。



**示例 1：**

```
输入：nums = [2,3,5,9], k = 2
输出：5
解释：
小偷窃取至少 2 间房屋，共有 3 种方式：
- 窃取下标 0 和 2 处的房屋，窃取能力为 max(nums[0], nums[2]) = 5 。
- 窃取下标 0 和 3 处的房屋，窃取能力为 max(nums[0], nums[3]) = 9 。
- 窃取下标 1 和 3 处的房屋，窃取能力为 max(nums[1], nums[3]) = 9 。
因此，返回 min(5, 9, 9) = 5 。
```

**示例 2：**

```
输入：nums = [2,7,9,3,1], k = 2
输出：2
解释：共有 7 种窃取方式。窃取能力最小的情况所对应的方式是窃取下标 0 和 4 处的房屋。返回 max(nums[0], nums[4]) = 2 。
```



**提示：**

- `1 <= nums.length <= 105`
- `1 <= nums[i] <= 109`
- `1 <= k <= (nums.length + 1)/2`

 ```cpp
 class Solution {
 public:
    bool check(vector<int> & nums, int k, int ability){
        // dp[i] : 前i个房屋最多能偷多少个
        // return : dp[n-1]
        int n = nums.size();
        vector<int> dp(n, 0);
        dp[0] = nums[0] <= ability ? 1 : 0;
         if(n == 1){
             return dp[0] >= k;
         }
        if(!(nums[0] > ability && nums[1] > ability)){
             dp[1] = 1;
         }
        for (int i = 2; i<n;i++){
            if (nums[i] <= ability){
                dp[i] = max(1 + dp[i-2], dp[i-1]);
            }
            else{
                dp[i] = dp[i-1];
            }
        }
        return k <= dp[n-1];
    }
     int minCapability(vector<int>& nums, int k) {
         int l = INT_MAX, r = INT_MIN, mid, ans = -1;
         int n = nums.size();
         for (int i = 0; i<n;i++){
            l = min(l, nums[i]);
            r = max(r, nums[i]);
        }
        while (l <= r){
            mid = l + (r - l) / 2;
            if (check(nums, k, mid)){
                ans = mid;
                r = mid - 1;
            }
            else{
                l = mid + 1;
            }
        }
        return ans;
     }
 };
 ```

## [leetcode 17.24. 最大子矩阵](https://leetcode.cn/problems/max-submatrix-lcci/description/)

给定一个正整数、负整数和 0 组成的 N × M 矩阵，编写代码找出元素总和最大的子矩阵。

返回一个数组 `[r1, c1, r2, c2]`，其中 `r1`, `c1` 分别代表子矩阵左上角的行号和列号，`r2`, `c2` 分别代表右下角的行号和列号。若有多个满足条件的子矩阵，返回任意一个均可。

**注意：**本题相对书上原题稍作改动

**示例：**

```
输入：
[
   [-1,0],
   [0,-1]
]
输出：[0,1,0,1]
解释：输入中标粗的元素即为输出所表示的矩阵
```



**说明：**

- `1 <= matrix.length, matrix[0].length <= 200`

```cpp
class Solution {
public:
    vector<int> getMaxMatrix(vector<vector<int>>& matrix) {
        int r1 = 0, c1 = 0, r2 = 0, c2 = 0;
		int max = INT_MIN;
		int n = matrix.size();
		int m = matrix[0].size();
		vector<int> nums(m, 0);
		for (int up = 0; up<n;up++){
			for (int down = up; down<n;down++){
				for(int l = 0, r = 0, pre = INT_MIN; r < m; r++){
					nums[r] += matrix[down][r];
					if (pre >= 0){
						pre += nums[r];
					}
					else{
						pre = nums[r];
						l = r;
					}
					if (pre > max){
						max = pre;
						r1 = up;
						c1 = l;
						r2 = down;
						c2 = r;
					}
				}
			}

		}
		vector<int> ans(4, 0);
		ans[0] = r1;
		ans[1] = c1;
		ans[2] = r2;
		ans[3] = c2;
		return ans;
    }
};
```

## [leetcode 152 乘积最大子数组](https://leetcode.cn/problems/maximum-product-subarray/description/)

给你一个整数数组 `nums` ，请你找出数组中乘积最大的非空连续 子数组（该子数组中至少包含一个数字），并返回该子数组所对应的乘积。

测试用例的答案是一个 **32-位** 整数。

**请注意**，一个只包含一个元素的数组的乘积是这个元素的值。



**示例 1:**

```
输入: nums = [2,3,-2,4]
输出: 6
解释: 子数组 [2,3] 有最大乘积 6。
```

**示例 2:**

```
输入: nums = [-2,0,-1]
输出: 0
解释: 结果不能为 2, 因为 [-2,-1] 不是子数组。
```



**提示:**

- `1 <= nums.length <= 2 * 104`
- `-10 <= nums[i] <= 10`
- `nums` 的任何子数组的乘积都 **保证** 是一个 **32-位** 整数

本题可以改成double类型的

```cpp
class Solution {
public:
    int maxProduct(vector<int>& nums) {
    	// 相比于最大累加和，需要考虑符号
        int n = nums.size();
        vector<int> dp1(n, 1);
        dp1[0] = nums[0];
        vector<int> dp2(n, 1);
        dp2[0] = nums[0];
        int ans = nums[0];
        for (int i = 1; i<n;i++){
        	dp1[i] = min(min(dp1[i-1] * nums[i], nums[i]), dp2[i-1] * nums[i]);
        	dp2[i] = max(max(dp1[i-1] * nums[i], nums[i]), dp2[i-1] * nums[i]);
        	ans = max(dp2[i], ans);
		}
		return ans;
    }
};
```

## 子序列累加和必须被7整除的最大累加和

子序列累加和必须被7整除的最大累加和

给定一个非负数组nums，可以任意选择数字组成子序列，但是子序列的累加和必须被7整除，返回最大累加和

```cpp
#include <bits/stdc++.h>
using namespace std;
// dp[i][j] : nums前i个数里形成子序列的累加和  % 7 == j，这样的子序列，最大累加和是多少？
int n;
int main(){
	cin >> n;
	vector<int> nums(n);
	for (int i = 0; i<n;i++){
		cin >> nums[i];
	}
	vector<vector<int>> dp(n+1, vector<int> (7, INT_MIN));
	dp[0][0] = 0;
	dp[0][nums[0] % 7] = nums[0];
	for (int i = 1; i<=n;i++){
		for (int j = 0; j<7;j++){
			dp[i][j] = dp[i-1][j];
			int need = (j - nums[i-1] % 7 + 7 ) % 7;
			if (dp[i-1][need] != INT_MIN){
				dp[i][j] = max(dp[i][j], nums[i-1] + dp[i-1][need]);
			}
		}
	}
	cout << dp[n][0];
}
```

## 魔法卷轴

给定一个数组nums，其中可能有正，负，0，每个魔法卷轴可以把nums中连续的一段全变成0，你希望数组整体的累加和尽可能大，卷轴使不使用、使用多少随意，但一共只有2个魔法卷轴，请返回数组尽可能大的累加和

这道题可以转化为：**在数组中找到至多两个互不重叠的连续子数组，使它们的累加和之和尽可能小。**

为什么以下代码没有单独考虑使用0，1个卷轴？

因为left 和right 初始化为0时，本身就不能使用卷轴

```cpp
#include <bits/stdc++.h>
using namespace std;
long long solve(vector<int>& nums){
    int n = nums.size();
    long long sum = 0;
    vector<long long> left(n+1, 0);
    vector<long long> right(n+1, 0);
    long long cur = 0;
    // 前 i 个元素的最小连续子数组和
    for(int i = 1; i <= n; i++){
        cur = min((long long)nums[i-1], cur + nums[i-1]);
        left[i] = min(left[i-1], cur);
        sum += nums[i-1];
    }
    cur = 0;
    // 下标 i 到 n-1 的最小连续子数组和
    for(int i = n-1; i >= 0; i--){
        cur = min((long long)nums[i], cur + nums[i]);
        right[i] = min(right[i+1], cur);
    }
    long long ans = sum;
    // 枚举分割点
    for(int i = 0; i <= n; i++){
        ans = max(ans, sum - left[i] - right[i]);
    }
    return ans;
}
```

## [leetcode 689 三个无重叠子数组的最大和](https://leetcode.cn/problems/maximum-sum-of-3-non-overlapping-subarrays/)

给你一个整数数组 `nums` 和一个整数 `k` ，找出三个长度为 `k` 、互不重叠、且全部数字和最大的子数组，并返回这三个子数组。

以下标的数组形式返回结果，数组中的每一项分别指示每个子数组的起始位置（下标从 **0** 开始）。如果有多个结果，返回字典序最小的一个。



**示例 1：**

```
输入：nums = [1,2,1,2,6,7,5,1], k = 2
输出：[0,3,5]
解释：子数组 [1, 2], [2, 6], [7, 5] 对应的起始下标为 [0, 3, 5]。
也可以取 [2, 1], 但是结果 [1, 3, 5] 在字典序上更大。
```

**示例 2：**

```
输入：nums = [1,2,1,2,1,2,1,2,1], k = 2
输出：[0,2,4]
```



**提示：**

- `1 <= nums.length <= 2 * 104`
- `1 <= nums[i] < 216`
- `1 <= k <= floor(nums.length / 3)`

```cpp
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        int m = n - k + 1;
        vector<int> sum(m, 0);
        // 滑动窗口求长度为k的子数组和
		for (int i = 0; i<k;i++){
			sum[0] +=  nums[i];
		}
		for (int i = 1; i<m;i++){
			sum[i] = sum[i-1] - nums[i-1] + nums[i+k-1];
		}
        // prefix[i] : argmax_k{sum[k]}, k属于[0, i];
		vector<int> prefix(m, 0);
		vector<int> suffix(m, 0);
		// 前缀最优下标
		for (int i = 1; i<m;i++){
			if(sum[i] > sum[prefix[i-1]]){
				prefix[i] = i;
			}
			else{
				prefix[i] = prefix[i-1];
			}
		}
		// 后缀最优下标
		suffix[m-1] = m - 1;
		for (int i = m - 2; i>=0;i--){
			if (sum[i] >= sum[suffix[i+1]]){
				suffix[i] = i;
			}
			else{
				suffix[i] = suffix[i+1];
			}
		}
		vector<int> ans(3);
		int maxsum = INT_MIN;
		for (int i = k; i<m - k;i++){
			int l = prefix[i-k];
			int r = suffix[i+k];
			int cur = sum[l] + sum[r] + sum[i];
			if (cur > maxsum){
				maxsum = cur;
				ans = {l, i, r};
			}
		}
		return ans;
    }
};
```

## 可以翻转1次的情况下子数组最大累加和

给定一个数组nums，现在允许你随意选择数组连续一段进行翻转，也就是子数组逆序的调整，返回必须随意翻转1次之后，子数组的最大累加和

```cpp
//翻转区域不可能在新数组最大累加和的子数组中
//翻转区域不可能完全包住新数组最大累加和的子数组
//翻转区域不可能和新数组最大累加和的子数组没有交集
//假如用集合的思想来类比，翻转区域和新数组最大累加和的子数组区域是有交集的，但没有包含关系
```

可以转化为**寻找两个互不重叠的连续子数组，并使它们的累加和之和最大。**

和魔法卷轴问题一样，枚举一个分割点，将原数组划分为左右两部分。

- `left[i]`：`nums[0...i]` 中的最大连续子数组和。
- `right[i]`：`nums[i...n-1]` 中的最大连续子数组和。

```cpp
class Solution {
public:
    int maxSum(vector<int>& nums) {
        int n = nums.size();
        vector<int> left(n, 0);
		vector<int> right(n, 0);
		left[0] = nums[0];
		int sum = nums[0];
		for (int i = 1; i<n;i++){
			sum = max(sum + nums[i], nums[i]);
			left[i] = max(left[i-1], sum);
		}
		right[n-1] = nums[n-1];
		sum = nums[n-1];
		for (int i = n -2;i>=0;i--){
			sum = max(sum + nums[i], nums[i]);
			right[i] = max(right[i+1], sum);
		}
		int ans = left[n-1];
		for (int i = 0; i<n-1;i++){
			ans = max(ans, left[i] + right[i+1]);
		}
		return ans;
    }
};
```

## 缺一道

有一个单调队列+动态规划没学
