#include<iostream>
#include<vector>
#include<algorithm>
#include <stack>
#include <climits>
using namespace std;
#define ll long long
 
vector<ll>segtree;
//build the segtree
void build(int i, int start, int end, vector<ll>&dp)
{
    if(start == end)
    {
        segtree[i] = dp[start];
        return;
    }
    int mid = (start + end)/2;
    build(2*i+1, start, mid, dp);
    build(2*i+2, mid+1, end, dp);
    segtree[i] = max(segtree[2*i+1],segtree[2*i+2]);
    return;
}
 
ll range(int i, int start, int end, int l, int r, vector<ll> &dp)
{
    if(start > r || l > end)
    {
        return 0;
    }
    if(l <= start && r >= end)
    {
        return segtree[i];
    }
    int mid = (start + end)/2;
    ll leftside = range(2*i+1 , start ,mid, l,r,dp );
    ll rightside =range(2*i+2, mid+1,end,l,r,dp);
    return max(leftside, rightside);
}
 
void update(int i ,int start, int end, int idx, ll value , vector<ll>&dp)
{
    if(start == end)
    {
        segtree[i] = value;
        return;
    }
    int mid = (start + end)/2;
    if(idx <= mid)
    {
        update(2*i+1, start, mid, idx, value,dp);
    }
    else
    {
        update(2*i+2,mid+1,end,idx,value,dp);
    }
    segtree[i] = max(segtree[2*i+1] , segtree[2*i+2]);
    return;
}
 
int main()
{
    ll n;
    cin>>n;
    vector<ll>arr(n);
    // make a vector whick keeps the values in a sorted order
    vector<pair<ll, int>> sorted;
    for(int i = 0 ; i < n ; i++)
    {
        cin>>arr[i];
        sorted.push_back({arr[i],i});
    }
    sort(sorted.begin(), sorted.end());
    //calculate the pge
    vector<ll>pge(n);
    stack<ll>s;
    pge[0] = -1;
    s.push(0);
    for(int i = 1;i<n;i++)
    {
        while(!s.empty() && arr[s.top()] < arr[i])
        {
            s.pop();
        }
        if(s.empty())
        {
            pge[i] = -1;
            s.push(i);
        }
        else
        {
            pge[i] = s.top();
            s.push(i);
        }
    }
    //calculate the nge
    vector<ll>nge(n);
    stack<ll>s2;
    nge[n-1] = n;
    s2.push(n-1);
    for(int i = n-2 ; i >= 0 ;i--)
    {
        while(!s2.empty() && arr[s2.top()] <= arr[i])
        {
            s2.pop();
        }
        if(s2.empty())
        {
            nge[i] = n;
        }
        else
        {
            nge[i] = s2.top();
        }
        s2.push(i);
    }
    //make the dp array
    vector<ll>dp(n,0);
    //build the segment tree
    segtree.resize(4*n);
    build(0,0,n-1,dp);
    //now I am going to fill the dp array in a sorted order
    for(int i = 0 ; i < sorted.size() ; i ++)
    {
        auto itr = sorted[i];
        ll value = itr.first;
        int orig_idx = itr.second;
        //on the left side see what range it can cover
        int leftstart = pge[orig_idx] + 1;
        int leftend = orig_idx-1;
        ll leftvalue = 0;
        if(leftstart <= leftend)
        {
            leftvalue = range(0,0,n-1,leftstart, leftend, dp);
        }
        //on the right side see what range it can cover and what is the maximum value
        int rightstart = orig_idx+1;
        int rightend = nge[orig_idx] - 1;
        ll rightvalue = 0;
        if(rightstart <= rightend)
        {
            rightvalue = range(0,0,n-1,rightstart, rightend,dp);
        }
        //check which one gives maximum value
        if(leftvalue < rightvalue)
        {
            dp[orig_idx] = rightvalue+1;
        }
        else
        {
            dp[orig_idx] = leftvalue + 1;
        }
        update(0,0,n-1, orig_idx, dp[orig_idx],dp);
 
    }
    cout<<*max_element(dp.begin(), dp.end())<<endl;
 
}