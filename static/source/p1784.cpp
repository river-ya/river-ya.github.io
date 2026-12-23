#include <bits/stdc++.h>
using namespace std;
int a[9][9];
bool row[9][10];
bool col[9][10];
bool box[9][10];
vector<pair<int, int>> pos;
bool dfs(int i){
    if(i == pos.size()){
        return true;
    }
    int x = pos[i].first;
    int y = pos[i].second;
    int b = x / 3 * 3 + y / 3;
    for(int k = 1; k <= 9; k++){
        if(!row[x][k] && !col[y][k] && !box[b][k]){
            a[x][y] = k;
            row[x][k] = true;
            col[y][k] = true;
            box[b][k] = true;
            if(dfs(i + 1)){
                return true;
            }
            a[x][y] = 0;
            row[x][k] = false;
            col[y][k] = false;
            box[b][k] = false;
        }
    }
    return false;
}
int main(){
    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            cin >> a[i][j];
            int k = a[i][j];
            if(k == 0){
                pos.push_back({i, j});
            }
            else{
                row[i][k] = true;
                col[j][k] = true;
                box[i / 3 * 3 + j / 3][k] = true;
            }
        }
    }
    dfs(0);
    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            cout << a[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}
