#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
#define MOD 1000000007
using namespace std;
#define ll long long
#define REP(i,n) for(int i = 0;i<n;i++)
#define REP2(i, n) for (int i = 1; i <= n; i++)
 
int main()
{
    int n,m;
    cin>>n>>m;
    vector<int>text1(n);
    vector<int> text2(m);
    REP(i,n)
    cin>>text1[i];
    REP(i,m)
    cin>>text2[i];
    vector<vector<int>>dp(n+1,vector<int>(m+1,0));    
    REP2(i,n)
    REP2(j,m)
    {
        if(text1[i-1] == text2[j-1])
        {
            dp[i][j] = dp[i-1][j-1]+1;
        }
        else
        {
            dp[i][j] = max(dp[i-1][j] , dp[i][j-1]);
        }
    }
    cout<<dp[n][m]<<endl;
    int i = n, j = m;
    vector<int>ans;
    while(i != 0 && j != 0)
    {
        if(text1[i-1] == text2[j-1])
        {
            ans.push_back(text1[i-1]);
            i--;
            j--;
        }
        else
        {
            if(dp[i-1][j] > dp[i][j-1])
            {
                i--;
            }
            else
            {
                j--;
            }
        }
    }
    reverse(ans.begin(),ans.end());
    for(auto itr : ans)
    {
        cout<<itr<<" ";
    }
    cout<<endl;
 
}