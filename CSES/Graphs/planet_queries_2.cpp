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
 
ll LOG = 20; // this is the maximum no of rows we need
//make the required number of vectors
//make the up vector( this time nodes on the rows)
vector<vector<ll>> up;
//make the len vector
vector<ll>len;
//make the child
vector<ll>arr;
//make the vis array
vector<ll>vis;
 
//make the function for filling up the len and up table
void dfs(ll node)
{
    if(vis[node])
    return;
    vis[node] = 1;
    dfs(arr[node]);//go to the child first
    len[node] = len[arr[node]] + 1;
    //now time to fill the up table
    //base casse
    up[node][0] = arr[node];//I am only processing for the current node
    for(int level = 1; level < 20 ; level++)
    {
        up[node][level] = up[up[node][level-1]][level - 1];
        //means that up[node][level-1] represents my parent 
        //from this parent I am making a jump of level-1
        
    }
}
 
 
ll jump(ll a, ll dist)//I have to go from 'a' dist no. of steps
{
    if(dist < 0)
    return -1;
    ll current = a;
    for(int i = 0 ; i < 20 ;i++)//go over all the 20 bits
    {
        if(dist & (1<<i))//if the bit is set
        {
            current = up[current][i];
        }
    }
    return current;
}
 
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n ,q;
    cin>>n>>q;
    arr.resize(n+1);
    for(int i = 1 ; i <= n ; i++)
    {
        cin>>arr[i];
    }
    up.resize(n+1,vector<ll>(20));
    len.resize(n+1);
    vis.resize(n+1,0);
    for(int i = 1 ; i <= n ; i++)
    {
        if(!vis[i])
        {
            dfs(i);
        }
    }
    ll ans;
    //processing the queries
    for(int i = 0 ; i < q; i++)
    {
        ll a, b;
        cin>>a>>b;
        int cycle_entry_of_a = jump(a , len[a]);
        //case 1
        if(jump(a , len[a] - len[b]) == b)
        {
            ans = len[a] - len[b];
        }
        //case 2
        else if(jump(cycle_entry_of_a , len[cycle_entry_of_a] - len[b]) == b)
        {
            ans = len[cycle_entry_of_a] - len[b] + len[a];
        }
        else
        {
            ans = -1;
        }
        cout<<ans<<endl;
    }
    
    // cout<<endl;
}