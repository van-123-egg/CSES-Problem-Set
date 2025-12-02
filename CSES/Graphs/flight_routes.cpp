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
 
int main()
{
    ll n, m,k;
    cin >> n >> m >> k; // n is the number of roads and m is the number of cities
    vector<vector<ll>> edges(m, vector<ll>(3));
    for (int i = 0; i < m; i++)
    {
        ll u, v, wt;
        cin >> u >> v >> wt;
        edges[i][0] = u;
        edges[i][1] = v;
        edges[i][2] = wt;
    }
    vector<vector<pair<ll,ll>>>adj_list(n);
    for(auto edge : edges)
    {
        ll u = edge[0] - 1;
        ll v = edge[1] - 1;
        ll wt = edge[2];
        adj_list[u].push_back({v,wt});
    }
    //lets make the vector of vectors to store the first k distances for all
    vector<vector<ll>>dist(n);
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>>pq;
    //do the normal dijikstra
    pq.push({0,0});
    //we dont need to put the dist[src] = 0  . we are anyways going to do it inside the loop
    while(!pq.empty())
    {
        auto itr = pq.top();
        pq.pop();
        ll node = itr.second;
        ll dis = itr.first;
        if(dist[node].size() >= k)
        continue;
        dist[node].push_back(itr.first);
        for(auto neigh : adj_list[node])
        {
            ll v = neigh.first;
            ll wt = neigh.second;
            pq.push({dis+wt , v});
        }
 
    }
    for(int i = 0 ; i < k ;i ++ )
    {
        cout<<dist[n-1][i]<<" ";
    }
    cout<<endl;
 
}