//证明贪心算法的有效性：两两合并 -> 哈夫曼树求二叉树叶子节点的深度问题
#include <bits/stdc++.h>
using namespace std;
int main()
{
    //1.输入种类数n和每种果子的数目
    //2.将每种果子数目从小到大排序
    //3.计算ans：
    //循环计算
    int n,ans = 0,num[10005] = {0};
    cin >> n;
    for (int i = 1; i<=n; i++)
    {
        scanf("%d", &num[i]);
    }
    stable_sort(num+1, num+n+1);
    for (int i =2; i<=n; i++)
    {
        num[i] += num[i-1];
        ans += num[i];
        for (int j = i+1; j< n+1; j++){
            if (num[j-1] > num[j])
            {
                swap(num[j-1], num[j]);
            }
            else break;
        }
        //sort(num+i, num+n+1);//时间复杂度极大
    }
    cout << ans;
    return 0;

}
