#include<iostream>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;
#define MOD 1000000007
 
 
vector<long long>segtree;
void update(long long node , long long start ,long long end, long long idx , long long value)
{
    if(start == end)
    {
        segtree[node] = value;
        return;
    }
    long long mid = (start + end)/2;
    if(idx >= start && idx <= mid)
    {
        update(2*node,start, mid, idx, value);
    }
    else{
        update(2 * node+1, mid+1, end, idx, value);
    }
    segtree[node] = (segtree[2*node] + segtree[2*node + 1])%MOD;
    return;
}
 
long long query(long long node, long long start, long long end , long long l ,long long r)
{
    if(r < start || l > end || l > r)
    {
        return 0;
    }
    if(start >= l && end <= r)
    return segtree[node];
    long long mid = (start + end)/2;
    long long left = query(2*node, start , mid, l , r);
    long long right = query(2*node+1, mid +1, end, l, r);
    return (left+right)%MOD;
 
}
 
int main()
{
    long long n; 
    cin>>n;
    vector<long long>arr(n);
    vector<long long>unique_val;
    for(long long i = 0 ; i < n ; i++)
    {
        cin>>arr[i];
        unique_val.push_back(arr[i]);
    }
    sort(unique_val.begin() , unique_val.end());
    unique_val.erase(unique(unique_val.begin(), unique_val.end()) , unique_val.end());
    map<long long,long long>val_compressed;
    long long unique_size = unique_val.size();
    for(long long i = 0 ; i < unique_size ;i++)
    {
        val_compressed[unique_val[i]] = i + 1;
    }
    //make the segment tree
    segtree.resize(4 * unique_size + 5 , 0);
    for(long long i = 0 ; i < n ; i++)
    {
        long long compressed_value = val_compressed[arr[i]];
        long long smaller_value = query(1 , 1 , unique_size , 1 , compressed_value);//node, start, end, l , r
        long long new_value = (1 + smaller_value)%MOD; 
        //time to update the value
        update(1 , 1 , unique_size , compressed_value , new_value);//node , start ,  end , idx , value
    }
    cout<<query(1, 1, unique_size , 1 , unique_size)<<endl;
 
 
}