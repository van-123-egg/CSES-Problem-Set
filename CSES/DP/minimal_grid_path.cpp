#include <bits/stdc++.h>
#include <iostream>
#include <vector>
using namespace std;
 
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
 
    int n;
    cin >> n;
    vector<string> grid(n);
    for (int i = 0; i < n; i++)
    {
        cin >> grid[i];
    }
 
    // total (n-1) steps right and (n-1) steps down we need to take
    // so in answer string there will be total (2n-2) + 1 = 2n - 1 character
    int total_steps = 2 * n - 2;
 
    string ans = "";
    vector<vector<int>> seen(n, vector<int>(n, -1));
    ans.push_back(grid[0][0]);
    vector<pair<int, int>> cur = {{0, 0}};
    seen[0][0] = -1;
 
    for (int i = 0; i < total_steps; i++)
    {
        char minChar = 'Z' + 1;
        vector<pair<int, int>> next;
        next.clear();
 
        for (auto it : cur)
        {
            int x = it.first;
            int y = it.second;
            if (x + 1 < n)
                minChar = min(minChar, grid[x + 1][y]);
            if (y + 1 < n)
                minChar = min(minChar, grid[x][y + 1]);
        }
 
        ans.push_back(minChar);
 
        for (auto it : cur)
        {
            int x = it.first;
            int y = it.second;
            if (x + 1 < n && grid[x + 1][y] == minChar && seen[x + 1][y] != i)
            {
                next.push_back({x + 1, y});
                seen[x + 1][y] = i;
            }
            if (y + 1 < n && grid[x][y + 1] == minChar && seen[x][y + 1] != i)
            {
                next.push_back({x, y + 1});
                seen[x][y + 1] = i;
            }
        }
 
        cur = next;
    }
 
    cout << ans;
 
    return 0;
}