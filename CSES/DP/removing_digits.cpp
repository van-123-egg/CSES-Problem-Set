#include<iostream>
#include <vector>
#include <climits>
using namespace std;
 
// vector<vector<int>>dp;
vector<int>dp;
int main()
{
    int n;
    cin>>n;
    // vector<int>arr;
    // int k = n;
    dp.resize(n+1,1e9);
    dp[0] = 0;
    for(int target = 1; target <= n; target++)
    {
        for(int i = 0; i<= 9 ;i++)
        {
            int temp = target;
            bool found = false;
            while(temp)
            {
                int r = temp%10;
                if(r == i)
                {
                    found  = true;
                    break;
                }
                temp = temp/10;
            }
            if(found == true)
            {
                if(i <= target)
                dp[target] = min(dp[target] , 1 + dp[target - i]);
            }
        }
    }
    cout<<dp[n]<<endl;
    
}