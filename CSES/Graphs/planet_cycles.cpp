#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include <algorithm>
#define ll long long
using namespace std;
#define REP(i, n) for (int i = 0; i < n; i++)
#define MOD 1000000007
 
//make the array first
vector<ll>arr;
//make the vis array for dfs
vector<ll>vis;
//make the dist array to store the dist from the point of start from dfs
vector<ll>dist;
//make the dp array where dp[u] represents the dist at which first visited node is found
vector<ll>dp;
 
ll cycle_len = 0;
ll cycle_start = -1;
 
// make the function for filling up the len and up table
void dfs(ll node , ll currentdist)
{
    if(vis[node] )
    return;
    vis[node] = 1;
    dist[node] = currentdist;
 
    //as this is a functional graph , you can directly see the adjacent
    ll v = arr[node];
 
    if(!vis[v])
    dfs(v , currentdist+1);
 
    if(vis[v])
    {
        //there are 2 cases here
        if(dp[v] == 0)//first time you detected a cycle
        {
            cycle_len = dist[node] - dist[v]  +1;
            cycle_start = v;
        }
        else
        {
            cycle_len = dp[v];//this is not the first time you are visiting
        }
    }
    //time to update the cycle if that was the first time detected
    if(cycle_start != -1)
    {
        dp[node] = cycle_len;
        if(node == cycle_start)
        cycle_start = -1;
    }
    else
    {
        dp[node] = dp[v] + 1;
    }
 
}
 
 
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n;
    cin >> n;
    arr.resize(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> arr[i];
    }
    dist.resize(n + 1);
    dp.resize(n + 1,0);
    vis.resize(n + 1, 0);
    for (int i = 1; i <= n; i++)
    {
        if (!vis[i])
        {
            dfs(i , 0);
        }
    }
    for(int i = 1 ; i <= n ;i++)
    {
        cout<<dp[i]<<" ";
    }
    cout<<endl;
    // cout<<endl;
}