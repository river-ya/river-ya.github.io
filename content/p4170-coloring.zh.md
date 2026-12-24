[洛谷 P4170](https://www.luogu.com.cn/problem/P4170)

## 题目描述

假设你有一条长度为 $n$ 的木板，初始时没有涂过任何颜色。你希望把它的 $n$ 个单位长度涂上目标颜色，用一个长度为 $n$ 的字符串表示这个目标。

每次你可以把一段连续的木板涂成一个给定的颜色，后涂的颜色覆盖先涂的颜色。

例如，对于目标字符串 $ \texttt{RGBGR} $ ，一种涂色方式为：第一次把木板涂成 $ \texttt{RRRRR} $ ，第二次涂成 $ \texttt{RGGGR} $ ，第三次涂成 $ \texttt{RGBGR} $ ，达到目标。

用尽量少的涂色次数达到目标。

## 输入格式

输入仅一行，包含一个长度为 $n$ 的字符串，即涂色目标。字符串中的每个字符都是一个大写字母，不同的字母代表不同颜色，相同的字母代表相同颜色。

## 输出格式

仅一行，包含一个数，即最少的涂色次数。

## 输入输出样例 #1

### 输入 #1

```
AAAAA
```

### 输出 #1

```
1
```

## 输入输出样例 #2

### 输入 #2

```
RGBGR
```

### 输出 #2

```
3
```

## 说明/提示

$40\%$ 的数据满足 $1\le n\le 10$。

$100\%$ 的数据满足 $1\le n\le 50$。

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

<a href="/assets/source/p4170.cpp" download>下载 C++ 源码</a>
