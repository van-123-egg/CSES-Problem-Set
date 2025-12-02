#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include<algorithm>
 
using namespace std;
 
int main()
{
    int n, m;
    cin >> n >> m; // n is the number of roads and m is the number of cities
    vector<vector<int>> edges(m, vector<int>(2));
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        edges[i][0] = u;
        edges[i][1] = v;
    }
    // convert it into an adjacency list which is 0 based
    vector<vector<int>> adj_list(n);
    for (auto itr : edges)
    {
        adj_list[itr[0] - 1].push_back(itr[1] - 1);
        adj_list[itr[1] - 1].push_back(itr[0] - 1);
    }
    //its time to make the distance array now
    vector<int>dis(n,INT_MAX);
    vector<int>parent(n);
    //make the visited arrat
    vector<int>vis(n,0);
    vector<int>res;
    //make the priority_queue
    priority_queue < pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>>pq;
    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
    }
    dis[0] =  0;
    pq.push({0,0});
    while(!pq.empty())
    {
        auto itr = pq.top();
        pq.pop();
        int dist = itr.first;
        int u = itr.second;
        vis[u] = 1;
        for(auto neigh : adj_list[u])
        {
            if(dis[neigh] > dis[u] + 1)
            {
                dis[neigh] = dis[u]+1;
                parent[neigh] = u;
                pq.push({dis[neigh] , neigh});
            }
        }
    }
    if(dis[n-1] == INT_MAX)
    {
        cout<<"IMPOSSIBLE"<<endl;
    }
    else
    {
    int i = n-1;
    while(parent[i] != i)
    {
        res.push_back(i+1);
        i = parent[i];
    }
    res.push_back(i+1);
    reverse(res.begin(),res.end());
    cout<<res.size()<<endl;
    for(auto itr : res)
    {
        cout<<itr<<" ";
    }
}
 
}