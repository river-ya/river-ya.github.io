#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MAXN = 6;
const int MAXM = 150 * 150 * 150;
int n, m;
ll val[MAXN][151];
ll lsum[MAXM];
ll rsum[MAXM];
ll qpow(ll a, int b) {
    ll res = 1;
    while (b) {
        if (b & 1) {
            res *= a;
        }
        b >>= 1;
        if (b) {
            a *= a;
        }
    }
    return res;
}
// 枚举 [i, e) 范围内所有可能的累加和
// 返回 ans 数组填到了什么位置
int f(int i, int e, ll s, ll ans[], int j) {
    if (i == e) {
        ans[j++] = s;
    }
	else{
        for(int x = 1; x <= m; x++) {
            j = f(i + 1, e, s + val[i][x], ans, j);
        }
    }
    return j;
}
ll compute() {
    int lsize = f(0, n >> 1, 0, lsum, 0);
    int rsize = f(n >> 1, n, 0, rsum, 0);
    sort(lsum, lsum + lsize);
    sort(rsum, rsum + rsize);
    ll ans = 0;
    int i = 0, j = rsize - 1;
    while (i < lsize && j >= 0) {
        ll sum = lsum[i] + rsum[j];
        if (sum < 0) {
            i++;
        }
		else if (sum > 0) {
            j--;
        }
		else {
			//乘法原理计算个数
            ll a = lsum[i];
            ll b = rsum[j];
            ll cnt1 = 0, cnt2 = 0;
            while (i < lsize && lsum[i] == a) {
                cnt1++;
                i++;
            }
            while (j >= 0 && rsum[j] == b) {
                cnt2++;
                j--;
            }
            ans += cnt1 * cnt2;
        }
    }
    return ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0, k, p; i < n; i++) {
        cin >> k >> p;
        for (int x = 1; x <= m; x++) {
            val[i][x] = (k == 0 ? 0 : k * qpow(x, p));
        }
    }
    cout << compute() << '\n';
    return 0;
}
