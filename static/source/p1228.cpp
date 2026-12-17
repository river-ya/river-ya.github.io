#include <bits/stdc++.h>
using namespace std;
int k;
int target_x, target_y;
void solve(int n, int x, int y, int hx, int hy){
    // x, y 当前棋盘左上角的位置
    // hx, hy 相对于当前棋盘不能填的格子的位置
    if (n <= 1) return;
    int nn = n / 2;
    if (hx >= 0 && hy >= 0 && hx < n && hy < n){
        if (hx < nn){
            if(hy < nn){
                // 左上
                cout << x + nn + 1 << ' ' << y + nn + 1 << " 1\n";

                solve(nn, x, y, hx, hy);                 // TL
                solve(nn, x, y + nn, nn - 1, 0);         // TR
                solve(nn, x + nn, y, 0, nn - 1);         // BL
                solve(nn, x + nn, y + nn, 0, 0);         // BR
            }
            else{
                // 右上
                cout << x + nn + 1 << ' ' << y + nn << " 2\n";

                solve(nn, x, y, nn - 1, nn - 1);         // TL
                solve(nn, x, y + nn, hx, hy - nn);      // TR
                solve(nn, x + nn, y, 0, nn - 1);         // BL
                solve(nn, x + nn, y + nn, 0, 0);         // BR
            }
        }
        else{
            if(hy < nn){
                // 左下
                cout << x + nn << ' ' << y + nn + 1 << " 3\n";

                solve(nn, x, y, nn - 1, nn - 1);         // TL
                solve(nn, x, y + nn, nn - 1, 0);         // TR
                solve(nn, x + nn, y, hx - nn, hy);      // BL
                solve(nn, x + nn, y + nn, 0, 0);         // BR
            }
            else{
                // 右下
                cout << x + nn << ' ' << y + nn << " 4\n";

                solve(nn, x, y, nn - 1, nn - 1);         // TL
                solve(nn, x, y + nn, nn - 1, 0);         // TR
                solve(nn, x + nn, y, 0, nn - 1);         // BL
                solve(nn, x + nn, y + nn, hx - nn, hy - nn); // BR
            }
        }
    }
}

int main() {
    cin >> k >> target_x >> target_y;
    solve(1 << k, 0, 0, target_x - 1, target_y - 1);
    return 0;
}
