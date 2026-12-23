#include <bits/stdc++.h>
using namespace std;
int f, v;
const int maxn = 502;
int a[maxn][maxn];
int ans[maxn];
int main(){
	cin >> f >> v;
	for (int i = 1;i<=f;i++){
		for(int j = 1;j<=v;j++){
			cin >> a[i][j];
		}
	}
	vector<vector<int>> dp(v+1, vector<int> (f+1, INT_MIN)); // 可能有负数的美学值
	for(int i = 0;i<=v;i++){
		dp[i][0] = 0;
	}
	for(int i = 1;i<=v;i++){
		for(int j = 1;j<=min(i, f);j++){
			// 前i个花瓶最多放i束花，一个小剪枝
			dp[i][j] = max(dp[i-1][j], dp[i-1][j-1] + a[j][i]);
		}
	}
	cout << dp[v][f] << '\n';
	int i = v, j = f;
	while(j > 0){
		if(dp[i-1][j] == dp[i][j]){
			i--;
		}
		else{
			ans[j] = i;
			j--;
			i--;
		}
	}
	for(int i = 1;i<=f;i++){
		cout << ans[i] << ' ';
	}
	return 0;
}
