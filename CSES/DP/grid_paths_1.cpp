#include<iostream>
#include<vector>
using namespace std;
#define MOD 1000000007
#define REP(i,n) for(int i = 0;i<n;i++)
#define REP2(i, n) for (int i = 1; i < n; i++)
 
int main()
{
    int n;
    cin>>n;
    vector<vector<char>>input(n,vector<char>(n));
    // vector<vector<int>> grid(n, vector<int>(n));
    vector<vector<int>> dp(n, vector<int>(n,0));
    REP(i,n)
    {
        REP(j,n)
        {
            cin>>input[i][j];
        }
    }
    if(input[0][0] == '*' || input[n-1][n-1] == '*')
    {
        cout<<0<<endl;
    }
    else
    {
        dp[0][0] = 1;
        REP2(i,n)
        {
            if(input[i][0] == '*')// important to block here
            {
                dp[i][0] = 0;
            }
            else// for any other one
            {
                dp[i][0] = dp[i-1][0];
            }
 
        }
        REP2(j, n)
        {
            if (input[0][j] == '*')
            {
                dp[0][j] = 0;
            }
            else
            {
                dp[0][j] = dp[0][j-1];
            }
        }
        REP2(i,n)
        {
            REP2(j,n)
            {
                int up = 0;
                if(input[i-1][j] != '*')
                {
                    up = dp[i-1][j];
                }
                int left = 0;
                if(input[i][j-1] != '*')
                {
                    left = dp[i][j-1];
                }
                dp[i][j] = (up + left)%MOD;
            }
        }
        cout<<dp[n-1][n-1]<<endl;
    }
}