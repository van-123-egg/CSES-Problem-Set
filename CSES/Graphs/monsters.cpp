#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include <algorithm>
 
using namespace std;
 
int finish_x = -1;
int finish_y = -1;
 
int main()
{
    int n, m;
    cin >> n >> m; 
    vector<vector<char>>arr(n,vector<char>(m));
    for(int i = 0 ; i < n ; i ++)
    {
        for(int j = 0 ; j < m ; j++)
        {
            cin>>arr[i][j];
        }
    }
    //make the combined queue
    queue<pair<int, int>>q;
    // find the coords of the monsters and the man and put them in a queue
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if(arr[i][j] == 'M')
            {
                q.push({i,j});
            }
        }
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (arr[i][j] == 'A')
            {
                q.push({i, j});
            }
        }
    }
    while(!q.empty())
    {
        auto [x,y] = q.front();
        q.pop();
        //try going up
        if(x - 1 >= 0 && arr[x-1][y] == '.')
        {
            arr[x-1][y] = (arr[x][y] == 'M') ? 'M' : 'U';
            q.push({x-1,y});
        }
        //try going left
        if (y - 1 >= 0 && arr[x][y-1] == '.')
        {
            arr[x][y-1] = (arr[x][y] == 'M') ? 'M' : 'L';
            q.push({x, y-1});
        }
        //try going right
        if (y+1 < m && arr[x][y+1] == '.')
        {
            arr[x][y+1] = (arr[x][y] == 'M') ? 'M' : 'R';
            q.push({x, y+1});
        }
        //try going down
        if (x + 1 < n && arr[x+1][y] == '.')
        {
            arr[x+1][y] = (arr[x][y] == 'M') ? 'M' : 'D';
            q.push({x + 1, y});
        }
    }
    //lets try to print the whole grid once
    // for (int i = 0; i < n; i++)
    // {
    //     for (int j = 0; j < m; j++)
    //     {
    //         cout<<arr[i][j];
    //     }
    //     cout<<endl;
    // }
    //its time to find the endpoints where we can escape
    //search in the first col and the last col
    for(int i = 0 ; i < n ; i++)
    {
        if(arr[i][0] != '#' && arr[i][0] != 'M' && arr[i][0] != '.')
        {
            finish_x = i;
            finish_y = 0;
        }
        if (arr[i][m-1] != '#' && arr[i][m-1] != 'M' && arr[i][m-1] != '.')
        {
            finish_x = i;
            finish_y = m-1;
        }
    }
    //search in the first row and the last row
    for(int i = 0 ; i < m ;i++)
    {
        if (arr[0][i] != '#' && arr[0][i] != 'M' && arr[0][i] != '.')
        {
            finish_x = 0;
            finish_y = i;
        }
        if (arr[n-1][i] != '#' && arr[n-1][i] != 'M' && arr[n-1][i] != '.')
        {
            finish_x = n-1;
            finish_y = i;
        }
    }
    // cout<<finish_x<<" "<<finish_y<<endl;
    if(finish_x == -1)
    {
        cout<<"NO"<<endl;
    }
    //we found atleast one candidate
    else
    {
        cout<<"YES"<<endl;
        string res = "";
        int x = finish_x;
        int y = finish_y;
        while(arr[x][y] != 'A')
        {
            res += arr[x][y];
            if(arr[x][y] == 'L')
            {
                y++;
            }
            else if (arr[x][y] == 'R')
            {
                y--;
            }
            else if (arr[x][y] == 'D')
            {
                x--;
            }
            else
            {
                x++;
            }
        }
        reverse(res.begin(),res.end());
        cout<<res.size()<<endl;
        cout<<res<<endl;
 
    }
 
}