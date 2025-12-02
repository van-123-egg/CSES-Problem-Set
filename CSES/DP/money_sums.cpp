#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <set>
#include<algorithm>
#include <bitset>
 
using namespace std;
 
int main()
{
    int n;
    cin>>n;
    vector<int>ans;
    // vector<int>arr(n);
    // int sum = 0;
    // for(int i = 0 ;i<n; i++)
    // {
    //     cin>>arr[i];
    //     sum += arr[i];
    // }
    // vector<vector<bool>>dp(n,vector<bool>(sum+1,false));
    // dp[0][0] = true;
    // dp[0][arr[0]] = true;
    // for(int i = 1;i<n; i++)
    // {
    //     for(int target = 0; target <= sum ; target++)
    //     {
    //         int take = false;
    //         if(arr[i] <= target)
    //         {
    //             take = dp[i-1][target - arr[i]];
    //         }
    //         int nottake = dp[i-1][target];
    //         dp[i][target] = take | nottake;
    //     }
    // }
    // for(int j = 0; j <= sum ;j++)
    // {
    //     if(dp[n-1][j] == true)
    //     ans.push_back(j);
    // }
    //------------------more optimized approach---------------------------------
    bitset<100001> temp;
    temp[0] = 1;
    for(int i = 0; i < n; i++)
    {
        int x;
        cin>>x;
        temp |= temp<<x;
    }
    for(int i = 0 ; i < 100001; i++)
    {
        if(temp[i])
        {
            ans.push_back(i);
        }
    }
    cout<<ans.size()-1<<endl;
    if(ans.size() - 1 != 0)
    for(int i = 1; i< ans.size();i++)
    cout<<ans[i]<<" ";
    cout<<endl;
}