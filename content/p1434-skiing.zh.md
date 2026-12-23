[洛谷 P1434](https://www.luogu.com.cn/problem/P1434)

## 题目描述

Michael 喜欢滑雪。这并不奇怪，因为滑雪的确很刺激。可是为了获得速度，滑的区域必须向下倾斜，而且当你滑到坡底，你不得不再次走上坡或者等待升降机来载你。Michael 想知道在一个区域中最长的滑坡。区域由一个二维数组给出。数组的每个数字代表点的高度。下面是一个例子：

```
1   2   3   4   5
16  17  18  19  6
15  24  25  20  7
14  23  22  21  8
13  12  11  10  9
```

一个人可以从某个点滑向上下左右相邻四个点之一，当且仅当高度会减小。在上面的例子中，一条可行的滑坡为 $24-17-16-1$（从 $24$ 开始，在 $1$ 结束）。当然 $25-24-23-\ldots-3-2-1$ 更长。事实上，这是最长的一条。

## 输入格式

输入的第一行为表示区域的二维数组的行数 $R$ 和列数 $C$。下面是 $R$ 行，每行有 $C$ 个数，代表高度（两个数字之间用 $1$ 个空格间隔）。

## 输出格式

输出区域中最长滑坡的长度。

## 输入输出样例 #1

### 输入 #1

```
5 5
1 2 3 4 5
16 17 18 19 6
15 24 25 20 7
14 23 22 21 8
13 12 11 10 9
```

### 输出 #1

```
25
```

## 说明/提示

对于 $100\%$ 的数据，$1\leq R,C\leq 100$。

对于任意输入的高度 $h$，满足 $0 \le h \le 10000$，且 $h$ 是整数。

```cpp
#include <bits/stdc++.h>
using namespace std;
int r, c;
const int maxn = 102;
int arr[maxn][maxn];
int f(int x, int y, vector<vector<int>> & dp){
	if(dp[x][y] != 0){
		return dp[x][y];
	}
	dp[x][y] = 1;
	// 向上
    if(x > 1 && arr[x-1][y] < arr[x][y]){
        dp[x][y] = max(dp[x][y], f(x-1, y, dp) + 1);
    }
    // 向下
    if(x < r && arr[x+1][y] < arr[x][y]){
        dp[x][y] = max(dp[x][y], f(x+1, y, dp) + 1);
    }
    // 向左
    if(y > 1 && arr[x][y-1] < arr[x][y]){
        dp[x][y] = max(dp[x][y], f(x, y-1, dp) + 1);
    }
    // 向右
    if(y < c && arr[x][y+1] < arr[x][y]){
        dp[x][y] = max(dp[x][y], f(x, y+1, dp) + 1);
    }

    return dp[x][y];
}
int main(){
	cin >> r >> c;
	for(int i = 1;i<=r;i++){
		for(int j = 1;j<=c;j++){
			cin >> arr[i][j];
		}
	}
	vector<vector<int>> dp(r+1, vector<int> (c+1, 0));
	int ans = 0;
	for(int i = 1;i<=r;i++){
		for(int j = 1;j<=c;j++){
			ans = max(ans, f(i, j, dp));
		}
	}
	cout << ans;
}
```

<a href="/assets/source/p1434.cpp" download>下载 C++ 源码</a>
