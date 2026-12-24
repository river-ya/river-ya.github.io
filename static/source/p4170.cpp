#include <bits/stdc++.h>
using namespace std;
string s;
int main(){
	cin >> s;
	int n = s.size();
	vector<vector<int>> dp(n, vector<int> (n, 0));
	//由于内部很可能会被顺带解决，不能直接把边缘全去掉，留前边缘或后边缘
	for(int i = 0;i<n;i++){
		dp[i][i] = 1;
	}
	for(int l = n - 2; l>=0;l--){
		for (int r = l + 1;r <n;r++){
			dp[l][r] = INT_MAX;
			if (s[l] == s[r]){
				dp[l][r] = dp[l][r-1];
			}
			for(int k = l;k<r;k++){
				dp[l][r] = min(dp[l][r], dp[l][k] + dp[k+1][r]);
			}
		}
	}
	cout << dp[0][n-1];
}
