[洛谷 P5691](https://www.luogu.com.cn/problem/P5691)

## 题目描述

已知一个 $n$ 元高次方程：

$$
\sum\limits_{i=1}^n k_ix_i^{p_i} = 0
$$

其中：$x_1, x_2, \dots ,x_n$ 是未知数，$k_1,k_2, \dots ,k_n$ 是系数，$p_1,p_2,…p_n$ 是指数。且方程中的所有数均为整数。

假设未知数 $x_i \in [1,m] \space ( i \in [1,n])$，求这个方程的整数解的个数。

## 输入格式

第一行一个正整数 $n$，表示未知数个数。
第二行一个正整数 $m$。
接下来 $n$ 行，每行两个整数 $k_i,p_i$。

## 输出格式

输出一行一个整数，表示方程解的个数。

## 输入输出样例 #1

### 输入 #1

```
3
150
1 2
-1 2
1 2
```

### 输出 #1

```
178
```

## 说明/提示

**【数据范围】**

对于 $100\%$ 的数据，$1\le n \le 6$，$1\le m \le 150$，且

$$
\sum\limits_{i=1}^n |k_im^{p_i}| < 2^{31}
$$

答案不超过 $2^{31}-1$，$p_i \in \mathbb N^*\cap[0,2^{31})$。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MAXN = 6;
const int MAXM = 150 * 150 * 150;
int n, m;
ll val[MAXN][151];
ll lsum[MAXM];
ll rsum[MAXM];
ll qpow(ll a, int b) {
    ll res = 1;
    while (b) {
        if (b & 1) {
            res *= a;
        }
        b >>= 1;
        if (b) {
            a *= a;
        }
    }
    return res;
}
// 枚举 [i, e) 范围内所有可能的累加和
// 返回 ans 数组填到了什么位置
int f(int i, int e, ll s, ll ans[], int j) {
    if (i == e) {
        ans[j++] = s;
    }
	else{
        for(int x = 1; x <= m; x++) {
            j = f(i + 1, e, s + val[i][x], ans, j);
        }
    }
    return j;
}
ll compute() {
    int lsize = f(0, n >> 1, 0, lsum, 0);
    int rsize = f(n >> 1, n, 0, rsum, 0);
    sort(lsum, lsum + lsize);
    sort(rsum, rsum + rsize);
    ll ans = 0;
    int i = 0, j = rsize - 1;
    while (i < lsize && j >= 0) {
        ll sum = lsum[i] + rsum[j];
        if (sum < 0) {
            i++;
        }
		else if (sum > 0) {
            j--;
        }
		else {
			//乘法原理计算个数
            ll a = lsum[i];
            ll b = rsum[j];
            ll cnt1 = 0, cnt2 = 0;
            while (i < lsize && lsum[i] == a) {
                cnt1++;
                i++;
            }
            while (j >= 0 && rsum[j] == b) {
                cnt2++;
                j--;
            }
            ans += cnt1 * cnt2;
        }
    }
    return ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0, k, p; i < n; i++) {
        cin >> k >> p;
        for (int x = 1; x <= m; x++) {
            val[i][x] = (k == 0 ? 0 : k * qpow(x, p));
        }
    }
    cout << compute() << '\n';
    return 0;
}
```

<a href="/assets/source/p5691.cpp" download>下载 C++ 源码</a>
