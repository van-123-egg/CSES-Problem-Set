#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <stack>
#include <algorithm>
 
#define ll long long
using namespace std;
 
ll n,m;
vector<vector<ll>>adj_list, adj_listreverse;
vector<ll>values;//this will save all the number of coins in a particular room
//stack to store the topsort in kosaraju
stack<ll>s;
vector<ll>vis;
//make the vector to store the component ids for all the nodes
vector<ll>components;
//vector to store the sum of all the components
vector<ll>SCCsum;
//vector to store topo order
vector<ll>topo;
 
vector<vector<ll>>condensed_graph;
vector<vector<ll>> condensedreverse_graph;
 
void dfsforward(ll node)
{
    if(vis[node])
    return;
    vis[node] = 1;
    for(auto itr : adj_list[node])
    {
        if(!vis[itr])
        dfsforward(itr);
    }
    s.push(node);//children will be before parents
}
 
void dfsreverse(ll node, ll componentid,ll& sum)
{
    if(components[node] != -1)
    return;
    sum += values[node];
    components[node] = componentid;
    for(auto itr : adj_listreverse[node])
    {
        if(components[itr] == -1)
        {
            dfsreverse(itr, componentid,sum);
        }
    }
}
 
void buildcondensedgraph(ll n ,int no_of_components)
{
    condensed_graph.resize(no_of_components);
    condensedreverse_graph.resize(no_of_components);
    //for all the nodes, go to the adjacency nodes of them , if it is in different component
    for(int i = 1;i<=n ;i++)
    {
        for(auto itr : adj_list[i])
        {
            if(components[i] != components[itr])
            {
                condensed_graph[components[i]].push_back(components[itr]);
                condensedreverse_graph[components[itr]].push_back(components[i]);
            }
        }
    }
    return;
}
 
void dfstopo(ll node,vector<ll>&vis2)
{
    if(vis2[node])
    return;
    vis2[node] = 1;
    for(auto itr : condensedreverse_graph[node])
    {
        if(!vis2[itr])
        {
            dfstopo(itr, vis2);
        }
    }
    topo.push_back(node);
}
 
 
 
 
 
 
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    //take the inputs;
    cin>>n>>m;
    adj_list.resize(n+1);
    adj_listreverse.resize(n + 1);
    values.resize(n+1);
    for(int i = 1 ; i <= n ; i++)
    {
        cin>>values[i];
    }
    for(int i = 0 ; i < m ; i ++)
    {
        ll x , y;
        cin>>x>>y;
        adj_list[x].push_back(y);
        adj_listreverse[y].push_back(x);
    }
    //its time to apply the kosaraju's algorithm
    //first apply the forward dfs
    vis.resize(n+1,0);
    for(int i = 1 ;i <=n ; i++) 
    {
        if(!vis[i])
        {
            dfsforward(i);
        }
    }  
    //print the stack
    // stack<ll>s2;
    // while(!s.empty())
    // {
    //     auto itr = s.top();
    //     cout<<itr<<" ";
    //     s.pop();
    //     s2.push(itr);
    // }
    // while(!s2.empty())
    // {
    //     s.push(s2.top());
    //     s2.pop();
    // }
    // cout<<endl;
 
    components.resize(n+1,-1);
    int componentid = 0;
    int no_of_component = 0;
    SCCsum.clear();
    //apply dfs on reverse graph
    while(!s.empty())
    {
        auto itr = s.top();
        s.pop();
        if(components[itr] == -1)
        {
            ll sum = 0;
            dfsreverse(itr,componentid,sum);
            //also push this components sum
            SCCsum.push_back(sum);
            componentid++;
            no_of_component++;
        }
       
    }      
    //print the components
    // for(int i = 0 ; i< no_of_component; i++)
    // {
    //     cout<<components[i]<<" ";
    // }
    // cout<<endl;
    //its time to build the adjacency list of the condensed graph
    //also build the reverse condensed with it for topo sort
    buildcondensedgraph(n,no_of_component);
    //visited array for topo sort
    vector<ll>vis2(no_of_component,0);
    //do the topo sort now
    for(int i = 0 ; i < no_of_component;i++)
    {
        if(!vis2[i])
        {
            dfstopo(i,vis2);
        }
    }
    //now you got the topo vector on condensed graph
    //make the dp for the answer
    vector<ll>dp(no_of_component,0);
    for(auto u : topo)
    {
        dp[u] += SCCsum[u];
        for(auto v : condensed_graph[u])
        {
            dp[v] = max(dp[v] , dp[u]);
        }
    }
    cout<<*std::max_element(dp.begin(), dp.end())<<endl;
 
}