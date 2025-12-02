#include <iostream>
#include <vector>
#include <climits>
using namespace std;
#define REP(i,n) for(int i = 0;i<n;i++)
#define REP2(i, n) for (int i = 1; i <= n; i++)
#define MOD 1000000007
 
vector<vector<int>>dp;
vector<int>temp;
int s;
bool isvalid(int prev , int m)
{
    return (prev >= 0 && prev <= m);
}
int main()
{
    int n,m;
    cin>>n>>m;
    vector<int>arr(n);
    REP(i,n)
    cin>>arr[i];
    temp = arr;
    s = temp.size();
    dp.resize(n+1,vector<int>(m+1,0));
    for(int i = 1; i <= m; i++)
    {
        if(arr[0] == 0 || arr[0] == i)
        {
            dp[1][i] = 1;
        }
    }
    for(int i = 2;i<=n;i++)
    {
        for(int k = 1; k <= m; k++)
        {
            if(arr[i-1] != 0 && arr[i-1] != k)
            {
                dp[i][k] = 0;
                continue;
            }
            for(int prev = k-1 ; prev <= k+1; prev++)
            {
                if(!isvalid(prev , m))
                continue;
 
                dp[i][k] = (dp[i][k] + dp[i-1][prev])%MOD;
            }
        }
    }
    int ans = 0;
    for(int i = 1; i<=m ; i++)
    {
        ans = (ans + dp[n][i])%MOD; 
    }
    cout<<ans<<endl;
    
}