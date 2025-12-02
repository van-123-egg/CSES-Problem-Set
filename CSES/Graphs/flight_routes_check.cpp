#include <iostream>
#include <vector>
#include <queue>
#include <map>
 
#define ll long long
using namespace std;
 
ll targetnode = -1;
bool orig = false;
bool reversed = false;
 
void dfs(ll node, vector<ll> &vis, vector<vector<ll>> &adj_list)
{
    if(vis[node] == 1)
    return;
    vis[node] = 1;
    for(auto itr: adj_list[node])
    {
        if(!vis[itr])
        {
            dfs(itr,vis, adj_list);
        }
    }
    return;
 
}
 
int main()
{
    ll n , m ;
    cin>>n>>m;
    vector<vector<ll>>edges(m,vector<ll>(2));
    for(int i = 0 ; i < m ;i++)
    {
        cin>>edges[i][0]>>edges[i][1];
    }
    vector<vector<ll>>adj_list(n);
    vector<vector<ll>> adj_list2(n);
    for (auto itr : edges)
    {
        adj_list[itr[0]-1].push_back(itr[1]-1);
        adj_list2[itr[1] - 1].push_back(itr[0] - 1);
    }
    //make the vis array for the original graph
    vector<ll> vis(n,0);
    //first apply dfs on the orginal graph
    dfs(0,vis, adj_list);
    //vis array for the reversed graph
    vector<ll>vis2(n,0);
    //apply dfs on the reversed graph
    dfs(0,vis2,adj_list2);
    //check if any node is left unvisited
    for (int i = 0; i < n; i++)
    {
        if (!vis[i])
        {
            targetnode = i;
            orig = true;
            break;
        }
        if(!vis2[i])
        {
            targetnode = i;
            reversed = true;
            break;
        }
    }
    if(targetnode == -1)
    {
        cout<<"YES"<<endl;
    }
    else
    {
        cout<<"NO"<<endl;
        if(reversed == true)
        cout<<targetnode+1<<" "<<1<<endl;
        else
        cout<<1<<" "<<targetnode+1<<endl;
    }
}