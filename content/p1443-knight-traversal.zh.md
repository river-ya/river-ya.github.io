[洛谷 P1443](https://www.luogu.com.cn/problem/P1443)

## 题目描述

有一个 $n \times m$ 的棋盘，在某个点 $(x, y)$ 上有一个马，要求你计算出马到达棋盘上任意一个点最少要走几步。

## 输入格式

输入只有一行四个整数，分别为 $n, m, x, y$。

## 输出格式

一个 $n \times m$ 的矩阵，代表马到达某个点最少要走几步（不能到达则输出 $-1$）。

## 输入输出样例 #1

### 输入 #1

```
3 3 1 1
```

### 输出 #1

```
0 3 2
3 -1 1
2 1 4
```

## 说明/提示

### 数据规模与约定

对于全部的测试点，保证 $1 \leq x \leq n \leq 400$，$1 \leq y \leq m \leq 400$。

2022 年 8 月之后，本题去除了对输出保留场宽的要求。为了与之兼容，本题的输出以空格或者合理的场宽分割每个整数都将判作正确。

```cpp
#include <bits/stdc++.h>
using namespace std;
int n, m, x, y;
int dx[] = {-2, -2, -1, -1, 1, 1, 2, 2};
int dy[] = {-1, 1, -2, 2, -2, 2, -1, 1};
int main(){
    cin >> n >> m >> x >> y;
    vector<vector<int>> matrix(n+1, vector<int>(m+1, -1));
    queue<pair<int, int>> q;
    q.push({x, y});
    matrix[x][y] = 0;
    while(!q.empty()){
        int a = q.front().first;
        int b = q.front().second;
        q.pop();
        for(int i = 0; i < 8; i++){
            int nx = a + dx[i];
            int ny = b + dy[i];
            if(nx >= 1 && nx <= n && ny >= 1 && ny <= m && matrix[nx][ny] == -1){
                matrix[nx][ny] = matrix[a][b] + 1;
                q.push({nx, ny});
            }
        }
    }
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= m; j++){
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
    return 0;
}
```

<a href="/assets/source/p1443.cpp" download>下载 C++ 源码</a>
