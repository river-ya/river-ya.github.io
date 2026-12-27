[洛谷 P1250](https://www.luogu.com.cn/problem/P1250)

## 题目背景

一条街的一边有几座房子，因为环保原因居民想要在路边种些树。

## 题目描述

路边的地区被分割成块，并被编号成 $1, 2, \ldots,n$。每个部分为一个单位尺寸大小并最多可种一棵树。

每个居民都想在门前种些树，并指定了三个号码 $b$，$e$，$t$。这三个数表示该居民想在地区 $b$ 和 $e$ 之间（包括 $b$ 和 $e$）种至少 $t$ 棵树。

居民们想种树的各自区域可以交叉。你的任务是求出能满足所有要求的最少的树的数量。

## 输入格式

输入的第一行是一个整数，代表区域的个数 $n$。

输入的第二行是一个整数，代表房子个数 $h$。

第 $3$ 到第 $(h + 2)$ 行，每行三个整数，第 $(i + 2)$ 行的整数依次为 $b_i, e_i, t_i$，代表第 $i$ 个居民想在 $b_i$ 和 $e_i$ 之间种至少 $t_i$ 棵树。

## 输出格式

输出一行一个整数，代表最少的树木个数。

## 输入输出样例 #1

### 输入 #1

```
9
4
1 4 2
4 6 2
8 9 2
3 5 2
```

### 输出 #1

```
5

```

## 说明/提示

#### 数据规模与约定

对于 $100\%$ 的数据，保证：

- $1 \leq n \leq 3 \times 10^4$，$1 \leq h \leq 5 \times 10^3$。
- $1 \leq b_i \leq e_i \leq n$，$1 \leq t_i \leq e_i - b_i + 1$。

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, h;
const int maxn = 30002;
const int maxm = 65001;
const int maxq = 30002;
int head[maxn];
int nxt[maxm];
int to[maxm];
int weight[maxm];
int cnt, l, r;
int que[maxq];
bool enter[maxn];
void addEdge(int u, int v, int w) {
    nxt[cnt] = head[u];
    to[cnt] = v;
    weight[cnt] = w;
    head[u] = cnt++;
}
int main() {
    cin >> n >> h;
    cnt = 1, l = 0, r = 0;
    for (int i = 0, b, e, t; i < h; i++) {
        cin >> b >> e >> t;
        addEdge(b - 1, e, t); // 前缀和 
    }
    // 每个区域只能种 0 棵或者 1 棵树
    // 0 <= s[i] - s[i-1] <= 1
    for (int i = 1; i <= n; i++) {
        addEdge(i - 1, i, 0);
        addEdge(i, i - 1, -1);
    }
    vector<int> distance(n + 1, INT_MIN);
    distance[0] = 0;
    que[r++] = 0;
    enter[0] = true;
    while (l != r) {
        int u = que[l];
        l = (l + 1) % maxq;
        enter[u] = false;
        for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
            int v = to[ei];
            int w = weight[ei];
            // SPFA 最长路
            if (distance[v] < distance[u] + w) {
                distance[v] = distance[u] + w;
                if (!enter[v]) {
                    que[r] = v;
                    r = (r + 1) % maxq;
                    enter[v] = true;
                }
            }
        }
    }
    cout << distance[n];
    return 0;
}
```

<a href="/assets/source/p1250.cpp" download>下载 C++ 源码</a>
