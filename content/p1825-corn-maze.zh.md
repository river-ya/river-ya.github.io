[洛谷 P1825](https://www.luogu.com.cn/problem/P1825)

## 题目描述

去年秋天，农夫约翰带着奶牛们参观了一个玉米迷宫。但这不是一个普通的玉米迷宫：它有几个重力驱动的传送滑梯，可以让奶牛瞬间从迷宫中的一个点传送到另一个点。滑梯是双向的：奶牛可以瞬间从滑梯的起点滑到终点，或者从终点滑到起点。如果奶牛踩到滑梯的任一端，她必须使用滑梯。

传送操作不能连续使用，即，传送一次之后，必须**通过非传送方式**移动至少一步才能再次进行传送。

玉米迷宫的外部完全由玉米包围，只有一个出口。

迷宫可以用一个 $N \times M$（$2 \leq N \leq 300$；$2 \leq M \leq 300$）的网格表示。每个网格元素包含以下项目之一：

* 玉米（玉米网格元素不可通行）
* 草地（容易通过！）
* 滑梯端点（会将奶牛传送到另一个端点）
* 出口

奶牛只能从一个空间移动到相邻的下一个空间，前提是它们相邻且都不包含玉米。每个草地空间有四个潜在的邻居可以让奶牛到达。从一个草地空间移动到相邻空间需要 $1$ 个时间单位；从一个滑梯端点移动到另一个端点需要 $0$ 个时间单位。

填满玉米的空间用井号（`#`）表示。草地空间用英文句号（`.`）表示。滑梯端点对用相同的大写字母（`A` 到 `Z`）表示，并且没有两个不同的滑梯端点用相同的字母表示。出口用等号（`=`）表示。

贝茜迷路了。她知道自己在网格中的位置，并用「at」符号（`@`）标记了她当前的草地空间。她需要的最短时间是多少才能移动到出口空间？

## 输入格式

第一行：两个用空格隔开的整数 $N$ 和 $M$。

第 $2 \sim N+1$ 行：第 $i+1$ 行描述了迷宫中的第 $i$ 行的情况（共有 $M$ 个字符，每个字符之间没有空格）。

## 输出格式

一个整数，表示起点到出口所需的最短时间。

## 输入输出样例 #1

### 输入 #1

```
5 6
###=##
#.W.##
#.####
#.@W##
######

```

### 输出 #1

```
3
```

## 说明/提示

例如以下矩阵，$N=5,M=6$。

```
###=##
#.W.##
#.####
#.@W##
######
```

唯一的一个装置的结点用大写字母 $\tt{W}$ 表示。

最优方案为：先向右走到装置的结点，花费一个单位时间，再到装置的另一个结点上，花费 $0$ 个单位时间，然后再向右走一个，再向上走一个，到达出口处，总共花费了 $3$ 个单位时间。

（由 ChatGPT 4o 翻译）

```cpp
#include <bits/stdc++.h>
using namespace std;
const int maxn = 305;
int n, m;
char graph[maxn][maxn];
int dis[maxn][maxn];
pair<int, int> que[maxn * maxn];
vector<pair<int, int>> trans[26];
int l, r;
int sx, sy, tx, ty;
int dx[4] = {1, -1, 0, 0};
int dy[4] = {0, 0, 1, -1};
int bfs(){
    memset(dis, -1, sizeof(dis));
    l = 0, r = 0;
    que[r++] = {sx, sy};
    dis[sx][sy] = 0;
    while(l < r){
        int x = que[l].first;
        int y = que[l++].second;
        if(x == tx && y == ty){
            return dis[x][y];
        }
        // 直接按照左右移动来处理，不考虑当前格子是否可以传送 
        for(int i = 0; i < 4; i++){
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 1 || nx > n || ny < 1 || ny > m){
                continue;
            }
            if(graph[nx][ny] == '#'){
                continue;
            }
            // 如果踩上传送门，立即进行传送，相当于我直接合并了移动+传送的过程，不需要额外判断连续传送的问题 
            if(graph[nx][ny] >= 'A' && graph[nx][ny] <= 'Z'){
                int k = graph[nx][ny] - 'A';
                if(trans[k][0] == make_pair(nx, ny)){
                    nx = trans[k][1].first;
                    ny = trans[k][1].second;
                }
                else{
                    nx = trans[k][0].first;
                    ny = trans[k][0].second;
                }
            }
            // 判断传送后的实际落点是否访问过
            if(dis[nx][ny] != -1){
                continue;
            }
            dis[nx][ny] = dis[x][y] + 1;
            que[r++] = {nx, ny};
        }
	}
    return -1;
}

int main(){
    cin >> n >> m;
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= m; j++){
            cin >> graph[i][j];
            char ch = graph[i][j];
            if(ch == '@'){
                sx = i;
                sy = j;
            }
            else if(ch == '='){
                tx = i;
                ty = j;
            }
            else if(ch >= 'A' && ch <= 'Z'){
                trans[ch - 'A'].push_back({i, j});
            }
        }
    }
    cout << bfs();
    return 0;
}
```

<a href="/assets/source/p1825.cpp" download>下载 C++ 源码</a>
