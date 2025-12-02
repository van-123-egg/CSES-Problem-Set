#include<iostream>
#include <vector>
#include <climits>
using namespace std;
#define REP(i,n) for(int i = 0;i<n;i++)
 
vector<int>dp;
int main()
{
    int n, x;
    cin>>n>>x;
    vector<int> prices(n);
    vector<int> pages(n);
    REP(i,n)
    {
        cin>>prices[i];
    }
    REP(i,n)
    {
        cin>>pages[i];
    }
    dp.resize(x+1,INT_MIN);
    dp[0] = 0;
    for(int i = 0 ; i < n; i++)
    {
        for (int price = x; price >= prices[i]; price--)
        { // backward loop
            if(dp[price - prices[i]] != INT_MIN)
            dp[price] = max(dp[price], pages[i] + dp[price - prices[i]]);
        }
    }
    // for any price less than or equal to the given price, find the maximum number of pages
    int answer = 0;
    for (int price = 0; price <= x; price++)
    {
        if (dp[price] > answer)
        {
            answer = dp[price];
        }
    }
    cout << answer << endl;
    // cout<<dp[x]<<endl;
}