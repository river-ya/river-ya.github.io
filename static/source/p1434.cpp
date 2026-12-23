#include <bits/stdc++.h>
using namespace std;
int r, c;
const int maxn = 102;
int arr[maxn][maxn];
int f(int x, int y, vector<vector<int>> & dp){
	if(dp[x][y] != 0){
		return dp[x][y];
	}
	dp[x][y] = 1;
	// 向上
    if(x > 1 && arr[x-1][y] < arr[x][y]){
        dp[x][y] = max(dp[x][y], f(x-1, y, dp) + 1);
    }
    // 向下
    if(x < r && arr[x+1][y] < arr[x][y]){
        dp[x][y] = max(dp[x][y], f(x+1, y, dp) + 1);
    }
    // 向左
    if(y > 1 && arr[x][y-1] < arr[x][y]){
        dp[x][y] = max(dp[x][y], f(x, y-1, dp) + 1);
    }
    // 向右
    if(y < c && arr[x][y+1] < arr[x][y]){
        dp[x][y] = max(dp[x][y], f(x, y+1, dp) + 1);
    }

    return dp[x][y];
}
int main(){
	cin >> r >> c;
	for(int i = 1;i<=r;i++){
		for(int j = 1;j<=c;j++){
			cin >> arr[i][j];
		}
	}
	vector<vector<int>> dp(r+1, vector<int> (c+1, 0));
	int ans = 0;
	for(int i = 1;i<=r;i++){
		for(int j = 1;j<=c;j++){
			ans = max(ans, f(i, j, dp));
		}
	}
	cout << ans;
}
