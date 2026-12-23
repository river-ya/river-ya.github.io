[洛谷 P1106](https://www.luogu.com.cn/problem/P1106)

## 题目描述

键盘输入一个高精度的正整数 $n$（不超过 $250$ 位），去掉其中任意 $k$ 个数字后剩下的数字按原左右次序将组成一个新的非负整数。编程对给定的 $n$ 和 $k$，寻找一种方案使得剩下的数字组成的新数最小。

## 输入格式

输入两行正整数。

第一行输入一个高精度的正整数 $n$。

第二行输入一个正整数 $k$，表示需要删除的数字个数。

## 输出格式

输出一个整数，最后剩下的最小数。

## 输入输出样例 #1

### 输入 #1

```
175438
4
```

### 输出 #1

```
13
```

## 说明/提示

用 $\operatorname{len}(n)$ 表示 $n$ 的**位数**，保证 $1 \leq k < \operatorname{len}(n) \leq 250$。

**注意：去掉若干数字后剩下的数可以存在前导零，而输出时不要输出前导零。**

```cpp
#include <bits/stdc++.h>
using namespace std;
int main(){
    string n, st;
    int k;
    cin >> n >> k;
    for(char ch : n){
        while(!st.empty() && k > 0 && st.back() > ch){
            st.pop_back();
            k--;
        }
        st.push_back(ch);
    }
    // 如果删除次数没有用完，从末尾删除
    while(k > 0){
        st.pop_back();
        k--;
    }
    // 去除前导零
    int i = 0;
    while(i < st.size() && st[i] == '0'){
        i++;
    }
    if(i == st.size()){
        cout << 0;
    }
    else{
        cout << st.substr(i);
    }
    return 0;
}
```

<a href="/assets/source/p1106.cpp" download>下载 C++ 源码</a>
