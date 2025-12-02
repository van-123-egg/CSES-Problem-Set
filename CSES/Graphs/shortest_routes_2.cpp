#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include <algorithm>
#define ll long long
using namespace std;
 
int main()
{
    ll n, m,q;
    cin >> n >> m >> q; // n is the number of roads and m is the number of cities
    // vector<vector<ll>> edges(m, vector<ll>(3,INT_MAX));
    // for (int i = 0; i < m; i++)
    // {
    //     ll u, v, wt;
    //     cin >> u >> v >> wt;
    //     edges[i][0] = u;
    //     edges[i][1] = v;
    //     edges[i][2] = min(wt,edges[i][2]);
    // }
   //make the adjacency matrix
   vector<vector<ll>>adj_mat(n,vector<ll>(n,LLONG_MAX));
   for(int i = 0 ; i < m ; i++)
   {
       ll u, v, wt;
       cin >> u >> v >> wt;
       adj_mat[u-1][v-1] = min(wt,adj_mat[u-1][v-1]);
       adj_mat[v-1][u-1] = min(wt , adj_mat[v-1][u-1]);
   }
   for(int i = 0 ; i < n ; i ++)
   {
    adj_mat[i][i] = 0;
   }
   //time to make the dp matrix
   vector<vector<ll>>dp = adj_mat;
   for(int k = 0 ; k < n ; k++)//you'll go through every node
   {
    for(int i = 0 ; i < n ;i++)// and see what affect does it creates for other pair
    {
        for(int j = 0 ; j < n ; j++)
        {
            if (dp[i][k] != LLONG_MAX && dp[k][j] != LLONG_MAX)
            {
                dp[i][j] = min(dp[i][j] , dp[i][k] + dp[k][j]);
            }
        }
    }
   }
   //now traverse through all the queries
   for(int i = 0 ; i < q ; i++)
   {
        int u , v;
        cin>>u>>v;
        if (dp[u - 1][v - 1] == LLONG_MAX)
        {
            cout<<-1<<endl;
        }
        else
        cout<<dp[u-1][v-1]<<endl;
   }
 
 
 
}