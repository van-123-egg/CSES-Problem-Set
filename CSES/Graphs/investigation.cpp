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
 
ll startnode = -1;
ll endnode = -1;
 
vector<ll>res;
void dfs(ll node, vector<ll>&vis , vector<vector<pair<ll,ll>>>&adj_list)
{
    vis[node] = 1;
    for(auto itr : adj_list[node])
    {
        ll v = itr.first;
        dfs(v, vis, adj_list);
    }
    res.push_back(node);
    return;
}
 
int main()
{
    ll n, m, k;
    cin >> n >> m; // n is the number of roads and m is the number of cities
    vector<vector<ll>> edges(m, vector<ll>(3));
    for (int i = 0; i < m; i++)
    {
        ll u, v,wt;
        cin >> u >> v >> wt;
        edges[i][0] = u;
        edges[i][1] = v;
        edges[i][2] = wt;
    }
 
    vector<vector<pair<ll,ll>>> adj_list(n);
    for (auto edge : edges)
    {
        adj_list[edge[0] - 1].push_back({edge[1] - 1, edge[2]});
    }
    //make the dist array
    vector<ll>dist(n,LLONG_MAX);
    dist[0] = 0;
    //make the array for the numbe rof routes
    vector<ll>no_of_routes(n,0);
    no_of_routes[0] = 1;
    //make the array for the min no of nodes
    vector<ll>min_on_routes(n,LLONG_MAX);
    min_on_routes[0] = 0;
    //make the array for the max no of routes
    vector<ll> max_on_routes(n, 0);
    min_on_routes[0] = 0;
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>>pq;
    pq.push({0,0});
    //lets try out relaxing the edges in the topological order
    while(!pq.empty())
    {
        auto itr = pq.top();
        pq.pop();
        ll node = itr.second;
        ll dis = itr.first;
        if(dist[node] < dis)
        continue;
        for(auto neigh : adj_list[node])
        {
            ll v = neigh.first;
            ll wt = neigh.second;
            if(dist[v] > dist[node] + wt)
            {
                dist[v] = dist[node] + wt;
                no_of_routes[v] = no_of_routes[node];
                min_on_routes[v] = min_on_routes[node] + 1;
                max_on_routes[v] = max_on_routes[node] + 1;
                pq.push({dist[v] , v});
            }
            else if (dist[v] == dist[node] + wt)
            {
                no_of_routes[v] = (no_of_routes[node] + no_of_routes[v]) % MOD;
                min_on_routes[v] = min(min_on_routes[v], min_on_routes[node] + 1);
                max_on_routes[v] = max(max_on_routes[v], max_on_routes[node] + 1);
            }
        }
    }
    cout<<dist[n-1]<<" "<<no_of_routes[n-1]<<" "<<min_on_routes[n-1]<<" "<<max_on_routes[n-1]<<endl;
}