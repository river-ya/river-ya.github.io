[洛谷 P1135](https://www.luogu.com.cn/problem/P1135)

## 题目背景

感谢 @[yummy](https://www.luogu.com.cn/user/101694) 提供的一些数据。

## 题目描述

呵呵，有一天我做了一个梦，梦见了一种很奇怪的电梯。大楼的每一层楼都可以停电梯，而且第 $i$ 层楼（$1 \le i \le N$）上有一个数字 $K_i$（$0 \le K_i \le N$）。电梯只有四个按钮：开，关，上，下。上下的层数等于当前楼层上的那个数字。当然，如果不能满足要求，相应的按钮就会失灵。例如：$3, 3, 1, 2, 5$ 代表了 $K_i$（$K_1=3$，$K_2=3$，……），从 $1$ 楼开始。在 $1$ 楼，按“上”可以到 $4$ 楼，按“下”是不起作用的，因为没有 $-2$ 楼。那么，从 $A$ 楼到 $B$ 楼至少要按几次按钮呢？

## 输入格式

共二行。  

第一行为三个用空格隔开的正整数，表示 $N, A, B$（$1 \le N \le 200$，$1 \le A, B \le N$）。

第二行为 $N$ 个用空格隔开的非负整数，表示 $K_i$。

## 输出格式

一行，即最少按键次数，若无法到达，则输出 `-1`。

## 输入输出样例 #1

### 输入 #1

```
5 1 5
3 3 1 2 5

```

### 输出 #1

```
3

```

## 说明/提示

对于 $100 \%$ 的数据，$1 \le N \le 200$，$1 \le A, B \le N$，$0 \le K_i \le N$。

本题共 $16$ 个测试点，前 $15$ 个每个测试点 $6$ 分，最后一个测试点 $10$ 分。

```cpp
#include <bits/stdc++.h>
using namespace std;
const int maxn = 201;
const int maxm = 400001;
int k[maxn];
int que[maxm];
bool visited[maxn];
int a, b, n, l, r;
int main(){
	cin >> n >> a >> b;
	if (a == b){
		cout << 0;
		return 0;
	}
	for (int i = 1;i<=n;i++){
		cin >> k[i];
	}
	l = 0, r = 0;
	que[r++] = a;
	int level = 1;
	while (l < r){
		int sz = r - l;
		while (sz--){
			int cur = que[l++];
			int up = cur + k[cur], down = cur - k[cur];
			if (up == b || down == b){
				cout << level;
				return 0;
			}
			if(up <= n && !visited[up]){
				visited[up] = true;
				que[r++] = up;
			}
			if(down >= 1 && !visited[down]){
				visited[down] = true;
				que[r++] = down;
			}
		}
		level++;
	}
	cout << -1;
	return 0;
}
```

<a href="/assets/source/p1135.cpp" download>下载 C++ 源码</a>
