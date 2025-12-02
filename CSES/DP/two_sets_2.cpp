#include<iostream>
#include <vector>
using namespace std;
#define MOD 1000000007
int main()
{
    int n;
    cin>>n;
    int total = (n*(1 + n))/2;
    if(total %2 != 0)
    cout<<0<<endl;
    else
    {
    int sum = total/2;
    vector<vector<int>>dp(n+1,vector<int>(sum+1,0));
    dp[1][1] = 1;
    for(int i = 2 ; i <=n ;i++)
    {
        for(int j = 0; j <= sum ;j++)
        {
            int take = 0;
            if( i<= j)
            {
                take = dp[i-1][j-i];
            }
            int nottake = dp[i-1][j];
            dp[i][j] = (take + nottake) % MOD;
        }
    }
    cout<<dp[n][sum]<<endl;
    }
}