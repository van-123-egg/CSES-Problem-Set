#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
    bool compare(pair<pair<long long, long long>,long long> &x, pair<pair<long long, long long>,long long>&y)
    {
        if(x.first.second == y.first.second)
        {
            return x.first.first < x.first.first;
        }
        return x.first.second < y.first.second;
    }
int main()
{
    long long n;
    cin>>n;
    long long deadline = 0;
    vector<pair<pair<long long,long long>,long long>>projects(n);
    for(long long i = 0;i<n;i++)
    {
        long long start , end , value;
        cin>>start>>end>>value;
        deadline = max(deadline , end);
        projects[i] = {{start, end},value};
    }//just sorting by the end days
    sort(projects.begin(), projects.end(),compare);
    //make the 1d dp
    vector<long long>dp(n);
    dp[0] = projects[0].second;
    for(long long i = 1 ; i < n; i++)
    {
        long long currentreward = projects[i].second;
        long long startday = projects[i].first.first;
        //check if there is a prev compatible index
        long long low = 0 , high = i-1;
        long long prev_idx = -1;
        while(low <= high)
        {
            long long mid = (low + high)/2;
            if(projects[mid].first.second < startday)
            {
                prev_idx = mid;
                low = mid + 1;//looking for a more recent value
            }
            else
            {
                high = mid - 1;
            }
        }
        if(prev_idx != -1)
        {
            currentreward += dp[prev_idx];
        }
        long long reward_without_taking = dp[i-1];
        dp[i] = max(currentreward , reward_without_taking);
    }
    cout<<dp[n-1]<<endl;
    
}