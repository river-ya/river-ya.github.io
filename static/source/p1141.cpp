#include <bits/stdc++.h>
using namespace std;
const int maxn = 1002;
int n, m;
char a[maxn][maxn];
int id[maxn][maxn];
int cnt[1000002];
int k = 0;
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};
void dfs(int x, int y){
    id[x][y] = k;
    cnt[k]++;
    for(int i = 0; i < 4; i++){
        int nx = x + dx[i];
        int ny = y + dy[i];
        if(nx >= 1 && nx <= n && ny >= 1 && ny <= n && id[nx][ny] == 0 && a[nx][ny] != a[x][y]){
            dfs(nx, ny);
        }
    }
}
int main(){
    cin >> n >> m;
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= n; j++){
            cin >> a[i][j];
        }
    }
    while(m--){
        int x, y;
        cin >> x >> y;
        if(id[x][y] == 0){
            k++;
            dfs(x, y);
        }
        cout << cnt[id[x][y]] << '\n';
    }
    return 0;
}
