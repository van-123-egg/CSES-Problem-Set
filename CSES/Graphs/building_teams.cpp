#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include <algorithm>
 
using namespace std;
 
bool bfs(int i , vector<char>&color , vector<int>&vis,vector<vector<int>>&adj_list)
{
    queue<int>q;
    q.push(i);
    while(!q.empty())
    {
        int node = q.front();
        q.pop();
        vis[node] = 1;
        if(color[node] == 'B')
        {
            for(auto neigh : adj_list[node])
            {
                if(color[neigh] == color[node])
                {
                    return false;
                }
                else if(color[neigh] != 'G' && color[neigh] != color[node])
                {
                    continue;
                }
                else
                {
                    if(!vis[neigh])
                    {
                        color[neigh] = 'R';
                        q.push(neigh);
                    }
                }
            }
        }
        else
        {
            for (auto neigh : adj_list[node])
            {
                if (color[neigh] == color[node])
                {
                    return false;
                }
                else if (color[neigh] != 'G' && color[neigh] != color[node])
                {
                    continue;
                }
                else
                {
                    if (!vis[neigh])
                    {
                        color[neigh] = 'B';
                        q.push(neigh);
                    }
                }
            }
        }
    }
    return true;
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
    vector<char>color(n,'G');//represents empty color
    vector<int>vis(n,0);
    bool flag = false;
    for(int i = 0 ; i < n ; i++ )
    {
        if(!vis[i])
        {
            color[i] = 'B';
            if(!bfs(i,color,vis,adj_list))
            {
                flag = true;
                break;
            }
        }
    }
    if(flag == true)
    {
        cout<<"IMPOSSIBLE"<<endl;
    }
    else
    {
        // vector<int>res(n);
        for(int i = 0 ; i < n ; i++)
        {
            if(color[i] == 'B')
            cout<<1<<" ";
            else
            cout<<2<<" ";
        }
        cout<<endl;
        
    }
}
