#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
 
using namespace std;
 
vector<vector<char>> grid;
vector<vector<pair<int,int>>>parent;
vector<int> dx = {-1, 0, +1, 0};
vector<int> dy = {0, +1, 0, -1};
 
pair<pair<int,int>,int> bfs(int i, int j, vector<vector<char>> &grid, vector<vector<int>> &vis)
{
    int n = grid.size();
    int m = grid[0].size();
 
    queue<pair<pair<int,int>, int>> q;
    q.push({{i, j},0});
    vis[i][j] = 1;
    while (!q.empty())
    {
        auto itr = q.front();
        q.pop();
        int x = itr.first.first;
        int y = itr.first.second;
        int dist = itr.second;
        if(grid[x][y] == 'B')
        return {{x,y},itr.second};
        for (int i = 0; i < 4; i++)
        {
            int newx = x + dx[i];
            int newy = y + dy[i];
            if (newx >= 0 && newx < n && newy >= 0 && newy < m && (grid[newx][newy] == '.' || grid[newx][newy] == 'B') && !vis[newx][newy])
            {
                vis[newx][newy] = 1;
                parent[newx][newy] = {x,y};
                q.push({{newx, newy} , dist+1});
            }
        }
    }
    return {{-1,-1},0};
}
 
int main()
{
    int n, m;
    cin >> n >> m;
    grid.resize(n, vector<char>(m));
    parent.resize(n, vector<pair<int,int>>(m));
    bool flag = true;
    vector<vector<int>> vis(n, vector<int>(m, 0));
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> grid[i][j];
        }
    }
    pair<pair<int,int>, int> temp;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (grid[i][j] == 'A')
            {
                temp = bfs(i, j, grid,vis);
                // cout<<temp.first<<" "<<
                if(temp.first.first == -1)
                flag = false;
            }
        }
    }
    //now its time to backtrack
    if(flag == false)
    {
        cout<<"NO"<<endl;
    }
    else
    {
        cout<<"YES"<<endl;
        string res = "";
        int x = temp.first.first;
        int y = temp.first.second;
        cout<<temp.second<<endl;
        // cout<<x<<" "<<y<<endl;
        // for(int i = 0 ; i < n ;i++)
        // {
        //     for(int j = 0 ; j < m ;j ++)
        //     {
        //         cout<<parent[i][j].first<<","<<parent[i][j].second<<" ";
        //     }
        //     cout<<endl;
        // }
        while(grid[x][y] != 'A')
        {
            int newx = parent[x][y].first;
            int newy = parent[x][y].second;
            int changex = newx - x;
            int changey = newy - y;
            if(changex == -1 && changey == 0)
            {
                res+= "D";
            }
            else if(changex == +1 && changey == 0)
            {
                res += "U";
            }
            else if(changex == 0 && changey == -1)
            {
                res += "R";
            }
            else
            {
                res += "L";
            }
            x = newx;
            y = newy;
        }
        //reverse the string
        reverse(res.begin(),res.end());
        cout<<res<<endl;
    }
}