#include <iostream>
#include <vector>
#include <queue>
#include <map>
 
#define ll long long
using namespace std;
 
vector<ll> parent;
vector<ll>sizes;
struct compare
{
    bool operator()(pair<int, pair<int, int>> &x, pair<int, pair<int, int>> &y) const
    {
        return x.first > y.first;
    }
};
// make the findparent
ll findparent(ll x)
{
    if (x != parent[x])
        return parent[x] = findparent(parent[x]);
    return x;
}
// make the union function by size
void unionf(ll u, ll v)
{
    ll pu = findparent(u);
    ll pv = findparent(v);
    if (pu != pv)
    {
        parent[pv] = pu;
        sizes[pu] += sizes[pv];
    }
    return;
}
 
int main()
{
    ll n, m;
    cin >> n >> m;
    //make the parent array
    //also a map to store the count of nodes having parent i
    //keep a variable to
    map<int,int>count_nodes;
    parent.resize(n);
    sizes.resize(n,1);
    ll maxnodes = -1;
    for(int i = 0 ; i < n ; i++)
    {
        parent[i] = i;
        count_nodes[i] = 1;
    }
    // now go over all the queries
    for(int i = 0 ; i < m ;i++)
    {
        ll u , v;
        cin>>u>>v;
        ll pu = findparent(u-1);
        ll pv = findparent(v-1);
        if(pu == pv)
        {
            cout << count_nodes.size() << " " << maxnodes << endl;
            continue;
        }
        unionf(u-1,v-1);
        maxnodes = max(maxnodes , sizes[pu]);
        count_nodes.erase(pv);
        cout<<count_nodes.size()<<" "<<maxnodes<<endl;
    }
    
}