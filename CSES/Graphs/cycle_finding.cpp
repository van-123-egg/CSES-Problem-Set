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
    vector<ll>dist(n,0);
    dist[0] = 0;
    vector<ll>parent(n);
    REP(i,n)
    parent[i] = i;
    REP(i,n-1)
    {
        for(auto edge : edges)
        {
            ll u = edge[0]-1;
            ll v = edge[1] - 1;
            ll wt = edge[2];
            if(dist[v] > dist[u] + wt)
            {
                dist[v] = dist[u] + wt;
                parent[v] = u;
            }
        }
    }
    bool found = false;
    //just one more iteration and I will find a node that is a part of a cycle
    ll cycle_entry_node = -1;
    for (auto edge : edges)
    {
        ll u = edge[0] - 1;
        ll v = edge[1] - 1;
        ll wt = edge[2];
        if(dist[u] != LLONG_MAX && dist[v] > dist[u] + wt)
        {
            found = true;
            cycle_entry_node = v;
            break;
        }
    }
    // REP(i,n-1)
    // {
    //     for (auto edge : edges)
    //     {
    //         ll u = edge[0] - 1;
    //         ll v = edge[1] - 1;
    //         ll wt = edge[2];
    //         if(dist[u] == N_INF)
    //         {
    //             dist[v] = N_INF;
    //         }
    //     }
    // }
    if(found == false)
    cout<<"NO"<<endl;
    else
    {
    cout<<"YES"<<endl;
    // now backtrack and find the node inside the cycle
    ll node_in_cycle = cycle_entry_node;
    for (int i = 0; i < n; i++)
    {
        node_in_cycle = parent[node_in_cycle];
    }
    // finally you can now backtrack
    vector<ll> res;
    ll current = node_in_cycle;
    while (true)
    {
        res.push_back(current + 1);
        current = parent[current];
        if (node_in_cycle == current)
        {
            res.push_back(current + 1);
            break;
        }
    }
    reverse(res.begin(), res.end());
    // //propagating the cycle
    // vector<ll>res;
    // REP(i,n)
    // {
    //     if(dist[i] == N_INF)
    //     {
    //         res.push_back(i+1);
    //     }
    // }
    // res.push_back(res[0]);
    for(auto itr : res)
    {
        cout<<itr<<" ";
    }
    cout<<endl;
    }
}