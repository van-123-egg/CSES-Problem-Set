#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <stack>
 
#define ll long long
using namespace std;
 
stack<ll>st;
vector<ll>res;
int k = 1;
 
void dfs(ll node, vector<vector<ll>> &adj_list,vector<ll>&vis)
{
    if(vis[node])
    return;
    vis[node] = 1;
    for(auto itr : adj_list[node])
    {
        if(!vis[itr])
        {
            dfs(itr, adj_list, vis);
        }
    }
    st.push(node);
}
 
void dfs_reversed(ll node, vector<vector<ll>>& adj_list,vector<ll>&vis , int k)
{
    if(vis[node])
    return;
    vis[node] = 1;
    res[node] = k;
    for (auto itr : adj_list[node])
    {
        if (!vis[itr])
        {
            dfs_reversed(itr, adj_list, vis,k);
        }
    }
    return;
}
 
int main()
{
    ll n,m;
    cin>>n>>m;
    vector<vector<ll>>edges(m,vector<ll>(2));
    for(int i = 0 ; i < m ; i++)
    {
        cin>>edges[i][0]>>edges[i][1];
    }
    //make the adjacency list for the orginal graph
    vector<vector<ll>>adj_list(n);
    //make the adjacency list for the reversed graph
    vector<vector<ll>> adj_list2(n);
    //fill the graphs
    for(auto itr : edges)
    {
        adj_list[itr[0]-1].push_back(itr[1]-1);
        adj_list2[itr[1]-1].push_back(itr[0]-1);
    }
    vector<ll>vis(n,0);
    //do the dfs to make the order
    for(int i = 0 ; i < n ;i++)
    {
        if(!vis[i])
        {
            dfs(i,adj_list,vis);
        }
    }
    vector<ll>vis2(n,0);
    //call the dfs for the reversed graph in topo order
    res.resize(n);
    while(!st.empty())
    {
        auto itr = st.top();   
        st.pop();
        if(!vis2[itr])
        {
            dfs_reversed(itr,adj_list2,vis2,k);
        }
        else
        {
            continue;
        }
        k++;
    }
    cout<<k-1<<endl;
    for(int i = 0 ; i < n ; i++ )
    {
        cout<<res[i]<<" ";
    }
    cout<<endl;
 
 
}