#include<iostream>
#include <vector>
#include <queue>
using namespace std;
 
vector<vector<char>>grid;
vector<int>dx = { -1 ,0,+1 ,0};
vector<int> dy = {0, +1, 0, -1};
 
void bfs(int i, int j, vector<vector<char>> &grid, vector<vector<int>> &vis)
{
    int n = grid.size();
    int m = grid[0].size();
 
    queue<pair<int,int>>q;
    q.push({i,j});
    vis[i][j] = 1;
    while(!q.empty())
    {
        auto itr = q.front();
        q.pop();
        int x = itr.first;
        int y = itr.second;
        for(int i = 0 ; i < 4; i++)
        {
            int newx = x + dx[i];
            int newy = y + dy[i];
            if(newx >=0 && newx < n && newy >= 0 && newy < m && grid[newx][newy] == '.' && !vis[newx][newy])
            {
                vis[newx][newy] = 1;
                q.push({newx, newy});
            }
        }
    }
    return;
 
}
 
int main()
{
    int n,m;
    cin>>n>>m;
    grid.resize(n,vector<char>(m));
    vector<vector<int>> vis(n, vector<int>(m,0));
    int count = 0;
    for(int i = 0 ; i < n;i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin>>grid[i][j];
        }
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if(grid[i][j] == '.' && vis[i][j] != 1)
            {
                bfs(i,j,grid,vis);
                count++;
            }
        }
    }
    cout<<count<<endl;
}