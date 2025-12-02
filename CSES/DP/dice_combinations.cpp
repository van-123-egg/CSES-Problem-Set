#include <iostream>
#include <vector>
#define MOD 1000000007
using namespace std;
 
vector<int>dp;
int main()
{
    int n;
    cin>>n;
    dp.resize(n+1,0);
    dp[0] = 1;
    for(int i = 1;i<=n;i++)
    {
        for(int j = 1; j <= 6; j++)
        {
            if(j <= i)
            {
                dp[i] = (dp[i] + dp[i-j])%MOD;
            }
        }
    }
    cout<<dp[n];
}