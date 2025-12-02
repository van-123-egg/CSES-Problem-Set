#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include <algorithm>
#define ll long long
using namespace std;
#define REP(i, n) for (int i = 0; i < n; i++)
const ll P_INF = 1e17;
const ll N_INF = -1e17;
 
vector<ll> toposort;
void dfs(ll node, vector<vector<ll>> &adj_list,vector<ll>&vis)
{
    vis[node] = 1;
    for(auto itr : adj_list[node])
    {
        if(!vis[itr])
        dfs(itr,adj_list , vis);
        // return;
    }
    toposort.push_back(node);
    return;
}
 
int main()
{
    ll n, m, k;
    cin >> n >> m; // n is the number of roads and m is the number of cities
    vector<vector<ll>> edges(m, vector<ll>(2));
    for (int i = 0; i < m; i++)
    {
        ll u, v;
        cin >> u >> v;
        edges[i][0] = u;
        edges[i][1] = v;
        // edges[i][2] = wt;
    }
    vector<vector<ll>> adj_list(n);
    for (auto edge : edges)
    {
        adj_list[edge[1] - 1].push_back(edge[0] - 1);
    }
    vector<vector<ll>> adj_list2(n);
    for (auto edge : edges)
    {
        adj_list2[edge[0] - 1].push_back(edge[1] - 1);
    }
    //topologically sorting the array reduces our work a lot
    vector<ll> vis(n, 0);
    for(int i = 0 ; i < n ; i++)
    {
        if(!vis[i])
        {
            // the graph is guaranteed DAG
            dfs(i,adj_list,vis);
        }
    }
    // for(int i = 0 ; i < toposort.size() ; i++)
    // {
    //     cout<<toposort[i]<<" ";
    // }
    // cout<<endl;
    vector<ll>dist(n,LLONG_MIN);
    dist[0] = 1;
    vector<ll> parent(n, -1);
    
    for(auto node : toposort)
    {
        // cout<<node<<" ";
        for(auto neigh : adj_list2[node])
        {
            if(dist[node] == LLONG_MIN)
            continue;
            if(dist[neigh] < dist[node] + 1)
            {
                dist[neigh] = dist[node] + 1;
                parent[neigh] = node;
            }
        }
    }
    // cout<<endl;
    if(dist[n-1] == LLONG_MIN)
    {
        cout<<"IMPOSSIBLE"<<endl;
    }
    // for(auto itr : parent)
    // {
    //     cout<<itr<<" ";
    // }
    // cout<<endl;
    else{
    vector<ll>res;
    ll i = n-1;
    while(parent[i] != -1)
    {
        res.push_back(i+1);
        i = parent[i];
    }
    res.push_back(i+1);
    reverse(res.begin() , res.end());
    cout<<res.size()<<endl;
    for(auto itr : res)
    {
        cout<<itr<<" ";
    }
    cout<<endl;
}
 
}