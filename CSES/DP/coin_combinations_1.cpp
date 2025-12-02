#include <iostream>
#include <vector>
#include <climits>
using namespace std;
#define MOD 1000000007
 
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
    dp.resize(x + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= x; i++)
    {
        for (int j = 0; j < arr.size(); j++)
        {
            if (arr[j] <= i)
            {
                dp[i] = (dp[i] + dp[i - arr[j]]) % MOD;
            }
        }
    }
    cout << dp[x] << endl;
}
