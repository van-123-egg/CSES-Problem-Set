#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <stack>
 
#define ll long long
using namespace std;
 
ll n,m;//m will be the no of edges and n will be the no of nodes(given)
//make the adjacency list
vector<vector<ll>>adj_list;
vector<vector<ll>> adj_reversed;
stack<ll>st;
vector<ll>res;
//make the add clause function
 
//make the negate function
 
ll negate_this(ll x)
{
    if(x < n)
    return x + n;
    else
    return x - n;
}
 
//make the dfs function
void dfs(ll node, vector<vector<ll>> &adj_list , vector<ll>&vis)
{
    if(vis[node])
    return;
    vis[node] = 1;
    for(auto itr : adj_list[node])
    {
        if(!vis[itr])
        {
            dfs(itr, adj_list ,vis);
        }
    }
    st.push(node);
    
}
 
void dfs_reversed(ll node, vector<ll>&vis, ll &comp)
{
    if(vis[node])
    return;
    vis[node] = 1;
    res[node] = comp;
 
    for(auto itr : adj_reversed[node])
    {
        if(!vis[itr])
        {
            dfs_reversed(itr, vis, comp);
        }
    }
    return;
}
 
void add_clause(ll x, ll y)
{
    adj_list[negate_this(x)].push_back(y);
    adj_list[negate_this(y)].push_back(x);
    adj_reversed[y].push_back(negate_this(x));
    adj_reversed[x].push_back(negate_this(y));
}
 
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>m>>n;
    adj_list.resize(2*n);
    adj_reversed.resize(2 * n);//n for nodes and n for negation of the nodes
    for(int i = 0 ; i < m ;i++)
    {
        string sign1 , sign2;
        ll x, y;
        cin>>sign1>>x>>sign2>>y;
        //convert to 0-based
        x--;
        y--;
        //see if you need to negate any x or y
        if(sign1 == "-") x = negate_this(x);
        if (sign2 == "-")
            y = negate_this(y);
        //add this clause to the adjacency list
        add_clause(x , y);
    }
    vector<ll>vis(2*n,0);
    //its time to do the kosaraju's algo
    for(int i = 0 ; i < 2*n ; i++)
    {
        if(!vis[i])
        {
            dfs(i, adj_list, vis);
        }
    }
    vector<ll>vis2(2*n,0);
    //we have already flipped the graph , nowjust traverse in that order
    res.resize(2*n);
    ll comp = 0;
    while(!st.empty())
    {
        auto itr = st.top();
        st.pop();
        if(!vis2[itr])
        {
            dfs_reversed(itr,vis2,comp);
            comp++;
        }
    }
    bool contradict = false;
    //time to check whether to include the element or not
    for(int i = 0 ; i < n ;i++)
    {
        if(res[i] == res[negate_this(i)])
        {
            contradict = true;
            break;
        }
    }
    // for(int i = 0 ; i < 2*n ;i++)
    // {
    //     cout<<res[i]<<" ";
    // }
    // cout<<endl;
    if(contradict == true)
    {
        cout<<"IMPOSSIBLE"<<endl;
    }
    else
    {
        for(int i = 0 ; i < n ; i ++)
        {
            if(res[i] > res[negate_this(i)])
            {
                cout<<'+'<<" ";
            }
            else
            {
                cout<<'-'<<" ";
            }
        }
        cout<<endl;
    }
 
}