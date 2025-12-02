#include <iostream>
#include <vector>
#include <queue>
#include <map>
 
using namespace std;
 
void dfs(int node, vector<vector<int>> &adj_list , vector<int>&vis)
{
    vis[node] = 1;
    for(auto itr : adj_list[node])
    {
        if(!vis[itr])
        {
            // unionf(parent,itr,node);
            dfs(itr,adj_list,vis);
            // return;//it will stop exploring the other neighbours
        }
    }
    return;
}
 
int main()
{
    int n, m;
    cin >> n >> m;//n is the number of roads and m is the number of cities
    vector<vector<int>>edges(m,vector<int>(2));
    for(int i = 0 ; i < m ; i++)
    {
        int u,v;
        cin>>u>>v;
        edges[i][0] = u;
        edges[i][1] = v;
    }
    //convert it into an adjacency list
    vector<vector<int>>adj_list(n);
    for(auto itr : edges)
    {
        adj_list[itr[0]-1].push_back(itr[1]-1);
        adj_list[itr[1]-1].push_back(itr[0]-1);
    }
    //make the visited array
    vector<int>vis(n,0);
    vector<int>res;
    for(int i = 0 ; i < n ; i ++)
    {
        if(!vis[i])
        {
            dfs(i,adj_list,vis);
            res.push_back(i+1);
            // cout<<"happy"<<endl;
        }
    }
    cout<<res.size()-1<<endl;
    for(int i = 1 ; i < res.size() ; i++)
    {
        cout<<res[i-1]<<" "<<res[i]<<endl;
    }
    cout<<endl;
    
    
}