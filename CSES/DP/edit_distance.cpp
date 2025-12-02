#include <iostream>
#include <vector>
#include <climits>
#define MOD 1000000007
using namespace std;
#define ll long long
 
 
int main()
{
    string text1 , text2;
    cin>>text1>>text2;
    int n = text1.size();
    int m = text2.size();
    vector<vector<int>>dp(n+1,vector<int>(m+1,0));
    for(int i = 0;i<=n;i++)
    {
        dp[i][0] = i;
    }
    for(int j = 0;j<=m;j++)
    {
        dp[0][j] = j;
    }
    for(int i = 1; i<=n;i++)
    {
        for(int j = 1;j<=m ;j++)
        {
            if(text1[i-1] == text2[j-1])
            {
                dp[i][j] = dp[i-1][j-1];
            }
            else{
                dp[i][j] = 1 + min(dp[i - 1][j - 1], min(dp[i - 1][j], dp[i][j - 1]));
            }
        }
    }
    cout<<dp[n][m]<<endl;
}