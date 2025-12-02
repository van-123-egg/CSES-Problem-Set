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
#define MOD 1000000007
 
ll startnode = -1;
ll endnode = -1;
vector<ll> res;
bool dfs(ll node, vector<vector<ll>> &adj_list, vector<ll> &vis)
{
    vis[node] = 1;
    for (auto neigh : adj_list[node])
    {
        // parent[neigh] = node;
        if (vis[neigh] == 1)
        {
            return true; // you detected a cycle
        }
        if (vis[neigh] == 0)
        {
            if (dfs(neigh, adj_list, vis))
                return true;
        }
    }
    res.push_back(node);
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
    vector<ll> vis(n, 0);
    bool found = false;
    // try to do a simple dfs for all the nodes to capture a node in a cycle
    for (int i = 0; i < n; i++)
    {
        if (!vis[i])
        {
            if (dfs(i, adj_list, vis))
            {
                found = true;
                break;
            }
        }
    }
    //I have my toposort in the result
    vector<ll>dist(n);
    dist[0] = 1;
    for(auto itr : res)
    {
        for(auto neigh : adj_list2[itr])
        {
            if(dist[itr] == LLONG_MAX)
            continue;
            dist[neigh] = (dist[itr] + dist[neigh])%MOD;
        }
    }
    cout<<dist[n-1]<<endl;
 
}