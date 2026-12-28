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
