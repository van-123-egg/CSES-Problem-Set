#include<iostream>
#include<cstring>
using namespace std;
 
long long dp[20][12][2][2];
string S;
long long solve(string nums , long long n ,long long prev, long long is_leading_zero , bool tight)
{
    if(n == 0)
    {
        return 1;
    }
    if(dp[n][prev+1][is_leading_zero][tight] != -1)
        return dp[n][prev + 1][is_leading_zero][tight];
               // calculating the upper bound of the number
    long long up = tight == 1 ? (nums[nums.length() - n] - '0') : 9;
    //taking answer 
    long long ans = 0;
    for(long long dig = 0 ; dig <= up ;dig++)
    {
        //if the leading_zero is also false, and the prev == dig
        if(!is_leading_zero && prev == dig)
        continue;
        //if we have the leading zero as true there are 2 cases
        //first is we are still continuing to put a 0
        if(is_leading_zero && dig == 0)
        ans += solve(nums, n-1 , 0 , true, tight && (dig==up));
        else
            ans += solve(nums, n - 1, dig, false, tight && (dig == up));
    }
    return dp[n][prev + 1][is_leading_zero][tight]  = ans;
}
 
long long count_valid(long long num)
{
    if (num < 0)
        return 0;
    S = to_string(num);
    // BUG FIX #3: The dp table MUST be reset before each new number count.
    memset(dp, -1, sizeof(dp));
    // BUG FIX #2: The initial call MUST start with is_leading_zero = true.
    return solve(S,S.length(), -1, true, true);
}
 
int main()
{
    long long a, b;
    memset(dp, -1, sizeof(dp));
    cin>>a>>b;
    long long count_b = count_valid(b);
    long long count_a_minus_1 = count_valid(a - 1);
    cout << count_b - count_a_minus_1 << endl;
}