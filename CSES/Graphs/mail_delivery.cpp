#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <stack>
#include <algorithm>
 
#define ll long long
using namespace std;
 
ll n, m;
vector<vector<pair<ll,ll>>>adj_list;
//a vector to assign indices to edges
vector<bool>seen;
//also check for the degree of each vertex
vector<ll>degree;
//also check for the connectivity of graph
vector<ll>vis;
//you have to keep a vector for nodes on the path
vector<ll>onpath;
int countit = 0;
 
void dfs(ll node)
{
    while(!adj_list[node].empty())
    {
        auto edge = adj_list[node].back();
        adj_list[node].pop_back();
        if(!seen[edge.second])
        {
            countit++;
            seen[edge.second] = true;
            dfs(edge.first);
        }
    }
    // vis[node] = 1;
    onpath.push_back(node);
}
 
int main()
{
    cin>>n>>m;
    adj_list.resize(n+1);
    degree.resize(n+1);
    vis.resize(n+1,0);
    for(int i = 0 ; i < m ; i++)
    {
        ll x, y;
        cin>>x>>y;
        adj_list[x].push_back({y,i});
        adj_list[y].push_back({x,i});
        degree[x]++;
        degree[y]++;
    }
    seen.resize(m, false);
    dfs(1);
    bool notfound = false;
    for(int i = 1 ; i <= n; i++)
    {
        if(degree[i] %2 != 0 )
        {
            notfound = true;break;
        }
    }
    if(notfound == true || countit != m)
    {
        cout<<"IMPOSSIBLE"<<endl;
    }
    else
    {
        for(int i = 0 ; i < onpath.size() ; i++)
        {
            cout<<onpath[i]<<" ";
        }
        cout<<endl;
    }
}