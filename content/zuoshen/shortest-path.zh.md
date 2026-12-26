# Floyd

```cpp
#include <bits/stdc++.h>
using namespace std;
const int maxn = 100;
void floyd(int n){
    //枚举每个跳点
    int distance[maxn][maxn] = {0};
    //注意 ： 跳点要最先枚举
    for (int bridge = 0; bridge < n; bridge++){
        for (int i = 0;i<n;i++){
            for (int j = 0;j<n;j++){
                // i -> …… bridge …… -> j
                // distance[i][j] 能不能缩短
                if (distance[i][bridge] != INT_MAX && distance[bridge][j] != INT_MAX && distance[i][j] > distance[i][bridge] + distance[bridge][j]){
                    distance[i][j] = distance[i][bridge] + distance[bridge][j];
                }
            }
        }
    }
}
```

# Dijkstra算法，分层图最短路

Dijkstra算法：给定一个源点，求解从源点到每个点的最短路径长度，单源最短路径算法

适用范围：**有向图/无向图，边的权值没有负数**

普通堆使用的Dijkstra算法，最普遍，最常用

算法核心过程：

1. 节点弹出就忽略

2. 节点没弹出过,处理所有边，让其他没弹出的节点，距离变小的记录加入堆

普通堆实现的Dijkstra算法，时间复杂度O(m * log m)，m为边数

1. distance[i]表示从源点到i点的最短距离，visited[i]表示i节点是否从小根堆弹出过

2. 准备好小根堆，小根堆存放记录，（x点，源点到x点的距离),小根堆根据距离组织

3. 另distance[源点] = 0，（源点，0）进入小根堆

4. 从小根堆弹出（u点，源点到u点的距离）

   * 如果visited[u] == true,不做任何处理，重复步骤4

   * 如果visited[u] == false,令visited[u] = true，u就算弹出过了

     然后考察u的每一条边，假设某边去往v，边权为w

     * 如果visited[v] == false && distance[u] + w < distance [v]

       令distance[v]  = distance[u] + w,把（v, distance[u] + w）加入小根堆

     * 处理完u的每一条边之后，重复步骤4

5. 小根堆为空过程结束，distance表记录了源点到每个节点的最短距离
