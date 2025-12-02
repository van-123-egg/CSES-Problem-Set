#include<iostream>
#include <vector>
// #include <>
 
using namespace std;
#define MOD 1000000007
int n, m;
int tilings[10001][1<<(10)];
 
 
void fillcol(int col , int idx , int curr_mask , int next_mask)
{
    if(idx == n)//we have filled all the cells of the current row
    {
        tilings[col + 1][next_mask] = (tilings[col][curr_mask] + tilings[col + 1][next_mask])%MOD;
        return;
    }
    //see if the cell is already blocked
    if(curr_mask & (1 << idx))
    {
        fillcol(col , idx + 1, curr_mask, next_mask);
    }
    else
    {
        //try to put the horizontal tile
        fillcol(col , idx + 1 ,curr_mask , next_mask | (1<<idx));
        //try to put the vertical tile here
        if(idx + 1 < n && !(curr_mask & (1 << (idx + 1))))
        {
            fillcol(col ,idx + 2, curr_mask , next_mask);
        }
    }
}
 
int main()
{
    cin>>n>>m;
    tilings[0][0] = 1;
    for(int col = 0 ; col < m ; col++)
    {
        for(int mask = 0 ; mask < (1<<n); mask++)
        {
            if(tilings[col][mask] > 0)
            {
                fillcol(col, 0 , mask , 0);
            }
        } 
    }
    cout<<tilings[m][0]<<endl;
}