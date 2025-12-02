#include<iostream>
#include <vector>
#include <queue>
 
#define ll long long
using namespace std;
 
vector<ll> parent;
struct compare
{
    bool operator()(pair<int, pair<int, int>> &x, pair<int, pair<int, int>>&y)const{
        return x.first > y.first;
    }
};
//make the findparent
ll findparent(ll x)
{
    if(x != parent[x])
    return parent[x] = findparent(parent[x]);
    return x;
}
//make the union function
void unionf(ll u, ll v)
{
    ll pu = findparent(u);
    ll pv = findparent(v);
    if(pu != pv)
    {
        parent[pu] = pv;
    }
    return;
}
 
int main()
{
    ll n , m;
    cin>>n>>m;
    vector<vector<ll>>edges(m,vector<ll>(3));
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, compare> pq;
    for(int i = 0 ; i < m ;i++)
    {
        ll a , b , c;
        cin>>a>>b>>c;
        edges[i][0] = a-1;
        edges[i][1] = b-1;
        edges[i][2] = c;//the weight of the edge
        pq.push({edges[i][2] , {edges[i][0] , edges[i][1]}});
    }
    //make the priority queue according to the weight
    vector<ll> vis(n, 0);
    ll count = 0;
    ll weight = 0;
    bool notcomplete = false;
    //make the parent array for DSU
    parent.resize(n);
    for(int i = 0 ; i < n ; i++)
    {
        parent[i ] = i;
    }
    //go over all the edges and see if you can put it into the min spanning tree
    while(!pq.empty())
    {
        auto itr = pq.top();
        pq.pop();
        ll wt = itr.first;
        ll u = itr.second.first;
        ll v = itr.second.second;
        ll parent_u = findparent(u);
        ll parent_v = findparent(v);
        if(parent_u == parent_v)
        {
            continue;
        }
        if (count == n - 1)
        break;
        vis[u] = 1;
        vis[v] = 1;
        unionf(u,v);
        count++;
        weight += wt;
        
    }
    ll eventual_parent = findparent(0);
    for(int i = 1; i < n ; i++)
    {
        ll p_i = findparent(i);
        if(p_i != eventual_parent)
        {
            notcomplete = true;
            break;
        }
    }
    if(notcomplete == true)
    cout<<"IMPOSSIBLE"<<endl;
    else
    cout<<weight<<endl;
 
}