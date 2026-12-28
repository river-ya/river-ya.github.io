#include <bits/stdc++.h>
using namespace std;
const int maxn = 305;
int m;
int destroytime[maxn][maxn];
int dis[maxn][maxn];
pair<int, int> que[maxn * maxn];
int l, r;
int dx[5] = {0, 1, -1, 0, 0};
int dy[5] = {0, 0, 0, 1, -1};
int bfs(){
    // 原点在时刻0就被摧毁
    if(destroytime[0][0] == 0){
        return -1;
    }
    memset(dis, -1, sizeof(dis));
    l = 0, r = 0;
    que[r++] = {0, 0};
    dis[0][0] = 0;
    while(l < r){
        int x = que[l].first;
        int y = que[l++].second;
        if(destroytime[x][y] == INT_MAX){
            return dis[x][y];
        }
        for(int i = 1; i <= 4; i++){
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 0 || nx >= maxn || ny < 0 || ny >= maxn){
                continue;
            }
            if(dis[nx][ny] != -1){
                continue;
            }
            int time = dis[x][y] + 1;
            if(time < destroytime[nx][ny]){
                dis[nx][ny] = time;
                que[r++] = {nx, ny};
            }
        }
    }
    return -1;
}
int main(){
    cin >> m;
    for(int i = 0; i < maxn; i++){
        for(int j = 0; j < maxn; j++){
            destroytime[i][j] = INT_MAX;
        }
    }
    for(int i = 0; i < m; i++){
        int x, y, t;
        cin >> x >> y >> t;
        for(int k = 0; k < 5; k++){
            int nx = x + dx[k];
            int ny = y + dy[k];
            if(nx < 0 || nx >= maxn || ny < 0 || ny >= maxn){
                continue;
            }
            destroytime[nx][ny] = min(destroytime[nx][ny], t); // 最早被摧毁的时间，INT_MAX就是安全区域 
        }
    }
    cout << bfs();
    return 0;
}
