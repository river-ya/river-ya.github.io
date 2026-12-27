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
