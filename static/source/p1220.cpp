#include <bits/stdc++.h>
using namespace std;
int n, c;
const int maxn = 51;
int arr[maxn][2];
int pre[maxn];
int main(){
	cin >> n >> c;
	for (int i = 1;i<=n;i++){
		cin >> arr[i][0] >> arr[i][1];
		pre[i] = pre[i-1] + arr[i][1];
	}
	vector<vector<vector<int>>> dp(n+1, (vector<vector<int>> (n+1, vector<int> (2, INT_MAX / 2))));
	// dp[l][r][0] : 表示[l,r]已经关灯，且位于l,最少消耗的电量 
	// dp[l][r][1] : 表示[l,r]已经关灯，且位于r,最少消耗的电量 
	dp[c][c][0] = 0;
	dp[c][c][1] = 0;
	for(int l = c;l>=1;l--){
		for(int r = c; r <= n; r++){
			if (l < c){
				int w1 = pre[n] - (pre[r] - pre[l]);
				// 上一个闭区间是[l+1, r] 
				dp[l][r][0] = min(dp[l+1][r][0] + (arr[l+1][0] - arr[l][0]) * w1, dp[l+1][r][1] + (arr[r][0] - arr[l][0]) * w1);
			}
			if (r > c){
				int w2 = pre[n] - (pre[r-1] - pre[l-1]); 
				// 上一个闭区间是[l, r-1] 
				dp[l][r][1] = min(dp[l][r-1][0] + (arr[r][0] - arr[l][0]) * w2, dp[l][r-1][1] + (arr[r][0] - arr[r-1][0]) * w2);
			}
		}
	} 
	cout << min(dp[1][n][0], dp[1][n][1]);
}
