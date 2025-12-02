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
 
ll startnode = -1;
ll endnode = -1;
 
bool dfs(ll node ,vector<vector<ll>>&adj_list,vector<ll>&vis,vector<ll>&parent)
{
    vis[node] = 1;
    for(auto neigh : adj_list[node])
    {
        // if(parent[node] == neigh)
        // {
        //     continue;
        // }
        if(vis[neigh] == 1)
        {
            startnode = node;
            endnode = neigh;
            return true;
        }
        if(vis[neigh] == 0)
        {
            parent[neigh] = node;
            if(dfs(neigh , adj_list, vis, parent))
            return true;
        }
    }
    vis[node] = 2;
    return false;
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
    vector<vector<ll>>adj_list(n);
    for(auto edge : edges)
    {
        adj_list[edge[0]-1].push_back(edge[1]-1);
    }
    vector<ll>vis(n,0);
    bool found = false;
    vector<ll>parent(n,-1);
    vector<ll>res;
    //try to do a simple dfs for all the nodes to capture a node in a cycle
    for(int i = 0 ; i < n ; i++)
    {
        if(!vis[i])
        {
        if(dfs(i,adj_list,vis,parent))
        {
            found = true;
            break;
        }
        }
    }
    if(startnode == -1)
    {
        cout<<"IMPOSSIBLE"<<endl;
    }
    else
    {
        // cout<<startnode<<" "<<endnode<<endl;
        ll curr = startnode;
        // res.push_back(curr);
        while(curr != endnode)
        {
            res.push_back(curr+1);
            // cout<<"pushing "<<curr<<endl;
            // cout<<"parent of "<<curr<<" is "<<parent[curr]<<" ";
            curr = parent[curr];
        }
        res.push_back(endnode+1);
        res.push_back(startnode+1);
        reverse(res.begin(), res.end());
        // res.push_back(startnode);
        cout<<res.size()<<endl;
        for(auto itr : res)
        {
            cout<<itr<<" ";
        }
        cout<<endl;
    }
}