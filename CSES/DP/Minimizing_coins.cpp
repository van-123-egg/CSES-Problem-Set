#include <iostream>
#include <vector>
#include <climits>
#define MOD 1000000007
using namespace std;
 
vector<int> dp;
int main()
{
    int n, x;
    cin >> n >> x;
    vector<int> arr(n);
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
    dp.resize(x + 1, 1e9);
    dp[0] = 0;
    for (int i = 1; i <= x; i++) // from making 1 as a sum to making x as a sum
    {
        for (int j = 0; j < arr.size(); j++)
        {
            int take = 1e9;
            if (arr[j] <= i)
            {
                take = 1 + dp[i - arr[j]];
            }
            int nottake = dp[i];
            dp[i] = min(take, nottake);
        }
    }
    if(dp[x] == 1e9)
    cout<<-1<<endl;
    else
    cout << dp[x] << endl;
}