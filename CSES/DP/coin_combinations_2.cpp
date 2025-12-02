#include <iostream>
#include <vector>
#include <climits>
#define MOD 1000000007
using namespace std;
 
vector<int>dp;
int main()
{
    int n, x;
    cin>>n>>x;
    vector<int>arr(n);
    for(int i = 0;i<n;i++)
    {
        cin>>arr[i];
    }
    dp.resize(x+1,0);
    dp[0] = 1;
    for (int i = 0; i < n; i++)
    {
        for (int target = arr[i]; target <= x; target++)
        {
            dp[target] = (dp[target] + dp[target - arr[i]]) % MOD;
        }
    }
    cout<<dp[x]<<endl;
    
 
}