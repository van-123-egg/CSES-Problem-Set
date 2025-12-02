#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include <algorithm>
 
using namespace std;
 
int cycle_start = -1;
int cycle_end = -1;
 
bool dfs(int u, int p,vector<int>&vis, vector<int>&parent,vector<vector<int>>&adj_list)
{
    vis[u] = 1;
    parent[u] = p;// p is the node that called it, or its parent only
    for(int neigh : adj_list[u])
    {
        //if the neighbour is its parent(can be in case of an undirected graph)
        //I will traverse all the nodes except my parent
        if(neigh == p)
        continue;
        //now if there is a cycle
        if(vis[neigh])
        {
            cycle_start = neigh;
            cycle_end = u;
            return true;
        }
        if(!vis[neigh])
        {
            if(dfs(neigh,u,vis,parent,adj_list))
            return true;
        }
 
    }
    return false;
}
 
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
    vector<int>vis(n,0);
    vector<int>parent(n);
 
    for(int i = 0 ; i < n; i++)
    {
        if(!vis[i])
        {
            if(dfs(i,-1,vis,parent,adj_list))
            {
                break;
            }
        }
    }
    if(cycle_start == -1)
    {
        cout<<"IMPOSSIBLE"<<endl;
    }
    else{
        vector<int>res;
        res.push_back(cycle_start+1);
        int curr = cycle_end;
        while(curr != cycle_start)
        {
            res.push_back(curr+1);
            curr = parent[curr];
        }
        res.push_back(curr+1);
        reverse(res.begin(),res.end());
        cout<<res.size()<<endl;
        for(auto itr : res)
        {
            cout<<itr<<" ";
        }
        cout<<endl;
    }
}
 