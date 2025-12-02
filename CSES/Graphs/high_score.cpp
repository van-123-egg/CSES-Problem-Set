#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include <algorithm>
#define ll long long
using namespace std;
#define REP(i,n) for(int i = 0 ; i < n ;i++)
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
    // making the distance array for the dijikstra
    vector<ll> dis(n+1, N_INF);
    dis[1] = 0;
    REP(i,n-1)
    {
        for(auto edge : edges)
        {
            int u = edge[0];
            int v = edge[1];
            int wt = edge[2];
            if(dis[u] != N_INF)
            {
                dis[v] = max(dis[v] , dis[u] + wt);
            }
        }
    }
    //lets do some more iterations to propagate the cycle
    REP(i,n)
    {
        for(auto edge : edges)
        {
            int u = edge[0];
            int v = edge[1];
            int wt = edge[2];
            //if a node is reachable from positive cycle
            if(dis[u] == P_INF)
            dis[v] = P_INF;
            //if this still can be relaxed
            else if(dis[u]!=N_INF)
            {
                if (dis[v] < dis[u] + wt)
                    dis[v] = P_INF;
            }
        }
    }
    if(dis[n] == P_INF)
    {
        cout<<-1<<endl;
    }
    else
    {
        cout<<dis[n]<<endl;
    }
}