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
