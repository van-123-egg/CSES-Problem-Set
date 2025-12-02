#include<iostream>
#include <vector>
using namespace std;
 
vector<vector<long long>>dp;
long long solve(long long l , long long r, vector<long long>&arr )
{
    if(l == r)
    return arr[l];
    if(dp[l][r] != -1)
    return dp[l][r];
    //taking leftmost
    long long left = arr[l] - solve(l+1,r,arr);
    //taking rightmost
    long long right = arr[r] - solve(l, r-1, arr);
    return dp[l][r] = max(left,right);
}
 
int main()
{
    long long n;
    cin>>n;
    vector<long long>arr(n);
    long long total = 0;
    for(long long i = 0;i<n;i++)
    {
    cin>>arr[i];
    total += arr[i];
    }
    dp.resize(5001,vector<long long>(5001,-1));
    long long maxdiff = solve(0, n - 1, arr);
    cout<<(maxdiff + total)/2<<endl;
}