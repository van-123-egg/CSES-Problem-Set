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
 
void dijikstra(ll src , vector<ll> &dist, vector<vector<pair<ll, ll>>> &adj_list)
{
    dist[src] = 0;
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>>pq;
    pq.push({0,src});
    while(!pq.empty())
    {
        auto itr = pq.top();
        pq.pop();
        ll dis = itr.first;
        ll node = itr.second;
        if(dist[node] < dis)
        {
            continue;
        }
        for(auto neigh : adj_list[node])
        {
            ll v = neigh.first;
            ll wt = neigh.second;
            if(dist[v] > dist[node] + wt)
            {
                dist[v] = dist[node] + wt;
                pq.push({dist[v] , v});
            }
        }
    }
}
 
int main()
{
    ll n, m;
    cin >> n >> m; // n is the number of roads and m is the number of cities
    vector<vector<ll>> edges(m, vector<ll>(3));
    for (int i = 0; i < m; i++)
    {
        ll u, v, wt;
        cin >> u >> v >> wt;
        edges[i][0] = u;
        edges[i][1] = v;
        edges[i][2] = wt;
    }
    //make the adjacency list for the orig graph
    vector<vector<pair<ll,ll>>>adj_list(n);
    //make the adjacency list for the reverse graph
    vector<vector<pair<ll, ll>>> adj_list2(n);
    for(auto edge : edges)
    {
        ll u = edge[0] - 1;
        ll v = edge[1] - 1;
        ll wt = edge[2];
        adj_list[u].push_back({v,wt});
        adj_list2[v].push_back({u, wt});
    }
    //make the two distance arrays
    vector<ll>dist1(n,LLONG_MAX);
    vector<ll> dist2(n, LLONG_MAX);
    //call dijikstra for both 
    dijikstra(0,dist1,adj_list);
    dijikstra(n-1,dist2, adj_list2);
    //now go through all the edges and see by trying to half each edge
    ll ans = LLONG_MAX;
    for(auto edge : edges)
    {
        ll u = edge[0]-1;
        ll v = edge[1]-1;
        ll wt = edge[2];
        if (dist1[u] != __LONG_LONG_MAX__ && dist2[v] != __LONG_LONG_MAX__)
            ans = min(ans, dist1[u] + (wt / 2) + dist2[v]);
 
    }
    cout<<ans<<endl;
}