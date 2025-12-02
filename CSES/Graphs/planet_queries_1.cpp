#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include <algorithm>
#define ll long long
using namespace std;
#define REP(i, n) for (int i = 0; i < n; i++)
#define MOD 1000000007
 
ll startnode = -1;
ll endnode = -1;
ll LOG = 30;// this is the maximum no of rows we need
vector<vector<ll>> up;
 
void build(vector<ll>&parent)
{
    ll n = parent.size();
    up.resize(LOG, vector<ll>(n));
    // fill the first row
    for (int i = 0; i < n; i++)
    {
        up[0][i] = parent[i]-1;
    }
    // now fill the up table
    for (int i = 1; i < LOG; i++)
    {
        for (int j = 0; j < n; j++)
        {
            up[i][j] = up[i - 1][up[i - 1][j]];
        }
    }
    return;
}
 
ll query(ll src , ll jumps)
{
    ll current = src;
    //check all the bits inside the jumps
    for(int i = 0 ; i < LOG ; i++)
    {
        if(jumps & (1 << i))//if the bit is set
        {
            current = up[i][current];
        }
    }
    return current;
}
 
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, q;
    cin >> n >> q; // n is the number of roads and m is the number of cities
    vector<ll>parent(n);
    for(int i = 0 ; i < n; i++)
    {
        cin>>parent[i];
    }
    build(parent);
    vector<vector<ll>>queries(q,vector<ll>(2));
    for(int i = 0 ; i < q ; i++)
    {
        cin>>queries[i][0]>>queries[i][1];
        cout<<query(queries[i][0]-1 , queries[i][1])+1<<endl;
    }
    // cout<<endl;
 
    
 
    
}