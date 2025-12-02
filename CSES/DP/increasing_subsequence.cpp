#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
using namespace std;
 
int main()
{
    int n ; 
    cin>>n;
    vector<int>subsequence;
    for(int i = 0;i<n;i++)
    {
        int value;
        cin>>value;
        int idx = lower_bound(subsequence.begin(), subsequence.end(),value) - subsequence.begin();
        //gives the value that is just greator than this current value
        if(idx == subsequence.size())//we didn't find a larger element
        {
            subsequence.push_back(value);
        }
        else
        {
            subsequence[idx] = value;
        }
 
    }
    cout<<subsequence.size()<<endl;
}