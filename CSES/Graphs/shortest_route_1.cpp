#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include <algorithm>
#define ll long long
using namespace std;
 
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
    // convert it into an adjacency list which is 0 based
    vector<vector<pair<ll,ll>>> adj_list(n);
    for (auto itr : edges)
    {
        adj_list[itr[0] - 1].push_back({itr[1] - 1 , itr[2]});
    }
    //making the distance array for the dijikstra
    vector<ll>dis(n,LLONG_MAX);
    dis[0] = 0;
 
    priority_queue < pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>>pq;
    pq.push({0,0});
    while(!pq.empty())
    {
        auto itr = pq.top();
        pq.pop();
        ll dist = itr.first;
        ll node = itr.second;
        if(dist > dis[node])
        continue;
        for(auto neigh : adj_list[node])
        {
            ll v = neigh.first;
            ll wt = neigh.second;
            if(dis[v] > dis[node] + wt)
            {
                dis[v] = dis[node] + wt;
                // cout<<dis[v]<<" "<<v<<endl;
                pq.push({dis[v],v});
            }
        }
    }
   
    for(auto itr : dis)
    {
        cout<<itr<<" ";
    }
    cout<<endl;
 
}