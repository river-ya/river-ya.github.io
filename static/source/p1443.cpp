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
