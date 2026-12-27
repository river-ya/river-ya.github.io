#include <bits/stdc++.h>
using namespace std;
int n, m;
const int maxn = 101;
const int maxm = 4001;
int head[maxn];
int nxt[maxm];
int to[maxm];
int weight[maxm];
int cnt;
bool visited[maxn][256];
void addEdge(int u, int v, int w) {
    nxt[cnt] = head[u];
    to[cnt] = v;
    weight[cnt] = w;
    head[u] = cnt++;
}
struct node {
    int point, time, maxtime;
};
struct cmp {
    bool operator()(const node &a, const node &b) const {
        return a.time + a.maxtime > b.time + b.maxtime;
    }
};
int main() {
    cin >> n >> m;
    cnt = 1;
    for (int i = 1, u, v, w; i <= m; i++) {
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    vector<vector<int>> distance(n + 1, vector<int>(256, INT_MAX));
    priority_queue<node, vector<node>, cmp> heap;
    distance[1][0] = 0;
    heap.push({1, 0, 0});
    while (!heap.empty()) {
        node tmp = heap.top();
        heap.pop();
        int u = tmp.point;
        int time = tmp.time;
        int maxtime = tmp.maxtime;
        if (visited[u][maxtime]) {
            continue;
        }
        if (u == n) {
            cout << time + maxtime;
            return 0;
        }
        visited[u][maxtime] = true;
        for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
            int v = to[ei];
            int w = weight[ei];
            int newtime = time + w;
            int newmax = max(maxtime, w);
            if (!visited[v][newmax] && distance[v][newmax] > newtime) {
                distance[v][newmax] = newtime;
                heap.push({v, newtime, newmax});
            }
        }
    }
    return 0;
}
